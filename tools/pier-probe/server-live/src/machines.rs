//! Block-machine event fixtures for a disposable, ticking overworld chunk.

use super::{expect, report};
use levilamina::plugin::command::{self, CommandPermission, ParamType};
use levilamina::plugin::event::{self, names, Event, Listener};
use levilamina::{Block, Error, Host, ItemStack, Logger, NbtValue, Result};
use std::sync::{
    atomic::{AtomicUsize, Ordering},
    Arc,
};

const COMMAND: &str = "setblock 8 146 9 gold_block";
const CELLS: [(i32, i32, i32); 11] = [
    (8, 144, 9),
    (9, 144, 9),
    (10, 144, 9),
    (8, 146, 9),
    (6, 145, 10),
    (6, 144, 10),
    (6, 143, 10),
    (11, 144, 12),
    (11, 144, 13),
    (12, 144, 12),
    (13, 144, 12),
];

fn cell(at: (i32, i32, i32)) -> Block {
    Block::at(0, at.0, at.1, at.2)
}

fn stock(at: (i32, i32, i32)) -> Result<u8> {
    let item = cell(at).container().item(0)?;
    if item.is_null()? {
        return Ok(0);
    }
    expect(
        item.type_name()? == "minecraft:stone",
        "unexpected item in machine slot",
    )?;
    item.count()
}

