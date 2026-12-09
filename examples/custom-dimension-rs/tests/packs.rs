use serde_json::Value;
use std::collections::HashSet;

#[test]
fn client_entity_resolves_its_geometry_texture_and_animation_tracks() {
    let entity: Value = serde_json::from_str(include_str!(
        "../packs/resource/entity/aurum_horror.entity.json"
    ))
    .unwrap();
    let client = &entity["minecraft:client_entity"]["description"];
    let model: Value = serde_json::from_str(include_str!(
        "../packs/resource/models/entity/aurum_sentinel.geo.json"
    ))
    .unwrap();
    let clips: Value = serde_json::from_str(include_str!(
        "../packs/resource/animations/aurum_sentinel.animation.json"
    ))
    .unwrap();
    let geometry = &model["minecraft:geometry"][0];
    assert_eq!(client["identifier"], "pier_demo:aurum_horror");
    assert_eq!(client["textures"]["default"], "textures/blocks/gold_block");
    assert_eq!(client["render_controllers"][0], "controller.render.default");
    assert_eq!(
        client["geometry"]["default"].as_str().unwrap(),
        geometry["description"]["identifier"]
    );
    let animations = clips["animations"].as_object().unwrap();
    let active = client["scripts"]["animate"].as_array().unwrap();
    assert!(!active.is_empty());
    for alias in active {
        let clip = client["animations"][alias.as_str().unwrap()]
            .as_str()
            .unwrap();
        assert!(animations.contains_key(clip), "missing animation: {clip}");
    }
    let bones = geometry["bones"].as_array().unwrap();
    let mut names = HashSet::new();
    for bone in bones {
        let name = bone["name"].as_str().unwrap();
        assert!(
            name.as_bytes().first().is_some_and(u8::is_ascii_lowercase)
                && name
                    .bytes()
                    .all(|b| b.is_ascii_lowercase() || b.is_ascii_digit() || b == b'_'),
            "invalid geometry bone: {name}"
        );
        assert!(names.insert(name), "duplicate geometry bone: {name}");
    }
    for bone in bones {
        if let Some(parent) = bone.get("parent") {
            assert!(
                names.contains(parent.as_str().unwrap()),
                "unknown parent: {parent}"
            );
        }
    }
    for (clip, animation) in animations {
        for track in animation["bones"].as_object().unwrap().keys() {
            assert!(
                names.contains(track.as_str()),
                "{clip}: unknown bone {track}"
            );
        }
    }
}

#[test]
fn horror_can_jump_while_walking() {
    let entity: Value =
        serde_json::from_str(include_str!("../packs/behavior/entities/aurum_horror.json")).unwrap();
    assert_eq!(
        entity["minecraft:entity"]["description"]["identifier"],
        "pier_demo:aurum_horror"
    );
    let components = &entity["minecraft:entity"]["components"];
    assert!(components["minecraft:jump.static"].is_object());
    let navigation = &components["minecraft:navigation.walk"];
    assert!(navigation.is_object());
    if let Some(can_jump) = navigation.get("can_jump") {
        assert_eq!(can_jump.as_bool(), Some(true));
    }
}

#[test]
fn horror_herds_use_separate_native_surface_and_cave_rules() {
    let doc: Value = serde_json::from_str(include_str!(
        "../packs/behavior/spawn_rules/aurum_horror.json"
    ))
    .unwrap();
    let spawn = &doc["minecraft:spawn_rules"];
    assert_eq!(spawn["description"]["identifier"], "pier_demo:aurum_horror");
    assert_eq!(spawn["description"]["population_control"], "monster");
    let rules = spawn["conditions"].as_array().unwrap();
    assert_eq!(rules.len(), 2);
    for (kind, other, min, max) in [
        (
            "minecraft:spawns_on_surface",
            "minecraft:spawns_underground",
            4,
            4,
        ),
        (
            "minecraft:spawns_underground",
            "minecraft:spawns_on_surface",
            1,
            2,
        ),
    ] {
        let rule = rules.iter().find(|r| r[kind].is_object()).unwrap();
        assert!(rule.get(other).is_none());
        assert!(
            rule.get("minecraft:brightness_filter").is_none(),
            "Rust owns the layer light limits"
        );
        assert_eq!(rule["minecraft:herd"]["min_size"], min);
        assert_eq!(rule["minecraft:herd"]["max_size"], max);
        assert_eq!(rule["minecraft:difficulty_filter"]["min"], "easy");
        assert_eq!(rule["minecraft:biome_filter"]["value"], "pier_demo_aurum");
    }
}

#[test]
fn public_packs_have_distinct_ids_and_matching_module_versions() {
    let mut ids = HashSet::new();
    for (source, kind) in [
        (include_str!("../packs/behavior/manifest.json"), "data"),
        (include_str!("../packs/resource/manifest.json"), "resources"),
    ] {
        let manifest: Value = serde_json::from_str(source).unwrap();
        let header = &manifest["header"];
        let module = &manifest["modules"][0];
        assert_eq!(header["version"], serde_json::json!([1, 0, 0]));
        assert_eq!(module["type"], kind);
        assert_eq!(module["version"], header["version"]);
        for part in [header, module] {
            assert!(ids.insert(part["uuid"].as_str().unwrap().to_owned()));
        }
    }
}
