//! Positive and negative fixtures for server-backed property getters.

use super::expect;
use levilamina::game::simulation;
use levilamina::{Block, Error, Host, ItemStack, NbtValue, Result, World};

pub(super) fn items() -> Result<()> {
    let item = |name| ItemStack::create(name, 1);
    let sword = item("minecraft:diamond_sword");
    let stone = item("minecraft:stone");
    let armor = item("minecraft:netherite_chestplate");
    let arrow = item("minecraft:arrow");
    let ball = item("minecraft:snowball");
    let disc = item("minecraft:music_disc_cat");
    for (name, yes, no) in [
        (
            "durability",
            sword.has_durability()?,
            stone.has_durability()?,
        ),
        (
            "fire resistance",
            armor.is_fire_resistant()?,
            sword.is_fire_resistant()?,
        ),
        ("throwable", ball.is_throwable()?, stone.is_throwable()?),
        ("music disc", disc.is_music_disc()?, stone.is_music_disc()?),
        ("offhand", arrow.is_offhand()?, sword.is_offhand()?),
        (
            "bundle",
            item("minecraft:bundle").is_bundle()?,
            stone.is_bundle()?,
        ),
        (
            "dyed bundle",
            item("minecraft:red_bundle").is_bundle()?,
            item("minecraft:shulker_box").is_bundle()?,
        ),
    ] {
        expect(
            yes && !no,
            &format!("{name}: positive={yes}, negative={no}"),
        )?;
    }
    let potion = |damage| {
        ItemStack::from_snbt(format!(
            r#"{{Name:"minecraft:potion",Count:1b,Damage:{damage}s}}"#
        ))
    };
    let healing = potion(21).effect_name()?;
    let swiftness = potion(14).effect_name()?;
    let plain = stone.effect_name()?;
    expect(
        !healing.is_empty() && !swiftness.is_empty() && healing != swiftness && plain.is_empty(),
        &format!("effect text: healing={healing:?}, swiftness={swiftness:?}, stone={plain:?}"),
    )
}

pub(super) fn blocks() -> Result<()> {
    let tile = Block::at(0, 5, 145, 5);
    expect(
        tile.read()?.is_air(),
        "block property fixture requires an empty cell",
    )?;
    let test = (|| {
        for (name, flags) in [
            ("minecraft:stone", [false; 5]),
            ("minecraft:iron_door", [true, false, false, false, true]),
            ("minecraft:oak_stairs", [false, true, false, false, false]),
            ("minecraft:bedrock", [false, false, true, false, false]),
            (
                "minecraft:crafting_table",
                [false, false, false, true, false],
            ),
        ] {
            tile.set(name)?;
            if name == "minecraft:oak_stairs" {
                tile.set_state("weirdo_direction", "2")?;
                tile.set_state("upside_down_bit", "1b")?;
                for (key, expected) in [("weirdo_direction", "2"), ("upside_down_bit", "1b")] {
                    let value = tile.state(key)?;
                    let action = tile.act(levilamina::sys::PIER_BACT_GET_STATE, key)?;
                    expect(
                        value == expected && action == value,
                        &format!("state {key} expected {expected}, got {value} / {action}"),
                    )?;
                }
                expect(
                    tile.state("not_a_state").is_err()
                        && tile
                            .act(levilamina::sys::PIER_BACT_GET_STATE, "not_a_state")
                            .is_err(),
                    "an unknown block state returned a value",
                )?;
            }
            let actual = [
                tile.is_door()?,
                tile.is_stair()?,
                tile.is_unbreakable()?,
                tile.is_crafting_block()?,
                tile.is_interactive_block()?,
            ];
            expect(
                actual == flags,
                &format!("{name}: {actual:?}, expected {flags:?}"),
            )?;
        }
        Ok(())
    })();
    tile.set("minecraft:air")?;
    test
}

