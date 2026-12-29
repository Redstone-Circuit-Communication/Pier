//! Shapes and native completion groups for an enum-derived command.
use super::{command_arg_key, CommandParameter, ParamType, Result};
use std::collections::HashMap;

/// Shared by the encoder and decoder; a grouped overload has one native argument layout.
#[doc(hidden)]
pub const ROUTE_WORD: &str = "action";

type Shape = Vec<Vec<CommandParameter>>;

type Append = fn(&mut Vec<CommandParameter>, &mut Vec<&'static str>, &mut Shape) -> Result<()>;

/// Groups sibling words by the schema following them, not by the name of their Rust type.
#[doc(hidden)]
pub fn append_routes(
    prefix: &[CommandParameter],
    path: &mut Vec<&'static str>,
    overloads: &mut Vec<Vec<CommandParameter>>,
    branches: &[(&'static str, Option<Append>)],
) -> Result<()> {
    let key = command_arg_key(path, ROUTE_WORD);
    let mut groups: Vec<(Shape, Vec<&'static str>)> = Vec::new();
    for &(word, append) in branches {
        let mut suffixes = Vec::new();
        if let Some(append) = append {
            path.push(ROUTE_WORD);
            let result = append(&mut Vec::new(), path, &mut suffixes);
            path.pop();
            result?;
        } else {
            suffixes.push(Vec::new());
        }
        if let Some((_, words)) = groups.iter_mut().find(|(shape, _)| *shape == suffixes) {
            words.push(word);
        } else {
            groups.push((suffixes, vec![word]));
        }
    }
    for (suffixes, words) in groups {
        let selector = if words.len() == 1 {
            CommandParameter::literal(key.clone(), words[0])
        } else {
            let mut p = CommandParameter::argument(key.clone(), ParamType::Enum, false, None);
            p.route_words = words;
            p
        };
        for suffix in suffixes {
            let mut overload = Vec::with_capacity(prefix.len() + 1 + suffix.len());
            overload.extend_from_slice(prefix);
            overload.push(selector.clone());
            overload.extend(suffix);
            overloads.push(overload);
        }
    }
    Ok(())
}

pub(super) fn bind_groups(
    command: &str,
    overloads: &mut [Vec<CommandParameter>],
    mut register: impl FnMut(&str, &[(&str, u64)]) -> Result<()>,
) -> Result<()> {
    let mut names = HashMap::<Vec<&str>, String>::new();
    for parameter in overloads
        .iter_mut()
        .flatten()
        .filter(|p| !p.route_words.is_empty())
    {
        let words = std::mem::take(&mut parameter.route_words);
        let index = names.len();
        let name = match names.entry(words) {
            std::collections::hash_map::Entry::Occupied(entry) => entry.into_mut(),
            std::collections::hash_map::Entry::Vacant(entry) => {
                let name = format!("pier_{command}_route_{index}");
                let values: Vec<_> = entry
                    .key()
                    .iter()
                    .enumerate()
                    .map(|(i, &word)| (word, i as u64))
                    .collect();
                register(&name, &values)?;
                entry.insert(name)
            }
        };
        parameter.enum_name = Some(name.clone());
    }
    Ok(())
}

#[cfg(test)]
mod tests {
    #![allow(
        dead_code,
        reason = "Command schemas describe host input rather than constructed Rust values"
    )]
    use super::*;
    use crate::plugin::command::__macro_support::CommandNode;
    use crate::plugin::command::{types, Command, Invocation};
    use crate::{sys, Error};

    #[derive(Command)]
    struct Target {
        player: types::Player,
    }
    #[derive(Command)]
    struct DifferentRustType {
        player: types::Player,
    }
    #[derive(Command)]
    struct Floor {
        floor: Option<types::BlockPos>,
    }
    #[derive(Command)]
    enum Travel {
        Visit(Target),
        Cave(DifferentRustType),
        Watch(Target),
        Ruin(Target),
        Spawns(Floor),
    }
    #[derive(Command)]
    enum Root {
        One(Travel),
        Two(Travel),
        Help,
        #[command(rename = "manual.tip")]
        Manual,
    }
    #[derive(Command)]
    struct Legacy {
        #[command(rename = "nav.tip")]
        nav: Option<Travel>,
    }
    #[derive(Command)]
    enum Home {
        #[command(default)]
        Start,
        Help,
    }

    #[derive(Command)]
    struct Bare;
    #[derive(Command)]
    struct Hollow {}
    #[derive(Command)]
    enum WithBare {
        Now(Bare),
        Later(Target),
    }

    fn schema<S: CommandNode>() -> Vec<Vec<CommandParameter>> {
        let mut overloads = Vec::new();
        S::__append(&mut Vec::new(), &mut Vec::new(), &mut overloads).unwrap();
        overloads
    }
    fn decode<S: CommandNode>(raw: &str) -> Result<S::Args> {
        unsafe extern "C" fn discard(_: *mut core::ffi::c_void, _: sys::PierStr) {}
        let mut inv = Invocation {
            raw,
            origin_raw: "{}",
            parsed: None,
            ctx: std::ptr::null_mut(),
            out_success: discard,
            out_error: discard,
        };
        let mut path = Vec::new();
        let result = S::__decode(&mut inv, &mut path);
        assert!(path.is_empty());
        result
    }

    #[test]
    fn same_player_schema_is_one_native_enum_and_floor_stays_an_optional_position() {
        let mut overloads = schema::<Travel>();
        let mut registrations = 0;
        bind_groups("pierdim", &mut overloads, |name, words| {
            registrations += 1;
            assert_eq!(name, "pier_pierdim_route_0");
            assert_eq!(
                words,
                &[("visit", 0), ("cave", 1), ("watch", 2), ("ruin", 3)]
            );
            Ok(())
        })
        .unwrap();
        assert_eq!(registrations, 1);
        assert_eq!(overloads.len(), 2);
        let (travel, inspect) = (&overloads[0], &overloads[1]);
        assert_eq!((travel.len(), inspect.len()), (2, 2));
        assert_eq!(travel[0].kind, Some(ParamType::Enum));
        assert_eq!(travel[0].enum_name.as_deref(), Some("pier_pierdim_route_0"));
        assert_eq!(travel[0].name, "action");
        assert_eq!(travel[1].name, "action_player");
        assert_eq!(travel[1].kind, Some(ParamType::Player));
        assert!(!travel[0].optional && !travel[1].optional);
        assert_eq!(inspect[0].literal.as_deref(), Some("spawns"));
        assert!(inspect[0].enum_name.is_none());
        assert_eq!(inspect[1].kind, Some(ParamType::BlockPos));
        assert!(inspect[1].optional);
    }

    #[test]
    fn a_struct_without_fields_is_the_bare_command() {
        for overloads in [schema::<Bare>(), schema::<Hollow>()] {
            assert_eq!(overloads.len(), 1);
            assert!(overloads[0].is_empty());
        }
        assert!(decode::<Bare>("{args:{}}").is_ok() && decode::<Hollow>("{args:{}}").is_ok());
        // Behind a word it is that word and nothing more.
        assert_eq!(schema::<WithBare>().len(), 2);
        assert!(matches!(
            decode::<WithBare>(r#"{args:{action:"now"}}"#),
            Ok(WithBare::Now(Bare))
        ));
    }

    #[test]
    fn selected_variant_decodes_only_its_native_payload() {
        let Travel::Cave(cave) = decode::<Travel>(
            r#"{args:{action:"CAVE",action_player:[{name:"Alex",xuid:"1",uuid:"2",id:9L}]}}"#,
        )
        .unwrap() else {
            panic!("wrong variant")
        };
        assert_eq!(cave.player[0].name, "Alex");
        let Travel::Spawns(spawns) = decode::<Travel>(r#"{args:{action:"spawns"}}"#).unwrap()
        else {
            panic!("wrong variant")
        };
        assert_eq!(spawns.floor, None);
        let Travel::Spawns(spawns) =
            decode::<Travel>(r#"{args:{action:"spawns",action_floor:{x:2,y:5,z:-8}}}"#).unwrap()
        else {
            panic!("wrong variant")
        };
        assert_eq!(spawns.floor, Some((2, 5, -8)));
        for raw in [
            "{args:{}}",
            "{args:{action:1}}",
            "{args:{action:other}}",
            "{args:{action:cave}}",
            "{args:{action:spawns,action_floor:3}}",
        ] {
            assert!(decode::<Travel>(raw).is_err(), "{raw}");
        }
    }

    #[test]
    fn nested_groups_register_once_and_both_kinds_of_command_node_can_dispatch() {
        let mut overloads = schema::<Root>();
        let mut registered = Vec::new();
        bind_groups("root", &mut overloads, |name, _| {
            registered.push(name.to_owned());
            Ok(())
        })
        .unwrap();
        assert_eq!(registered.len(), 3);
        assert_eq!(overloads.len(), 3);
        assert_eq!(overloads[0][0].enum_name, overloads[1][0].enum_name);
        assert!(matches!(
            decode::<Root>("{args:{action:manual.tip}}").unwrap(),
            Root::Manual
        ));
        let Root::Two(Travel::Visit(target)) =
            decode::<Root>("{args:{action:two,action_action:visit,action_action_player:[]}}")
                .unwrap()
        else {
            panic!("wrong nested variant")
        };
        assert!(target.player.is_empty());
        let args = decode::<Legacy>(r#"{args:{"__pier_cmd_7_nav.tip":"nav.tip","nav.tip_action":"watch","nav.tip_action_player":[]}}"#).unwrap();
        assert!(matches!(args.nav, Some(Travel::Watch(_))));
        assert!(decode::<Root>("{args:{action:one,action_action:visit}}").is_err());
        let err = bind_groups("root", &mut schema::<Root>(), |_, _| {
            Err(Error::new("registry unavailable"))
        })
        .unwrap_err();
        assert_eq!(err.to_string(), "registry unavailable");
    }

    #[test]
    fn a_default_variant_is_the_bare_command_and_has_no_word() {
        let overloads = schema::<Home>();
        assert_eq!(overloads.len(), 2);
        assert!(overloads[0].is_empty());
        assert!(matches!(decode::<Home>("{args:{}}").unwrap(), Home::Start));
        assert!(matches!(
            decode::<Home>("{args:{action:help}}").unwrap(),
            Home::Help
        ));
        assert!(decode::<Home>("{args:{action:start}}").is_err());
    }
}
