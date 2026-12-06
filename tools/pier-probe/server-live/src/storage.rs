//! Round trips through Bedrock's scoreboard and block inventories.

use super::expect;
use levilamina::plugin::event::{self, names};
use levilamina::{Block, Host, ItemStack, Logger, Result, Scoreboard};
use std::sync::{
    atomic::{AtomicUsize, Ordering},
    Arc,
};

pub(super) fn scoreboard() -> Result<()> {
    const OBJECTIVE: &str = "pier_probe_obj";
    const HOLDER: &str = "PierLedger";
    let board = Scoreboard::get();
    expect(
        !board.objectives()?.iter().any(|o| o.name == OBJECTIVE),
        "the audit objective already exists",
    )?;
    board.add_objective(OBJECTIVE, "Pier Audit")?;
    let check = (|| {
        expect(
            board
                .objectives()?
                .iter()
                .any(|o| o.name == OBJECTIVE && o.display_name == "Pier Audit")
                && board.score(OBJECTIVE, HOLDER)?.is_none(),
            "new objective or absent score was read incorrectly",
        )?;
        board.set_score(OBJECTIVE, HOLDER, 0)?;
        expect(
            board.score(OBJECTIVE, HOLDER)? == Some(0),
            "zero score was lost",
        )?;
        let hits = Arc::new(AtomicUsize::new(0));
        let count = Arc::clone(&hits);
        let listener = event::subscribe(names::SCORE_CHANGED, move |ev| {
            if ev.str_at("objective").ok() == Some(OBJECTIVE)
                && ev.str_at("name").ok() == Some(HOLDER)
                && ev.str_at("kind").ok() == Some("fake")
                && ev.i32_at("score").ok() == Some(-3)
                && ev.cancel().is_err()
            {
                Logger::get().info(&format!("[interaction] {}", ev.snbt()));
                count.fetch_add(1, Ordering::Relaxed);
            }
        })?;
        let host = Host::get();
        host.execute_command(&format!("scoreboard players set {HOLDER} {OBJECTIVE} -4"))?;
        expect(
            board.score(OBJECTIVE, HOLDER)? == Some(-4)
                && board.add_score(OBJECTIVE, HOLDER, 6)? == 2
                && board.reduce_score(OBJECTIVE, HOLDER, 5)? == -3,
            "Rust and the vanilla command disagreed on the score",
        )?;
        host.execute_command(&format!(
            "scoreboard players test {HOLDER} {OBJECTIVE} -3 -3"
        ))?;
        expect(
            hits.load(Ordering::Relaxed) == 1,
            "score change was not observed exactly once",
        )?;
        drop(listener);
        board.set_score(OBJECTIVE, HOLDER, 0)?;
        board.set_score(OBJECTIVE, HOLDER, -3)?;
        expect(
            board
                .set_score(OBJECTIVE, HOLDER, i64::from(i32::MAX) + 1)
                .is_err()
                && board.score(OBJECTIVE, HOLDER)? == Some(-3)
                && hits.load(Ordering::Relaxed) == 1,
            "rejected write changed the score or the listener survived removal",
        )?;
        board.reset_score(OBJECTIVE, HOLDER)?;
        expect(
            board.score(OBJECTIVE, HOLDER)?.is_none(),
            "reset left a score behind",
        )
    })();
    check.and(board.remove_objective(OBJECTIVE))?;
    expect(
        board.score(OBJECTIVE, HOLDER).is_err()
            && !board.objectives()?.iter().any(|o| o.name == OBJECTIVE),
        "a removed objective was still readable",
    )
}

pub(super) fn barrel() -> Result<()> {
    let cell = Block::at(0, 12, 145, 4);
    expect(cell.is_air()?, "the barrel fixture is occupied")?;
    cell.set("minecraft:barrel")?;
    let inventory = cell.container();
    let check = (|| {
        let size = inventory.size()?;
        expect(size == 27, "wrong barrel size")?;
        let apples = ItemStack::create("minecraft:apple", 5);
        inventory.set_item(size - 1, &apples)?;
        inventory.add_item(&ItemStack::create("minecraft:diamond", 3))?;
        inventory.remove_item(size - 1, 2)?;
        let contents = inventory.items()?;
        expect(
            contents.len() == size as usize
                && contents[0].type_name()? == "minecraft:diamond"
                && contents[0].count()? == 3
                && contents[1].is_null()?
                && contents[26].type_name()? == "minecraft:apple"
                && contents[26].count()? == 3
                && inventory.item(26)?.count()? == 3,
            "bulk and single-slot reads disagreed on inventory layout or stack sizes",
        )?;
        expect(
            inventory.item(-1).is_err()
                && inventory.set_item(size, &apples).is_err()
                && inventory.remove_item(26, 0).is_err()
                && inventory.item(26)?.count()? == 3,
            "an invalid slot or removal changed the stored stack",
        )?;
        let stone = ItemStack::create("minecraft:stone", 64);
        for slot in 0..size {
            inventory.set_item(slot, &stone)?;
        }
        expect(
            inventory.add_item(&apples).is_err(),
            "full barrel accepted more items",
        )?;
        for stack in inventory.items()? {
            expect(
                stack.type_name()? == "minecraft:stone" && stack.count()? == 64,
                "a failed addition changed a full stack",
            )?;
        }
        inventory.clear()?;
        for stack in inventory.items()? {
            expect(stack.is_null()?, "cleared barrel still contained items")?;
        }
        Ok(())
    })();
    check
        .and(inventory.clear())
        .and(cell.set("minecraft:air"))?;
    expect(
        inventory.size().is_err() && inventory.items().is_err(),
        "removed barrel still resolved through its handle",
    )
}
