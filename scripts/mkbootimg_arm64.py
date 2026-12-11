#!/usr/bin/env python3
"""
mkbootimg_arm64.py - minimal Android boot.img v0-v4 packer / unpacker.

Primary purpose: take a stock boot.img, keep its header verbatim, and
replace the kernel payload with an EDK2 UEFI FD (the "fake kernel" trick
used by Renegade-style ports). Preserving the stock header exactly is what
makes ABL accept the result.

Usage:
  python3 mkbootimg_arm64.py --info dumps/boot_stock.img
  python3 mkbootimg_arm64.py --from-stock dumps/boot_stock.img \\
      --kernel build/XIAOMIPAD8_UEFI.fd --ramdisk /dev/null \\
      -o dumps/boot_uefi.img
  python3 mkbootimg_arm64.py --kernel k.bin --ramdisk r.cpio.gz \\
      --header-version 2 --page-size 2048 --cmdline "..." -o boot.img
"""
import argparse
import hashlib
import struct
import sys

MAGIC = b"ANDROID!"
PAGE_V3 = 4096


def align(n, a):
    return (n + a - 1) & ~(a - 1)


def u32(buf, off):
    return struct.unpack_from("<I", buf, off)[0]


def u64(buf, off):
    return struct.unpack_from("<Q", buf, off)[0]


def put_u32(buf, off, v):
    struct.pack_into("<I", buf, off, v)


def put_u64(buf, off, v):
    struct.pack_into("<Q", buf, off, v)


def pad_to(data, size):
    if len(data) % size == 0:
        return data
    return data + b"\x00" * (size - len(data) % size)


def read_file(path):
    if path is None:
        return b""
    if path == "/dev/null":
        return b""
    with open(path, "rb") as f:
        return f.read()


def parse(data):
    if len(data) < 48 or data[:8] != MAGIC:
        raise ValueError("not an Android boot image")
    version = u32(data, 40)
    if version in (0, 1, 2):
        return parse_v0_v2(data, version)
    if version in (3, 4):
        return parse_v3_v4(data, version)
    raise ValueError("unsupported boot header version %d" % version)


def parse_v0_v2(data, version):
    ps = u32(data, 36)
    h = {
        "header_version": version,
        "page_size": ps,
        "kernel_size": u32(data, 8),
        "kernel_addr": u32(data, 12),
        "ramdisk_size": u32(data, 16),
        "ramdisk_addr": u32(data, 20),
        "second_size": u32(data, 24),
        "second_addr": u32(data, 28),
        "tags_addr": u32(data, 32),
        "os_version": u32(data, 44),
        "name": data[48:64],
        "cmdline": data[64:576],
        "id": data[576:608],
        "extra_cmdline": data[608:1632],
        "recovery_dtbo_size": 0,
        "recovery_dtbo_offset": 0,
        "header_size": 0,
        "dtb_size": 0,
        "dtb_addr": 0,
    }
    off = 1632
    if version >= 1:
        h["recovery_dtbo_size"] = u32(data, off); off += 4
        h["recovery_dtbo_offset"] = u64(data, off); off += 8
        h["header_size"] = u32(data, off); off += 4
    if version >= 2:
        h["dtb_size"] = u32(data, off); off += 4
        h["dtb_addr"] = u64(data, off); off += 8

    cur = ps
    h["kernel"] = data[cur:cur + h["kernel_size"]];            cur = align(cur + h["kernel_size"], ps)
    h["ramdisk"] = data[cur:cur + h["ramdisk_size"]];          cur = align(cur + h["ramdisk_size"], ps)
    h["second"] = data[cur:cur + h["second_size"]];            cur = align(cur + h["second_size"], ps)
    if version >= 1:
        h["recovery_dtbo"] = data[cur:cur + h["recovery_dtbo_size"]]; cur = align(cur + h["recovery_dtbo_size"], ps)
    else:
        h["recovery_dtbo"] = b""
    if version >= 2:
        h["dtb"] = data[cur:cur + h["dtb_size"]]
    else:
        h["dtb"] = b""
    return h


def parse_v3_v4(data, version):
    h = {
        "header_version": version,
        "page_size": PAGE_V3,
        "kernel_size": u32(data, 8),
        "ramdisk_size": u32(data, 12),
        "os_version": u32(data, 16),
        "header_size": u32(data, 20),
        "cmdline": data[44:44 + 1536],
        "signature_size": u32(data, 1580) if version == 4 else 0,
    }
    cur = PAGE_V3
    h["kernel"] = data[cur:cur + h["kernel_size"]];            cur = align(cur + h["kernel_size"], PAGE_V3)
    h["ramdisk"] = data[cur:cur + h["ramdisk_size"]];          cur = align(cur + h["ramdisk_size"], PAGE_V3)
    if version == 4 and h["signature_size"] > 0:
        h["signature"] = data[cur:cur + h["signature_size"]]
    else:
        h["signature"] = b""
    return h


