#!/usr/bin/env python3
"""Verify a locally supplied Windows image using its published SHA-256 digest.

This tool does not download, mount, modify, partition, or install an image.
It verifies byte integrity only; it does not prove that an image is ARM64
or compatible with the Xiaomi Pad 8.
"""
from __future__ import annotations

import argparse
import hashlib
import re
import sys
from pathlib import Path

CHUNK_SIZE = 1024 * 1024
SHA256_RE = re.compile(r"^[0-9a-fA-F]{64}$")


def sha256_file(path: Path) -> str:
    if not path.is_file():
        raise ValueError(f"not a regular file: {path}")
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        while chunk := stream.read(CHUNK_SIZE):
            digest.update(chunk)
    return digest.hexdigest()


def verify(path: Path, expected: str) -> tuple[bool, str]:
    if not SHA256_RE.fullmatch(expected):
        raise ValueError("expected SHA-256 must contain exactly 64 hexadecimal characters")
    actual = sha256_file(path)
    return actual.lower() == expected.lower(), actual


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=Path, help="path to a locally stored image file")
    parser.add_argument("--sha256", required=True, help="trusted expected SHA-256 digest")
    args = parser.parse_args()
    try:
        matched, actual = verify(args.image, args.sha256)
    except (OSError, ValueError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 2
    print(f"File:   {args.image}")
    print(f"SHA256: {actual}")
    if not matched:
        print("RESULT: MISMATCH — do not use this file.")
        return 1
    print("RESULT: MATCH — file bytes match the supplied digest.")
    print("NOTE: this does not verify CPU architecture, signatures, or device compatibility.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
