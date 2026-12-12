#!/usr/bin/env python3
"""Static repository checks for known Xiaomi Pad 8 bring-up limitations.

These checks prevent source-derived guesses and incomplete drivers from being
mistaken for validated hardware support. They do not emulate or test hardware.
"""
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]

def read(relative: str) -> str:
    path = ROOT / relative
    if not path.is_file():
        raise AssertionError(f"required project file is missing: {relative}")
    return path.read_text(encoding="utf-8")

def require(condition: bool, message: str) -> None:
    if not condition:
        raise AssertionError(message)

def main() -> int:
    config = read("devices/xiaomi-pad8/config.yaml")
    status = read("guide/English/status.md")
    hardware = read("guide/English/hardware-values.md")
    readme = read("README.md")
    ufs = read("Platforms/XiaomiPad8Pkg/Drivers/XiaomiPad8UfsDxe/XiaomiPad8UfsDxe.c")
    usb = read("Platforms/XiaomiPad8Pkg/Drivers/XiaomiPad8UsbDxe/XiaomiPad8UsbDxe.c")
    gop = read("Platforms/XiaomiPad8Pkg/Drivers/XiaomiPad8GopDxe/XiaomiPad8GopDxe.c")

    # Unknown hardware values must remain explicitly unknown until sourced.
    for marker in ("boot_header_version: TODO", "irq: TODO", "framebuffer: TODO"):
        require(marker in config, f"unknown hardware value must remain marked TODO: {marker}")

    # Source-derived hardware values must not be presented as physical validation.
    require("not" in config.lower() and "verified on hardware" in config.lower(), "device config must retain source-only warning")
    require("not from a running tablet" in hardware, "hardware notes must distinguish source from device validation")

    # User-facing readiness warnings must remain visible.
    require("Physical installation is not ready" in status, "status must say physical installation is not ready")
    require("Do not flash" in status, "status must warn against flashing")
    require("THIS PROJECT HAS NOT BEEN TESTED ON A PHYSICAL XIAOMI PAD 8" in readme,
            "README must retain the physical-device testing warning")

    # Do not let placeholder drivers silently look like functional implementations.
    require("stub" in ufs.lower() and "TODO" in ufs, "UFS driver must remain clearly identified as a stub")
    require("stub" in usb.lower() and "TODO" in usb, "USB driver must remain clearly identified as a stub")
    require("framebuffer not described yet" in gop, "GOP must fail closed when framebuffer data is unknown")

    # Catch accidental root-level copies of files that belong in structured folders.
    misplaced = ("XiaomiPad8.h", "AcpiTables.h", "Madt.c", "Gtdt.c", "Dsdt.asl",
                 "config.yaml", "hardware-values.md")
    found = [name for name in misplaced if (ROOT / name).exists()]
    require(not found, "misplaced root-level files found: " + ", ".join(found))

    print("Project contract checks passed.")
    print("Reminder: static checks do not prove physical Xiaomi Pad 8 compatibility.")
    return 0

if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except AssertionError as exc:
        print(f"CHECK FAILED: {exc}", file=sys.stderr)
        raise SystemExit(1)
