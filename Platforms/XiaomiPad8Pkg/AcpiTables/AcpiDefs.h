/** @file
  Shared constants and helpers for the SM8735 ACPI tables.

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#ifndef XIAOMI_PAD8_ACPI_DEFS_H_
#define XIAOMI_PAD8_ACPI_DEFS_H_

#include <Uefi.h>
#include <IndustryStandard/Acpi.h>
#include <IndustryStandard/Acpi63.h>

#define PAD8_OEM_ID            { 'X','I','A','O','M','I' }
#define PAD8_OEM_TABLE_ID      SIGNATURE_64 ('P','A','D','8','S','M','8','7')
#define PAD8_OEM_REVISION      0x00000001
#define PAD8_CREATOR_ID        SIGNATURE_32 ('P','A','D','8')
#define PAD8_CREATOR_REVISION  0x00000001

// Standard ACPI description header initializer. Checksum is fixed up by
// AcpiTableDxe when the table is installed.
#define PAD8_HDR(Sig, Len, Rev)  {                                    \
    (Sig), (Len), (Rev), 0x00, PAD8_OEM_ID, PAD8_OEM_TABLE_ID,        \
    PAD8_OEM_REVISION, PAD8_CREATOR_ID, PAD8_CREATOR_REVISION         \
  }

#endif
