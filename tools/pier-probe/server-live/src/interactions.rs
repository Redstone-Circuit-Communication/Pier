//! Player interactions and their server-side effects in an isolated overworld chunk.

use super::expect;
use levilamina::game::simulation::{self, SimPlayer};
use levilamina::plugin::event::{self, names, Event, Listener};
use levilamina::{Block, GameMode, Host, ItemStack, Logger, Result, World};
use std::sync::{
    atomic::{AtomicUsize, Ordering},
    Arc,
};

fn with_cells(cells: &[Block], run: impl FnOnce() -> Result<()>) -> Result<()> {
    for cell in cells {
        expect(
            cell.is_air()?,
            &format!("occupied fixture cell {:?}", cell.position()),
        )?;
    }
    let check = run();
    check.and(clear_cells(cells))
}

fn clear_cells(cells: &[Block]) -> Result<()> {
    let mut cleanup = Ok(());
    for cell in cells {
        let clear = || {
            if !cell.is_air()? {
                cell.set("minecraft:air")?;
            }
            Ok(())
        };
        cleanup = cleanup.and(clear());
    }
    cleanup
}

fn with_bot(name: &str, run: impl FnOnce(&SimPlayer) -> Result<()>) -> Result<()> {
    let bot = simulation::spawn(name, 0, 7.5, 144., 5.5)?;
    let result = bot
        .player()
        .set_gamemode(GameMode::Survival)
        .and_then(|()| run(&bot));
    result.and(bot.despawn())
}

