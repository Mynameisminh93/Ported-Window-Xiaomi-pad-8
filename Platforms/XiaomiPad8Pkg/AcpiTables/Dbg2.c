/** @file
  DBG2 with one serial debug device, namespace \_SB.URT0 (see Dsdt.asl).

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#include "AcpiTables.h"

PAD8_DBG2  Dbg2 = {
  .Header = {
    PAD8_HDR (SIGNATURE_32 ('D','B','G','2'), sizeof (PAD8_DBG2),
              EFI_ACPI_DEBUG_PORT_2_TABLE_REVISION),
    .OffsetDbgDeviceInfo = sizeof (EFI_ACPI_DEBUG_PORT_2_DESCRIPTION_TABLE),
    .NumberDbgDeviceInfo = 1
  },
  .Device = {
    .Dev = {
      .Revision = EFI_ACPI_DBG2_DEBUG_DEVICE_INFORMATION_STRUCT_REVISION,
      .Length = sizeof (PAD8_DBG2_DEVICE),
      .NumberofGenericAddressRegisters = 1,
      .NameSpaceStringLength = sizeof (((PAD8_DBG2_DEVICE *)0)->Name),
      .NameSpaceStringOffset = OFFSET_OF (PAD8_DBG2_DEVICE, Name),
      .PortType = EFI_ACPI_DBG2_PORT_TYPE_SERIAL,
      .PortSubtype = EFI_ACPI_DBG2_PORT_SUBTYPE_SERIAL_ARM_PL011_UART, // TODO
      .BaseAddressRegisterOffset = OFFSET_OF (PAD8_DBG2_DEVICE, Gas),
      .AddressSizeOffset = OFFSET_OF (PAD8_DBG2_DEVICE, AddressSize)
    },
    .Gas = {
      EFI_ACPI_5_0_SYSTEM_MEMORY, 32, 0, EFI_ACPI_5_0_DWORD, XIAOMI_PAD8_UART_BASE
    },
    .AddressSize = XIAOMI_PAD8_UART_SIZE,
    .Name = "\\_SB.URT0"
  }
};
