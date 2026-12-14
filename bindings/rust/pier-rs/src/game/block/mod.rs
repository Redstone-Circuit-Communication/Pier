//! Blocks: a cell addressed by a dimension plus a coordinate.
//!
//! # There are two write paths, and the native one is the default
//!
//! [`Block::set`] goes through `set_block`, meaning `BlockSource::setBlock`, and takes a name or
//! full SNBT. [`Block::set_states`] and [`Block::set_nbt`] go through `edit_*` and add a
//! [`crate::data::types::BlockUpdate`] letting the caller decide whether to notify neighbors and synchronize the
//! client. Turning both off during a bulk fill is an order of magnitude faster, at the cost of
//! resynchronizing afterwards.
//!
//! # A waterlogged block needs the liquid layer
//!
//! Waterlogging in Bedrock is not a block state but a second block in the same cell: the main layer
//! is the stair and the liquid layer is the water. [`Block::name`] sees only the main layer, so
//! copying and pasting a waterlogged stair loses the water entirely: the main layer is exact and
//! the water is gone. Moving the water with it means reading and writing [`Block::extra`].

mod edit;
mod props;
mod state;

use core::ffi::c_void;

use crate::data::nbt::NbtValue;
use crate::data::types::{Bounds, PositionI32};
use crate::rt::error::{Error, Result};
use crate::rt::ffi::{call_out_str, r_owned, s};
use crate::sys;

/// What one block cell reads back as.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct BlockInfo {
    /// Integer block coordinates within the dimension.
    pub pos: PositionI32,
    /// The type name, such as `"minecraft:redstone_wire"`.
    pub name: String,
    /// The full serialization, `{name, states, version}`.
    pub snbt: String,
}

impl BlockInfo {
    /// Whether the block type is exactly `minecraft:air`.
    pub fn is_air(&self) -> bool {
        self.name == "minecraft:air"
    }
}

/// One cell in the world.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub struct Block {
    dim: i32,
    x: i32,
    y: i32,
    z: i32,
}

impl Block {
    /// Creates a handle for the block at `(x, y, z)` in `dim`.
    ///
    /// This only stores the location; it does not check that the dimension or block exists.
    pub fn at(dim: i32, x: i32, y: i32, z: i32) -> Block {
        Block { dim, x, y, z }
    }

    /// Creates a handle for the block at `pos` in `dim`.
    ///
    /// This only stores the location; it does not check that the dimension or block exists.
    pub fn at_pos(dim: i32, pos: PositionI32) -> Block {
        Block {
            dim,
            x: pos.0,
            y: pos.1,
            z: pos.2,
        }
    }

    /// Returns the dimension ID stored in this handle.
    pub fn dimension(&self) -> i32 {
        self.dim
    }

    /// Returns the integer block coordinates stored in this handle.
    pub fn position(&self) -> PositionI32 {
        (self.x, self.y, self.z)
    }

    // Reading

    /// The type name and the full SNBT, both from one call.
    pub fn read(&self) -> Result<BlockInfo> {
        let f = crate::slot!(get_block);
        let mut out: Option<BlockInfo> = None;
        let ok = unsafe {
            f(
                self.dim,
                self.x,
                self.y,
                self.z,
                (&mut out as *mut Option<BlockInfo>).cast(),
                set_block_info,
            )
        };
        if !ok {
            return Err(Error(format!(
                "{self} could not be read: the level is not ready, or the dimension is unavailable"
            )));
        }
        out.ok_or_else(|| {
            Error(format!(
                "the host reported reading {self} as a success and wrote nothing back"
            ))
        })
    }

    /// Parses the full serialization into an NBT tree. Writing it back unchanged uses
    /// [`Block::set_nbt`], a path that does not go through the parser of this layer.
    pub fn to_nbt(&self) -> Result<NbtValue> {
        let text = self.snbt()?;
        NbtValue::parse(&text).map_err(|e| Error(format!("parsing the block SNBT failed: {e}")))
    }

    /// Reads a `PIER_BPROP_*` numeric property.
    pub fn num(&self, prop: i32) -> Result<f64> {
        let f = crate::slot!(block_get_num);
        let mut out = 0.0f64;
        let ok = unsafe { f(self.dim, self.x, self.y, self.z, prop, &mut out) };
        if ok {
            Ok(out)
        } else {
            Err(Error(format!(
                "property {prop} of {self} could not be read: the level is not ready, or the host does not recognize the property number"
            )))
        }
    }

