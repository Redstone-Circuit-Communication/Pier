//! Literal construction for the existing NBT value type; no host or SNBT parser is involved.

/// Builds an [`NbtValue`](crate::NbtValue) from compounds, lists and Rust expressions.
/// Wrap computed keys in parentheses. Leaves use `Into<NbtValue>`. Rust `bool`, `i32` and
/// `i64` yield byte, int and long tags. `[B; ...]`, `[I; ...]` and `[L; ...]` construct
/// packed arrays. Use the same tag type for all elements of a Bedrock list.
/// Available with default features.
/// ```
/// use levilamina::{nbt, NbtValue};
/// let floor = 7;
/// let tag = nbt!({"rules": {"surface": true, "y": floor + 1}, "offset": [0, -1, 2]});
/// assert_eq!(tag.path("rules.surface"), Some(&NbtValue::Byte(1)));
/// assert_eq!(tag.get_i32("rules.y"), Ok(8));
/// ```
#[macro_export]
macro_rules! nbt {
    ([B; $($n:expr),* $(,)?]) => { $crate::NbtValue::ByteArray(::std::vec![$($n),*]) };
    ([I; $($n:expr),* $(,)?]) => { $crate::NbtValue::IntArray(::std::vec![$($n),*]) };
    ([L; $($n:expr),* $(,)?]) => { $crate::NbtValue::LongArray(::std::vec![$($n),*]) };
    // Flat literals expand in one repetition regardless of the number of entries.
    ([$($v:tt),* $(,)?]) => { $crate::NbtValue::List(::std::vec![$($crate::nbt!($v)),*]) };
    ({$($k:tt : $v:tt),* $(,)?}) => {
        $crate::NbtValue::Compound(::std::collections::BTreeMap::from([
            $(($crate::nbt!(@key $k), $crate::nbt!($v))),*
        ]))
    };
    ([$($items:tt)+]) => { $crate::nbt!(@list [] $($items)+) };
    ({$($fields:tt)+}) => { $crate::nbt!(@map [] $($fields)+) };
    (@key ($k:expr)) => { ::core::convert::Into::<::std::string::String>::into($k) };
    (@key $k:expr) => { ::core::convert::Into::<::std::string::String>::into($k) };
    (@list [$($out:tt)*]) => { $crate::NbtValue::List(::std::vec![$($out)*]) };
    (@list [$($out:tt)*] $v:tt $(, $($rest:tt)*)?) => {
        $crate::nbt!(@list [$($out)* $crate::nbt!($v),] $($($rest)*)?)
    };
    (@list [$($out:tt)*] $v:expr $(, $($rest:tt)*)?) => {
        $crate::nbt!(@list [$($out)* $crate::nbt!($v),] $($($rest)*)?)
    };
    (@map [$($out:tt)*]) => { $crate::NbtValue::Compound(::std::collections::BTreeMap::from([$($out)*])) };
    (@map [$($out:tt)*] $k:tt : $v:tt $(, $($rest:tt)*)?) => {
        $crate::nbt!(@map [$($out)* ($crate::nbt!(@key $k), $crate::nbt!($v)),] $($($rest)*)?)
    };
    (@map [$($out:tt)*] $k:tt : $v:expr $(, $($rest:tt)*)?) => {
        $crate::nbt!(@map [$($out)* ($crate::nbt!(@key $k), $crate::nbt!($v)),] $($($rest)*)?)
    };
    ($value:expr) => { ::core::convert::Into::<$crate::NbtValue>::into($value) };
}

#[cfg(test)]
mod tests {
    use crate::NbtValue as N;

    #[test]
    fn expressions_and_nested_literals_keep_tag_widths_on_the_wire() {
        let id = String::from("test:entity");
        let tag = nbt!({
            "rules": {"surface": true, "min": -2i16, "max": 8 + 7},
            "id": id, "seed": i64::MIN, "f": 1.5f32, "d": 2.0f64,
            "layers": [[1, -2, 3], [4, 5, 6],], "empty": {}, "empty_list": [],
            "bytes": [B; -1, 2], "ints": [I; 1, 2], "longs": [L; i64::MAX],
        });
        assert_eq!(tag.path("rules.surface"), Some(&N::Byte(1)));
        assert_eq!(tag.path("rules.min"), Some(&N::Short(-2)));
        assert_eq!(tag.path("rules.max"), Some(&N::Int(15)));
        assert_eq!(tag.get("seed"), Some(&N::Long(i64::MIN)));
        assert_eq!(tag.get("f"), Some(&N::Float(1.5)));
        assert_eq!(tag.get("d"), Some(&N::Double(2.0)));
        assert_eq!(
            tag.get("layers"),
            Some(&N::from(vec![vec![1, -2, 3], vec![4, 5, 6]]))
        );
        assert_eq!(tag.get("empty"), Some(&N::compound()));
        assert_eq!(tag.get("empty_list"), Some(&N::List(vec![])));
        assert_eq!(tag.get("bytes"), Some(&N::ByteArray(vec![-1, 2])));
        assert_eq!(tag.get("ints"), Some(&N::IntArray(vec![1, 2])));
        assert_eq!(tag.get("longs"), Some(&N::LongArray(vec![i64::MAX])));
        assert_eq!(N::parse(&tag.to_snbt()).unwrap(), tag);
    }

    #[test]
    fn computed_keys_and_values_are_evaluated_once_in_source_order() {
        let mut n = 0;
        let mut next = || {
            n += 1;
            n
        };
        let tag = nbt!({(next().to_string()): [next(), next(),], "last": next()});
        assert_eq!(tag, N::obj([("1", vec![2, 3].into()), ("last", 4.into())]));
        assert_eq!(n, 4);
    }
}
