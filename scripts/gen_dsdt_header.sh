#!/usr/bin/env bash
# Compile Platforms/XiaomiPad8Pkg/AcpiTables/Dsdt.asl to DsdtAml.h.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
root="$(cd "$here/.." && pwd)"
acpi="$root/Platforms/XiaomiPad8Pkg/AcpiTables"

if ! command -v iasl >/dev/null 2>&1; then
  echo "iasl not found; install the ACPI Component Architecture compiler" >&2
  exit 1
fi

cd "$acpi"
iasl -p Dsdt Dsdt.asl >/dev/null
python3 "$here/aml2carray.py" Dsdt.aml DsdtAml > DsdtAml.h
echo "Generated $acpi/DsdtAml.h"
