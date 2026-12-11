# Xiaomi Pad 8 – Windows on ARM UEFI (Renegade-style)

Experimental UEFI for the Xiaomi Pad 8 (Snapdragon 8s Gen 4 / SM8735) intended
to boot ARM64 Windows. **Nothing here has run on the tablet.** It builds, and
it boots far enough under QEMU to run the Pad 8 drivers (see Status).

## Design
UEFI is packaged as an arm64 Linux `Image` (header in the FDF) loaded by the
Android bootloader like a kernel. Per the arm64 boot protocol the bootloader
passes the device tree in x0; PrePi derives DRAM, PSCI method, GIC and timers
from it, so nothing about DDR is hardcoded. Based on
`ArmVirtPkg/ArmVirtQemuKernel` from upstream edk2.

## Build
    EDK2=~/edk2 ./scripts/build.sh RELEASE        # needs edk2 + submodules, BaseTools, aarch64 gcc, iasl
    ./scripts/make_boot_img.sh stock_boot.img $EDK2/Build/XiaomiPad8Pkg/RELEASE_GCC/FV/XIAOMI_PAD8.fd boot_pad8.img

## Layout
- `Platforms/XiaomiPad8Pkg/` – DEC/DSC/FDF, MemInfoLib, drivers (platform, GOP, UFS/USB stubs), ACPI tables (FACS/FADT/MADT/GTDT/SPCR/DBG2/PPTT, IORT disabled, DSDT in ASL)
- `scripts/` – build, boot.img packer (fixed), QEMU smoke test, device info collector
- `devices/xiaomi-pad8/config.yaml` – facts + TODOs

## Status (verified by actually building and running)
- DEBUG/RELEASE build succeeds (edk2 master, GCC aarch64).
- Image header correct (`ARMd` magic, `b 0x8000`).
- QEMU smoke test checks GICv3 discovery/mapping, the Variable Arch Protocol,
  and DRAM discovery from the DT. The CI log is retained as an artifact.
- All ACPI tables compile against real EDK2 headers; sizes match the spec.

## Known problems / TODO
1. QEMU DXE initialization had two independent configuration faults:
   - The QEMU smoke build mapped the entire 0..1 GiB peripheral aperture as
     device memory. `ArmVirtGicPlatformDxe` separately discovers GICD/GICR
     from the FDT and maps those ranges with `MapMmioMemory()`. The broad
     aperture overlaps those ranges and can make the GIC MMIO mapping fail.
     The QEMU test map now includes only the PL011 UART page discovered from
     the FDT; the GIC driver owns its own mappings. On success,
     `ArmVirtGicPlatformDxe` deliberately returns `EFI_REQUEST_UNLOAD_IMAGE`
     after publishing the GIC-version marker. That is its normal self-unload
     behavior, not a driver failure.
   - `XiaomiPad8Pkg.dsc` attempted to set
     `FLASH_BACKED_RUNTIME_VARIABLE=FALSE`, but `ArmVirt.dsc.inc` overwrites
     that define for ordinary virt platforms. The build therefore selected
     the flash-backed variable path even though this project has no NOR/FVB
     store in its firmware volume. `VariableRuntimeDxe` could not dispatch,
     so DXE reported the Variable Arch Protocol missing. The platform now
     selects ArmVirt's volatile-only variable path; variables are RAM-only
     and do not persist across resets.
2. Every hardware address is TODO: MMIO window, framebuffer (PCDs in the DEC),
   UART (`Include/XiaomiPad8.h`), GIC/ACPI bases. Fill from device-tree dumps.
3. UFS and USB drivers are stubs. GOP needs a real framebuffer address.
4. Serial still uses the ArmVirt PL011 lib; Qualcomm GENI UART needs its own.
5. IORT is disabled (needs real SMMU/ITS data). No Windows drivers exist for
   the Adreno 825 – expect software rendering at best.
6. Android boot.img v3/v4: stock signature dropped; needs verification disabled.
7. Unlocking the bootloader and recovery path are unverified. Brick risk.

## GitHub / CI
Pushing triggers `.github/workflows/ci.yml`: it fetches a pinned edk2, builds
RELEASE and DEBUG, checks the arm64 header and boots the DEBUG image in QEMU.
The test passes when the log shows the Pad 8 platform driver reading system
memory from the device tree. The built `XIAOMI_PAD8.fd` files are uploaded as
workflow artifacts.
