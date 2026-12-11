#!/usr/bin/env python3
"""
Convert a compiled .aml into a C header containing a UINT8 array.

Usage:
  python3 aml2carray.py Dsdt.aml DsdtAml > DsdtAml.h
"""
import sys


def main():
    if len(sys.argv) != 3:
        print("usage: aml2carray.py <input.aml> <array_name> > header.h",
              file=sys.stderr)
        return 2
    data = open(sys.argv[1], "rb").read()
    name = sys.argv[2]
    out = sys.stdout
    out.write("// Auto-generated from %s - do not edit\n" % sys.argv[1])
    out.write("#pragma once\n")
    out.write("#include <Uefi.h>\n\n")
    out.write("STATIC CONST UINT8 %s[] = {\n" % name)
    for i in range(0, len(data), 16):
        out.write("  " + ", ".join("0x%02X" % b for b in data[i:i + 16]) + ",\n")
    out.write("};\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
