/** @file
  UFS host controller driver stub.

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <XiaomiPad8.h>

EFI_STATUS
EFIAPI
XiaomiPad8UfsDxeEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  DEBUG ((DEBUG_WARN, "XiaomiPad8UfsDxe: stub, UFS base = 0x%lx (TODO)\n",
          (UINT64)XIAOMI_PAD8_UFS_BASE));
  return EFI_SUCCESS;
}
