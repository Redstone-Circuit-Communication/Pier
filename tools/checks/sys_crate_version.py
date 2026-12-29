# -*- coding: utf-8 -*-
"""sys-crate-version: `pier-sys-rs` carries the version of the Pier whose abi.h it mirrors.

What it watches: the sys crate is the function table of one Pier, and its version says which. The
two moved together through every release up to 26.60.1; 26.60.2 published the crate as 3.0.0,
along with pier-rs, which has a version of its own. 3.0.0 is lower than 26.51.4, so
`cargo add pier-sys-rs` kept handing out the bindings of ABI v2, and nothing failed on the way.

Two criteria:

1. the version in `lip.toml`, in `manifest.json` and in the crate are one;
2. `pier-rs` asks for exactly that crate (`=`). A range would let a dependency update lengthen the
   table a mod is built against, and with it raise the Pier the mod needs (contract §2.2).

What it cannot see: what was published. A version goes to crates.io from someone's machine.
"""
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
from _abi import ROOT, Result  # noqa: E402


def read(*parts):
    with open(os.path.join(ROOT, *parts), encoding="utf-8") as f:
        return f.read()


def run():
    r = Result("sys-crate-version")
    versions = {
        "manifest.json": json.loads(read("manifest.json"))["version"],
    }
    for name, parts in (("lip.toml", ("lip.toml",)),
                        ("pier-sys-rs", ("bindings", "rust", "pier-sys-rs", "Cargo.toml"))):
        m = re.search(r'^version = "([^"]+)"', read(*parts), re.M)
        versions[name] = m.group(1) if m else "no version"
    if len(set(versions.values())) != 1:
        r.fail("the versions differ: %s. The sys crate carries Pier's"
               % ", ".join("%s %s" % pair for pair in sorted(versions.items())))
    asked = re.search(r'^pier-sys-rs = \{ version = "([^"]+)"',
                      read("bindings", "rust", "pier-rs", "Cargo.toml"), re.M)
    want = "=" + versions["pier-sys-rs"]
    if not asked or asked.group(1) != want:
        r.fail("pier-rs asks for pier-sys-rs %s and has to ask for %s"
               % (asked.group(1) if asked else "nothing", want))
    r.note("Pier and its sys crate are %s; what crates.io holds is not looked at"
           % versions["pier-sys-rs"])
    return r


if __name__ == "__main__":
    sys.exit(run().report())
