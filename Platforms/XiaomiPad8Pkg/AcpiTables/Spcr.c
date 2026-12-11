/** @file
  SPCR for the debug UART. InterfaceType is a TODO: Qualcomm GENI UARTs are
  not PL011; confirm against the Windows QcUart binding before relying on it.

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#include "AcpiTables.h"

EFI_ACPI_SERIAL_PORT_CONSOLE_REDIRECTION_TABLE  Spcr = {
  .Header = PAD8_HDR (EFI_ACPI_6_3_SERIAL_PORT_CONSOLE_REDIRECTION_TABLE_SIGNATURE,
                      sizeof (EFI_ACPI_SERIAL_PORT_CONSOLE_REDIRECTION_TABLE),
                      EFI_ACPI_SERIAL_PORT_CONSOLE_REDIRECTION_TABLE_REVISION),
  .InterfaceType = EFI_ACPI_SERIAL_PORT_CONSOLE_REDIRECTION_TABLE_INTERFACE_TYPE_ARM_PL011_UART,
  .BaseAddress = {
    EFI_ACPI_5_0_SYSTEM_MEMORY, 32, 0, EFI_ACPI_5_0_DWORD, XIAOMI_PAD8_UART_BASE
  },
  .InterruptType = 0x08,          // bit 3: GSIV
  .GlobalSystemInterrupt = 0,     // TODO
  .BaudRate = 7,                  // 115200
  .Parity = 0,
  .StopBits = 1,
  .FlowControl = 0,
  .TerminalType = 3,              // VT-UTF8
  .PciDeviceId = 0xFFFF,
  .PciVendorId = 0xFFFF
};
