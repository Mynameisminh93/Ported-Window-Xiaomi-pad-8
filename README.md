# Xiaomi Pad 8 – Experimental Windows-on-ARM UEFI

Experimental ARM64 UEFI project for the Xiaomi Pad 8 (Snapdragon 8s Gen 4 / SM8735).

> [!WARNING]
> **NOT TESTED ON PHYSICAL HARDWARE.** The firmware has compiled successfully and passed the configured QEMU smoke test, but it has **not** been booted on a real Xiaomi Pad 8. Device-specific boot compatibility, partition layout, display, storage, USB, and recovery have not been verified. **Do not flash this image to your tablet.** It may fail to boot or leave the device needing recovery.

## Current status

- EDK2 RELEASE and DEBUG firmware builds: passed in GitHub Actions.
- ARM64 Image header check: passed.
- QEMU smoke test: passed for the configured virtual ARM platform.
- Physical Xiaomi Pad 8 boot/install: **not tested**.
- This is not a Windows installer or a complete Windows device-support package.

See the [latest GitHub Actions run](https://github.com/Mynameisminh93/Ported-Window-Xiaomi-pad-8/actions) for the build and QEMU test logs.

## Installation / test preparation

The steps below build the firmware and prepare an Android boot image. They do **not** install or flash it to the tablet.

### 1. Download the CI build

1. Open [GitHub Actions](https://github.com/Mynameisminh93/Ported-Window-Xiaomi-pad-8/actions).
2. Open the successful **Xiaomi Pad 8 UEFI CI** run.
3. Download the `pad8-uefi-test-output` artifact.
4. Extract it. It contains the RELEASE and DEBUG `XIAOMI_PAD8.fd` firmware images and the QEMU log.

### 2. Prepare a boot image on a computer

Requirements: Linux or WSL, Python 3, a copy of the exact stock boot image from your own device, and this repository.

The repository's packer uses the stock image's Android boot-header settings:

```bash
./scripts/make_boot_img.sh stock_boot.img XIAOMI_PAD8.fd boot_pad8.img
```

Replace `stock_boot.img` with your own backed-up stock boot image, and `XIAOMI_PAD8.fd` with the extracted RELEASE firmware file. Keep the original stock image unchanged and store another backup somewhere safe.

**Important:** Creating `boot_pad8.img` only packages the image. It does not prove that the image is compatible with the tablet. The current packer notes that Android boot image v3/v4 signature handling is unresolved; do not bypass verification or flash the result.

### 3. Before any physical-device installation

Physical installation instructions are intentionally **withheld until hardware validation is complete**. Before that can be considered, the project needs verified Xiaomi Pad 8 boot-chain details, exact partition/slot mapping, a tested recovery route, and successful testing on the actual device. Do not guess partition names or use generic `fastboot flash` commands.

## Design

The firmware is packaged as an ARM64 Linux `Image` (the header is placed in the firmware volume) and is intended to be loaded through the Android boot chain. The ARM64 boot protocol passes the device tree in x0; PrePi derives memory, PSCI method, GIC, and timer information from it rather than relying on guessed DRAM values. The project is based on upstream edk2 `ArmVirtPkg/ArmVirtQemuKernel`.

## Build from source

Requirements: an edk2 checkout with submodules initialized, EDK2 BaseTools built, an AArch64 GCC cross-compiler, ACPICA `iasl`, and Python 3.

```bash
git clone https://github.com/tianocore/edk2.git
cd edk2
git submodule update --init
make -C BaseTools
```

Then, from the root of this repository:

```bash
EDK2=/path/to/edk2 ./scripts/build.sh RELEASE
```

For the DEBUG image used by the QEMU smoke test:

```bash
EDK2=/path/to/edk2 QEMU_TEST=1 ./scripts/build.sh DEBUG
EDK2=/path/to/edk2 ./scripts/test_qemu.sh
```

Output:
`$EDK2/Build/XiaomiPad8Pkg/RELEASE_GCC/FV/XIAOMI_PAD8.fd`

## Repository layout

- `Platforms/XiaomiPad8Pkg/` – EDK2 DEC/DSC/FDF, platform libraries/drivers, and ACPI sources.
- `scripts/` – build, Android boot-image packaging, QEMU smoke test, and device-info utilities.
- `devices/xiaomi-pad8/config.yaml` – known device facts and hardware TODOs.
- `.github/workflows/install-and-test.yml` – GitHub Actions build and QEMU validation workflow.

## Known limitations and TODOs

1. Hardware-specific MMIO windows, framebuffer, UART, GIC, and ACPI addresses remain TODOs and must be confirmed from reliable device data; no values should be guessed.
2. UFS and USB drivers are stubs. GOP needs a verified framebuffer address.
3. Serial support currently uses the ArmVirt PL011 library; Qualcomm GENI UART support is not implemented.
4. IORT is disabled pending real SMMU/ITS information.
5. Windows hardware drivers are not included. GPU acceleration and other device functions are not established.
6. Android boot image v3/v4 signature handling is unresolved.
7. Bootloader behavior, partition mapping, physical boot, and recovery are unverified.

## QEMU DXE fixes covered by the smoke test

- The QEMU test configuration maps only the PL011 UART page discovered from the device tree; the GIC driver maps its own GICD/GICR ranges.
- The platform selects the ArmVirt volatile-only variable path. UEFI variables are RAM-only and do not persist across resets.
- The smoke test checks GICv3 discovery, Variable Arch Protocol availability, and device-tree memory discovery.

These results apply to the configured QEMU environment only; they do not establish compatibility with the physical Xiaomi Pad 8.
