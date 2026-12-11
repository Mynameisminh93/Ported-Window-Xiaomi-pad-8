# Running Windows on the Xiaomi Pad 8

Experimental ARM64 UEFI development for the Xiaomi Pad 8 (Snapdragon 8s Gen 4 / SM8735).

## ⚠️ Warning

> [!WARNING]
> **NOT TESTED ON PHYSICAL HARDWARE.**
>
> The firmware builds successfully and passes the configured QEMU smoke test, but it has not been booted on a real Xiaomi Pad 8. Physical boot compatibility, partition layout, display, storage, USB, and recovery are unverified. **Do not flash this project to your tablet.**

> [!IMPORTANT]
> This repository is for Xiaomi Pad 8 only. Do not copy Xiaomi Pad 5 firmware, partition names, or flashing commands from other projects. Device instructions are not interchangeable.

## Get Started

- [**📖 IMPORTANT: READ FIRST!**](guide/English/important.md)
- [**📊 Project status**](guide/English/status.md)
- [**📥 Installation and testing**](guide/English/installation.md)

## Development and testing

- [**GitHub Actions – build and QEMU test results**](https://github.com/Mynameisminh93/Ported-Window-Xiaomi-pad-8/actions)
- [**Build from source**](#build-from-source)
- [**QEMU test**](#qemu-test)

## Build from source

Requirements: Linux or WSL, an edk2 checkout with submodules initialized, EDK2 BaseTools, an AArch64 GCC cross-compiler, ACPICA `iasl`, and Python 3.

```bash
git clone https://github.com/tianocore/edk2.git
cd edk2
git submodule update --init
make -C BaseTools
```

From the root of this repository, build RELEASE:

```bash
EDK2=/path/to/edk2 ./scripts/build.sh RELEASE
```

Build DEBUG and run the configured QEMU smoke test:

```bash
EDK2=/path/to/edk2 QEMU_TEST=1 ./scripts/build.sh DEBUG
EDK2=/path/to/edk2 ./scripts/test_qemu.sh
```

Output:
`$EDK2/Build/XiaomiPad8Pkg/RELEASE_GCC/FV/XIAOMI_PAD8.fd`

## Project design

The firmware is based on upstream edk2 `ArmVirtPkg/ArmVirtQemuKernel`. The ARM64 boot protocol passes the device tree in x0; PrePi derives memory, PSCI, GIC, and timer information from that device tree instead of relying on guessed DRAM values.

## Repository layout

- `Platforms/XiaomiPad8Pkg/` – EDK2 platform configuration, drivers, libraries, and ACPI sources.
- `scripts/` – build, boot-image packaging, QEMU testing, and device-info utilities.
- `devices/xiaomi-pad8/` – device configuration and hardware TODOs.
- `guide/English/` – project status, safety notes, and testing/installation documentation.
- `.github/workflows/` – automated build and QEMU validation.

## Current limitations

- No physical Xiaomi Pad 8 boot test has been completed.
- Hardware-specific MMIO, framebuffer, UART, GIC, and ACPI details still need device confirmation.
- UFS and USB support are incomplete; GOP needs a verified framebuffer.
- Qualcomm GENI UART support is not implemented.
- Windows drivers and GPU acceleration are not included or established.
- Android boot image v3/v4 signature handling remains unresolved.
- Bootloader behavior, partition mapping, and recovery are unverified.

**Physical installation instructions will be published only after those device-specific details and a recovery procedure have been validated.**
