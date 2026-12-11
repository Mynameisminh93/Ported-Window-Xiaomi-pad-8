/** @file
  IORT with a single SMMUv3 node and no ID mappings.
  NOT INSTALLED by default (see XIAOMI_PAD8_INSTALL_IORT in the installer):
  the values below are placeholders, and a wrong IORT is worse than none.

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#include "AcpiTables.h"

PAD8_IORT  Iort = {
  .Header = PAD8_HDR (SIGNATURE_32 ('I','O','R','T'), sizeof (PAD8_IORT),
                      EFI_ACPI_IO_REMAPPING_TABLE_REVISION_00),
  .NumNodes   = 1,
  .NodeOffset = OFFSET_OF (PAD8_IORT, Smmu),
  .Smmu = {
    .Type = 0x04,                          // SMMUv3
    .Length = sizeof (PAD8_IORT_SMMUV3),
    .Revision = 0,
    .Identifier = 0,
    .NumIdMappings = 0,
    .IdMappingOffset = 0,
    .BaseAddress = 0,                      // TODO
    .Model = 0
  }
};
