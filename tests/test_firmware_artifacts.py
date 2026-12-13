import struct
import tempfile
import unittest
from pathlib import Path

from check_firmware_artifacts import ARM64_MAGIC, EXPECTED_BRANCH, HEADER_MIN_SIZE, inspect_image


def make_image(path: Path, *, branch: int = EXPECTED_BRANCH, magic: bytes = ARM64_MAGIC,
               image_size: int = 0x300000, file_size: int = 0x300000) -> None:
    data = bytearray(file_size)
    struct.pack_into("<IIQQ", data, 0, 0x10000001, branch, 0x80000, image_size)
    data[0x38:0x3C] = magic
    path.write_bytes(data)


class FirmwareArtifactTests(unittest.TestCase):
    def test_accepts_valid_image_header(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "firmware.fd"
            make_image(path)
            result = inspect_image(path)
            self.assertEqual(result["file_size"], 0x300000)
            self.assertEqual(result["image_size"], 0x300000)

    def test_rejects_missing_file(self):
        with tempfile.TemporaryDirectory() as directory:
            with self.assertRaisesRegex(ValueError, "does not exist"):
                inspect_image(Path(directory) / "missing.fd")

    def test_rejects_short_file(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "short.fd"
            path.write_bytes(b"short")
            with self.assertRaisesRegex(ValueError, "too small"):
                inspect_image(path)

    def test_rejects_wrong_branch(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "wrong-branch.fd"
            make_image(path, branch=0)
            with self.assertRaisesRegex(ValueError, "entry branch"):
                inspect_image(path)

    def test_rejects_wrong_magic(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "wrong-magic.fd"
            make_image(path, magic=b"NOPE")
            with self.assertRaisesRegex(ValueError, "magic"):
                inspect_image(path)

    def test_rejects_zero_image_size(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "zero-size.fd"
            make_image(path, image_size=0)
            with self.assertRaisesRegex(ValueError, "zero image_size"):
                inspect_image(path)

    def test_rejects_image_size_larger_than_file(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "oversized.fd"
            make_image(path, image_size=0x400000, file_size=0x300000)
            with self.assertRaisesRegex(ValueError, "exceeds firmware file size"):
                inspect_image(path)


if __name__ == "__main__":
    unittest.main()