fn watch(
    id: &str,
    filter: impl Fn(&mut Event<'_>) -> bool + Send + Sync + 'static,
    veto: bool,
) -> Result<(Listener, Arc<AtomicUsize>)> {
    let hits = Arc::new(AtomicUsize::new(0));
    let count = Arc::clone(&hits);
    let listener = event::subscribe(id, move |ev| {
        if ev
            .player()
            .is_some_and(|p| p.name.starts_with("PierInteract"))
            && ev.dim().ok() == Some(0)
        {
            Logger::get().info(&format!("[interaction] {}", ev.snbt()));
            if filter(ev) && ev.cancel().is_ok() == veto {
                count.fetch_add(1, Ordering::Relaxed);
            }
        }
    })?;
    Ok((listener, hits))
}

pub(super) fn milk_cow() -> Result<()> {
    with_bot("PierInteractMilk", |bot| {
        let player = bot.player();
        player.set_item(0, &ItemStack::create("minecraft:bucket", 1))?;
        player.set_selected_slot(0)?;
        let cow = World::get().spawn_mob(0, "minecraft:cow", 8.5, 144., 5.5)?;
        let check = (|| {
            cow.execute_event("minecraft:ageable_grow_up")?;
            expect(!cow.is_baby()?, "milking requires an adult cow")?;
            let (veto, hits) = watch(
                names::PLAYER_INTERACT_ENTITY,
                |ev| {
                    ev.str_at("item").ok() == Some("minecraft:bucket")
                        && ev.str_at("target").ok() == Some("minecraft:cow")
                        && ev.bool_at("targetIsPlayer").ok() == Some(false)
                },
                true,
            )?;
            let refused = player.interact(cow).is_err();
            expect(
                refused
                    && hits.load(Ordering::Relaxed) == 1
                    && player.carried_item()?.type_name()? == "minecraft:bucket",
                "cancelled milking changed the bucket or missed the callback",
            )?;
            drop(veto);
            player.interact(cow)?;
            expect(
                player.carried_item()?.type_name()? == "minecraft:milk_bucket"
                    && hits.load(Ordering::Relaxed) == 1,
                "milking failed after removing the listener",
            )
        })();
        check.and(cow.despawn())
    })
}

pub(super) fn armor_stand() -> Result<()> {
    use levilamina::EquipSlot;

    const HELMET: &str = "minecraft:iron_helmet";
    with_bot("PierInteractStand", |bot| {
        let player = bot.player();
        player.set_item(0, &ItemStack::create(HELMET, 1))?;
        player.set_selected_slot(0)?;
        let stand = World::get().spawn_mob(0, "minecraft:armor_stand", 8.5, 144., 5.5)?;
        let check = (|| {
            let (veto, hits) = watch(
                names::ARMOR_STAND_SWAP_ITEM,
                move |ev| ev.i64_at("standId").ok() == Some(stand.id()),
                true,
            )?;
            let _blocked = player.interact(stand);
            let held = player.carried_item()?.type_name()?;
            let empty = stand.equipped_item(EquipSlot::Helmet)?.is_null()?;
            let called = hits.load(Ordering::Relaxed);
            drop(veto);
            let retry = player.interact(stand);
            let final_hand = player.carried_item()?;
            let final_stand = stand.equipped_item(EquipSlot::Helmet)?.type_name()?;
            expect(
                called == 1 && held == HELMET && empty && hits.load(Ordering::Relaxed) == called
                    && retry.is_ok() && final_hand.is_null()? && final_stand == HELMET,
                &format!("calls={called}, hand after veto={held}, stand empty={empty}, retry={retry:?}, final hand={}, final helmet={final_stand}", final_hand.type_name()?),
            )
        })();
        check.and(stand.despawn())
    })
}

pub(super) fn attack_target() -> Result<()> {
    with_bot("PierInteractHit", |bot| {
        let target = World::get().spawn_mob(0, "minecraft:pig", 8.5, 144., 5.5)?;
        let check = (|| {
            let before = target.health()?;
            let (veto, hits) = watch(
                names::PLAYER_ATTACK_TARGET,
                |ev| {
                    ev.str_at("target").ok() == Some("minecraft:pig")
                        && ev.bool_at("targetKnown").ok() == Some(true)
                        && ev.bool_at("targetIsPlayer").ok() == Some(false)
                },
                true,
            )?;
            bot.player().attack(target)?;
            expect(
                target.health()? == before && hits.load(Ordering::Relaxed) == 1,
                "attack veto did not preserve health",
            )?;
            drop(veto);
            bot.player().attack(target)?;
            expect(
                target.health()? < before && hits.load(Ordering::Relaxed) == 1,
                "attack after unsubscribe did not lower health",
            )
        })();
        check.and(target.despawn())
    })
}

pub(super) fn change_mode() -> Result<()> {
    with_bot("PierInteractMode", |bot| {
        let player = bot.player();
        let (veto, hits) = watch(
            names::PLAYER_CHANGE_GAME_MODE,
            |ev| {
                ev.i32_at("from").ok() == Some(GameMode::Survival as i32)
                    && ev.i32_at("to").ok() == Some(GameMode::Creative as i32)
            },
            true,
        )?;
        player.set_gamemode(GameMode::Creative)?;
        expect(
            player.game_type()? == GameMode::Survival && hits.load(Ordering::Relaxed) == 1,
            "game mode changed despite the veto",
        )?;
        drop(veto);
        player.set_gamemode(GameMode::Creative)?;
        expect(
            player.game_type()? == GameMode::Creative && hits.load(Ordering::Relaxed) == 1,
            "game mode failed to change after unsubscribe",
        )
    })
}

pub(super) fn experience() -> Result<()> {
    with_bot("PierInteractXP", |bot| {
        let player = bot.player();
        player.set_level(0)?;
        player.set_experience(0.)?;
        let (veto, hits) = watch(
            names::PLAYER_ADD_EXPERIENCE,
            |event| event.i32_at("experience").ok() == Some(3),
            true,
        )?;
        player.add_experience(3)?;
        expect(
            hits.load(Ordering::Relaxed) == 1 && player.level()? == 0 && player.experience()? == 0.,
            "cancelled experience changed the player's level or progress, or the callback was missed",
        )?;
        drop(veto);
        player.add_experience(3)?;
        expect(
            hits.load(Ordering::Relaxed) == 1 && player.level()? == 0 && player.experience()? > 0.,
            "experience did not increase on retry or the removed listener ran",
        )
    })
}

pub(super) fn hotbar_slot() -> Result<()> {
    with_bot("PierInteractSlot", |bot| {
        let player = bot.player();
        player.set_item(2, &ItemStack::create("minecraft:apple", 2))?;
        player.set_selected_slot(0)?;
        let (listener, hits) = watch(
            names::PLAYER_CHANGE_SLOT,
            |event| {
                event.i32_at("from").ok() == Some(0)
                    && event.i32_at("to").ok() == Some(2)
                    && event.str_at("item").ok() == Some("minecraft:apple")
            },
            false,
        )?;
        let select = || -> Result<()> {
            player.set_selected_slot(2)?;
            let hand = player.carried_item()?;
            expect(
                player.selected_slot()? == 2
                    && hand.type_name()? == "minecraft:apple"
                    && hand.count()? == 2
                    && hits.load(Ordering::Relaxed) == 1,
                "slot change payload, selected index, held stack or listener count differed",
            )
        };
        select()?;
        drop(listener);
        player.set_selected_slot(0)?;
        select()
    })
}

pub(super) fn inventory_change() -> Result<()> {
    with_bot("PierInteractInv", |bot| {
        let player = bot.player();
        let old = ItemStack::create("minecraft:stone", 4);
        let new = ItemStack::create("minecraft:apple", 2);
        player.set_item(3, &old)?;
        let (listener, hits) = watch(
            names::PLAYER_INVENTORY_CHANGE,
            |event| {
                event.i32_at("slot").ok() == Some(3)
                    && event.str_at("oldItem").ok() == Some("minecraft:stone")
                    && event.i32_at("oldCount").ok() == Some(4)
                    && event.str_at("newItem").ok() == Some("minecraft:apple")
                    && event.i32_at("newCount").ok() == Some(2)
            },
            false,
        )?;
        let replace = || -> Result<()> {
            player.set_item(3, &new)?;
            let stack = player.item(3)?;
            expect(
                stack.type_name()? == "minecraft:apple"
                    && stack.count()? == 2
                    && hits.load(Ordering::Relaxed) == 1,
                "stored stack or count of matching inventory notifications differed",
            )
        };
        replace()?;
        drop(listener);
        player.set_item(3, &old)?;
        replace()
    })
}

pub(super) fn effects() -> Result<()> {
    with_bot("PierInteractFX", |bot| {
        let actor = bot.player().as_entity()?;
        let is_speed = move |ev: &mut Event<'_>| {
            ev.i64_at("actorId").ok() == Some(actor.id()) && ev.i32_at("effectId").ok() == Some(1)
        };
        let has_speed = || {
            Ok::<_, levilamina::Error>(
                actor
                    .effects()?
                    .iter()
                    .any(|e| e.id == "1" && e.amplifier == 1 && e.ticks > 0),
            )
        };
        let (veto, additions) = watch(
            names::ACTOR_GET_EFFECT,
            move |ev| {
                is_speed(ev)
                    && ev.i32_at("amplifier").ok() == Some(1)
                    && ev.i32_at("duration").ok() == Some(200)
            },
            true,
        )?;
        actor.add_effect("speed", 200, 1, false)?;
        expect(
            !has_speed()? && additions.load(Ordering::Relaxed) == 1,
            "cancelled speed effect was applied or callback missing",
        )?;
        drop(veto);
        let (end, removals) = watch(names::ACTOR_REMOVE_EFFECT, is_speed, false)?;
        actor.add_effect("speed", 200, 1, false)?;
        expect(
            has_speed()? && additions.load(Ordering::Relaxed) == 1,
            "speed was not applied after unsubscribe",
        )?;
        actor.remove_effect("speed")?;
        expect(
            !has_speed()? && removals.load(Ordering::Relaxed) == 1,
            "speed removal state or callback count differs",
        )?;
        drop(end);
        actor.add_effect("speed", 200, 1, false)?;
        expect(has_speed()?, "second application failed")?;
        actor.remove_effect("speed")?;
        expect(
            !has_speed()? && removals.load(Ordering::Relaxed) == 1,
            "removed listener received another speed removal",
        )
    })
}

