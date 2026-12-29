# -*- coding: utf-8 -*-
"""abi-stubs-generated: `Unsupported.gen.cpp` and `TableCuts.gen.h` in pier-host/src are what
gen-abi-stubs.py makes of abi.h now.

What it watches: the host fills every slot no capability package filled with a stub of the same
signature (contract §2.1). A slot added to abi.h without a stub would stay NULL on a host built
without its package, and a binding calls every slot without testing it. Without its cut, the host
would refuse every mod built against the table that ends with it (contract §2.2).
What it cannot see: whether the stubs compile; the C++ build does, and the CI job compiles the
file on its own as well.
"""
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(__file__))
from _abi import ROOT, Result  # noqa: E402


def run():
    r = Result("abi-stubs-generated")
    gen = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "gen-abi-stubs.py"), "--check"],
                         capture_output=True, text=True)
    if gen.returncode != 0:
        r.fail(gen.stdout.strip() or gen.stderr.strip())
    r.note("compares both generated files with the committed ones; the C++ build compiles them")
    return r


if __name__ == "__main__":
    sys.exit(run().report())
