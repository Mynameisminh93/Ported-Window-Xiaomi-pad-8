/** @file
  GTDT: architectural timer PPIs (GSIV = 16 + PPI number).
  Values are the standard Arm ones used by Linux DTs on Snapdragon; verify.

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
  .SecurePL1TimerGSIV      = 29,
  .SecurePL1TimerFlags     = PAD8_TIMER_FLAGS,
  .NonSecurePL1TimerGSIV   = 30,
  .NonSecurePL1TimerFlags  = PAD8_TIMER_FLAGS,
  .VirtualTimerGSIV        = 27,
  .VirtualTimerFlags       = PAD8_TIMER_FLAGS,
  .NonSecurePL2TimerGSIV   = 26,
  .NonSecurePL2TimerFlags  = PAD8_TIMER_FLAGS,
  .CntReadBasePhysicalAddress = 0xFFFFFFFFFFFFFFFFULL,
  .PlatformTimerCount      = 0,
  .PlatformTimerOffset     = 0,
  .VirtualPL2TimerGSIV     = 0,
  .VirtualPL2TimerFlags    = 0
};
