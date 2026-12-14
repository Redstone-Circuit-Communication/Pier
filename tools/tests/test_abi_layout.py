"""PIER_ABI_LAYOUT: a change to one slot of the tables changes the fingerprint.

    python3 -m unittest discover -s tools/tests
"""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "checks"))
from _abi import layout_hash, read_abi  # noqa: E402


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


if __name__ == "__main__":
    unittest.main()
