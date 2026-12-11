# Installation and testing

> [!CAUTION]
> **There is currently no verified physical Xiaomi Pad 8 installation procedure. Do not flash this project to your tablet.**

This page separates the tests that can currently be performed from physical installation, which is not yet supported.

## 1. Download the tested CI output

1. Open the [GitHub Actions page](https://github.com/Mynameisminh93/Ported-Window-Xiaomi-pad-8/actions).
2. Open a successful **Xiaomi Pad 8 UEFI CI** run.
3. Download the `pad8-uefi-test-output` artifact.
4. Extract the RELEASE image, DEBUG image, and QEMU log.

These files are CI outputs. They are not confirmed as flashable Xiaomi Pad 8 images.

## 2. Run the available QEMU test

Use the repository's build environment and follow the commands in the root README's **Build from source** section. The QEMU test validates the configured virtual ARM platform only.

## 3. Physical-device installation

**Not available yet.** The project still needs verified device-specific boot-chain information, partition and slot mapping, boot-image format/signature handling, and a tested recovery route.

Do not substitute Xiaomi Pad 5 commands or follow generic `fastboot flash` instructions. Those details are device-specific and have not been established for the Xiaomi Pad 8.

This page will be updated when a complete procedure has been validated on the actual device.
