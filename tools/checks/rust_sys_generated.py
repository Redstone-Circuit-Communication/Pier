# -*- coding: utf-8 -*-
"""rust-sys-generated: `pier-sys-rs/src/api.rs` and its layout test are what gen-rust-sys.py makes
of abi.h now.

What it watches: the Rust mirror of PierApi is generated, so a hand edit, or an abi.h change
without a run of the generator, leaves a table that may still compile with every slot after the
change one cell off. The layout test is regenerated only where a C compiler is on the path.
What it cannot see: whether the committed layout test passes; `cargo test -p pier-sys-rs` runs it.
"""
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(__file__))
from _abi import ROOT, Result  # noqa: E402


def run():
    r = Result("rust-sys-generated")
    gen = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "gen-rust-sys.py"), "--check"],
                         capture_output=True, text=True)
    if gen.returncode != 0:
        r.fail(gen.stdout.strip() or gen.stderr.strip())
    r.note("compares the generated table with the committed one; cargo runs the layout test")
    return r


if __name__ == "__main__":
    sys.exit(run().report())
