//! Console-triggered behavior tests for a disposable dedicated-server world.

mod gameplay;
mod interactions;
mod machines;
mod properties;
mod storage;

use levilamina::data::nbt::{NbtFormat, NbtValue};
use levilamina::game::simulation;
use levilamina::plugin::command::{self, CommandPermission, ParamType};
use levilamina::plugin::event::{self, names};
use levilamina::prelude::*;
use levilamina::{Block, BlockUpdate, Enchant, Error, ItemStack, Logger, World};
use std::sync::{
    atomic::{AtomicUsize, Ordering},
    Arc,
};
use std::time::Duration;

fn expect(ok: bool, why: &str) -> Result<()> {
    if ok {
        Ok(())
    } else {
        Err(Error(why.into()))
    }
}

fn report(case: &str, result: Result<()>) -> bool {
    let passed = result.is_ok();
    match result {
        Ok(()) => Logger::get().info(&format!("[server-contract] PASS {case}")),
        Err(err) => Logger::get().error(&format!("[server-contract] FAIL {case}: {err}")),
    }
    passed
}

fn player_score() -> Result<()> {
    let player = simulation::spawn("PierContractScore", 0, 5.5, 80., 5.5)?;
    let result = (|| {
        let actor = player.player().as_entity()?;
        actor.set_score_tag("Score 12")?;
        expect(actor.score_tag()? == "Score 12", "score was not stored")?;
        actor.set_score_tag("")?;
        expect(actor.score_tag()?.is_empty(), "score was not cleared")
    })();
    player.despawn()?;
    // A successful spawn must always produce a bot addressable by the requested name.
    if let Ok(again) = simulation::spawn("PierContractScore", 0, 5.5, 80., 5.5) {
        expect(
            again.try_is_simulated()?,
            "replacement bot could not be addressed",
        )?;
        again.despawn()?;
    }
    result
}

fn snapshots() -> Result<()> {
    let world = World::get();
    let pig = world.spawn_mob(0, "minecraft:pig", 4.5, 80., 4.5)?;
    let mut owned = vec![pig];
    let result = (|| {
        expect(
            pig.score_tag().is_err() && pig.set_score_tag("no field").is_err(),
            "pig accepted an unsupported score field",
        )?;
        pig.set_name_tag("Original")?;
        let pos = pig.pos()?;
        let snapshot = pig.snapshot()?.to_snbt();
        let copy = world.spawn_entity_nbt(0, &snapshot, None)?;
        owned.push(copy);
        let target = (6.5, 81., 4.5);
        let moved = world.spawn_entity_nbt(0, &snapshot, Some(target))?;
        owned.push(moved);
        Logger::get().info(&format!(
            "[server-contract] snapshot IDs {:?}; positions {:?}, {:?}",
            [pig.id(), copy.id(), moved.id()],
            copy.pos()?,
            moved.pos()?
        ));
        expect(
            pig != copy && copy != moved && pig != moved,
            "snapshot IDs were reused",
        )?;
        expect(
            copy.type_name()? == "minecraft:pig" && moved.type_name()? == "minecraft:pig",
            "wrong spawned type",
        )?;
        expect(
            copy.pos()? == pos && moved.pos()? == target,
            "saved or overridden position was lost",
        )?;
        expect(
            copy.name_tag()? == "Original" && moved.name_tag()? == "Original",
            "snapshot properties were not loaded",
        )?;
        copy.set_name_tag("Changed")?;
        expect(
            copy.name_tag()? == "Changed"
                && pig.name_tag()? == "Original"
                && moved.name_tag()? == "Original",
            "actor writes were not independent",
        )?;
        if let Ok(unexpected) = world.spawn_entity_nbt(0, "{}", None) {
            owned.push(unexpected);
            return Err(Error("an empty compound spawned an actor".into()));
        }
        Ok(())
    })();
    let mut removed = true;
    for actor in &owned {
        removed &= actor.despawn().is_ok();
    }
    Host::get().schedule_after(Duration::from_millis(500), move || {
        report(
            "snapshot.cleanup",
            expect(
                removed && owned.iter().all(|actor| !actor.exists()),
                "an audit actor remains",
            ),
        );
    })?;
    result
}

