# Xiaomi Pad 8 project status

## Verified

- EDK2 RELEASE firmware build passed in GitHub Actions.
- EDK2 DEBUG firmware build passed in GitHub Actions.
- ARM64 Image header validation passed.
- The configured QEMU ARM virtual-platform smoke test passed.
- The CI workflow uploaded RELEASE, DEBUG, and QEMU log artifacts.
- In QEMU the DEBUG firmware reaches the UEFI Boot Manager Menu with no DEBUG assertion (boot-menu PCD fixed to match the shipped UiApp).

See [GitHub Actions](https://github.com/Mynameisminh93/Ported-Window-Xiaomi-pad-8/actions) for the run logs and artifacts.

## Known issues

- `ArmVirtGicPlatformDxe` reports "start failed: 00000001" in the QEMU log, although the GIC is found and the GIC driver loads. Not yet investigated; it may be benign.
- `XiaomiPad8GopDxe` reports "framebuffer not described yet" because the framebuffer PCDs are still TODO.
- QEMU results come from a generic virtual platform and say nothing about the real tablet.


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
