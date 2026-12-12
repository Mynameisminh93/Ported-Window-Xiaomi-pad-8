/** @file
  Table types and externs shared between the table files and the installer.

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#ifndef XIAOMI_PAD8_ACPI_TABLES_H_
#define XIAOMI_PAD8_ACPI_TABLES_H_

#include "AcpiDefs.h"
#include <IndustryStandard/DebugPort2Table.h>
#include <IndustryStandard/IoRemappingTable.h>
#include <IndustryStandard/SerialPortConsoleRedirectionTable.h>
#include <XiaomiPad8.h>

#pragma pack(1)

typedef struct {
  EFI_ACPI_6_3_MULTIPLE_APIC_DESCRIPTION_TABLE_HEADER  Header;
  EFI_ACPI_6_3_GIC_DISTRIBUTOR_STRUCTURE               Gicd;
  EFI_ACPI_6_3_GICR_STRUCTURE                          Gicr;
  EFI_ACPI_6_3_GIC_ITS_STRUCTURE                       Its;
  EFI_ACPI_6_3_GIC_STRUCTURE                           Gicc[XIAOMI_PAD8_CPU_COUNT];
} PAD8_MADT;

typedef struct {
  UINT8     Type;
  UINT8     Length;
  UINT16    Reserved;
  UINT32    Flags;
  UINT32    Parent;
  UINT32    AcpiProcessorId;
  UINT32    NumberOfPrivateResources;
} PAD8_PPTT_PROCESSOR;

typedef struct {
  EFI_ACPI_DESCRIPTION_HEADER  Header;
  PAD8_PPTT_PROCESSOR          Package;
  PAD8_PPTT_PROCESSOR          Core[XIAOMI_PAD8_CPU_COUNT];
} PAD8_PPTT;

typedef struct {
  EFI_ACPI_DBG2_DEBUG_DEVICE_INFORMATION_STRUCT  Dev;
  EFI_ACPI_5_0_GENERIC_ADDRESS_STRUCTURE         Gas;
  UINT32                                         AddressSize;
  CHAR8                                          Name[10];
} PAD8_DBG2_DEVICE;

typedef struct {
  EFI_ACPI_DEBUG_PORT_2_DESCRIPTION_TABLE  Header;
  PAD8_DBG2_DEVICE                         Device;
} PAD8_DBG2;

// IORT SMMUv3 node: 16-byte node header + 52 bytes of SMMUv3 data.
typedef struct {
  UINT8     Type;
  UINT16    Length;
  UINT8     Revision;
  UINT32    Identifier;
  UINT32    NumIdMappings;
  UINT32    IdMappingOffset;
  UINT64    BaseAddress;
  UINT32    Flags;
  UINT32    Reserved;
  UINT64    VatosAddress;
  UINT32    Model;
  UINT32    EventGsiv;
  UINT32    PriGsiv;
  UINT32    GerrGsiv;
  UINT32    SyncGsiv;
  UINT32    ProximityDomain;
  UINT32    DeviceIdMappingIndex;
} PAD8_IORT_SMMUV3;

typedef struct {
  EFI_ACPI_DESCRIPTION_HEADER  Header;
  UINT32                       NumNodes;
  UINT32                       NodeOffset;
  UINT32                       Reserved;
  PAD8_IORT_SMMUV3             Smmu;
} PAD8_IORT;

#pragma pack()

extern EFI_ACPI_6_3_FIRMWARE_ACPI_CONTROL_STRUCTURE         Facs;
extern EFI_ACPI_6_3_FIXED_ACPI_DESCRIPTION_TABLE            Fadt;
extern PAD8_MADT                                            Madt;
extern EFI_ACPI_6_3_GENERIC_TIMER_DESCRIPTION_TABLE         Gtdt;
extern EFI_ACPI_SERIAL_PORT_CONSOLE_REDIRECTION_TABLE       Spcr;
extern PAD8_DBG2                                            Dbg2;
extern PAD8_PPTT                                            Pptt;
extern PAD8_IORT                                            Iort;

#endif