pub(super) fn freezing() -> Result<()> {
    let cells = [
        Block::at(0, 12, 142, 8),
        Block::at(0, 12, 143, 8),
        Block::at(0, 12, 144, 8),
    ];
    for block in cells {
        expect(block.is_air()?, "freezing fixture needs three empty cells")?;
    }
    let bot = simulation::spawn("PierColdCheck", 0, 12.5, 143., 8.5)?;
    let check = (|| {
        let player = bot.player();
        player.set_gamemode(levilamina::GameMode::Survival)?;
        let actor = player.as_entity()?;
        expect(!actor.is_frozen()?, "dry player was frozen")?;
        cells[0].set("minecraft:stone")?;
        cells[1].set("minecraft:powder_snow")?;
        cells[2].set("minecraft:powder_snow")?;
        player.teleport(0, 12.5, 143., 8.5)?;
        Host::get().schedule_after(std::time::Duration::from_secs(10), move || {
            let frozen = actor.is_frozen();
            let position = actor.pos();
            let clean = clear_cold(&cells);
            let removed = simulation::SimPlayer::by_name("PierColdCheck").despawn();
            super::report(
                "entity.powder_snow_freeze",
                frozen
                    .and_then(|is_frozen| {
                        expect(
                            is_frozen,
                            &format!("player in powder snow at {position:?} did not freeze"),
                        )
                    })
                    .and(clean)
                    .and(removed),
            );
        })?;
        Ok(())
    })();
    if check.is_err() {
        let clean = clear_cold(&cells);
        let removed = bot.despawn();
        clean.and(removed)?;
    }
    check
}

fn clear_cold(cells: &[Block]) -> Result<()> {
    for cell in cells {
        if !cell.is_air()? {
            cell.set("minecraft:air")?;
        }
    }
    Ok(())
}

pub(super) fn appearance() -> Result<()> {
    let horse = World::get().spawn_mob(0, "minecraft:horse", 5.5, 80., 2.5)?;
    let check = (|| {
        for (variant, marking, skin) in [(3, 2, 7), (1, 4, 3)] {
            horse.set_variant(variant)?;
            horse.set_mark_variant(marking)?;
            horse.set_skin_id(skin)?;
            let tag = horse.snapshot()?;
            let saved = ["Variant", "MarkVariant", "SkinID"].map(|k| tag.opt_i64(k));
            expect(
                horse.variant()? == variant && horse.mark_variant()? == marking
                    && saved == [variant, marking, skin].map(|v| Some(i64::from(v))),
                &format!("horse metadata: variant={variant} marking={marking} skin={skin} saved={saved:?}"),
            )?;
        }
        Ok(())
    })();
    check.and(horse.despawn())
}

pub(super) fn actors() -> Result<()> {
    let world = World::get();
    let pig = world.spawn_mob(0, "minecraft:pig", 5.5, 80., 5.5)?;
    let test = (|| {
        expect(!pig.is_persistent()?, "new pig was already persistent")?;
        let initial = pig.attribute_info("minecraft:health")?;
        let changed = initial.default as f32 - 1.;
        pig.set_attribute_default("minecraft:health", changed)?;
        pig.set_attribute_default("minecraft:health", changed)?;
        let updated = pig.attribute_info("minecraft:health")?;
        expect(
            updated.default == f64::from(changed) && updated.current == f64::from(changed),
            "default attribute write or repeat failed",
        )?;
        pig.set_attribute_default("minecraft:health", initial.default as f32)?;
        pig.set_persistent()?;
        expect(
            pig.is_persistent()?,
            "persistence did not survive the setter",
        )?;
        expect(
            !pig.is_frozen()?
                && pig.scale()? == 1.
                && !pig.is_in_lava()?
                && !pig.has_totem()?
                && !pig.is_invulnerable()?
                && !pig.is_in_love()?,
            "unexpected adult pig properties",
        )?;
        Ok(())
    })();
    pig.despawn()?;
    test
}

