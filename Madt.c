/** @file
  MADT: GICv3 distributor + redistributor region + one GICC per core.
  GIC and MPIDR values come from Xiaomi's yupei device tree (see XiaomiPad8.h).

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#include "AcpiTables.h"

#define PAD8_GICC(Id)  {                                              \
    .Type = EFI_ACPI_6_3_GIC, .Length = sizeof (EFI_ACPI_6_3_GIC_STRUCTURE), \
    .CPUInterfaceNumber = (Id), .AcpiProcessorUid = (Id),             \
    .Flags = EFI_ACPI_6_3_GIC_ENABLED,                                \
    .MPIDR = XIAOMI_PAD8_CPU_MPIDR (Id) /* DT: cpu@(Id*0x100) */ \
  }

PAD8_MADT  Madt = {
  .Header = {
    PAD8_HDR (EFI_ACPI_6_3_MULTIPLE_APIC_DESCRIPTION_TABLE_SIGNATURE,
              sizeof (PAD8_MADT),
              EFI_ACPI_6_3_MULTIPLE_APIC_DESCRIPTION_TABLE_REVISION),
    .LocalApicAddress = 0,
    .Flags            = 0
  },
  .Gicd = {
    .Type = EFI_ACPI_6_3_GICD,
    .Length = sizeof (EFI_ACPI_6_3_GIC_DISTRIBUTOR_STRUCTURE),
    .PhysicalBaseAddress = XIAOMI_PAD8_GIC_DIST_BASE,
    .GicVersion = EFI_ACPI_6_3_GIC_V3
  },
  .Gicr = {
    .Type = EFI_ACPI_6_3_GICR,
    .Length = sizeof (EFI_ACPI_6_3_GICR_STRUCTURE),
    .DiscoveryRangeBaseAddress = XIAOMI_PAD8_GIC_REDIST_BASE,
    .DiscoveryRangeLength = (UINT32)XIAOMI_PAD8_GIC_REDIST_SIZE
  },
  .Its = {
    .Type = EFI_ACPI_6_3_GIC_ITS,
    .Length = sizeof (EFI_ACPI_6_3_GIC_ITS_STRUCTURE),
    .GicItsId = 0,
    .PhysicalBaseAddress = XIAOMI_PAD8_GIC_ITS_BASE
  },
  .Gicc = {
    PAD8_GICC (0), PAD8_GICC (1), PAD8_GICC (2), PAD8_GICC (3),
    PAD8_GICC (4), PAD8_GICC (5), PAD8_GICC (6), PAD8_GICC (7)
  }
};