fn item_snapshot() -> Result<()> {
    let mut stack = ItemStack::create("minecraft:apple", 3);
    expect(
        stack.count()? == 3 && stack.custom_name()?.is_empty(),
        "wrong original item",
    )?;
    stack.set_count(6)?;
    stack.set_custom_name("Six apples")?;
    expect(
        stack.count()? == 6 && stack.custom_name()? == "Six apples",
        "cached fields survived a transform",
    )?;
    for name in ["true", "false"] {
        stack.set_custom_name(name)?;
        let nbt = NbtValue::parse(stack.snbt())?;
        expect(
            stack.custom_name()? == name && nbt.get_str("tag.display.Name")? == name,
            "the item snapshot changed a string name into a byte tag",
        )?;
        for format in [NbtFormat::LittleEndian, NbtFormat::Network] {
            let decoded = NbtValue::from_binary(&nbt.to_binary(format)?, format)?;
            expect(decoded == nbt, "binary NBT changed the item tag types")?;
        }
    }
    let armor = ItemStack::create("minecraft:leather_chestplate", 1);
    let rgb = armor.color()?;
    expect(
        rgb == (160, 101, 64),
        &format!("expected undyed leather RGB, got {rgb:?}"),
    )
}

fn enchantments() -> Result<()> {
    let mut sword = ItemStack::create("minecraft:diamond_sword", 1);
    sword.set_custom_name("Audit blade")?;
    sword.add_enchant("minecraft:sharpness", 3)?;
    let sharp = Enchant {
        id: "9".into(),
        level: 3,
    };
    let tough = Enchant {
        id: "17".into(),
        level: 2,
    };
    expect(
        sword.enchants()? == [sharp.clone()],
        "sharpness III was not readable",
    )?;
    let mut both = sword.with_enchants(&[
        sharp.clone(),
        Enchant {
            id: "unbreaking".into(),
            level: 2,
        },
    ])?;
    let read = both.enchants()?;
    expect(
        read.len() == 2 && read.contains(&sharp) && read.contains(&tough),
        &format!("wrong enchantments: {read:?}"),
    )?;
    expect(
        sword.enchants()? == [sharp.clone()] && both.custom_name()? == "Audit blade",
        "replacement changed the source or lost its name",
    )?;
    expect(
        both.with_enchants(&read)?.enchants()? == read,
        "read IDs could not be written back",
    )?;
    both.add_enchant("sharpness", 0)?;
    expect(
        both.enchants()? == [tough],
        "removing one enchantment affected another",
    )?;
    let cleared = both.with_enchants(&[])?;
    expect(
        cleared.enchants()?.is_empty() && !cleared.is_enchanted()?,
        "clear kept enchantments",
    )?;
    let before = sword.snbt().to_owned();
    let invalid = Enchant {
        id: "pier:missing".into(),
        level: 1,
    };
    expect(
        sword.with_enchants(&[sharp, invalid]).is_err()
            && sword.add_enchant("sharpness", 99).is_err()
            && sword.snbt() == before,
        "invalid enchantments were accepted or changed the source",
    )
}

