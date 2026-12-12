# Running Windows on the Xiaomi Pad 8

Experimental ARM64 UEFI development for the **Xiaomi Pad 8** (Qualcomm Snapdragon 8s Gen 4 / SM8735).

## Language

**English**

## ⚠️ Warning

> [!WARNING]
> **THIS PROJECT HAS NOT BEEN TESTED ON A PHYSICAL XIAOMI PAD 8.**
>
> The firmware has been built and the configured QEMU smoke test has been run. QEMU uses a virtual ARM platform; it does not prove that this firmware can boot on the tablet. Physical boot, display, storage, USB, partition layout, bootloader behavior, and recovery are still unverified.
>
> **Do not flash this firmware to a physical tablet.**

> [!IMPORTANT]
> This repository targets the Xiaomi Pad 8 only. Do not reuse Xiaomi Pad 5 firmware, partition layouts, or device-specific installation commands. The devices are different, and their instructions are not interchangeable.

> [!CAUTION]
> Do not attempt physical installation until the device-specific hardware information, boot process, and a tested recovery procedure are available.

## Get Started

- [**📖 IMPORTANT: READ FIRST!**](guide/English/important.md)
- [**📊 Project status**](guide/English/status.md)
- [**📥 Installation and testing guide**](guide/English/installation.md)

## Development and Testing

- [**Build and QEMU test results – GitHub Actions**](https://github.com/Mynameisminh93/Ported-Window-Xiaomi-pad-8/actions)
- [**Build from source**](#build-from-source)
- [**Run the QEMU smoke test**](#qemu-smoke-test)

## Build from Source

### Requirements

- Linux environment
- EDK2 source with submodules initialized
- EDK2 BaseTools
- AArch64 GCC cross-compiler
- ACPICA `iasl`
- Python 3

### Prepare EDK2

```bash
git clone https://github.com/tianocore/edk2.git
cd edk2
git submodule update --init
make -C BaseTools
```

### Build RELEASE

Run from the root of this repository:

```bash
EDK2=/path/to/edk2 ./scripts/build.sh RELEASE
```

### Build DEBUG

```bash
EDK2=/path/to/edk2 QEMU_TEST=1 ./scripts/build.sh DEBUG
```

## QEMU Smoke Test

Run the configured virtual-platform test:

```bash
EDK2=/path/to/edk2 ./scripts/test_qemu.sh
```

The QEMU test is for development and basic firmware-flow checks only. It is **not** a Xiaomi Pad 8 hardware compatibility test.

Expected firmware output:

```text
$EDK2/Build/XiaomiPad8Pkg/RELEASE_GCC/FV/XIAOMI_PAD8.fd
```

## Project Design

The firmware is based on EDK2 and the `ArmVirtPkg/ArmVirtQemuKernel` reference platform. The ARM64 boot protocol passes the device tree in `x0`; PrePi obtains memory, PSCI, GIC, and timer information from that device tree rather than relying on unverified fixed DRAM values.

This is an experimental platform bring-up project. Hardware-specific implementation must be confirmed against reliable Xiaomi Pad 8 device information before it is treated as ready for physical use.

## Project Status

The repository currently supports source builds and a configured QEMU smoke test. The following device-specific areas remain incomplete or unverified:

- Physical Xiaomi Pad 8 boot has not been tested.
- Hardware MMIO, framebuffer, UART, GIC, and ACPI values need device confirmation.
- UFS and USB support are incomplete.
- GOP requires a verified physical framebuffer configuration.
- Qualcomm GENI UART support is not implemented.
- Windows device drivers and GPU acceleration are not established by this project.
- Android boot image v3/v4 signature handling remains unresolved.
- Bootloader behavior, partition mapping, and recovery are unverified.

See [Project status](guide/English/status.md) for the current development notes. Physical installation instructions will be provided only after the required device-specific details and recovery procedure have been validated.

## Repository Layout

| Path | Description |
| --- | --- |
| `Platforms/XiaomiPad8Pkg/` | EDK2 platform configuration, drivers, libraries, and ACPI sources |
| `devices/xiaomi-pad8/` | Xiaomi Pad 8 device configuration and hardware notes |
| `guide/English/` | Project status, important safety information, and development guides |
| `scripts/` | Build, packaging, QEMU testing, and device-information utilities |
| `.github/workflows/` | Automated build and test workflows |

## Contributors and AI Assistance

This project was created with assistance from **Claude, ChatGPT, DeepSeek, and Grok**, alongside the project owner. These AI systems assisted with research, planning, code drafting, review, and documentation.

AI-generated or AI-assisted work is not a substitute for hardware validation. Device-specific values and implementation details must be independently checked before physical use.

## Acknowledgements

Thanks to the EDK2 project and the wider UEFI development community for the open-source foundations and technical references used in this work.

---

**Project:** Ported-Window-Xiaomi-pad-8  
**Target device:** Xiaomi Pad 8  
**Architecture:** ARM64  
**Status:** Experimental — QEMU-tested; physical hardware untested
