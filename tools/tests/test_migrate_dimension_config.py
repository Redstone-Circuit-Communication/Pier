"""The dimension config migration: a run that fails leaves the original as it was, and runs
one after the other each keep their own backup.

    python3 -m unittest discover -s tools/tests
"""
import json
import os
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
import migrate_dimension_config as mig  # noqa: E402

LEGACY = {"dimensionList": {"a": {"sNbt": '{seed:5,generatorType:"Void"}'}}}


class MigrationWrites(unittest.TestCase):
    def setUp(self):
        self.dir = tempfile.TemporaryDirectory()
        self.path = os.path.join(self.dir.name, "dimension_config.json")
        with open(self.path, "w", encoding="utf-8") as f:
            json.dump(LEGACY, f)

    def tearDown(self):
        self.dir.cleanup()

    def backups(self):
        return [n for n in os.listdir(self.dir.name) if n.endswith(".bak")]

    def test_a_write_that_fails_leaves_the_original_and_no_temporary_file(self):
        with mock.patch.object(mig.json, "dump", side_effect=OSError("disk full")):
            with self.assertRaises(OSError):
                mig.main(self.path)
        with open(self.path, encoding="utf-8") as f:
            self.assertEqual(json.load(f), LEGACY)
        self.assertFalse([n for n in os.listdir(self.dir.name) if n.endswith(".tmp")])

    def test_two_runs_keep_two_backups(self):
        mig.main(self.path)
        with open(self.path, "w", encoding="utf-8") as f:
            json.dump(LEGACY, f)
        mig.main(self.path)
        self.assertEqual(len(self.backups()), 2)


if __name__ == "__main__":
    unittest.main()
