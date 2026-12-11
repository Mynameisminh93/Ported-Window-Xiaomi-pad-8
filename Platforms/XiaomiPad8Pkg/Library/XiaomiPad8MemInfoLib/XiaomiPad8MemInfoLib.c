/** @file
  Virtual memory map for the Xiaomi Pad 8, used by the ArmVirt MemoryInitPei
  library to build the initial MMU tables.

  Layout: [0] system DRAM (write-back), [1] this firmware's FV (write-back,
  read-only), [2] SoC peripheral window (device memory, from PCDs, TODO),
  [3] terminator.

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#include <Uefi.h>
#include <Pi/PiMultiPhase.h>
#include <Library/ArmLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PcdLib.h>
#include <Library/ArmVirtMemInfoLib.h>
#include <Library/FdtSerialPortAddressLib.h>

#define MAX_VIRTUAL_MEMORY_MAP_DESCRIPTORS  8

/**
  Remember the DRAM size in a HOB: the PCD is patched by PrePi and is not
  reliable in later phases.
**/
RETURN_STATUS
EFIAPI
XiaomiPad8MemInfoLibConstructor (
  VOID
  )
{
  UINT64  Size;
  VOID    *Hob;

  Size = PcdGet64 (PcdSystemMemorySize);
  Hob  = BuildGuidDataHob (&gArmVirtSystemMemorySizeGuid, &Size, sizeof Size);
  ASSERT (Hob != NULL);
  return RETURN_SUCCESS;
}

VOID
EFIAPI
ArmVirtGetMemoryMap (
  OUT ARM_MEMORY_REGION_DESCRIPTOR  **VirtualMemoryMap
  )
{
  ARM_MEMORY_REGION_DESCRIPTOR  *Table;
  VOID                          *SizeHob;
  UINTN                         Idx;

  ASSERT (VirtualMemoryMap != NULL);

  SizeHob = GetFirstGuidHob (&gArmVirtSystemMemorySizeGuid);
  ASSERT (SizeHob != NULL);
  if (SizeHob == NULL) {
    return;
  }

  Table = AllocatePool (sizeof (ARM_MEMORY_REGION_DESCRIPTOR) * MAX_VIRTUAL_MEMORY_MAP_DESCRIPTORS);
  if (Table == NULL) {
    DEBUG ((DEBUG_ERROR, "%a: out of resources\\n", __func__));
    return;
  }

  Idx = 0;

  Table[Idx].PhysicalBase = PcdGet64 (PcdSystemMemoryBase);
  Table[Idx].VirtualBase  = Table[Idx].PhysicalBase;
  Table[Idx].Length       = *(UINT64 *)GET_GUID_HOB_DATA (SizeHob);
  Table[Idx].Attributes   = ARM_MEMORY_REGION_ATTRIBUTE_WRITE_BACK;
  Idx++;

  Table[Idx].PhysicalBase = PcdGet64 (PcdFvBaseAddress);
  Table[Idx].VirtualBase  = Table[Idx].PhysicalBase;
  Table[Idx].Length       = FixedPcdGet32 (PcdFvSize);
  Table[Idx].Attributes   = ARM_MEMORY_REGION_ATTRIBUTE_WRITE_BACK_RO;
  Idx++;

  if (FixedPcdGetBool (PcdSm8735QemuTest)) {
    //
    // QEMU's whole 0..1 GiB peripheral aperture must NOT be mapped here.
    // ArmVirtGicPlatformDxe maps the exact GICD/GICR ranges from the DT with
    // MapMmioMemory(). Pre-mapping a broad aperture creates overlapping GCD
    // MMIO descriptors with different attributes and makes that driver fail.
    // Map only the UART page needed for early PL011 debug output; its address
    // is discovered from the QEMU DT, never hardcoded.
    //
    VOID              *DeviceTreeBase;
    FDT_SERIAL_PORTS  Ports;
    RETURN_STATUS    Status;
    UINTN            PortIdx;
    UINT64           MappingBase;

    DeviceTreeBase = (VOID *)(UINTN)PcdGet64 (PcdDeviceTreeInitialBaseAddress);
    Status = FdtSerialGetPorts (DeviceTreeBase, "arm,pl011", &Ports);
    if (RETURN_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "%a: cannot find QEMU PL011 in DT: %r\\n", __func__, Status));
      return;
    }

    for (PortIdx = 0; PortIdx < Ports.NumberOfPorts; PortIdx++) {
      MappingBase = Ports.BaseAddress[PortIdx] & ~(UINT64)EFI_PAGE_MASK;
      Table[Idx].PhysicalBase = MappingBase;
      Table[Idx].VirtualBase  = MappingBase;
      Table[Idx].Length       = EFI_PAGE_SIZE;
      Table[Idx].Attributes   = ARM_MEMORY_REGION_ATTRIBUTE_DEVICE;
      Idx++;
      ASSERT ((Idx + 1) <= MAX_VIRTUAL_MEMORY_MAP_DESCRIPTORS);
    }
  } else if (PcdGet64 (PcdSm8735MmioSize) != 0) {
    //
    // Real-device peripheral aperture. Keep this as a TODO until its exact
    // DT-derived ranges and attributes are known; do not use the QEMU window
    // as a substitute for SM8735 hardware addresses.
    //
    Table[Idx].PhysicalBase = PcdGet64 (PcdSm8735MmioBase);
    Table[Idx].VirtualBase  = Table[Idx].PhysicalBase;
    Table[Idx].Length       = PcdGet64 (PcdSm8735MmioSize);
    Table[Idx].Attributes   = ARM_MEMORY_REGION_ATTRIBUTE_DEVICE;
    Idx++;
  }

  ZeroMem (&Table[Idx], sizeof (ARM_MEMORY_REGION_DESCRIPTOR));
  ASSERT ((Idx + 1) <= MAX_VIRTUAL_MEMORY_MAP_DESCRIPTORS);
  *VirtualMemoryMap = Table;
}