pub(super) fn containers() -> Result<()> {
    let power = Block::at(0, 8, 144, 13);
    let piston = Block::at(0, 8, 144, 12);
    let chest = Block::at(0, 9, 144, 12);
    let dest = Block::at(0, 10, 144, 12);
    let cells = [power, piston, chest, dest];
    for cell in cells {
        expect(cell.is_air()?, "piston fixture needs empty cells")?;
    }
    let bot = simulation::spawn("PierInteractChest", 0, 9.5, 144., 11.5)?;
    let run = (|| {
        Host::get().execute_command(r#"setblock 8 144 12 piston ["facing_direction"=4]"#)?;
        chest.set("minecraft:chest")?;
        chest
            .container()
            .set_item(0, &ItemStack::create("minecraft:apple", 3))?;
        let (sub, hits) = watch(
            names::PLAYER_CLOSE_CONTAINER,
            move |e| {
                e.pos().ok() == Some(chest.position())
                    && e.str_at("block").ok() == Some("minecraft:chest")
            },
            false,
        )?;
        let opened = Arc::new(AtomicUsize::new(0));
        let opens = Arc::clone(&opened);
        let screen = event::subscribe(names::PLAYER_OPEN_CONTAINER_SCREEN, move |e| {
            if e.player().is_some_and(|p| p.name == "PierInteractChest")
                && e.str_at("owner").ok() == Some("block")
                && e.i32_at("ownerX").ok() == Some(9)
                && e.i32_at("ownerY").ok() == Some(144)
                && e.i32_at("ownerZ").ok() == Some(12)
            {
                opens.fetch_add(1, Ordering::Relaxed);
            }
        })?;
        bot.interact_block(9, 144, 12, 1)?;
        expect(
            opened.load(Ordering::Relaxed) == 1,
            "container screen did not open on the test chest",
        )?;
        drop(screen);
        power.set("minecraft:redstone_block")?;
        Host::get().schedule_after(std::time::Duration::from_secs(2), move || {
            let verify = (|| {
                let moved = dest.name()?;
                let count = hits.load(Ordering::Relaxed);
                expect(
                    moved == "minecraft:chest" && count == 1,
                    &format!("moved block={moved}, close callbacks={count}"),
                )?;
                expect(
                    dest.container().item(0)?.count()? == 3,
                    "chest lost its contents during movement",
                )
            })();
            drop(sub);
            let cleanup = clear_cells(&cells);
            let removed = SimPlayer::by_name("PierInteractChest").despawn();
            super::report("event.close_moved_chest", verify.and(cleanup).and(removed));
        })?;
        Ok(())
    })();
    if run.is_err() {
        let cleanup = clear_cells(&cells);
        let removed = bot.despawn();
        cleanup.and(removed)?;
    }
    run
}

pub(super) fn sleep() -> Result<()> {
    let head = Block::at(0, 8, 144, 6);
    let foot = Block::at(0, 8, 144, 5);
    let floor = [Block::at(0, 8, 143, 5), Block::at(0, 8, 143, 6)];
    with_cells(&[head, foot, floor[0], floor[1]], || {
        with_bot("PierInteractSleep", |bot| {
            for b in floor {
                b.set("minecraft:stone")?;
            }
            with_bot("PierInteractBuild", |builder| {
                let player = builder.player();
                player.set_item(0, &ItemStack::create("minecraft:bed", 1))?;
                player.set_selected_slot(0)?;
                player.as_entity()?.set_rotation(30., 0.)?;
                builder.use_item_on(8, 143, 5, 1)
            })?;
            expect(
                foot.name()? == "minecraft:bed" && head.name()? == "minecraft:bed",
                &format!("bed foot={} head={}", foot.read()?.snbt, head.read()?.snbt),
            )?;
            let world = World::get();
            let old = world.time()?;
            world.set_time(18000)?;
            let run = (|| {
                let pl = bot.player();
                let (veto, starts) = watch(
                    names::PLAYER_SLEEP,
                    move |e| e.pos().ok() == Some(head.position()),
                    true,
                )?;
                let _ = bot.interact_block(8, 144, 6, 1);
                expect(
                    starts.load(Ordering::Relaxed) == 1 && !pl.is_sleeping()?,
                    "cancelled sleep was not observed awake",
                )?;
                drop(veto);
                let (sub, stops) = watch(
                    names::PLAYER_STOP_SLEEP,
                    |e| {
                        e.bool_at("forceful").ok() == Some(true)
                            && e.bool_at("updateLevelList").ok() == Some(true)
                    },
                    false,
                )?;
                bot.interact_block(8, 144, 6, 1)?;
                expect(pl.is_sleeping()?, "retry did not put player to bed")?;
                pl.stop_sleeping(true)?;
                expect(
                    !pl.is_sleeping()? && stops.load(Ordering::Relaxed) == 1,
                    "expected one wake callback and an awake player",
                )?;
                drop(sub);
                bot.interact_block(8, 144, 6, 1)?;
                expect(pl.is_sleeping()?, "second sleep failed")?;
                pl.stop_sleeping(true)?;
                expect(
                    !pl.is_sleeping()?
                        && starts.load(Ordering::Relaxed) == 1
                        && stops.load(Ordering::Relaxed) == 1,
                    "sleep subscriptions survived removal",
                )
            })();
            run.and(world.set_time(old))
        })
    })
}

pub(super) fn buckets() -> Result<()> {
    let base = Block::at(0, 8, 143, 5);
    let snow = Block::at(0, 8, 144, 5);
    with_cells(&[snow, base], || {
        base.set("minecraft:stone")?;
        for (place, event, before, after) in [
            (
                true,
                names::PLAYER_USE_BUCKET_PLACE,
                "minecraft:powder_snow_bucket",
                "minecraft:bucket",
            ),
            (
                false,
                names::PLAYER_USE_BUCKET_TAKE,
                "minecraft:bucket",
                "minecraft:powder_snow_bucket",
            ),
        ] {
            let pos = snow.position();
            let (sub, hits) = watch(
                event,
                move |ev| {
                    ev.pos().ok() == Some(pos)
                        && ev.str_at("item").ok() == Some(before)
                        && ev.str_at("block").ok() == Some("minecraft:powder_snow")
                        && ev.bool_at("byPlayer").ok() == Some(true)
                },
                true,
            )?;
            let attempt = |name, blocked| {
                with_bot(name, |bot| {
                    let player = bot.player();
                    player.set_item(0, &ItemStack::create(before, 1))?;
                    player.set_selected_slot(0)?;
                    let clicked = if place { base } else { snow };
                    let (x, y, z) = clicked.position();
                    let action = bot.use_item_on(x, y, z, 1);
                    let held = player.carried_item()?.type_name()?;
                    let block = snow.name()?;
                    let want = if place != blocked {
                        "minecraft:powder_snow"
                    } else {
                        "minecraft:air"
                    };
                    expect(block==want && held==if blocked {before} else {after} && hits.load(Ordering::Relaxed)==1,
                    &format!("place={place} blocked={blocked} action={action:?} block={block} held={held} calls={}",hits.load(Ordering::Relaxed)))
                })
            };
            let (one, two) = if place {
                ("PierInteractPlace", "PierInteractPour")
            } else {
                ("PierInteractTake", "PierInteractFill")
            };
            attempt(one, true)?;
            drop(sub);
            attempt(two, false)?;
        }
        Ok(())
    })
}
