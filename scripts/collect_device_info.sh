#!/usr/bin/env bash
# Read-only hardware info collector for the Xiaomi Pad 8 (needs adb + USB debugging).
set -u
OUT="$(dirname "$0")/../dumps"
mkdir -p "$OUT"
command -v adb >/dev/null || { echo "adb not found"; exit 1; }
adb get-state >/dev/null 2>&1 || { echo "No device authorized over adb"; exit 1; }

echo "[*] Collecting properties..."
adb shell getprop > "$OUT/getprop.txt"
for p in ro.product.device ro.product.model ro.board.platform ro.boot.hardware \
         ro.boot.slot_suffix ro.build.fingerprint ro.boot.verifiedbootstate; do
  printf '%s=%s\n' "$p" "$(adb shell getprop $p | tr -d '\r')"
done | tee "$OUT/summary.txt"

echo "[*] Non-root info..."
adb shell cat /proc/cpuinfo > "$OUT/cpuinfo.txt"
adb shell cat /proc/meminfo > "$OUT/meminfo.txt"
adb shell cat /proc/cmdline > "$OUT/cmdline.txt" 2>/dev/null || true
adb shell ls -l /dev/block/by-name/ > "$OUT/partitions.txt" 2>/dev/null || true

echo "[*] Root-only info (skipped if su is unavailable)..."
if adb shell 'su -c id' 2>/dev/null | grep -q uid=0; then
  adb shell su -c "cat /proc/iomem" > "$OUT/iomem.txt"
  adb shell su -c "dmesg"          > "$OUT/dmesg.txt"
  adb shell su -c "cat /sys/firmware/fdt" > "$OUT/fdt.dtb" 2>/dev/null || true
else
  echo "    no root; collect iomem/dmesg/fdt another way (see docs/EXTRACTION.md)"
fi
echo "[+] Done. Review $OUT before sharing; remove serials/IMEI."
