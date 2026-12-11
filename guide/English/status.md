# Xiaomi Pad 8 project status

## Verified

- EDK2 RELEASE firmware build passed in GitHub Actions.
- EDK2 DEBUG firmware build passed in GitHub Actions.
- ARM64 Image header validation passed.
- The configured QEMU ARM virtual-platform smoke test passed.
- The CI workflow uploaded RELEASE, DEBUG, and QEMU log artifacts.

See [GitHub Actions](https://github.com/Mynameisminh93/Ported-Window-Xiaomi-pad-8/actions) for the run logs and artifacts.

## Not verified

- Booting on a physical Xiaomi Pad 8.
- Compatibility with the device's bootloader and Android boot chain.
- Correct physical-device partition and slot mapping.
- Display, UFS storage, USB, UART, and other device-specific hardware support.
- Windows boot and Windows hardware-driver support.
- A tested recovery procedure for a failed boot.

## Current project stage

**Build and QEMU testing only. Physical installation is not ready.**

A QEMU pass is not evidence of physical-device compatibility. Do not flash the current images to a tablet.
