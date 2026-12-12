# Hardware values and where they come from

Xiaomi publishes the Pad 8 kernel sources (codename `yupei`) on GitHub:
`MiCode/kernel_devicetree`, branch `yupei-w-oss`. The SoC base file is
`qcom/tuna.dtsi` (SM8735). The values below were read from it and written into
`Platforms/XiaomiPad8Pkg/Include/XiaomiPad8.h`, the ACPI tables and
`devices/xiaomi-pad8/config.yaml`.

| Item | Value | Source file |
| --- | --- | --- |
| GICv3 distributor | `0x17100000`, size `0x10000` | `tuna.dtsi` |
| GICv3 redistributors | `0x17180000`, size `0x200000`, stride `0x40000`, 8 cores | `tuna.dtsi` |
| GIC ITS | `0x17140000`, size `0x20000` | `tuna.dtsi` |
| Arch timer PPIs | secure 13, non-secure 14, virtual 11, hyp 12 (GSIV 29/30/27/28) | `tuna.dtsi` |
| Timer frequency | 19.2 MHz | `tuna.dtsi` |
| CPUs | 8, MPIDR Aff1 = 0..7, PSCI | `tuna.dtsi` |
| Debug UART | `0xA9C000`, size `0x4000`, SPI 579 (GENI, 115200n8) | `tuna-qupv3.dtsi` |
| UFS | `0x1D84000`, size `0x3000`, SPI 265 | `tuna.dtsi` |
| USB (dwc3) | `0xA600000`, size `0x100000` | `tuna-usb.dtsi` |

Corrected by this data: the ACPI GTDT hypervisor timer was 26 (Arm default);
on this SoC it is PPI 12 = GSIV 28.

Not in the device tree: DRAM layout (the bootloader fills the memory node),
the framebuffer, and USB interrupt numbers. Those remain TODO.

These values come from source code, not from a running tablet. Treat them as
strong hints until confirmed on hardware. The ACPI hardware IDs in the DSDT
(`QCOM0A10..12`) are placeholders, not real Qualcomm IDs.
