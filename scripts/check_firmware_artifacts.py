#!/usr/bin/env python3
"""Read-only sanity checks for generated ARM64 Linux Image-style firmware files.

This validates the small Image header used by this project. It does not prove
that the image is a valid UEFI firmware for, or can boot on, a Xiaomi Pad 8.
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

HEADER_MIN_SIZE = 0x3C
ARM64_MAGIC = b"ARM\x64"
EXPECTED_BRANCH = 0x14001FFF  # b 0x8000, used by this project's FDF


def inspect_image(path: Path) -> dict[str, int]:
    if not path.is_file():
        raise ValueError(f"firmware file does not exist: {path}")
    size = path.stat().st_size
    if size < HEADER_MIN_SIZE:
        raise ValueError(f"firmware file is too small for an ARM64 Image header: {size} bytes")

    with path.open("rb") as stream:
        header = stream.read(HEADER_MIN_SIZE)
    if len(header) != HEADER_MIN_SIZE:
        raise ValueError("could not read complete ARM64 Image header")

    code0, code1 = struct.unpack_from("<II", header, 0)
    text_offset, image_size = struct.unpack_from("<QQ", header, 8)
    magic = header[0x38:0x3C]

    if code1 != EXPECTED_BRANCH:
        raise ValueError(f"unexpected entry branch: 0x{code1:08x}")
    if magic != ARM64_MAGIC:
        raise ValueError(f"invalid ARM64 Image magic: {magic!r}")
    if image_size == 0:
        raise ValueError("ARM64 Image header declares a zero image_size")
    if image_size > size:
        raise ValueError(
            f"header image_size ({image_size}) exceeds firmware file size ({size})"
        )

    return {
        "file_size": size,
        "code0": code0,
        "text_offset": text_offset,
        "image_size": image_size,
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("firmware", type=Path, nargs="+", help="firmware files to inspect")
    args = parser.parse_args()
    failed = False
    for path in args.firmware:
        try:
            info = inspect_image(path)
        except (OSError, ValueError) as exc:
            print(f"FAIL: {path}: {exc}", file=sys.stderr)
            failed = True
            continue
        print(
            f"PASS: {path}: file={info['file_size']} bytes, "
            f"header image_size={info['image_size']} bytes, "
            f"text_offset={info['text_offset']}"
        )
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
