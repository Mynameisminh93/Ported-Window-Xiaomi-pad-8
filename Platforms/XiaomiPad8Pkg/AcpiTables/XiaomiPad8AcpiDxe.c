/** @file
  Installs all SM8735 ACPI tables through EFI_ACPI_TABLE_PROTOCOL.

  Install order matters: the FADT must be present before the DSDT, because
  AcpiTableDxe patches the FADT's Dsdt/XDsdt fields when it sees the DSDT.

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Protocol/AcpiTable.h>
#include "AcpiTables.h"
#include "DsdtAml.h"

// Set to 1 only after Iort.c holds real SMMU/ITS data.
#define XIAOMI_PAD8_INSTALL_IORT  0

typedef struct {
  VOID    *Data;
  UINTN   Length;
} PAD8_ACPI_TABLE_ENTRY;

#define HDR_TABLE(T)  { &(T), sizeof (T) }

STATIC PAD8_ACPI_TABLE_ENTRY  mTables[] = {
  { &Facs, sizeof (Facs) },
  HDR_TABLE (Fadt),
  HDR_TABLE (Madt),
  HDR_TABLE (Gtdt),
  HDR_TABLE (Spcr),
  HDR_TABLE (Dbg2),
  HDR_TABLE (Pptt),
#if XIAOMI_PAD8_INSTALL_IORT
  HDR_TABLE (Iort),
#endif
};

EFI_STATUS
EFIAPI
XiaomiPad8AcpiDxeEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_STATUS              Status;
  EFI_ACPI_TABLE_PROTOCOL *AcpiTable;
  UINTN                   Index;
  UINTN                   TableKey;

  DEBUG ((DEBUG_INFO, "XiaomiPad8AcpiDxe: enter\n"));

  Status = gBS->LocateProtocol (&gEfiAcpiTableProtocolGuid, NULL, (VOID **)&AcpiTable);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "XiaomiPad8AcpiDxe: no AcpiTable protocol: %r\n", Status));
    return Status;
  }

  for (Index = 0; Index < ARRAY_SIZE (mTables); Index++) {
    TableKey = 0;
    Status = AcpiTable->InstallAcpiTable (
                          AcpiTable,
                          mTables[Index].Data,
                          mTables[Index].Length,
                          &TableKey
                          );
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR,
              "XiaomiPad8AcpiDxe: table %u failed: %r\n",
              (UINT32)Index, Status));
      return Status;
    }
    DEBUG ((DEBUG_INFO, "XiaomiPad8AcpiDxe: installed table %u\n",
            (UINT32)Index));
  }

  TableKey = 0;
  Status = AcpiTable->InstallAcpiTable (
                        AcpiTable,
                        (VOID *)DsdtAml,
                        sizeof (DsdtAml),
                        &TableKey
                        );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "XiaomiPad8AcpiDxe: DSDT failed: %r\n", Status));
    return Status;
  }

  DEBUG ((DEBUG_INFO, "XiaomiPad8AcpiDxe: done\n"));
  return EFI_SUCCESS;
}
