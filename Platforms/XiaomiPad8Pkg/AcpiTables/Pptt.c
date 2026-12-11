/** @file
  PPTT: one physical package containing eight leaf cores.
  Cache nodes and big/little cluster levels are not described yet.

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#include "AcpiTables.h"

#define PKG_OFFSET   sizeof (EFI_ACPI_DESCRIPTION_HEADER)
// Flags: bit0 PhysicalPackage, bit1 AcpiProcessorIdValid, bit3 NodeIsALeaf
#define PKG_FLAGS    0x1
#define CORE_FLAGS   ((1u << 1) | (1u << 3))
#define PAD8_CORE(Id)  { 0x00, sizeof (PAD8_PPTT_PROCESSOR), 0, CORE_FLAGS, PKG_OFFSET, (Id), 0 }

PAD8_PPTT  Pptt = {
  .Header  = PAD8_HDR (SIGNATURE_32 ('P','P','T','T'), sizeof (PAD8_PPTT),
                       EFI_ACPI_6_3_PROCESSOR_PROPERTIES_TOPOLOGY_TABLE_REVISION),
  .Package = { 0x00, sizeof (PAD8_PPTT_PROCESSOR), 0, PKG_FLAGS, 0, 0, 0 },
  .Core    = {
    PAD8_CORE (0), PAD8_CORE (1), PAD8_CORE (2), PAD8_CORE (3),
    PAD8_CORE (4), PAD8_CORE (5), PAD8_CORE (6), PAD8_CORE (7)
  }
};
