/** @file
  Platform constants for the Xiaomi Pad 8 (SM8735).

  EVERYTHING marked TODO must be replaced with a value obtained from your
  own dumps (see docs/EXTRACTION.md). The zeros below are intentionally
  invalid so the first boot obviously fails rather than silently misbehaving.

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

#define XIAOMI_PAD8_GIC_DIST_BASE    0x0000000000000000ULL   // TODO
#define XIAOMI_PAD8_GIC_REDIST_BASE  0x0000000000000000ULL   // TODO
#define XIAOMI_PAD8_GIC_REDIST_SIZE  0x0000000000000000ULL   // TODO
#define XIAOMI_PAD8_UART_BASE        0x0000000000000000ULL   // TODO
#define XIAOMI_PAD8_UART_SIZE        0x0000000000001000ULL
#define XIAOMI_PAD8_UFS_BASE         0x0000000000000000ULL   // TODO
#define XIAOMI_PAD8_UFS_SIZE         0x0000000000001000ULL
#define XIAOMI_PAD8_USB_BASE         0x0000000000000000ULL   // TODO
#define XIAOMI_PAD8_USB_SIZE         0x0000000000100000ULL

#define XIAOMI_PAD8_FB_BASE          0x0000000000000000ULL   // TODO
#define XIAOMI_PAD8_FB_STRIDE        0x0000000000000000ULL   // TODO
#define XIAOMI_PAD8_FB_WIDTH         0                       // TODO
#define XIAOMI_PAD8_FB_HEIGHT        0                       // TODO
#define XIAOMI_PAD8_FB_BPP           32

#define XIAOMI_PAD8_CPU_COUNT        8

#endif // XIAOMI_PAD8_H_
