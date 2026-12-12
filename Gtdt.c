/** @file
  GTDT: architectural timer PPIs (GSIV = 16 + PPI number).
  PPI numbers come from the yupei device tree arm,armv8-timer node. Note the
  hypervisor timer is PPI 12 on this SoC (GSIV 28), not the Arm default 26.

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#include "AcpiTables.h"

// Level-triggered, active low (matches IRQ_TYPE_LEVEL_LOW in Qualcomm DTs).
#define PAD8_TIMER_FLAGS  EFI_ACPI_6_3_GTDT_TIMER_FLAG_TIMER_INTERRUPT_POLARITY

EFI_ACPI_6_3_GENERIC_TIMER_DESCRIPTION_TABLE  Gtdt = {
  .Header = PAD8_HDR (EFI_ACPI_6_3_GENERIC_TIMER_DESCRIPTION_TABLE_SIGNATURE,
                      sizeof (EFI_ACPI_6_3_GENERIC_TIMER_DESCRIPTION_TABLE),
                      EFI_ACPI_6_3_GENERIC_TIMER_DESCRIPTION_TABLE_REVISION),
  .CntControlBasePhysicalAddress = 0xFFFFFFFFFFFFFFFFULL,
  .SecurePL1TimerGSIV      = XIAOMI_PAD8_TIMER_SECURE_GSIV,
  .SecurePL1TimerFlags     = PAD8_TIMER_FLAGS,
  .NonSecurePL1TimerGSIV   = XIAOMI_PAD8_TIMER_NONSECURE_GSIV,
  .NonSecurePL1TimerFlags  = PAD8_TIMER_FLAGS,
  .VirtualTimerGSIV        = XIAOMI_PAD8_TIMER_VIRTUAL_GSIV,
  .VirtualTimerFlags       = PAD8_TIMER_FLAGS,
  .NonSecurePL2TimerGSIV   = XIAOMI_PAD8_TIMER_HYP_GSIV,
  .NonSecurePL2TimerFlags  = PAD8_TIMER_FLAGS,
  .CntReadBasePhysicalAddress = 0xFFFFFFFFFFFFFFFFULL,
  .PlatformTimerCount      = 0,
  .PlatformTimerOffset     = 0,
  .VirtualPL2TimerGSIV     = 0,
  .VirtualPL2TimerFlags    = 0
};
