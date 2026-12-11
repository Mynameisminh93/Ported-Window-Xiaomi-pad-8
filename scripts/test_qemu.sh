#!/usr/bin/env bash
# Boot the DEBUG image in QEMU as a smoke test (needs QEMU_TEST=1 build).
#   EDK2=/path/to/edk2 QEMU_TEST=1 ./scripts/build.sh DEBUG && EDK2=... ./scripts/test_qemu.sh
set -euo pipefail
: "${EDK2:?set EDK2}"
exec qemu-system-aarch64 -M virt,gic-version=3 -cpu cortex-a72 -m 1G \
  -nographic -serial mon:stdio -monitor none -net none \
  -kernel "$EDK2/Build/XiaomiPad8Pkg/DEBUG_GCC/FV/XIAOMI_PAD8.fd"
