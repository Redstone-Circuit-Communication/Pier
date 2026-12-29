"""The fingerprints of abi.h, and the rule that a table only grows (contract section 2.2).

    python3 -m unittest discover -s tools/tests
"""
import importlib.util
import os
import sys
import tempfile
import unittest

TOOLS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
sys.path.insert(0, os.path.join(TOOLS, "checks"))
import abi_additive  # noqa: E402
from _abi import Result, cells, layout_hash, read_abi, read_snapshot, snapshot  # noqa: E402

LAST = "} PierApi;\n"
ADDED = "    bool (*added_by_a_test)(int32_t dim);\n"


def generator():
    spec = importlib.util.spec_from_file_location("gen_abi_stubs", os.path.join(TOOLS, "gen-abi-stubs.py"))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def released(src):
    kept = snapshot(src)
    return layout_hash(src, kept.api_cells, kept.mod_cells)


class Fingerprint(unittest.TestCase):
    def test_a_signature_a_place_or_a_name_changes_it(self):
        src = read_abi()
        base = layout_hash(src)
        renamed = src.replace("(*md_dimension_suspended)", "(*md_dimension_paused)", 1)
        retyped = src.replace("int32_t (*md_dimension_suspended)(int32_t dim)",
                              "int32_t (*md_dimension_suspended)(int64_t dim)", 1)
        self.assertNotEqual(layout_hash(renamed), base)
        self.assertNotEqual(layout_hash(retyped), base)

    def test_a_comment_does_not_change_it(self):
        src = read_abi()
        commented = src.replace("    uint32_t layout;", "    /* note */ uint32_t layout;", 1)
        self.assertEqual(layout_hash(commented), layout_hash(src))

    def test_a_slot_at_the_end_changes_that_of_the_table_and_not_the_released_one(self):
        src = read_abi()
        grown = src.replace(LAST, ADDED + LAST, 1)
        self.assertNotEqual(layout_hash(grown), layout_hash(src))
        # The value every mod of ABI v3 was built with and compares the host's with.
        self.assertEqual(released(grown), released(src))
        self.assertEqual(released(src), 0x6EDEE61B)


class Growth(unittest.TestCase):
    def setUp(self):
        self.src = read_abi()
        self.kept = snapshot(self.src)

    def after(self, old, new):
        self.assertEqual(self.src.count(old), 1, old)
        return abi_additive.difference(self.kept, cells(self.src.replace(old, new), "PierApi"))

    def test_only_a_slot_after_the_last_is_an_addition(self):
        self.assertIsNone(self.after(LAST, ADDED + LAST))
        first = "    int32_t (*gaming_status)(void);\n"
        self.assertIn("gaming_status", self.after(first, ADDED + first))
        self.assertIn("gaming_status", self.after(first, ""))
        self.assertIn("gaming_status", self.after(first, "    int64_t (*gaming_status)(void);\n"))

    def test_a_slot_gone_from_the_end_is_not_one(self):
        shorter = cells(self.src, "PierApi")[:-1]
        self.assertIn("gone", abi_additive.difference(self.kept, shorter))

    def test_blessing_records_an_addition_and_refuses_any_other_change(self):
        with tempfile.TemporaryDirectory() as tmp:
            header, mirror = os.path.join(tmp, "abi.h"), os.path.join(tmp, "lib.rs")
            path = os.path.join(tmp, "abi-v3.slots")
            keep = abi_additive.ABI_H, abi_additive.LAYOUT_RS
            with open(abi_additive.LAYOUT_RS, encoding="utf-8") as f:
                rust = f.read()
            with open(os.path.join(TOOLS, "abi-v3.slots"), encoding="utf-8") as f:
                before = f.read()
            abi_additive.ABI_H, abi_additive.LAYOUT_RS = header, mirror
            try:
                for text, blessed in ((self.src.replace(LAST, ADDED + LAST, 1), True),
                                      (self.src.replace("(*gaming_status)", "(*status)", 1), False)):
                    for name, body in ((header, text), (mirror, rust), (path, before)):
                        with open(name, "w", encoding="utf-8") as f:
                            f.write(body)
                    r = Result("test")
                    abi_additive._bless(text, "3", path, r)
                    self.assertEqual(not r.failures, blessed, r.failures)
                    with open(path, encoding="utf-8") as f:
                        self.assertEqual(f.read() != before, blessed)
                    if blessed:
                        now = read_snapshot(path)
                        self.assertEqual((now.api_cells, now.mod_cells), (self.kept.api_cells, self.kept.mod_cells))
                        self.assertEqual(now.table[-1], "added_by_a_test: bool (*added_by_a_test)(int32_t dim)")
                        with open(header, encoding="utf-8") as f:
                            self.assertIn("#define PIER_ABI_LAYOUT 0x6EDEE61Bu", f.read())
            finally:
                abi_additive.ABI_H, abi_additive.LAYOUT_RS = keep


class Cuts(unittest.TestCase):
    def test_there_is_one_for_the_released_table_and_one_for_every_slot_since(self):
        src = read_abi()
        kept, made = snapshot(src), generator().cuts(src)
        self.assertEqual(len(made), len(kept.table) - kept.api_cells + 1)
        self.assertEqual(made[0][1], released(src))
        self.assertEqual(made[-1][1], layout_hash(src, None, kept.mod_cells))
        self.assertEqual(len({value for _, value in made}), len(made))
        # A later table keeps the cuts of the ones before it: that is what lets an old mod load.
        grown = generator().cuts(src.replace(LAST, ADDED + LAST, 1))
        self.assertEqual(grown[:-1], made)


if __name__ == "__main__":
    unittest.main()
