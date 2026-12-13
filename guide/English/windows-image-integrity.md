# Windows image integrity check

The repository includes a small offline SHA-256 verifier inspired by the
image-validation stage of the reference `woa-installer` project.

## What it does

- Reads a local image file in bounded 1 MiB chunks.
- Computes its SHA-256 digest.
- Compares the digest with a value supplied by the user.
- Returns a non-zero exit code if the file is missing, the digest is invalid,
  or the calculated digest does not match.

Example:

```bash
python3 scripts/verify_image.py /path/to/Windows_ARM64.iso --sha256 <64-hex-digest>
```

Obtain the expected digest from the image publisher or another trusted,
independent source. A digest copied from the same untrusted download location
does not establish authenticity.

## Important limitations

This is an integrity check only. It does **not**:

- identify or validate ARM64 architecture;
- verify a Microsoft signature or secure-boot trust chain;
- inspect WIM/ESD editions or drivers;
- generate or modify BCD;
- mount, write, repartition, or install anything;
- establish compatibility with Xiaomi Pad 8.

The script is intentionally read-only. Do not treat a matching digest as
permission to flash or install the image on the tablet. Physical boot and
recovery remain unverified; follow the project's hardware-readiness warnings.
