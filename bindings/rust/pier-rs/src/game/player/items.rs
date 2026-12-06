//! Inventory, equipment, held item and cooldown.
//!
//! The container accessors only build a [`crate::Container`] value and do not cross the
//! ABI; the real read or write happens when it is used.

use crate::data::nbt::{DisplaySource, NbtPathPart, NbtValue};
use crate::game::container::{Container, ContainerKind};
use crate::game::item::ItemStack;
use crate::game::player::Player;
use crate::rt::error::{Error, Result};
use crate::rt::ffi::{call_out_str, s};
use crate::sys;

impl Player {
    // Inventory

    /// Returns a handle to the player's main inventory.
    pub fn inventory(&self) -> Container {
        Container::of_player(self.sel.clone(), ContainerKind::Inventory)
    }
    /// Returns a handle to the player's ender chest storage.
    pub fn ender_chest(&self) -> Container {
        Container::of_player(self.sel.clone(), ContainerKind::EnderChest)
    }
    /// Returns a handle to the player's armor slots.
    pub fn armor(&self) -> Container {
        Container::of_player(self.sel.clone(), ContainerKind::Armor)
    }
    /// Returns a handle to the player's one-slot off-hand container.
    pub fn offhand_container(&self) -> Container {
        Container::of_player(self.sel.clone(), ContainerKind::OffHand)
    }

    /// The item in the off hand. An empty hand gives the air item and is not an error.
    pub fn offhand(&self) -> Result<ItemStack> {
        self.offhand_container().item(0)
    }

    /// Writes the off hand. Remember [`Container::refresh`] afterwards, otherwise the client
    /// keeps showing the old item.
    pub fn set_offhand(&self, item: &ItemStack) -> Result<()> {
        self.offhand_container().set_item(0, item)
    }

    /// Formats the selected inventory item's saved NBT for chat, preserving the original tag types.
    pub fn display_selected_item_nbt(&self, path: &[NbtPathPart<'_>]) -> Result<String> {
        DisplaySource::SelectedItem(self.resolve()?).display(path)
    }

    /// The item in hand.
    pub fn carried_item(&self) -> Result<ItemStack> {
        let f = crate::require_slot!(player_get_carried_item, "reading the held item of a player");
        let snbt = call_out_str(|ctx, sink| unsafe { f(self.sel.raw(), ctx, sink) })
            .ok_or_else(|| Error(format!("what player {} holds could not be read", self.sel)))?;
        Ok(ItemStack::from_snbt(snbt))
    }

    /// One inventory slot.
    pub fn item(&self, slot: i32) -> Result<ItemStack> {
        let f = crate::require_slot!(player_get_item, "reading an inventory slot of a player");
        let snbt = call_out_str(|ctx, sink| unsafe { f(self.sel.raw(), slot, ctx, sink) })
            .ok_or_else(|| {
                Error(format!(
                    "inventory slot {slot} of player {} could not be read",
                    self.sel
                ))
            })?;
        Ok(ItemStack::from_snbt(snbt))
    }

    /// Replaces one inventory slot with `item`.
    ///
    /// Call [`Container::refresh`] after writing if the client must immediately see the change.
    pub fn set_item(&self, slot: i32, item: &ItemStack) -> Result<()> {
        let f = crate::require_slot!(player_set_item, "writing an inventory slot of a player");
        let ok = unsafe { f(self.sel.raw(), slot, s(item.snbt())) };
        if ok {
            Ok(())
        } else {
            Err(Error(format!(
                "inventory slot {slot} of player {} could not be written: they are offline, the slot is out of range, or the item SNBT is invalid",
                self.sel
            )))
        }
    }

    /// Exchanges two main inventory slots on the server. Call [`Container::refresh`] to update the client.
    /// Identical slot indices succeed. An invalid slot or a client-side player returns an error.
    pub fn swap_inventory_slots(&self, from: i32, to: i32) -> Result<()> {
        self.act(
            sys::PIER_PACT_SWAP_INVENTORY_SLOTS,
            "",
            from.into(),
            to.into(),
            0.0,
        )
        .map(|_| ())
    }

    /// Sends a normal two-slot swap transaction for the local player on a client host.
    /// Equal items need no packet. A dedicated host, a different player or an invalid slot returns an error.
    pub fn request_inventory_swap(&self, from: i32, to: i32) -> Result<()> {
        self.act(
            sys::PIER_PACT_REQUEST_INVENTORY_SWAP,
            "",
            from.into(),
            to.into(),
            0.0,
        )
        .map(|_| ())
    }

    /// The full equipment set. For the `slot` numbering see [`crate::data::types::EquipSlot`].
    pub fn equipment(&self) -> Result<Vec<(i32, ItemStack)>> {
        let f = crate::require_slot!(player_get_equipment, "reading the equipment of a player");
        let text =
            call_out_str(|ctx, sink| unsafe { f(self.sel.raw(), ctx, sink) }).ok_or_else(|| {
                Error(format!(
                    "the equipment of player {} could not be read",
                    self.sel
                ))
            })?;
        let v = NbtValue::parse(&text)
            .map_err(|e| Error(format!("parsing the equipment SNBT failed: {e}")))?;
        let Some(items) = v.as_list() else {
            return Err(Error(format!(
                "the equipment is not a list but {}",
                v.type_name()
            )));
        };
        Ok(items
            .iter()
            .filter_map(|e| {
                let slot = e.opt_i32("slot")?;
                let snbt = e.opt_str("item_snbt")?;
                Some((slot, ItemStack::from_snbt(snbt)))
            })
            .collect())
    }

    /// How many ticks of cooldown one item has left.
    ///
    /// On the ABI a -1 means both not on cooldown and the player being offline. It is handed
    /// over unchanged and stated rather than guessed at on the caller's behalf
    /// (contract §5.2). Telling them apart starts with
    /// [`Player::is_online`].
    pub fn cooldown(&self, item_name: &str) -> Result<i32> {
        let f = crate::require_slot!(player_get_cooldown, "reading an item cooldown");
        Ok(unsafe { f(self.sel.raw(), s(item_name)) })
    }

    /// Starts using `item` in the main hand for `duration_ticks` game ticks.
    pub fn start_using_item(&self, item: &ItemStack, duration_ticks: i32) -> Result<()> {
        self.act(
            sys::PIER_PACT_START_USING_ITEM,
            item.snbt(),
            f64::from(duration_ticks),
            0.0,
            0.0,
        )
        .map(|_| ())
    }

    /// Releases the item the player is currently using.
    pub fn stop_using_item(&self) -> Result<()> {
        self.act(sys::PIER_PACT_STOP_USING_ITEM, "", 0.0, 0.0, 0.0)
            .map(|_| ())
    }

    /// Starts an item cooldown for `ticks` game ticks.
    ///
    /// Returns an error if the player is offline or the host does not recognize `item_name`.
    pub fn start_cooldown(&self, item_name: &str, ticks: i32) -> Result<()> {
        let f = crate::require_slot!(player_start_cooldown, "starting an item cooldown");
        let ok = unsafe { f(self.sel.raw(), s(item_name), ticks) };
        if ok {
            Ok(())
        } else {
            Err(Error(format!(
                "the {item_name} cooldown of player {} could not be started: they are offline, or the item name is unrecognized",
                self.sel
            )))
        }
    }
}
