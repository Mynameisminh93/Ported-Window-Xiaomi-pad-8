import hashlib
import tempfile
import unittest
from pathlib import Path

from verify_image import sha256_file, verify


class VerifyImageTests(unittest.TestCase):
    def test_hash_matches_known_bytes(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "sample.img"
            path.write_bytes(b"Pad 8 test image")
            expected = hashlib.sha256(b"Pad 8 test image").hexdigest()
            self.assertEqual(sha256_file(path), expected)
            self.assertEqual(verify(path, expected), (True, expected))

    def test_mismatch_is_reported(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "sample.img"
            path.write_bytes(b"not the expected content")
            matched, actual = verify(path, "0" * 64)
            self.assertFalse(matched)
            self.assertEqual(len(actual), 64)

    def test_invalid_digest_is_rejected(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "sample.img"
            path.write_bytes(b"x")
            with self.assertRaises(ValueError):
                verify(path, "not-a-digest")

    def test_missing_file_is_rejected(self):
        with tempfile.TemporaryDirectory() as directory:
            with self.assertRaises(ValueError):
                sha256_file(Path(directory) / "missing.img")


if __name__ == "__main__":
    unittest.main()