fn adventure_lists() -> Result<()> {
    let mut stack = ItemStack::create("minecraft:diamond_pickaxe", 1);
    stack.set_custom_name("Audit pick")?;
    stack.set_can_destroy(&["minecraft:stone", "minecraft:dirt"])?;
    stack.set_can_place_on(&["minecraft:oak_log"])?;
    let reference = simulation::spawn("PierContractItem", 0, 5.5, 80., 5.5)?;
    let vanilla = (|| {
        Host::get().execute_command(r#"replaceitem entity PierContractItem slot.hotbar 0 minecraft:diamond_pickaxe 1 0 {"minecraft:can_destroy":{"blocks":["stone","dirt"]},"minecraft:can_place_on":{"blocks":["oak_log"]}}"#)?;
        reference.player().item(0)
    })();
    reference.despawn()?;
    let vanilla = vanilla?;
    let check = ItemStack::from_snbt(stack.snbt());
    let mut actual = check.can_destroy()?;
    let mut expected = vanilla.can_destroy()?;
    actual.sort();
    expected.sort();
    expect(
        vanilla.type_name()? == "minecraft:diamond_pickaxe"
            && expected.iter().any(|b| b == "minecraft:stone")
            && expected.iter().any(|b| b == "minecraft:dirt")
            && actual == expected
            && check.can_place_on()? == ["minecraft:oak_log"]
            && check.can_place_on()? == vanilla.can_place_on()?,
        &format!("saved block lists differ from vanilla: {actual:?} vs {expected:?}"),
    )?;
    let before = stack.snbt().to_owned();
    expect(
        stack
            .set_can_destroy(&["minecraft:stone", "pier:no_such_block"])
            .is_err()
            && before == stack.snbt(),
        "an unknown block was silently accepted",
    )?;
    stack.set_can_destroy(&[])?;
    expect(
        stack.can_destroy()?.is_empty()
            && stack.can_place_on()? == ["minecraft:oak_log"]
            && stack.custom_name()? == "Audit pick",
        "clear affected another property",
    )
}

fn actor_ride() -> Result<()> {
    let world = World::get();
    let pig = world.spawn_mob(0, "minecraft:pig", 5.5, 80., 3.5)?;
    let mut vehicle = None;
    let test = (|| {
        let existing: Vec<_> = Entity::list(Some(0)).into_iter().map(|e| e.id).collect();
        Host::get().execute_command("summon minecraft:minecart 5.5 80 3.5")?;
        let cart = Entity::list(Some(0))
            .into_iter()
            .find(|e| e.type_name == "minecraft:minecart" && !existing.contains(&e.id))
            .map(|e| Entity::from_id(e.id))
            .ok_or_else(|| Error("could not resolve the summoned minecart".into()))?;
        vehicle = Some(cart);
        let callbacks = Arc::new(AtomicUsize::new(0));
        let hits = Arc::clone(&callbacks);
        let veto = event::subscribe(names::ACTOR_RIDE, move |e| {
            if e.i64_at("passengerId").ok() == Some(pig.id())
                && e.i64_at("vehicleId").ok() == Some(cart.id())
                && e.str_at("passenger").ok() == Some("minecraft:pig")
                && e.str_at("vehicle").ok() == Some("minecraft:minecart")
                && e.dim().ok() == Some(0)
                && e.player().is_none()
                && e.cancel().is_ok()
            {
                hits.fetch_add(1, Ordering::Relaxed);
            }
        })?;
        let attempt = pig.start_riding(&cart, false);
        let mounted = pig.vehicle()?;
        let initial_hits = callbacks.load(Ordering::Relaxed);
        drop(veto);
        let retry = pig.start_riding(&cart, false);
        Logger::get().info(&format!("[server-contract] riding: veto={attempt:?}, first vehicle={mounted:?}, callbacks={initial_hits}, retry={retry:?}"));
        expect(
            initial_hits > 0
                && mounted.is_none()
                && retry.is_ok()
                && pig.vehicle()? == Some(cart)
                && cart.first_passenger()? == Some(pig)
                && callbacks.load(Ordering::Relaxed) == initial_hits,
            "veto, payload or riding relationship did not match",
        )
    })();
    let removed = pig.despawn();
    if let Some(cart) = vehicle {
        cart.despawn()?;
    }
    removed?;
    test
}

fn chunk_keys() -> Result<()> {
    let world = World::get();
    expect(
        world.chunks_loaded(0, 0, 0, 0, 0)?,
        "the audit chunk must be loaded",
    )?;
    let mut before = world.chunk_keys(0, 0, 0)?;
    before.sort();
    expect(
        !before.is_empty()
            && before
                .iter()
                .all(|k| k.starts_with(&[0; 8]) && matches!(k.len(), 9 | 10)),
        "expected full save keys for the audit chunk",
    )?;
    expect(
        world.delete_chunk_keys(0, 0, 0).is_err(),
        "loaded chunk was accepted for deletion",
    )?;
    let mut after = world.chunk_keys(0, 0, 0)?;
    after.sort();
    expect(after == before, "refused deletion changed a loaded chunk")
}

fn navigation() -> Result<()> {
    let world = World::get();
    let mut floor = Vec::new();
    let mut actors = Vec::new();
    let test = (|| {
        for x in 4..=12 {
            for z in 1..=3 {
                let tile = Block::at(0, x, 79, z);
                let old = tile.read()?;
                expect(
                    Block::at(0, x, 80, z).read()?.is_air()
                        && Block::at(0, x, 81, z).read()?.is_air(),
                    "path fixture needs clear headroom",
                )?;
                if old.name == "minecraft:stone" {
                    continue;
                }
                expect(old.is_air(), "refusing to overwrite an occupied test cell")?;
                floor.push((tile, old.snbt));
                tile.set("minecraft:stone")?;
            }
        }
        let pig = world.spawn_mob(0, "minecraft:pig", 5.5, 80., 2.5)?;
        actors.push(pig);
        let route = world.find_path(pig, 11, 80, 2)?;
        let nodes = route
            .get("nodes")
            .and_then(|v| v.as_list())
            .ok_or_else(|| Error("no node list".into()))?;
        let coords: Vec<_> = nodes
            .iter()
            .map(|n| (n.opt_i32("x"), n.opt_i32("y"), n.opt_i32("z")))
            .collect();
        Logger::get().info(&format!(
            "[server-contract] walkable route: {}",
            route.to_snbt()
        ));
        expect(
            route.opt_bool("reached") == Some(true)
                && coords.len() > 1
                && coords.last() == Some(&(Some(11), Some(80), Some(2))),
            "route did not reach the requested cell",
        )?;
        expect(
            coords.iter().all(|&(x, y, z)| {
                matches!(x, Some(4..=12)) && y == Some(80) && matches!(z, Some(1..=3))
            }),
            "route left the walkable platform",
        )?;
        let missing = world.find_path(pig, 11, 112, 2)?;
        Logger::get().info(&format!(
            "[server-contract] unreachable route: {}",
            missing.to_snbt()
        ));
        expect(
            missing.opt_bool("reached") == Some(false) && pig.pos()? == (5.5, 80., 2.5),
            "an unreachable route was marked complete or the query moved the actor",
        )?;
        let stand = world.spawn_mob(0, "minecraft:armor_stand", 7.5, 80., 2.5)?;
        actors.push(stand);
        expect(
            world.find_path(stand, 11, 80, 2).is_err(),
            "actor without navigation produced a route",
        )
    })();
    let mut clean = true;
    for actor in actors {
        clean &= actor.despawn().is_ok();
    }
    for (tile, old) in floor.into_iter().rev() {
        clean &= tile.set_nbt(&old, BlockUpdate::DEFAULT).is_ok()
            && tile.read().is_ok_and(|v| v.snbt == old);
    }
    expect(clean, "could not restore the navigation fixture")?;
    test
}

struct Contracts;
impl LeviMod for Contracts {
    fn on_load(_: &ModContext) -> Result<Self> {
        Ok(Self)
    }
    fn on_enable(&mut self, _: &ModContext) -> Result<()> {
        machines::register()?;
        command::builder(
            "piercheckraid",
            "Check a player's raid membership",
            CommandPermission::Owner,
        )
        .overload(|o| {
            o.required("name", ParamType::String)
                .required("expected", ParamType::Bool)
        })
        .register(|cmd| {
            if !cmd.origin().is_console() {
                cmd.error("Run this command from the dedicated-server console.");
                return;
            }
            let expected = cmd.arg_bool("expected");
            let Some(name) = cmd.arg_str("name") else {
                cmd.error("Missing player name.");
                return;
            };
            match (Player::by_name(name).is_in_raid(), expected) {
                (Ok(actual), Some(wanted)) if actual == wanted => {
                    cmd.success(&format!("Raid membership matched {actual}."))
                }
                (Ok(actual), Some(wanted)) => {
                    cmd.error(&format!("Expected {wanted}, got {actual}."))
                }
                (Err(err), _) => cmd.error(&err.to_string()),
                (_, None) => cmd.error("Missing expected raid membership."),
            }
        })?;
        command::builder(
            "piercheckserver",
            "Run disposable server behavior checks",
            CommandPermission::Owner,
        )
        .overload(|o| o.required("protocol", ParamType::Int))
        .register(|cmd| {
            if !cmd.origin().is_console() {
                cmd.error("Run this command from the dedicated-server console.");
                return;
            }
            let Some(expected) = cmd.arg_i64("protocol").and_then(|v| u32::try_from(v).ok()) else {
                cmd.error("Usage: piercheckserver <protocol from the BDS banner>");
                return;
            };
            let results = [
                (
                    "host.protocol_matches_banner",
                    Host::get().protocol_version().and_then(|v| {
                        expect(v == expected, &format!("expected {expected}, got {v}"))
                    }),
                ),
                ("entity.player_score_write_read_clear", player_score()),
                ("scoreboard.command_and_event_round_trip", storage::scoreboard()),
                ("container.barrel_slots_and_capacity", storage::barrel()),
                ("item.warm_snapshot_and_tint", item_snapshot()),
                ("item.engine_properties", properties::items()),
                ("block.engine_properties", properties::blocks()),
                ("world.spawn_pool_override_restore", properties::spawn_limits()),
                ("entity.engine_properties", properties::actors()),
                ("entity.appearance_metadata", properties::appearance()),
                ("entity.powder_snow_setup", properties::freezing()),
                ("player.engine_properties", properties::players()),
                ("player.direction_and_spawn", properties::player_direction_and_spawn()),
                ("player.spyglass_active_item", properties::scope()),
                ("item.enchantment_replacement_and_rejection", enchantments()),
                ("item.adventure_lists_persist_and_clear", adventure_lists()),
                ("world.nonmoving_path_preview", navigation()),
                ("world.loaded_chunk_keys_preserved", chunk_keys()),
                ("event.actor_ride_veto_and_unsubscribe", actor_ride()),
                ("event.use_item_on_veto", gameplay::item_use()),
                ("event.snowball_veto", gameplay::snowball()),
                ("event.armor_veto_and_unsubscribe", gameplay::armor()),
                ("event.totem_veto_and_unsubscribe", gameplay::totem()),
                ("event.close_chest_setup", interactions::containers()),
                ("event.milk_bucket_veto_and_unsubscribe", interactions::milk_cow()),
                ("event.attack_health_veto_and_unsubscribe", interactions::attack_target()),
                ("event.armor_stand_veto_and_unsubscribe", interactions::armor_stand()),
                ("event.game_mode_veto_and_unsubscribe", interactions::change_mode()),
                ("event.experience_veto_and_unsubscribe", interactions::experience()),
                ("event.hotbar_slot_and_unsubscribe", interactions::hotbar_slot()),
                ("event.inventory_change_and_unsubscribe", interactions::inventory_change()),
                ("event.mob_spawn_veto_and_unsubscribe", gameplay::mob_spawn()),
                ("event.effect_apply_remove_and_unsubscribe", interactions::effects()),
                ("event.sleep_and_wake", interactions::sleep()),
                ("event.bucket_place_and_take", interactions::buckets()),
                ("entity.snapshot_clone_twice", snapshots()),
            ];
            let mut ok = true;
            for (case, result) in results {
                ok &= report(case, result);
            }
            if ok {
                cmd.success("Synchronous checks passed. Wait for snapshot.cleanup, event.use_item_on_retry, event.snowball_retry, event.close_moved_chest and entity.powder_snow_freeze.");
            } else {
                cmd.error("One or more checks failed; see [server-contract] in the log.");
            }
        })
    }
}
levilamina::register_mod!(Contracts);
