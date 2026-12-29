# -*- coding: utf-8 -*-
"""abi-additive: within one ABI version `PierApi` only grows, and only at its end (contract §2.2).

What it watches: a mod loads on every later host of its own ABI version and calls the slots it
was built against without testing one. A released slot that is removed, moved or given another
signature under the same version number makes such a mod call the wrong function; a slot added
after the last leaves every place it knows as it was. The comparison runs against
`tools/abi-v<version>.slots`, the cells of that version in order, and the two fingerprints of
abi.h are checked with it: PIER_ABI_LAYOUT over the cells the version was first released with,
PIER_ABI_TABLE_LAYOUT over the added slots too.

`--bless` records what was added and writes the fingerprints. It refuses anything but an addition
while the version stays the same, so a released slot cannot be changed by blessing the change.
After PIER_ABI_VERSION advances there is no snapshot of the new version, and it writes the first.
An added slot that has not been released yet may still change: take its line out of the snapshot
and bless again.
What it cannot see: whether an added slot was released; whoever takes the line out answers that.
"""

import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
from _abi import ABI_H, ROOT, Result, Snapshot, cells, defines, layout_hash, read_abi, \
    read_snapshot, snapshot_path  # noqa: E402

LAYOUT_RS = os.path.join(ROOT, "bindings", "rust", "pier-sys-rs", "src", "lib.rs")


def fingerprints(src, kept):
    """What the two fingerprints have to be for this table."""
    return {
        "PIER_ABI_LAYOUT": layout_hash(src, kept.api_cells, kept.mod_cells),
        "PIER_ABI_TABLE_LAYOUT": layout_hash(src, None, kept.mod_cells),
    }


def difference(kept, table):
    """What is wrong with `table` as a later table of the version, or None."""
    for at, cell in enumerate(kept.table):
        if at >= len(table):
            return "released slots are gone from its end: %s" % kept.table[at:at + 5]
        if table[at] != cell:
            return "cell %d was `%s` and is now `%s`" % (at, cell, table[at])
    return None


def _bless(src, version, path, r):
    table = cells(src, "PierApi")
    kept = read_snapshot(path)
    if kept is None:
        kept = Snapshot(len(table), len(cells(src, "PierModVTable")), [])
    else:
        why = difference(kept, table)
        if why:
            r.fail("a released table changes only with its version, so this is not blessed: %s. "
                   "Advance PIER_ABI_VERSION, or put it back" % why)
            return
    for name, value in fingerprints(src, kept).items():
        src = re.sub(r"(#define %s )0x[0-9A-Fa-f]+u" % name, r"\g<1>0x%08Xu" % value, src)
        with open(LAYOUT_RS, encoding="utf-8", newline="") as f:
            rs = f.read()
        rs = re.sub(r"(pub const %s: u32 = )0x[0-9A-Fa-f]+;" % name, r"\g<1>0x%08X;" % value, rs)
        with open(LAYOUT_RS, "w", encoding="utf-8", newline="") as f:
            f.write(rs)
    with open(ABI_H, "w", encoding="utf-8", newline="") as f:
        f.write(src)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("# The PierApi table of ABI v%s, what the abi-additive check compares against.\n" % version)
        f.write("# Slots are added at the end with --bless; what is above them never changes.\n")
        f.write("# !released: how many cells of PierApi and of PierModVTable the version began with.\n")
        f.write("!released %d %d\n" % (kept.api_cells, kept.mod_cells))
        f.write("\n".join(table) + "\n")
    r.note("blessed %s: %d cells, %d of them new"
           % (os.path.relpath(path, ROOT), len(table), len(table) - len(kept.table)))


def run(bless=False):
    r = Result("abi-additive")
    with open(ABI_H, encoding="utf-8", newline="") as f:
        src = f.read()
    version = defines(src).get("PIER_ABI_VERSION", "?").rstrip("u")
    path = snapshot_path(version)
    if bless:
        _bless(src, version, path, r)
        return r
    kept = read_snapshot(path)
    if kept is None:
        r.fail("there is no snapshot of ABI v%s; run checks/abi_additive.py --bless" % version)
        return r
    table = cells(src, "PierApi")
    why = difference(kept, table)
    if why:
        r.fail("PierApi is not a later table of ABI v%s: %s. A released slot changes only with "
               "PIER_ABI_VERSION" % (version, why))
    elif len(table) > len(kept.table):
        r.fail("%d added slot(s) are not in the snapshot; run checks/abi_additive.py --bless: %s"
               % (len(table) - len(kept.table), table[len(kept.table):][:5]))
    for name, want in fingerprints(src, kept).items():
        have = defines(src).get(name, "").rstrip("u")
        if not have or int(have, 16) != want:
            r.fail("%s is %s and the tables hash to 0x%08X; run checks/abi_additive.py --bless "
                   "after adding a slot" % (name, have or "absent", want))
    r.note("%d cells compared one for one; the first %d are those ABI v%s was released with"
           % (len(table), kept.api_cells, version))
    return r


if __name__ == "__main__":
    sys.exit(run(bless="--bless" in sys.argv).report())
