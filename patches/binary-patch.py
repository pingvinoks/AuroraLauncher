#!/usr/bin/env python3
"""
Aurora Launcher binary patcher (macOS, Freesm Launcher 2.3.2, fat x86_64+arm64).

Applies, in order:
  1. Horizontal instance toolbar (Qt::Horizontal = 1) instead of forced Vertical.
  2. Compact instance icon: 160x80 -> 64x32, minHeight 80 -> 32.
  3. Rebrand strings (all replacements are length-preserving).
  4. Restore original GPL copyright notices verbatim.

Usage:
  python3 binary-patch.py /path/to/freesmlauncher
"""
import sys
from pathlib import Path


def replace(data: bytearray, old: str, new: str, label: str) -> int:
    """Replace equal-length strings in every encoding found in the Mach-O."""
    count = 0
    for enc in ("ascii", "utf-16-le"):
        a, b = old.encode(enc), new.encode(enc)
        if len(a) != len(b):
            raise ValueError(f"length mismatch: {label} [{enc}]")
        i = 0
        while True:
            i = data.find(a, i)
            if i < 0:
                break
            data[i:i + len(b)] = b
            i += len(b)
            count += 1
    print(f"{label}: {count}")
    return count


def restore_upstream_endpoints(data: bytearray) -> None:
    """Keep endpoints that must keep working after rebranding.

    - ELYBY_CLIENT_ID shares its string literal with LAUNCHER_APP_BINARY_NAME
      (identical constants are merged by the linker). Ely.by only accepts the
      registered client id, so the standalone literal must stay "freesmlauncher".
    - The metadata mirror host must stay meta.freesmlauncher.org.
    """
    old = b"auroralauncher"
    new = b"freesmlauncher"
    i = 0
    literals = 0
    while True:
        i = data.find(old, i)
        if i < 0:
            break
        if i > 0 and data[i - 1] == 0 and data[i + len(old)] == 0:
            data[i:i + len(old)] = new
            literals += 1
        i += len(old)
    print(f"upstream literals restored: {literals}")
    replace(data, "meta.auroralauncher.org", "meta.freesmlauncher.org", "meta host")


def replace_logo(data: bytearray, svg_path) -> bytearray:
    """Swap the upstream logo artwork for original Aurora art (same byte length)."""
    import re
    new = Path(svg_path).read_bytes()
    pat = re.compile(rb"<svg[^>]*>\s*<title>Aurora Launcher Logo</title>.*?</svg>", re.S)
    out = bytearray()
    pos = 0
    count = 0
    for m in pat.finditer(bytes(data)):
        if len(m.group()) != len(new):
            raise ValueError(f"logo block length mismatch: {len(m.group())} != {len(new)}")
        out += data[pos:m.start()]
        out += new
        pos = m.end()
        count += 1
    out += data[pos:]
    print(f"logo blocks replaced: {count}")
    return out


def disable_news(data: bytearray) -> None:
    """Point the RSS URL at a closed local port; the cached feed is empty."""
    old = "https://auroralauncher.org/feed"
    new = "http://127.0.0.1:9/feed"
    total = 0
    for enc in ("ascii", "utf-16-le"):
        a = old.encode(enc)
        b = new.encode(enc) + bytes(len(a) - len(new.encode(enc)))
        i = 0
        while True:
            i = data.find(a, i)
            if i < 0:
                break
            data[i:i + len(b)] = b
            i += len(b)
            total += 1
    print(f"news feed disabled: {total}")


def main() -> None:
    if len(sys.argv) != 2:
        raise SystemExit("usage: binary-patch.py <freesmlauncher binary>")
    path = Path(sys.argv[1])
    data = bytearray(path.read_bytes())

    # 1. MainWindow.cpp: setOrientation(Qt::Vertical) -> Qt::Horizontal
    for off, val in ((0x82740D, 0x01), (0x1E34B14, 0x21)):
        print(f"orientation @{off:#x}: {data[off]:#x} -> {val:#x}")
        data[off] = val

    # 2. LabeledToolButton::resetIcon: 160x80 -> 64x32, minHeight 80 -> 32
    for off, val in (
        (0xAF7B70, bytes.fromhex("48b84000000020000000")),
        (0xAF7BB0, bytes.fromhex("3d40000000")),
        (0xAF7BB5, bytes.fromhex("b940000000")),
        (0xAF7BC0, bytes.fromhex("c745e420000000")),
        (0xAF7BF0, bytes.fromhex("be20000000")),
        (0xBE29C8, struct_float32(32.0)),
        (0x20C0838, bytes.fromhex("0844a852")),
        (0x20C0848, bytes.fromhex("09088052")),
        (0x20C084C, bytes.fromhex("1f810171")),
        (0x20C0854, bytes.fromhex("09048052")),
        (0x20C0884, bytes.fromhex("01048052")),
    ):
        data[off:off + len(val)] = val

    # 3. Rebrand (identical byte lengths, so no offset shift)
    replace(data, "Freesm Launcher", "Aurora Launcher", "display name")
    replace(data, "FreesmLauncher", "AuroraLauncher", "application/data dir")
    replace(data, "freesmlauncher", "auroralauncher", "binary/config/URL scheme")
    replace(data, "FREESMLAUNCHER", "AURORALAUNCHER", "env prefix")

    # 4. Disable news: never contact a third-party feed. Equal-length + NUL padding.
    disable_news(data)

    # 5. Keep Ely.by client id and the metadata mirror pointing upstream.
    restore_upstream_endpoints(data)

    # 6. Replace upstream logo artwork with the original Aurora logo (same length).
    data = replace_logo(data, Path(__file__).resolve().parent / "aurora-logo.svg")

    # 7. GPL: keep the original copyright holders' notices verbatim
    replace(data, "Aurora Launcher Contributors", "Freesm Launcher Contributors", "copyright")

    path.write_bytes(data)
    print("patched:", path)


def struct_float32(value: float) -> bytes:
    import struct
    return struct.pack("<f", value)


if __name__ == "__main__":
    main()
