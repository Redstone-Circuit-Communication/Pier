//! Gameplay event checks driven by a server-side simulated player.

use super::{expect, report};
use levilamina::game::simulation;
use levilamina::plugin::event::{self, names, Event, Listener};
use levilamina::{Ability, Block, Entity, EquipSlot, GameMode, Host, ItemStack, Logger, Result};
use std::sync::{
    atomic::{AtomicI64, AtomicUsize, Ordering},
    Arc,
};
use std::time::Duration;

const PLAYER: &str = "PierContractUse";
const BASE: (i32, i32, i32) = (8, 80, 5);

fn watch(
    id: &'static str,
    player: &'static str,
    filter: impl Fn(&mut Event<'_>) -> bool + Send + Sync + 'static,
) -> Result<(Listener, Arc<AtomicUsize>)> {
    let calls = Arc::new(AtomicUsize::new(0));
    let hits = Arc::clone(&calls);
    let sub = event::subscribe(id, move |ev| {
        if ev.player().is_some_and(|p| p.name == player) && ev.dim().ok() == Some(0) {
            Logger::get().info(&format!("[gameplay-event] {}", ev.snbt()));
            if filter(ev) && ev.cancel().is_ok() {
                hits.fetch_add(1, Ordering::Relaxed);
            }
        }
    })?;
    Ok((sub, calls))
}

pub(super) fn item_use() -> Result<()> {
    let base = Block::at(0, BASE.0, BASE.1, BASE.2);
    let placed = Block::at(0, BASE.0, BASE.1 + 1, BASE.2);
    expect(
        base.is_air()? && placed.is_air()?,
        "item-use fixture needs two empty cells",
    )?;
    let bot = simulation::spawn(PLAYER, 0, 6.5, 80., 6.5)?;
    let test = (|| {
        bot.player().set_gamemode(GameMode::Survival)?;
        base.set("minecraft:stone")?;
        let brick = ItemStack::create("minecraft:gold_block", 3);
        bot.player().set_item(0, &brick)?;
        bot.player().set_selected_slot(0)?;
        let (sub, hits) = watch(names::PLAYER_USE_ITEM_ON, PLAYER, |e| {
            e.pos().ok() == Some(BASE)
                && e.i32_at("face").ok() == Some(1)
                && e.str_at("item").ok() == Some("minecraft:gold_block")
        })?;
        let _attempt = bot.use_item_on(BASE.0, BASE.1, BASE.2, 1);
        let held = bot.player().carried_item()?.count()?;
        let refused = placed.is_air()?;
        let called = hits.load(Ordering::Relaxed);
        drop(sub);
        expect(
            called == 1 && refused && held == 3,
            "cancelled placement changed the world or stack",
        )?;
        Host::get().schedule_after(Duration::from_millis(600), move || {
            let retry = simulation::SimPlayer::by_name(PLAYER);
            let check = (|| {
                let build = retry.player().can_use_ability(Ability::Build)?;
                let result = retry.use_item_on(BASE.0, BASE.1, BASE.2, 1);
                let block = placed.name()?;
                let count = retry.player().carried_item()?.count()?;
                Logger::get().info(&format!(
                    "[gameplay-event] retry={result:?} build={build} block={block} count={count}"
                ));
                expect(
                    result.is_ok()
                        && block == "minecraft:gold_block"
                        && count == 2
                        && hits.load(Ordering::Relaxed) == called,
                    "placement did not complete after unsubscribe",
                )
            })();
            let clean = clear_placement(base, placed);
            let removed = retry.despawn();
            report("event.use_item_on_retry", check.and(clean).and(removed));
        })?;
        Ok(())
    })();
    if test.is_err() {
        let clean = clear_placement(base, placed);
        let removed = bot.despawn();
        clean?;
        removed?;
    }
    test
}

fn clear_placement(base: Block, placed: Block) -> Result<()> {
    if !placed.is_air()? {
        placed.set("minecraft:air")?;
    }
    if !base.is_air()? {
        base.set("minecraft:air")?;
    }
    Ok(())
}

pub(super) fn snowball() -> Result<()> {
    const NAME: &str = "PierThrowCheck";
    let bot = simulation::spawn(NAME, 0, 5.5, 144., 7.5)?;
    let start = (|| {
        let player = bot.player();
        player.set_gamemode(GameMode::Survival)?;
        player.set_selected_slot(2)?;
        player.set_item(2, &ItemStack::create("minecraft:snowball", 3))?;
        let holder = player.as_entity()?.id();
        let (veto, hits) = watch(names::PLAYER_SPAWN_PROJECTILE, NAME, |e| {
            e.str_at("projectile").ok() == Some("minecraft:snowball")
        })?;
        let launches = Arc::new(AtomicUsize::new(0));
        let observed = Arc::clone(&launches);
        let observer = event::subscribe(names::PLAYER_SPAWN_PROJECTILE, move |e| {
            if e.player().is_some_and(|p| p.name == NAME) {
                observed.fetch_add(1, Ordering::Relaxed);
            }
        })?;
        let created = Arc::new(AtomicI64::new(0));
        let projectile = Arc::clone(&created);
        let post = event::subscribe(names::PROJECTILE_CREATED, move |e| {
            if e.i64_at("spawnerId").ok() == Some(holder)
                && e.str_at("projectile").ok() == Some("minecraft:snowball")
            {
                projectile.store(e.i64_at("projectileId").unwrap_or(0), Ordering::Relaxed);
            }
        })?;
        let _attempt = bot.use_item();
        expect(
            hits.load(Ordering::Relaxed) == 1 && created.load(Ordering::Relaxed) == 0,
            "launch veto did not prevent snowball creation",
        )?;
        let before = launches.load(Ordering::Relaxed);
        drop(veto);
        Host::get().schedule_after(Duration::from_secs(1), move || {
            let sim = simulation::SimPlayer::by_name(NAME);
            let result = (|| {
                let held = sim.player().carried_item()?.count()?;
                sim.use_item()?;
                let after = sim.player().carried_item()?.count()?;
                let id = created.load(Ordering::Relaxed);
                let calls = launches.load(Ordering::Relaxed) - before;
                let live = Entity::list(Some(0))
                    .iter()
                    .any(|actor| actor.id == id && actor.type_name == "minecraft:snowball");
                expect(
                    calls == 1
                        && hits.load(Ordering::Relaxed) == 1
                        && held.checked_sub(1) == Some(after)
                        && live,
                    &format!(
                        "launches={calls}, stack={held}->{after}, created id={id}, live={live}"
                    ),
                )
            })();
            drop((observer, post));
            report("event.snowball_retry", result.and(sim.despawn()));
        })?;
        Ok(())
    })();
    if start.is_err() {
        bot.despawn()?;
    }
    start
}

pub(super) fn armor() -> Result<()> {
    let bot = simulation::spawn("PierGearCheck", 0, 6.5, 80., 6.5)?;
    let test = (|| {
        let actor = bot.player().as_entity()?;
        let helmet = ItemStack::create("minecraft:iron_helmet", 1);
        let (sub, hits) = watch(names::PLAYER_SET_ARMOR, "PierGearCheck", |e| {
            e.str_at("item").ok() == Some("minecraft:iron_helmet")
                && e.i32_at("count").ok() == Some(1)
                && e.i32_at("slot").ok() == Some(0)
        })?;
        actor.set_equipped_item(EquipSlot::Helmet, &helmet)?;
        let refused = actor.equipped_item(EquipSlot::Helmet)?.is_null()?;
        let called = hits.load(Ordering::Relaxed);
        drop(sub);
        actor.set_equipped_item(EquipSlot::Helmet, &helmet)?;
        expect(
            called == 1
                && hits.load(Ordering::Relaxed) == called
                && refused
                && actor.equipped_item(EquipSlot::Helmet)?.type_name()? == "minecraft:iron_helmet",
            &format!("armor calls={called}, empty after veto={refused}"),
        )
    })();
    bot.despawn()?;
    test
}

pub(super) fn totem() -> Result<()> {
    const TARGET: &str = "PierTotemVeto";
    let safe = "PierTotemAfter";
    let bot = simulation::spawn(TARGET, 0, 5.5, 80., 6.5)?;
    let test = (|| {
        let player = bot.player();
        player.set_gamemode(GameMode::Survival)?;
        player.set_offhand(&ItemStack::create("minecraft:totem_of_undying", 1))?;
        let actor = player.as_entity()?;
        let hits = Arc::new(AtomicUsize::new(0));
        let count = Arc::clone(&hits);
        let sub = event::subscribe(names::PLAYER_CONSUME_TOTEM, move |e| {
            if e.player()
                .is_some_and(|p| p.name == TARGET || p.name == safe)
                && e.dim().ok() == Some(0)
                && e.cancel().is_ok()
            {
                count.fetch_add(1, Ordering::Relaxed);
            }
        })?;
        Host::get().execute_command(&format!("damage {TARGET} 1000 entity_attack"))?;
        let health = actor.health()?;
        let dead = health <= 0.;
        Logger::get().info(&format!(
            "[gameplay-event] totem veto health={health} alive={:?} offhand={:?}",
            actor.is_alive(),
            player.offhand()?.type_name()
        ));
        let called = hits.load(Ordering::Relaxed);
        drop(sub);
        let control = simulation::spawn(safe, 0, 5.5, 80., 6.5)?;
        let retry = (|| {
            let p = control.player();
            p.set_gamemode(GameMode::Survival)?;
            p.set_offhand(&ItemStack::create("minecraft:totem_of_undying", 1))?;
            Host::get().execute_command(&format!("damage {safe} 1000 entity_attack"))?;
            let actor = p.as_entity()?;
            expect(
                dead && called == 1
                    && hits.load(Ordering::Relaxed) == called
                    && actor.is_alive()?
                    && actor.health()? == 1.
                    && p.offhand()?.is_null()?,
                &format!(
                    "totem calls={called}, died after veto={dead}, control health={:?}",
                    actor.health()
                ),
            )
        })();
        control.despawn()?;
        retry
    })();
    bot.despawn()?;
    test
}

/// Compares a spawn veto and its retry with the actors actually present in the level.
pub(super) fn mob_spawn() -> Result<()> {
    const KIND: &str = "minecraft:pig";
    const POS: (f64, f64, f64) = (10.5, 144., 5.5);
    let at_fixture = |event: &mut Event<'_>| {
        event.dim().ok() == Some(0)
            && event.str_at("_identifier.canonical").ok() == Some(KIND)
            && event.pos_f64().ok() == Some(POS)
    };
    let present = || {
        Entity::list(Some(0))
            .into_iter()
            .filter(|actor| {
                actor.type_name == KIND && Entity::from_id(actor.id).pos().ok() == Some(POS)
            })
            .map(|actor| actor.id)
            .collect::<Vec<_>>()
    };
    expect(present().is_empty(), "spawn fixture already contains a pig")?;
    let vetoes = Arc::new(AtomicUsize::new(0));
    let count = Arc::clone(&vetoes);
    let veto = event::subscribe(names::SPAWNING_MOB, move |event| {
        if at_fixture(event) && event.cancel().is_ok() {
            count.fetch_add(1, Ordering::Relaxed);
        }
    })?;
    let births = Arc::new(AtomicUsize::new(0));
    let count = Arc::clone(&births);
    let after = event::subscribe(names::SPAWNED_MOB, move |event| {
        if at_fixture(event)
            && event.i64_at("mob").is_ok_and(|ptr| ptr != 0)
            && event.cancel().is_err()
        {
            count.fetch_add(1, Ordering::Relaxed);
        }
    })?;
    let spawn = || levilamina::World::get().spawn_mob(0, KIND, POS.0, POS.1, POS.2);
    if let Ok(unexpected) = spawn() {
        unexpected.despawn()?;
        return expect(false, "cancelled spawn returned a live actor");
    }
    expect(
        vetoes.load(Ordering::Relaxed) == 1
            && births.load(Ordering::Relaxed) == 0
            && present().is_empty(),
        "cancelled spawn had a mob or missed the veto callback",
    )?;
    drop(veto);
    let retry = |expected_births| -> Result<()> {
        let actor = spawn()?;
        let check = expect(
            present() == [actor.id()]
                && births.load(Ordering::Relaxed) == expected_births
                && vetoes.load(Ordering::Relaxed) == 1,
            "spawned actor ID or number of pre/post callbacks differed",
        );
        check.and(actor.despawn())
    };
    retry(1)?;
    drop(after);
    retry(1)
}
