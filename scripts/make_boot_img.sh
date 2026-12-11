#!/usr/bin/env bash
# Wrap XIAOMI_PAD8.fd (already an arm64 Image) into an Android boot.img
# using the stock image's header settings.
#   ./scripts/make_boot_img.sh stock_boot.img XIAOMI_PAD8.fd out_boot.img
# NOTE: v3/v4 images lose the stock boot_signature (invalid for a new kernel);
# flash with verification disabled (e.g. a vbmeta with --disable-verity
# --disable-verification) and keep a backup of the stock boot partition.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
[ $# -eq 3 ] || { echo "usage: $0 stock_boot.img XIAOMI_PAD8.fd out_boot.img"; exit 1; }
python3 "$here/mkbootimg_arm64.py" --from-stock "$1" --kernel "$2" --ramdisk /dev/null -o "$3"