pub(super) fn player_direction_and_spawn() -> Result<()> {
    let bot = simulation::spawn("PierSpawnCheck", 0, 6.5, 80., 4.5)?;
    let test = (|| {
        let player = bot.player();
        let actor = player.as_entity()?;
        for (yaw, direction) in [
            (0., 0),
            (44.9, 0),
            (45., 1),
            (90., 1),
            (135., 2),
            (180., 2),
            (-135., 3),
            (-90., 3),
            (-45., 0),
            (-45.1, 3),
            (450., 1),
        ] {
            actor.set_rotation(80., yaw)?;
            let actual = player.direction()?;
            expect(
                actual == direction,
                &format!("yaw {yaw} gave {actual}, expected {direction}"),
            )?;
        }
        let clear = || Host::get().execute_command("clearspawnpoint PierSpawnCheck");
        clear()?;
        expect(
            !player.has_respawn_position()?,
            "spawn point remained after clearspawnpoint",
        )?;
        player.set_spawn_point(0, 9, 79, 7)?;
        let pos = NbtValue::parse(&player.respawn_pos()?).map_err(|e| Error(e.to_string()))?;
        expect(
            player.has_respawn_position()?
                && ["x", "y", "z", "dim"].map(|k| pos.opt_i64(k))
                    == [Some(9), Some(79), Some(7), Some(0)],
            &format!(
                "set spawn: {} / {:?}",
                pos.to_snbt(),
                player.has_respawn_position()
            ),
        )?;
        clear()?;
        expect(
            !player.has_respawn_position()?,
            "clearing the set spawn point was not reflected",
        )
    })();
    bot.despawn()?;
    test
}

pub(super) fn scope() -> Result<()> {
    let bot = simulation::spawn("PierScopeCheck", 0, 7.5, 80., 4.5)?;
    let test = (|| {
        let player = bot.player();
        let glass = ItemStack::create("minecraft:spyglass", 1);
        player.set_item(0, &glass)?;
        player.set_selected_slot(0)?;
        expect(
            !player.is_scoping()?,
            "holding a spyglass counted as scoping",
        )?;
        player.start_using_item(&glass, 1200)?;
        expect(
            player.is_using_item()? && player.is_scoping()?,
            "active spyglass did not scope",
        )?;
        player.stop_using_item()?;
        expect(
            !player.is_scoping()? && !player.is_using_item()?,
            "released spyglass stayed active",
        )?;
        let bow = ItemStack::create("minecraft:bow", 1);
        player.set_item(0, &bow)?;
        player.start_using_item(&bow, 1200)?;
        expect(
            player.is_using_item()? && !player.is_scoping()?,
            "a bow counted as scoping",
        )
    })();
    bot.despawn()?;
    test
}

pub(super) fn players() -> Result<()> {
    let bot = simulation::spawn("PierContractProps", 0, 6.5, 80., 5.5)?;
    let test = (|| {
        let player = bot.player();
        let actor = player.as_entity()?;
        expect(
            !actor.has_totem()?
                && !player.is_using_item()?
                && !player.is_emoting()?
                && !player.is_in_raid()?,
            "unexpected initial player properties",
        )?;
        player.set_offhand(&ItemStack::create("minecraft:totem_of_undying", 1))?;
        expect(actor.has_totem()?, "equipped totem was not recognized")?;
        player.set_offhand(&ItemStack::create("minecraft:arrow", 1))?;
        expect(!actor.has_totem()?, "arrow counted as a totem")?;
        actor.set_status_flag(92, true)?;
        expect(player.is_emoting()?, "emote metadata was not read")?;
        actor.set_status_flag(92, false)?;
        expect(!player.is_emoting()?, "emote metadata was not cleared")?;
        let luck = actor.attribute_info("minecraft:luck")?;
        expect(
            player.luck()? == luck.current,
            "luck differs from the attribute value",
        )?;
        Ok(())
    })();
    bot.despawn()?;
    test
}

pub(super) fn spawn_limits() -> Result<()> {
    let world = World::get();
    let original = world.spawn_density(0, 0, 0)?.surface.caps;
    let mut limits = [None; 7];
    limits[0] = Some(0.25);
    world.override_spawn_caps(0, true, limits)?;
    let result = (|| {
        let actual = world.spawn_density(0, 0, 0)?.surface.caps;
        expect(
            actual[0] == 0.25 && actual[1..] == original[1..],
            "unselected spawn limits changed",
        )?;
        expect(
            world.set_spawn_density_caps(0, true, original).is_err(),
            "bulk write overrode an owned pool",
        )?;
        limits[1] = Some(f32::NAN);
        expect(
            world.override_spawn_caps(0, true, limits).is_err(),
            "invalid spawn cap accepted",
        )
    })();
    world.override_spawn_caps(0, true, [None; 7])?;
    result?;
    expect(
        world.spawn_density(0, 0, 0)?.surface.caps == original,
        "spawn limits were not restored",
    )
}
