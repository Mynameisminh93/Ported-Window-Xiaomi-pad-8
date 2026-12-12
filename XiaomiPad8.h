/** @file
  Platform constants for the Xiaomi Pad 8 (SM8735).

  Values marked "DT" come from Xiaomi's published device tree for the Pad 8
  (codename yupei, SoC node "tuna" = SM8735):
    https://github.com/MiCode/kernel_devicetree  branch yupei-w-oss,
    commit ef2f7d0, qcom/tuna.dtsi, tuna-qupv3.dtsi, tuna-usb.dtsi.
  They are read from source, NOT verified on hardware. Everything still
  marked TODO is unknown; the zeros are intentionally invalid so a first boot
  fails loudly instead of silently misbehaving.

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#ifndef XIAOMI_PAD8_H_
#define XIAOMI_PAD8_H_

#define XIAOMI_PAD8_SOC_NAME         "Qualcomm Snapdragon 8s Gen 4 (SM8735)"
#define XIAOMI_PAD8_CPU_DESC         "1x Cortex-X4 + 7x Cortex-A720"

#define XIAOMI_PAD8_DDR_BASE         0x0000000080000000ULL
#define XIAOMI_PAD8_DDR_SIZE         0x0000000000000000ULL   // TODO
#define XIAOMI_PAD8_MMIO_BASE        0x0000000000000000ULL   // TODO
#define XIAOMI_PAD8_MMIO_SIZE        0x0000000000000000ULL   // TODO

#define XIAOMI_PAD8_GIC_DIST_BASE    0x0000000017100000ULL   // DT: GICD
#define XIAOMI_PAD8_GIC_REDIST_BASE  0x0000000017180000ULL   // DT: GICR, 8 cores
#define XIAOMI_PAD8_GIC_REDIST_STRIDE 0x0000000000040000ULL  // DT: redistributor-stride
#define XIAOMI_PAD8_GIC_ITS_BASE     0x0000000017140000ULL   // DT: gic-v3-its (0x20000 long)
#define XIAOMI_PAD8_GIC_REDIST_SIZE  0x0000000000200000ULL   // DT
#define XIAOMI_PAD8_UART_BASE        0x0000000000A9C000ULL   // DT: qupv3_se7 geni debug uart (serial0, 115200n8)
#define XIAOMI_PAD8_UART_SIZE        0x0000000000004000ULL   // DT
#define XIAOMI_PAD8_UART_SPI         579                      // DT: GIC_SPI 579 (GSIV = 32 + 579 = 611)
#define XIAOMI_PAD8_UFS_BASE         0x0000000001D84000ULL   // DT: ufshc (ufs_mem)
#define XIAOMI_PAD8_UFS_SIZE         0x0000000000003000ULL   // DT
#define XIAOMI_PAD8_USB_BASE         0x0000000000A600000ULL  // DT: ssusb / dwc3 core_base
#define XIAOMI_PAD8_USB_SIZE         0x0000000000100000ULL   // DT

#define XIAOMI_PAD8_FB_BASE          0x0000000000000000ULL   // TODO
#define XIAOMI_PAD8_FB_STRIDE        0x0000000000000000ULL   // TODO
#define XIAOMI_PAD8_FB_WIDTH         0                       // TODO
#define XIAOMI_PAD8_FB_HEIGHT        0                       // TODO
#define XIAOMI_PAD8_FB_BPP           32

#define XIAOMI_PAD8_CPU_COUNT        8                        // DT: cpu@0,100,...,700
#define XIAOMI_PAD8_CPU_MPIDR(Id)    ((UINT64)(Id) << 8)      // DT: reg = <0x0 0x100 * Id>

// Arch timer PPIs from DT (GSIV = 16 + PPI): secure 13, non-secure 14, virtual 11, hyp 12
#define XIAOMI_PAD8_TIMER_SECURE_GSIV   29
#define XIAOMI_PAD8_TIMER_NONSECURE_GSIV 30
#define XIAOMI_PAD8_TIMER_VIRTUAL_GSIV  27
#define XIAOMI_PAD8_TIMER_HYP_GSIV      28
#define XIAOMI_PAD8_TIMER_FREQ_HZ       19200000

#endif // XIAOMI_PAD8_H_
