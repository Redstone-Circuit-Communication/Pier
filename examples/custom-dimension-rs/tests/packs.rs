use serde_json::Value;
use std::collections::HashSet;

#[test]
fn geometry_and_animation_tracks_share_bedrock_safe_bone_names() {
    let model: Value = serde_json::from_str(include_str!(
        "../packs/resource/models/entity/entity_vmrznf.geo.json"
    ))
    .unwrap();
    let clips: Value = serde_json::from_str(include_str!(
        "../packs/resource/animations/entity_vmrznf.animation.json"
    ))
    .unwrap();
    let bones = model["minecraft:geometry"][0]["bones"].as_array().unwrap();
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
    for (clip, animation) in clips["animations"].as_object().unwrap() {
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
