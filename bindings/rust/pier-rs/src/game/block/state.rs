//! Block states and block entities.
//!
//! A block state is part of the identity of a block, so changing one makes it a different
//! block, while a block entity is extra data attached to the cell, such as the contents of
//! a chest or the text on a sign. The two are not the same thing.

use super::parse_boxes;
use crate::data::nbt::{DisplaySource, NbtPathPart, NbtValue};
use crate::data::types::Bounds;
use crate::game::block::Block;
use crate::rt::error::{Error, Result};
use crate::rt::ffi::{call_out_str, s};
use crate::sys;

impl Block {
    /// Formats the block's serialized NBT for chat. Pass `&[]` for the whole tag.
    pub fn display_nbt(&self, path: &[NbtPathPart<'_>]) -> Result<String> {
        DisplaySource::Block(self.dim, self.position()).display(path)
    }

    /// Formats the block entity's saved NBT for chat. A missing block entity or path returns an error.
    pub fn display_block_entity_nbt(&self, path: &[NbtPathPart<'_>]) -> Result<String> {
        DisplaySource::BlockEntity(self.dim, self.position()).display(path)
    }

    /// Reads the main or extra block serialization as native little-endian NBT on the server thread.
    pub fn state_nbt_le(&self, extra: bool) -> Result<Vec<u8>> {
        crate::data::nbt::binary::snapshot_le(
            if extra { 4 } else { 0 },
            0,
            self.dim,
            self.position(),
        )
    }

    /// Saves this block entity directly to little-endian NBT on the server thread. Missing entities return an error.
    pub fn block_entity_nbt_le(&self) -> Result<Vec<u8>> {
        crate::data::nbt::binary::snapshot_le(1, 0, self.dim, self.position())
    }

    // Block states

    /// Reads the value of one block state.
    pub fn state(&self, name: &str) -> Result<String> {
        let f = crate::slot!(block_get_state);
        call_out_str(|ctx, sink| unsafe { f(self.dim, self.x, self.y, self.z, s(name), ctx, sink) })
            .ok_or_else(|| Error(format!("{self} has no block state named {name}")))
    }

    /// Every block state.
    pub fn states(&self) -> Result<NbtValue> {
        let text = self.text(sys::PIER_BSTR_STATE)?;
        NbtValue::parse(&text)
            .map_err(|e| Error(format!("parsing the block state SNBT failed: {e}")))
    }

    /// Writes one state value while leaving the block type and other state values intact.
    ///
    /// The host rejects unknown state names and values outside the state range.
    pub fn set_state(&self, name: &str, value: &str) -> Result<()> {
        let f = crate::slot!(block_set_state);
        let ok = unsafe { f(self.dim, self.x, self.y, self.z, s(name), s(value)) };
        if ok {
            Ok(())
        } else {
            Err(Error(format!(
                "the state {name}={value} of {self} could not be written: the block has no such state, or the value is outside its range"
            )))
        }
    }

    /// The collision box.
    pub fn collision_shape(&self) -> Result<Vec<Bounds>> {
        let f = crate::slot!(block_get_collision_shape);
        let text =
            call_out_str(|ctx, sink| unsafe { f(self.dim, self.x, self.y, self.z, ctx, sink) })
                .ok_or_else(|| Error(format!("the collision box of {self} could not be read")))?;
        parse_boxes(&text)
    }

    // Block entities

    /// The NBT of the block entity. A cell with no block entity gives `Ok(None)`.
    pub fn block_entity(&self) -> Result<Option<NbtValue>> {
        let f = crate::slot!(block_entity_snbt);
        let Some(text) =
            call_out_str(|ctx, sink| unsafe { f(self.dim, self.x, self.y, self.z, ctx, sink) })
        else {
            return Ok(None);
        };
        let v = NbtValue::parse(&text)
            .map_err(|e| Error(format!("parsing the block entity SNBT failed: {e}")))?;
        Ok(Some(v))
    }

    /// Writes the NBT of the block entity back, through `BlockActor::load`.
    /// The cell already has to hold the matching kind of block.
    pub fn set_block_entity(&self, snbt: &str) -> Result<()> {
        let f = crate::slot!(edit_set_block_entity);
        let ok = unsafe { f(self.dim, self.x, self.y, self.z, s(snbt)) };
        if ok {
            Ok(())
        } else {
            Err(Error(format!(
                "the block entity of {self} could not be written: the cell does not hold the matching block, or the NBT shape is wrong"
            )))
        }
    }
}
