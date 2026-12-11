# AcpiTables

The DSDT is written in ASL (`Dsdt.asl`) and compiled by `iasl`; the fixed
tables (FADT, FACS, MADT, GTDT, IORT, SPCR, DBG2, PPTT) are written as C
structs and installed at runtime by `XiaomiPad8AcpiDxe`.

## Install order

1. FACS
2. FADT
3. MADT
4. GTDT
5. IORT
6. SPCR
7. DBG2
8. PPTT
9. DSDT (last, so AcpiTableDxe patches FADT.Dsdt/XDsdt)

## Before this can boot Windows

Every `TODO` below is a field Windows actually reads. The most important:

- `Madt.c` - GICC MPIDR values must match the real CPU numbering.
- `Gtdt.c` - CNTCTLBase and CNTBase come from `/proc/iomem`.
- `Iort.c` - SMMU base and StreamID mappings come from the DTB.
- `Dsdt.asl` - every `_CRS` block needs real addresses.
