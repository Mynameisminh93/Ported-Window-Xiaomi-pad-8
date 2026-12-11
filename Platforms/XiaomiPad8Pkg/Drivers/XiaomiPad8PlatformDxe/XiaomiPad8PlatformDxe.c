/** @file
  Platform DXE driver: logs what the bootloader handed over and is the place
  for future platform init (PCD-driven device setup, SoC identification).

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#include <PiDxe.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/DxeServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Protocol/Variable.h>
#include <XiaomiPad8.h>

EFI_STATUS
EFIAPI
XiaomiPad8PlatformDxeEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_STATUS                       Status;
  UINTN                            Count;
  UINTN                            Index;
  EFI_GCD_MEMORY_SPACE_DESCRIPTOR  *Map;
  VOID                             *VariableArch;
  UINT64                           Total;

  DEBUG ((DEBUG_INFO, "XiaomiPad8PlatformDxe: %a\n", XIAOMI_PAD8_SOC_NAME));

  // The smoke test requires this protocol to be installed before this driver
  // runs. Depex enforces that; log the result either way.
  Status = gBS->LocateProtocol (
                  &gEfiVariableArchProtocolGuid,
                  NULL,
                  &VariableArch
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Variable Arch Protocol not present\n"));
  } else {
    DEBUG ((DEBUG_INFO, "Variable Arch Protocol present\n"));
  }

  // DRAM is discovered from the bootloader's device tree by PrePi; report
  // what the GCD ended up with instead of any hardcoded value.
  Status = gDS->GetMemorySpaceMap (&Count, &Map);
  if (!EFI_ERROR (Status)) {
    Total = 0;
    for (Index = 0; Index < Count; Index++) {
      if (Map[Index].GcdMemoryType == EfiGcdMemoryTypeSystemMemory) {
        Total += Map[Index].Length;
      }
    }
    DEBUG ((DEBUG_INFO, "XiaomiPad8PlatformDxe: %lu MiB system memory (from device tree)\n", Total >> 20));
    FreePool (Map);
  }
  return EFI_SUCCESS;
}