    /// Reads a `PIER_BSTR_*` string property.
    pub fn text(&self, prop: i32) -> Result<String> {
        let f = crate::slot!(block_get_str);
        call_out_str(|ctx, sink| unsafe { f(self.dim, self.x, self.y, self.z, prop, ctx, sink) })
            .ok_or_else(|| {
                Error(format!(
                    "string property {prop} of {self} could not be read"
                ))
            })
    }

    /// The block tags.
    pub fn tags(&self) -> Result<Vec<String>> {
        crate::game::item::parse_str_list(&self.text(sys::PIER_BSTR_TAGS)?, "the block tags")
    }

    /// Runs one verb slot on this block; the output is what the slot wrote.
    fn verb(
        &self,
        what: &str,
        f: impl FnOnce(*mut c_void, sys::PierStrSink) -> bool,
    ) -> Result<String> {
        call_out_str(f).ok_or_else(|| Error(format!("{what} on {self} failed")))
    }

    /// Checks whether the block has `tag`.
    ///
    /// Returns an error if the host cannot read the block or run the tag action.
    pub fn has_tag(&self, tag: &str) -> Result<bool> {
        let out = self.verb("block_has_tag", |ctx, sink| unsafe {
            crate::slot!(block_has_tag)(self.dim, self.x, self.y, self.z, s(tag), ctx, sink)
        })?;
        Ok(out.trim() == "1")
    }

    /// Treats this cell as an item, through `Block::asItemInstance`.
    pub fn as_item(&self) -> Result<crate::game::item::ItemStack> {
        Ok(crate::game::item::ItemStack::from_snbt(self.verb(
            "block_as_item",
            |ctx, sink| unsafe {
                crate::slot!(block_as_item)(self.dim, self.x, self.y, self.z, s(""), ctx, sink)
            },
        )?))
    }

    /// Returns the stack produced by the engine pick-block action, optionally including block actor data.
    pub fn pick_stack(&self, with_data: bool) -> Result<crate::game::item::ItemStack> {
        Ok(crate::game::item::ItemStack::from_snbt(self.verb(
            "block_as_item",
            |ctx, sink| unsafe {
                crate::slot!(block_as_item)(
                    self.dim,
                    self.x,
                    self.y,
                    self.z,
                    s(if with_data { "" } else { "without_data" }),
                    ctx,
                    sink,
                )
            },
        )?))
    }

    /// Breaks the block with its drops, as `/setblock ... destroy` does.
    pub fn break_with_drops(&self) -> Result<()> {
        self.verb("block_break_with_drops", |_, _| unsafe {
            crate::slot!(block_break_with_drops)(self.dim, self.x, self.y, self.z)
        })
        .map(|_| ())
    }
}

impl std::fmt::Display for Block {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        write!(f, "block[{},{},{},{}]", self.dim, self.x, self.y, self.z)
    }
}

/// # Safety
/// `ctx` must be a valid `*mut Option<BlockInfo>`.
unsafe extern "C" fn set_block_info(
    ctx: *mut c_void,
    x: i32,
    y: i32,
    z: i32,
    name: sys::PierStr,
    snbt: sys::PierStr,
) {
    *ctx.cast::<Option<BlockInfo>>() = Some(BlockInfo {
        pos: (x, y, z),
        name: r_owned(name),
        snbt: r_owned(snbt),
    });
}

/// Parses a box list shaped `[{min:[x,y,z],max:[x,y,z]}, ...]`.
///
/// The coordinates are floats in the SNBT, since a collision box is an offset within a
/// cell, while [`Bounds`] is in whole cells, so they are floored to the cell they are in.
/// A caller needing sub-cell precision reads `PIER_BSTR_COLLISION_SHAPE` and parses it
/// itself.
fn parse_boxes(text: &str) -> Result<Vec<Bounds>> {
    if text.trim().is_empty() {
        return Ok(Vec::new());
    }
    let v = NbtValue::parse(text)
        .map_err(|e| Error(format!("parsing the collision box SNBT failed: {e}")))?;
    let Some(items) = v.as_list() else {
        return Err(Error(format!(
            "the collision box is not a list but {}",
            v.type_name()
        )));
    };
    let floor = |t: (f64, f64, f64)| (t.0.floor() as i32, t.1.floor() as i32, t.2.floor() as i32);
    Ok(items
        .iter()
        .filter_map(|b| {
            Some(Bounds {
                min: floor(b.get_vec3("min").ok()?),
                max: floor(b.get_vec3("max").ok()?),
            })
        })
        .collect())
}
