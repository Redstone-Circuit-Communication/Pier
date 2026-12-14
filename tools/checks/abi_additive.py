# -*- coding: utf-8 -*-
"""abi-frozen: `PierApi` does not change while `PIER_ABI_VERSION` stays the same (contract §2.2).

What it watches: a mod loads only on a host of its own ABI version, and calls every slot without
testing it. So the table of one version is a fixed fact: a slot added, removed, reordered or
given another signature under the same version number would make a mod built against the other
table call the wrong function. The comparison runs against `tools/abi-v<version>.slots`, the
snapshot of every slot and its signature committed with that version.

When to rewrite the snapshot (`--bless`): when the version advanced, and while a version has not
been released yet, which is when its table is still being decided. Otherwise it is a read-only
fact.
What it cannot see: whether a version was released; the person blessing answers that.
"""

import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
from _abi import ABI_H, ROOT, Result, cells, defines, layout_hash, read_abi  # noqa: E402


def _table(src):
    """Every PierApi cell as `name: declaration`, whitespace evened out."""
    return cells(src, "PierApi")


def _snapshot(version):
    return os.path.join(ROOT, "tools", "abi-v%s.slots" % version)


LAYOUT_RS = os.path.join(ROOT, "bindings", "rust", "pier-sys-rs", "src", "lib.rs")


def _bless_layout(src):
    """Writes the hash of the tables into PIER_ABI_LAYOUT in abi.h and in the Rust mirror."""
    value = "0x%08X" % layout_hash(src)
    src = re.sub(r"(#define PIER_ABI_LAYOUT )0x[0-9A-Fa-f]+u", r"\g<1>%su" % value, src)
    with open(ABI_H, "w", encoding="utf-8") as f:
        f.write(src)
    with open(LAYOUT_RS, encoding="utf-8") as f:
        rs = f.read()
    rs = re.sub(r"(pub const PIER_ABI_LAYOUT: u32 = )0x[0-9A-Fa-f]+;", r"\g<1>%s;" % value, rs)
    with open(LAYOUT_RS, "w", encoding="utf-8") as f:
        f.write(rs)
    return src


def run(bless=False):
    r = Result("abi-frozen")
    src = read_abi()
    if bless:
        src = _bless_layout(src)
    want = layout_hash(src)
    have = defines(src).get("PIER_ABI_LAYOUT", "").rstrip("u")
    if not have or int(have, 16) != want:
        r.fail("PIER_ABI_LAYOUT is %s and the tables hash to 0x%08X; run checks/abi_additive.py "
               "--bless after a change to an unreleased table" % (have or "absent", want))
    version = defines(src).get("PIER_ABI_VERSION", "?").rstrip("u")
    table = _table(src)
    path = _snapshot(version)
    if bless:
        with open(path, "w", encoding="utf-8") as f:
            f.write("# The PierApi table of ABI v%s, what the abi-frozen check compares against.\n" % version)
            f.write("# Rewrite it with --bless only for a version that advanced or is not released yet.\n")
            f.write("\n".join(table) + "\n")
        r.note("blessed %s with %d cells" % (os.path.relpath(path, ROOT), len(table)))
        return r
    if not os.path.exists(path):
        r.fail("there is no snapshot of ABI v%s; run checks/abi_additive.py --bless" % version)
        return r
    with open(path, encoding="utf-8") as f:
        frozen = [l.rstrip("\n") for l in f if l.strip() and not l.startswith("#")]
    if frozen != table:
        changed = [c for c in table if c not in frozen][:5]
        gone = [c for c in frozen if c not in table][:5]
        r.fail("PierApi differs from the snapshot of ABI v%s while the version is the same; advance "
               "PIER_ABI_VERSION, or bless the snapshot if v%s is not released yet. New or changed: "
               "%s; gone: %s" % (version, version, changed, gone))
    r.note("the table is compared cell for cell with the snapshot of its version")
    return r


if __name__ == "__main__":
    sys.exit(run(bless="--bless" in sys.argv).report())
