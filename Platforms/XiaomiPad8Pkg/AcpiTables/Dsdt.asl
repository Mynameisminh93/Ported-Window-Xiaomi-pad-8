/*
 * DSDT for the Xiaomi Pad 8 (SM8735).
 *
 * Every _CRS / _HID below is a placeholder. Replace the addresses and
 * interrupt numbers with values read from dumps/iomem.txt and dumps/fdt.dts.
 */

DefinitionBlock (
    "Dsdt.aml",
    "DSDT",
    0x06,
    "XIAOMI",
    "PAD8SM87",
    0x00000001
    )
{
    Scope (\_SB)
    {
        Device (UFS0)
        {
            Name (_HID, "QCOM0A10")
            Name (_UID, 0)
            Name (_CCA, 0)
            Method (_STA, 0, NotSerialized) { Return (0x0F) }
            Method (_CRS, 0, Serialized)
            {
                Name (RBUF, ResourceTemplate ()
                {
                    Memory32Fixed (ReadWrite, 0x00000000, 0x00010000)
                    Interrupt (ResourceConsumer, Level, ActiveHigh, Exclusive) { 0x00000000 }
                })
                Return (RBUF)
            }
        }

        Device (XHC0)
        {
            Name (_HID, "QCOM0A11")
            Name (_UID, 0)
            Name (_CCA, 0)
            Method (_STA, 0, NotSerialized) { Return (0x0F) }
            Method (_CRS, 0, Serialized)
            {
                Name (RBUF, ResourceTemplate ()
                {
                    Memory32Fixed (ReadWrite, 0x00000000, 0x00100000)
                    Interrupt (ResourceConsumer, Level, ActiveHigh, Exclusive) { 0x00000000 }
                })
                Return (RBUF)
            }
        }

        Device (URT0)
        {
            Name (_HID, "QCOM0A12")
            Name (_UID, 0)
            Method (_STA, 0, NotSerialized) { Return (0x0F) }
            Method (_CRS, 0, Serialized)
            {
                Name (RBUF, ResourceTemplate ()
                {
                    Memory32Fixed (ReadWrite, 0x00000000, 0x00001000)
                    Interrupt (ResourceConsumer, Level, ActiveHigh, Exclusive) { 0x00000000 }
                })
                Return (RBUF)
            }
        }

        Device (PWRB)
        {
            Name (_HID, EisaId ("PNP0C0C"))
            Method (_STA, 0, NotSerialized) { Return (0x0F) }
        }
    }
}
