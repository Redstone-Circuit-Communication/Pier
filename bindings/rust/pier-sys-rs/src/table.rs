//! What the table answers about itself: how long the host made it, and which target it was built
//! for. Kept apart from `api.rs`, which is generated from abi.h.

use crate::api::PierApi;

impl PierApi {
    /// Whether the host table is long enough to cover a given byte offset.
    ///
    /// This is the only basis for forward compatibility (contract §2.2): with an old host
    /// and a new mod, the slots the new mod cannot reach are simply not in the memory the
    /// host allocated. Length is checked first, then the slot for non-null.
    ///
    /// `offset_of!` is used rather than counting bytes by hand, because a hand-counted
    /// number goes quietly wrong on the next append, and it goes wrong in the direction of
    /// believing the table is long enough.
    #[inline]
    pub fn covers(&self, offset: usize, size: usize) -> bool {
        (self.struct_size as usize) >= offset + size
    }

    /// Whether the host was built for the client target.
    #[inline]
    pub fn is_client_host(&self) -> bool {
        (self.host_flags & crate::PIER_FLAG_CLIENT) != 0
    }
}
