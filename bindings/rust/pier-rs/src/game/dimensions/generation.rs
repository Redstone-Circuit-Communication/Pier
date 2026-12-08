//! Column access and palette declarations for plugin-owned terrain.

use super::{ChunkBuffer, ChunkSource, Terrain};

/// Declares palette indices and their registry names in the same order. The first
/// material must be air. The same macro can declare a biome palette.
/// ```
/// use levilamina::terrain_palette;
/// terrain_palette! { enum Ground { Air = "minecraft:air", Gold = "minecraft:gold_block" } }
/// assert_eq!(Ground::Gold as u16, 1);
/// assert_eq!(Ground::NAMES[Ground::Air as usize], "minecraft:air");
/// ```
#[macro_export]
macro_rules! terrain_palette {
    ($(#[doc = $doc:literal])* $vis:vis enum $name:ident { $($variant:ident = $id:literal),+ $(,)? }) => {
        $(#[doc = $doc])*
        #[doc = "Indices into the registration palette in declaration order."]
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        #[repr(u16)]
        $vis enum $name { $(#[doc = $id] $variant),+ }
        impl $name {
            /// Registry names or block states in palette-index order.
            pub const NAMES: &'static [&'static str] = &[$($id),+];
        }
    };
}

impl<F> ChunkSource for F
where
    F: Fn(&mut ChunkBuffer<'_>) -> bool + Send + Sync + 'static,
{
    fn fill(&self, chunk: &mut ChunkBuffer<'_>) -> bool {
        self(chunk)
    }
}

impl Terrain {
    /// Takes a chunk source or generator function and copies the palettes in iteration order.
    /// ```
    /// use levilamina::game::dimensions::{ChunkBuffer, Terrain};
    /// fn generate(chunk: &mut ChunkBuffer<'_>) -> bool {
    ///     for mut column in chunk.columns_mut() {
    ///         let ground = if column.x == column.z { 50 } else { 48 };
    ///         for (y, block) in column.blocks_mut() { *block = u16::from(y <= ground); }
    ///     }
    ///     true
    /// }
    /// let terrain = Terrain::new(generate, ["minecraft:air", "minecraft:stone"], ["minecraft:plains"]);
    /// assert_eq!(terrain.materials[1], "minecraft:stone");
    /// ```
    pub fn new(
        source: impl ChunkSource,
        materials: impl IntoIterator<Item = impl AsRef<str>>,
        biomes: impl IntoIterator<Item = impl AsRef<str>>,
    ) -> Self {
        Self {
            source: Box::new(source),
            materials: materials
                .into_iter()
                .map(|s| s.as_ref().to_owned())
                .collect(),
            biomes: biomes.into_iter().map(|s| s.as_ref().to_owned()).collect(),
        }
    }
}

/// Mutable layers of one terrain column. Slice index zero corresponds to `min_y`.
pub struct ChunkColumn<'a> {
    /// World X in blocks.
    pub x: i32,
    /// World Z in blocks.
    pub z: i32,
    /// World Y of the first block in each slice.
    pub min_y: i32,
    /// Primary blocks from bottom to top.
    pub blocks: &'a mut [u16],
    /// Secondary blocks from bottom to top.
    pub extra: &'a mut [u16],
    /// Column biome for supplied terrain. Native overlays use `biomes_3d`.
    pub biome: &'a mut u16,
    /// Per-cell biomes. Leave unlisted native values (`u16::MAX`) untouched to preserve them.
    pub biomes_3d: &'a mut [u16],
}

impl ChunkColumn<'_> {
    /// Pairs each primary block with its absolute Y, starting at the bottom of the column.
    pub fn blocks_mut(&mut self) -> impl Iterator<Item = (i32, &mut u16)> {
        (self.min_y..=i32::MAX).zip(self.blocks.iter_mut())
    }
}

impl ChunkBuffer<'_> {
    /// Borrows the host's columns in local X/Z order without allocating or initializing any layer.
    pub fn columns_mut(&mut self) -> impl ExactSizeIterator<Item = ChunkColumn<'_>> {
        let height = self.request.height as usize;
        let min_y = self.min_y;
        let (cx, cz) = self.position;
        let world = |chunk: i32, local: usize| {
            (i64::from(chunk) * 16 + local as i64).clamp(i64::from(i32::MIN), i64::from(i32::MAX))
                as i32
        };
        self.blocks
            .chunks_exact_mut(height)
            .zip(self.extra.chunks_exact_mut(height))
            .zip(self.biomes_3d.chunks_exact_mut(height))
            .zip(self.biomes.iter_mut())
            .enumerate()
            .map(
                move |(i, (((blocks, extra), biomes_3d), biome))| ChunkColumn {
                    x: world(cx, i / 16),
                    z: world(cz, i % 16),
                    min_y,
                    blocks,
                    extra,
                    biome,
                    biomes_3d,
                },
            )
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sys::PierChunkRequest;

    terrain_palette! { enum Material { Air = "minecraft:air", Gold = "minecraft:gold_block" } }

    #[test]
    fn columns_edit_the_abi_buffers_in_place_and_preserve_unlisted_overlay_values() {
        const HEIGHT: usize = 4;
        let mut terrain = Terrain::new(
            |chunk: &mut ChunkBuffer<'_>| {
                assert!(chunk.native_overlay);
                let columns = chunk.columns_mut();
                assert_eq!(columns.len(), 256);
                for (i, mut column) in columns.enumerate() {
                    assert_eq!(
                        (column.x, column.z),
                        (-32 + i as i32 / 16, -16 + i as i32 % 16)
                    );
                    assert_eq!(column.min_y, -2);
                    for (y, block) in column.blocks_mut() {
                        if y == 0 {
                            *block = Material::Gold as u16;
                        }
                    }
                    if i == 17 {
                        column.extra[0] = Material::Air as u16;
                        column.biomes_3d[3] = 0;
                    }
                }
                true
            },
            Material::NAMES,
            ["demo:biome"],
        );
        assert_eq!(terrain.materials, ["minecraft:air", "minecraft:gold_block"]);
        assert_eq!(terrain.biomes, ["demo:biome"]);

        let mut blocks = vec![u16::MAX; HEIGHT * 256];
        let mut extra = blocks.clone();
        let mut biomes_3d = blocks.clone();
        let mut biomes = [u16::MAX; 256];
        let request = PierChunkRequest {
            dim_id: 4,
            chunk_x: -2,
            chunk_z: -1,
            min_y: -2,
            height: HEIGHT as i32,
            out_materials: blocks.as_mut_ptr(),
            out_extra: extra.as_mut_ptr(),
            out_biomes: biomes.as_mut_ptr(),
            out_biomes_3d: biomes_3d.as_mut_ptr(),
            native_overlay: true,
            context: std::ptr::null_mut(),
            read_original: None,
            put_block_entity: None,
        };
        let result = unsafe {
            super::super::generate_trampoline(std::ptr::from_mut(&mut terrain).cast(), &request)
        };
        assert_eq!(result, 1);
        for column in blocks.chunks(HEIGHT) {
            assert_eq!(column, [u16::MAX, u16::MAX, 1, u16::MAX]);
        }
        assert_eq!(biomes, [u16::MAX; 256]);
        assert_eq!(extra[17 * HEIGHT], 0);
        assert_eq!(biomes_3d[17 * HEIGHT + 3], 0);
        assert_eq!(extra.iter().filter(|&&v| v != u16::MAX).count(), 1);
        assert_eq!(biomes_3d.iter().filter(|&&v| v != u16::MAX).count(), 1);
    }
}
