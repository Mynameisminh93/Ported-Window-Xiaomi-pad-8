#!/usr/bin/env bash
# Build the Xiaomi Pad 8 UEFI image against an upstream edk2 checkout.
#
#   EDK2=/path/to/edk2 ./scripts/build.sh [RELEASE|DEBUG]
#
# Requirements: git-cloned edk2 with submodules (git submodule update --init),
# BaseTools built (make -C BaseTools), aarch64-linux-gnu-gcc, iasl, python3.
# Output: $EDK2/Build/XiaomiPad8Pkg/<TARGET>_GCC/FV/XIAOMI_PAD8.fd
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
root="$(cd "$here/.." && pwd)"
: "${EDK2:?set EDK2 to your edk2 checkout}"
TARGET="${1:-RELEASE}"

"$here/gen_dsdt_header.sh"

export WORKSPACE="$EDK2"
export EDK_TOOLS_PATH="$EDK2/BaseTools"
export PACKAGES_PATH="$EDK2:$root/Platforms"
export GCC_AARCH64_PREFIX="${GCC_AARCH64_PREFIX:-aarch64-linux-gnu-}"
export PATH="$EDK2/BaseTools/BinWrappers/PosixLike:$PATH"
export PYTHONPATH="$EDK2/BaseTools/Source/Python"
cd "$EDK2"
mkdir -p Conf
for t in build_rule target tools_def; do
  [ -f "Conf/$t.txt" ] || cp "BaseTools/Conf/$t.template" "Conf/$t.txt"
done

EXTRA=()
# QEMU smoke test: map only the PL011 UART page discovered from the DT.
# The GIC driver maps its own GICD/GICR ranges through MapMmioMemory().
if [ "${QEMU_TEST:-0}" = 1 ]; then
  EXTRA+=(--pcd gXiaomiPad8TokenSpaceGuid.PcdSm8735QemuTest=TRUE)
fi

python3 BaseTools/Source/Python/build/build.py -a AARCH64 -t GCC -b "$TARGET" \
  -p XiaomiPad8Pkg/XiaomiPad8Pkg.dsc \
  -D NETWORK_DRIVER_ENABLE=FALSE -D SECURE_BOOT_ENABLE=FALSE -D TPM2_ENABLE=FALSE \
  -D NETWORK_HTTP_BOOT_ENABLE=FALSE -D NETWORK_TLS_ENABLE=FALSE \
  "${EXTRA[@]}" -n "$(nproc)"

echo "Image: $EDK2/Build/XiaomiPad8Pkg/${TARGET}_GCC/FV/XIAOMI_PAD8.fd"