def build_v0_v2(h, kernel, ramdisk, second=b"", recovery_dtbo=b"", dtb=b""):
    ps = h["page_size"]
    header = bytearray(ps)
    header[:8] = MAGIC
    put_u32(header, 8, len(kernel))
    put_u32(header, 12, h["kernel_addr"])
    put_u32(header, 16, len(ramdisk))
    put_u32(header, 20, h["ramdisk_addr"])
    put_u32(header, 24, len(second))
    put_u32(header, 28, h["second_addr"])
    put_u32(header, 32, h["tags_addr"])
    put_u32(header, 36, ps)
    put_u32(header, 40, h["header_version"])
    put_u32(header, 44, h["os_version"])
    header[48:64] = h["name"][:16].ljust(16, b"\x00")
    header[64:576] = h["cmdline"][:512].ljust(512, b"\x00")
    header[608:1632] = h["extra_cmdline"][:1024].ljust(1024, b"\x00")
    off = 1632
    if h["header_version"] >= 1:
        put_u32(header, off, len(recovery_dtbo)); off += 4
        # offset depends on the NEW kernel/ramdisk/second sizes, not the stock ones
        dtbo_off = (ps + len(pad_to(kernel, ps)) + len(pad_to(ramdisk, ps)) +
                    len(pad_to(second, ps))) if recovery_dtbo else 0
        put_u64(header, off, dtbo_off); off += 8
        put_u32(header, off, h["header_size"]); off += 4
    if h["header_version"] >= 2:
        put_u32(header, off, len(dtb)); off += 4
        put_u64(header, off, h["dtb_addr"]); off += 8

    sha = hashlib.sha1()
    for part in (kernel, ramdisk, second):
        if part:
            sha.update(part)
            sha.update(struct.pack("<I", len(part)))
    header[576:596] = sha.digest()  # 20-byte SHA-1; slot is 32 bytes (do NOT resize the header)

    out = bytearray(header)
    out += pad_to(kernel, ps)
    out += pad_to(ramdisk, ps)
    out += pad_to(second, ps)
    if h["header_version"] >= 1:
        out += pad_to(recovery_dtbo, ps)
    if h["header_version"] >= 2:
        out += pad_to(dtb, ps)
    return bytes(out)


def build_v3_v4(h, kernel, ramdisk, signature=b""):
    header = bytearray(PAGE_V3)
    header[:8] = MAGIC
    put_u32(header, 8, len(kernel))
    put_u32(header, 12, len(ramdisk))
    put_u32(header, 16, h["os_version"])
    put_u32(header, 20, 1580 if h["header_version"] == 3 else 1584)
    put_u32(header, 40, h["header_version"])
    header[44:44 + 1536] = h["cmdline"][:1536].ljust(1536, b"\x00")
    if h["header_version"] == 4:
        put_u32(header, 1580, len(signature))

    out = bytearray(header)
    out += pad_to(kernel, PAGE_V3)
    out += pad_to(ramdisk, PAGE_V3)
    if h["header_version"] == 4 and len(signature) > 0:
        out += pad_to(signature, PAGE_V3)
    return bytes(out)


def main():
    ap = argparse.ArgumentParser(description="Android boot.img v0-v4 packer")
    ap.add_argument("--from-stock", metavar="IMG",
                    help="use this boot.img's header verbatim")
    ap.add_argument("--kernel", metavar="FILE")
    ap.add_argument("--ramdisk", metavar="FILE")
    ap.add_argument("--second", metavar="FILE")
    ap.add_argument("--dtb", metavar="FILE")
    ap.add_argument("--cmdline")
    ap.add_argument("--header-version", type=int, choices=range(0, 5))
    ap.add_argument("--page-size", type=int)
    ap.add_argument("--os-version", type=int)
    ap.add_argument("--name", type=str)
    ap.add_argument("-o", "--output", metavar="FILE")
    ap.add_argument("--info", action="store_true")
    ap.add_argument("--print-cmdline", action="store_true")
    args = ap.parse_args()

    if args.from_stock:
        stock = parse(open(args.from_stock, "rb").read())
    else:
        if args.header_version is None or args.page_size is None:
            ap.error("need --header-version and --page-size when not using --from-stock")
        stock = {
            "header_version": args.header_version,
            "page_size": args.page_size,
            "kernel_addr": 0x00080000,
            "ramdisk_addr": 0x01000000,
            "second_addr": 0x00f00000,
            "tags_addr": 0x00000100,
            "os_version": args.os_version or 0,
            "name": (args.name or "").encode(),
            "cmdline": (args.cmdline or "").encode(),
            "extra_cmdline": b"",
            "recovery_dtbo_offset": 0,
            "header_size": 0,
            "dtb_addr": 0x01f00000,
            "dtb": b"",
        }

    if args.print_cmdline:
        print(stock.get("cmdline", b"").split(b"\x00", 1)[0].decode("utf-8", "replace"))
        return 0

    if args.info:
        print("header_version : %d" % stock["header_version"])
        print("page_size      : %d" % stock["page_size"])
        print("kernel_size    : %d" % stock["kernel_size"])
        print("ramdisk_size   : %d" % stock["ramdisk_size"])
        if "kernel_addr" in stock:
            print("kernel_addr    : 0x%08x" % stock["kernel_addr"])
            print("ramdisk_addr   : 0x%08x" % stock["ramdisk_addr"])
            print("tags_addr      : 0x%08x" % stock["tags_addr"])
        print("cmdline        : %r" % stock.get("cmdline", b"")[:80])
        return 0

    if not args.output:
        ap.error("need -o/--output")
    if args.kernel is None:
        ap.error("need --kernel")

    kernel = read_file(args.kernel)
    ramdisk = read_file(args.ramdisk) if args.ramdisk else stock.get("ramdisk", b"")
    second = read_file(args.second) if args.second else stock.get("second", b"")
    dtb = read_file(args.dtb) if args.dtb else stock.get("dtb", b"")
    recovery_dtbo = stock.get("recovery_dtbo", b"")

    if args.cmdline is not None:
        stock["cmdline"] = args.cmdline.encode()

    v = stock["header_version"]
    if v in (0, 1, 2):
        img = build_v0_v2(stock, kernel, ramdisk, second, recovery_dtbo, dtb)
    else:
        img = build_v3_v4(stock, kernel, ramdisk, b"")  # stock boot_signature is invalid for a new kernel

    with open(args.output, "wb") as f:
        f.write(img)
    print("wrote %s (%d bytes, header v%d, page %d)" %
          (args.output, len(img), v, stock["page_size"]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