fn listener(
    name: &str,
    count: &Arc<AtomicUsize>,
    matches: fn(&mut Event<'_>) -> bool,
    veto: bool,
) -> Result<Listener> {
    let hits = Arc::clone(count);
    event::subscribe(name, move |ev| {
        if matches(ev) {
            Logger::get().info(&format!("[machine-event] {}", ev.snbt()));
            if veto == ev.cancel().is_ok() {
                hits.fetch_add(1, Ordering::Relaxed);
            }
        }
    })
}

#[derive(Default)]
struct Machines {
    listeners: Vec<Listener>,
    calls: [Arc<AtomicUsize>; 4],
    before: [usize; 4],
}

impl Machines {
    fn ensure_empty() -> Result<()> {
        for at in CELLS {
            expect(
                cell(at).read()?.is_air(),
                "the machine fixture needs empty cells",
            )?;
        }
        Ok(())
    }

    fn cleanup(&mut self) -> Result<()> {
        self.listeners.clear();
        for at in CELLS {
            let block = cell(at);
            if !block.is_air()? {
                block.set("minecraft:air")?;
            }
        }
        Ok(())
    }

    fn arm(&mut self) -> Result<()> {
        cell(CELLS[0]).set("minecraft:command_block")?;
        let mut tag = cell(CELLS[0])
            .block_entity()?
            .ok_or_else(|| Error("missing command block entity".into()))?;
        tag.insert("Command", NbtValue::String(COMMAND.into()));
        cell(CELLS[0]).set_block_entity(&tag.to_snbt())?;
        expect(
            cell(CELLS[0])
                .block_entity()?
                .and_then(|v| v.opt_str("Command").map(str::to_owned))
                .as_deref()
                == Some(COMMAND),
            "command was not stored",
        )?;
        Host::get().execute_command(r#"setblock 10 144 9 dispenser ["facing_direction"=5]"#)?;
        cell(CELLS[2])
            .container()
            .set_item(0, &ItemStack::create("minecraft:stone", 3))?;
        cell(CELLS[6]).set("minecraft:chest")?;
        Host::get().execute_command(r#"setblock 6 144 10 hopper ["facing_direction"=0]"#)?;
        cell(CELLS[4]).set("minecraft:chest")?;
        Host::get().execute_command(r#"setblock 11 144 12 piston ["facing_direction"=4]"#)?;
        cell(CELLS[9]).set("minecraft:gold_block")?;
        self.listeners = vec![
            listener(
                names::PISTON_PUSH,
                &self.calls[3],
                |ev| {
                    ev.pos().ok() == Some(CELLS[7])
                        && ev.dim().ok() == Some(0)
                        && ev
                            .value_opt()
                            .and_then(|v| v.get("facing"))
                            .map(NbtValue::to_snbt)
                            .as_deref()
                            == Some("[1,0,0]")
                        && ev
                            .value_opt()
                            .and_then(|v| v.get("attached"))
                            .map(NbtValue::to_snbt)
                            .as_deref()
                            == Some("[[12,144,12]]")
                },
                true,
            )?,
            listener(
                names::COMMAND_BLOCK_EXECUTE,
                &self.calls[0],
                |ev| {
                    ev.pos().ok() == Some(CELLS[0])
                        && ev.dim().ok() == Some(0)
                        && ev.str_at("command").ok() == Some(COMMAND)
                        && ev.bool_at("minecart").ok() == Some(false)
                },
                true,
            )?,
            listener(
                names::DISPENSE_ITEM,
                &self.calls[1],
                |ev| {
                    ev.pos().ok() == Some(CELLS[2])
                        && ev.dim().ok() == Some(0)
                        && ev.str_at("item").ok() == Some("minecraft:stone")
                        && ev.i32_at("slot").ok() == Some(0)
                        && ev.i32_at("count").ok() == Some(3)
                        && ev.i32_at("face").ok() == Some(5)
                },
                true,
            )?,
            listener(
                names::HOPPER_TRANSFER,
                &self.calls[2],
                |ev| {
                    ev.pos().ok() == Some(CELLS[5])
                        && ev.i32_at("slot").ok() == Some(0)
                        && ((ev.str_at("item").ok() == Some("minecraft:stone")
                            && ev.i32_at("count").ok() == Some(1)
                            && ev.i32_at("old_count").ok() == Some(0))
                            || (ev.str_at("old_item").ok() == Some("minecraft:stone")
                                && ev.i32_at("old_count").ok() == Some(1)
                                && ev.i32_at("count").ok() == Some(0)))
                },
                false,
            )?,
        ];
        Ok(())
    }

    fn power(&self) -> Result<()> {
        cell(CELLS[4])
            .container()
            .set_item(0, &ItemStack::create("minecraft:stone", 1))?;
        cell(CELLS[8]).set("minecraft:redstone_block")?;
        cell(CELLS[1]).set("minecraft:redstone_block")
    }

    fn check(&mut self, released: bool) -> Result<()> {
        let counts = self.calls.each_ref().map(|c| c.load(Ordering::Relaxed));
        let marker = cell(CELLS[3]).read()?.name;
        let dispenser = stock(CELLS[2])?;
        let source = stock(CELLS[4])?;
        let dest = stock(CELLS[6])?;
        Logger::get().info(&format!("[machine-event] released={released} calls={counts:?} marker={marker} dispenser={dispenser} source={source} destination={dest}"));
        let stationary = cell(CELLS[9]).name()?;
        let moved = cell(CELLS[10]).name()?;
        let (cmd, dispense, hopper, piston) = if released {
            (
                marker == "minecraft:gold_block"
                    && counts[0] == self.before[0]
                    && self.before[0] == 1,
                dispenser == 2 && counts[1] == self.before[1] && self.before[1] == 1,
                source == 0 && dest == 2 && counts[2] == self.before[2] && self.before[2] > 0,
                moved == "minecraft:gold_block" && counts[3] == self.before[3] && counts[3] > 0,
            )
        } else {
            self.before = counts;
            self.listeners.clear();
            cell(CELLS[1]).set("minecraft:air")?;
            cell(CELLS[8]).set("minecraft:air")?;
            (
                marker == "minecraft:air" && counts[0] == 1,
                dispenser == 3 && counts[1] == 1,
                source == 0 && dest == 1 && counts[2] > 0,
                stationary == "minecraft:gold_block" && moved == "minecraft:air" && counts[3] > 0,
            )
        };
        let phase = if released { "unsubscribe" } else { "listener" };
        for (name, pass) in [
            ("command_block", cmd),
            ("dispenser", dispense),
            ("hopper", hopper),
            ("piston", piston),
        ] {
            report(
                &format!("event.{name}.{phase}"),
                expect(pass, "see machine-event state"),
            );
        }
        expect(
            cmd && dispense && hopper && piston,
            "machine event check failed",
        )
    }
}

pub(super) fn register() -> Result<()> {
    let mut state = None;
    command::builder(
        "piercheckmachines",
        "Test command blocks, dispensers and hoppers on a disposable server",
        CommandPermission::Owner,
    )
    .overload(|o| o.required("phase", ParamType::String))
    .register(move |cmd| {
        if !cmd.origin().is_console() {
            cmd.error("Run this command from the dedicated-server console.");
            return;
        }
        let result = match (cmd.arg_str("phase"), &mut state) {
            (Some("arm"), None) => Machines::ensure_empty().and_then(|()| {
                let test = state.insert(Machines::default());
                if let Err(setup) = test.arm() {
                    test.cleanup()
                        .map_err(|e| Error(format!("{setup}. Fixture cleanup failed: {e}")))?;
                    state = None;
                    return Err(setup);
                }
                Ok(())
            }),
            (Some("power"), Some(s)) => s.power(),
            (Some("check"), Some(s)) => s.check(false),
            (Some("verify"), Some(s)) => s.check(true),
            (Some("cleanup"), Some(test)) => test.cleanup().map(|()| state = None),
            (Some("cleanup"), None) => Ok(()),
            _ => Err(Error(
                "Expected arm, power, check, power, verify, cleanup in that order".into(),
            )),
        };
        match result {
            Ok(()) => cmd.success("Machine step complete"),
            Err(e) => cmd.error(&e.to_string()),
        }
    })
}
