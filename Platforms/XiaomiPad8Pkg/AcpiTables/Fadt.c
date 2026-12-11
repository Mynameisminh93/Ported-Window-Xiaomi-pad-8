/** @file
  FADT: hardware-reduced ACPI, PSCI via SMC. Dsdt/XDsdt/FACS pointers are
  filled in by AcpiTableDxe when those tables are installed.

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#include "AcpiTables.h"

EFI_ACPI_6_3_FIXED_ACPI_DESCRIPTION_TABLE  Fadt = {
  .Header = PAD8_HDR (EFI_ACPI_6_3_FIXED_ACPI_DESCRIPTION_TABLE_SIGNATURE,
                      sizeof (EFI_ACPI_6_3_FIXED_ACPI_DESCRIPTION_TABLE),
                      EFI_ACPI_6_3_FIXED_ACPI_DESCRIPTION_TABLE_REVISION),
  .Flags = EFI_ACPI_6_3_HW_REDUCED_ACPI | EFI_ACPI_6_3_LOW_POWER_S0_IDLE_CAPABLE,
  .ArmBootArch = EFI_ACPI_6_3_ARM_PSCI_COMPLIANT,   // SMC conduit; TODO verify
  .MinorVersion = EFI_ACPI_6_3_FIXED_ACPI_DESCRIPTION_TABLE_MINOR_REVISION
};
