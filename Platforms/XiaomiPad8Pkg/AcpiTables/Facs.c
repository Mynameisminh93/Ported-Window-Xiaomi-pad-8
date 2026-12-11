/** @file
  FACS.

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#include "AcpiTables.h"

EFI_ACPI_6_3_FIRMWARE_ACPI_CONTROL_STRUCTURE  Facs = {
  .Signature = EFI_ACPI_6_3_FIRMWARE_ACPI_CONTROL_STRUCTURE_SIGNATURE,
  .Length    = sizeof (EFI_ACPI_6_3_FIRMWARE_ACPI_CONTROL_STRUCTURE),
  .Version   = EFI_ACPI_6_3_FIRMWARE_ACPI_CONTROL_STRUCTURE_VERSION
};
