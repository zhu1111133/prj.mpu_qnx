#!/usr/bin/env python3
"""
Flash Image Comparator  –  NOR & eMMC
--------------------------------------
Parses a Flashcontainer XML descriptor to extract each SESSION's:
  - Build artefact filename
  - TARGET-START-ADR / TARGET-END-ADR
  - Device type  (NOR → byte addresses | eMMC → 512-byte sector addresses)
  - Expected MD5SUM

For every session it:
  1. Reads the slice from the combined flash image at the computed byte offset.
  2. Reads the individual .img file.
  3. Compares the slice vs the individual file (full-slice + file-portion).
  4. Cross-checks against the MD5SUM declared in the XML.

Supported combined flash images:
  NOR   – nor_flash.img       (XML addresses are byte offsets)
  eMMC  – emmc_flash.dataio   (XML addresses are 512-byte LBA sector numbers)

Device type is auto-detected from the <Device> tag in the XML.
All reads are seek-based and streaming – the combined image is never fully loaded.

Usage:
    python3 compare_nor_emmc_flash_container.py <xml> <flash_image> [--dir <img_dir>]

Examples:
    python3 compare_nor_emmc_flash_container.py Flashcontainer_32MB_NOR.xml nor_flash.img
    python3 compare_nor_emmc_flash_container.py Flashcontainer_8GB_EMMC.xml emmc_flash.dataio
    python3 compare_nor_emmc_flash_container.py /path/Flashcontainer.xml /path/flash.img --dir /path/imgs
"""

import argparse
import hashlib
import os
import sys
import xml.etree.ElementTree as ET

# ─────────────────────────────── constants ──────────────────────────────────

# Address unit → bytes multiplier per device type
SECTOR_SIZE = {
    "NOR":  1,    # NOR XML addresses are plain byte offsets
    "EMMC": 512,  # eMMC XML addresses are 512-byte LBA sector numbers
}

READ_CHUNK = 1 << 16   # 64 KiB streaming chunk size

# ─────────────────────────────── colours ────────────────────────────────────

RESET  = "\033[0m"
GREEN  = "\033[92m"
RED    = "\033[91m"
YELLOW = "\033[93m"
CYAN   = "\033[96m"
BOLD   = "\033[1m"

# ─────────────────────────────── helpers ────────────────────────────────────


def md5_of_file(path: str) -> str:
    """Stream-hash a whole file with MD5 (never fully loaded into RAM)."""
    h = hashlib.md5()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(READ_CHUNK), b""):
            h.update(chunk)
    return h.hexdigest()


def md5_of_flash_slice(flash_path: str, byte_offset: int, byte_length: int) -> str:
    """Seek to byte_offset in flash_path and stream-hash byte_length bytes."""
    h = hashlib.md5()
    remaining = byte_length
    with open(flash_path, "rb") as f:
        f.seek(byte_offset)
        while remaining > 0:
            chunk = f.read(min(READ_CHUNK, remaining))
            if not chunk:
                break
            h.update(chunk)
            remaining -= len(chunk)
    return h.hexdigest()


def read_flash_bytes(flash_path: str, byte_offset: int, n: int) -> bytes:
    """Read n bytes from flash_path at byte_offset."""
    with open(flash_path, "rb") as f:
        f.seek(byte_offset)
        return f.read(n)


def find_first_diff(flash_path: str, byte_offset: int,
                    file_path: str, compare_len: int) -> int | None:
    """
    Return the byte index (0-based, relative to the slice start) of the first
    difference between flash[byte_offset : byte_offset+compare_len] and file_path,
    or None if the two are identical up to compare_len bytes.
    Reads both sources in chunks to stay memory-efficient.
    """
    with open(flash_path, "rb") as fflash, open(file_path, "rb") as ffile:
        fflash.seek(byte_offset)
        pos = 0
        while pos < compare_len:
            n = min(READ_CHUNK, compare_len - pos)
            flash_chunk = fflash.read(n)
            file_chunk  = ffile.read(n)
            if not flash_chunk or not file_chunk:
                break
            for i, (fb, mb) in enumerate(zip(flash_chunk, file_chunk)):
                if fb != mb:
                    return pos + i
            pos += n
    return None


def resolve_img_file(img_dir: str, artefact_name: str) -> str | None:
    """Return full path for artefact_name; falls back to case-insensitive match."""
    exact = os.path.join(img_dir, artefact_name)
    if os.path.isfile(exact):
        return exact

    lower = artefact_name.lower()
    for entry in os.listdir(img_dir):
        if entry.lower() == lower and os.path.isfile(os.path.join(img_dir, entry)):
            return os.path.join(img_dir, entry)

    return None


# ─────────────────────────────── XML parsing ────────────────────────────────

def parse_xml(xml_path: str) -> tuple[list[dict], str]:
    """
    Parse the Flashcontainer XML and return (sessions, detected_device_type).
    detected_device_type is 'NOR' or 'EMMC' (uppercase), inferred from <Device> tags.
    """
    tree = ET.parse(xml_path)
    root = tree.getroot()

    sessions = []
    device_types: set[str] = set()

    for session in root.iter("SESSION"):
        name      = session.get("name", "<unnamed>")
        artefact  = (session.findtext("BUILD-ARTEFACT") or "").strip()
        start_str = (session.findtext("TARGET-START-ADR") or "0").strip()
        end_str   = (session.findtext("TARGET-END-ADR")   or "0").strip()
        xml_md5   = (session.findtext("MD5SUM")           or "").strip().lower()
        device    = (session.findtext("Device")           or "NOR").strip().upper()

        device_types.add(device)

        sessions.append({
            "name":     name,
            "artefact": artefact,
            "start":    int(start_str, 16),
            "end":      int(end_str,   16),
            "xml_md5":  xml_md5,
            "device":   device,
        })

    detected = "EMMC" if "EMMC" in device_types else "NOR"
    return sessions, detected


# ─────────────────────────────── core logic ─────────────────────────────────

def compare_sessions(flash_path: str, img_dir: str, sessions: list[dict],
                     sector_size: int, device_label: str) -> None:
    """Compare each XML session slice against the combined flash image."""

    flash_size  = os.path.getsize(flash_path)
    flash_label = "eMMC" if device_label == "EMMC" else "NOR"
    addr_unit   = "sectors" if sector_size > 1 else "bytes"

    print(f"\n{BOLD}{CYAN}Combined flash image : {flash_path}{RESET}")
    print(f"  Device type  : {flash_label}")
    print(f"  Sector size  : {sector_size} byte(s) per address unit  ({addr_unit})")
    print(f"  Image size   : {flash_size:,} bytes  ({flash_size / 1024 / 1024 / 1024:.3f} GB)\n")
    print("=" * 80)

    pass_count = fail_count = skip_count = 0

    for s in sessions:
        name      = s["name"]
        artefact  = s["artefact"]
        raw_start = s["start"]
        raw_end   = s["end"]
        xml_md5   = s["xml_md5"]

        # Convert address units → byte offsets
        byte_start  = raw_start * sector_size
        byte_end    = raw_end   * sector_size
        byte_length = byte_end - byte_start

        print(f"{BOLD}SESSION : {name}{RESET}")
        print(f"  Artefact     : {artefact}")
        if sector_size > 1:
            print(f"  Address      : 0x{raw_start:08X} → 0x{raw_end:08X}  ({addr_unit})")
            print(f"  Byte offset  : 0x{byte_start:012X} → 0x{byte_end:012X}  ({byte_length:,} bytes)")
        else:
            print(f"  Address      : 0x{byte_start:08X} → 0x{byte_end:08X}  ({byte_length:,} bytes)")

        # ── Boundary check ────────────────────────────────────────────────
        if byte_length <= 0 or byte_start >= flash_size or byte_end > flash_size:
            print(f"  {RED}SKIP  – byte range 0x{byte_start:X}–0x{byte_end:X} is outside "
                  f"combined image (size 0x{flash_size:X}){RESET}\n")
            skip_count += 1
            continue

        # ── MD5 of flash slice (streaming seek – no full image load) ──────
        slice_md5 = md5_of_flash_slice(flash_path, byte_start, byte_length)

        # ── Locate individual image file ──────────────────────────────────
        img_path = resolve_img_file(img_dir, artefact)
        if img_path is None:
            print(f"  {YELLOW}SKIP  – file not found: {artefact}{RESET}")
            print(f"  Slice MD5 : {slice_md5}")
            if xml_md5:
                ok     = slice_md5 == xml_md5
                colour = GREEN if ok else RED
                mark   = "✔ matches XML" if ok else "✘ MISMATCH with XML"
                print(f"  XML MD5   : {xml_md5}  {colour}[{mark}]{RESET}")
            print()
            skip_count += 1
            continue

        # ── Hash the individual file (streaming) ──────────────────────────
        img_size = os.path.getsize(img_path)
        img_md5  = md5_of_file(img_path)

        print(f"  File path    : {os.path.relpath(img_path, img_dir)}")
        print(f"  File size    : {img_size:,} bytes")

        # ── Size note ─────────────────────────────────────────────────────
        size_match = (img_size == byte_length)
        if not size_match and img_size < byte_length:
            print(f"  {YELLOW}NOTE – file ({img_size:,} B) < allocated region "
                  f"({byte_length:,} B) → region is padded beyond file content{RESET}")
        elif not size_match:
            print(f"  {YELLOW}WARNING – file ({img_size:,} B) is LARGER than allocated region "
                  f"({byte_length:,} B){RESET}")

        # ── Full-slice comparison ─────────────────────────────────────────
        print(f"\n  [Full-slice comparison  –  flash[0x{byte_start:X}:0x{byte_end:X}] vs file]")
        print(f"  Slice MD5 : {slice_md5}")
        print(f"  File MD5  : {img_md5}")

        full_match = (slice_md5 == img_md5)
        if full_match:
            print(f"  {GREEN}✔  Full slice  ↔  individual file   MATCH{RESET}")
        else:
            print(f"  {RED}✘  Full slice  ↔  individual file   MISMATCH{RESET}")
            if not size_match and img_size < byte_length:
                print(f"     (file occupies first {img_size:,} B of a padded region)")

        # ── File-portion comparison (when file < allocated region) ────────
        effective_match = full_match
        if not size_match and img_size < byte_length:
            prefix_md5   = md5_of_flash_slice(flash_path, byte_start, img_size)
            prefix_match = (prefix_md5 == img_md5)
            effective_match = prefix_match

            print(f"\n  [File-portion comparison  –  flash[0x{byte_start:X}:0x{byte_start + img_size:X}] vs file]")
            print(f"  Prefix MD5 : {prefix_md5}")
            print(f"  File MD5   : {img_md5}")
            if prefix_match:
                print(f"  {GREEN}✔  Prefix  ↔  individual file   MATCH "
                      f"(content correct; trailing padding differs){RESET}")
            else:
                print(f"  {RED}✘  Prefix  ↔  individual file   MISMATCH{RESET}")
                first_diff = find_first_diff(flash_path, byte_start, img_path, img_size)
                if first_diff is not None:
                    flash_byte = read_flash_bytes(flash_path, byte_start + first_diff, 1)[0]
                    with open(img_path, "rb") as ffile:
                        ffile.seek(first_diff)
                        file_byte = ffile.read(1)[0]
                    print(f"  First difference at offset 0x{first_diff:X} "
                          f"(flash=0x{flash_byte:02X}, file=0x{file_byte:02X})")

        elif not full_match:
            # Same size but content differs – find first differing byte
            first_diff = find_first_diff(flash_path, byte_start, img_path, byte_length)
            if first_diff is not None:
                flash_byte = read_flash_bytes(flash_path, byte_start + first_diff, 1)[0]
                with open(img_path, "rb") as ffile:
                    ffile.seek(first_diff)
                    file_byte = ffile.read(1)[0]
                print(f"  First difference at offset 0x{first_diff:X} "
                      f"(flash=0x{flash_byte:02X}, file=0x{file_byte:02X})")

        # ── XML MD5 cross-check ───────────────────────────────────────────
        if xml_md5:
            print(f"\n  [XML MD5 cross-check]")
            print(f"  XML MD5   : {xml_md5}")
            file_vs_xml  = (img_md5   == xml_md5)
            slice_vs_xml = (slice_md5 == xml_md5)
            for label, result in [("File  vs XML", file_vs_xml), ("Slice vs XML", slice_vs_xml)]:
                colour = GREEN if result else RED
                mark   = "✔" if result else "✘"
                status = "MATCH" if result else "MISMATCH"
                print(f"  {colour}{mark}  {label:<18} {status}{RESET}")

        # ── Tally ─────────────────────────────────────────────────────────
        if effective_match:
            pass_count += 1
        else:
            fail_count += 1

        print()

    # ── Summary ───────────────────────────────────────────────────────────
    print("=" * 80)
    print(f"{BOLD}SUMMARY{RESET}")
    print(f"  Total sessions : {len(sessions)}")
    print(f"  {GREEN}PASS           : {pass_count}{RESET}")
    print(f"  {RED}FAIL           : {fail_count}{RESET}")
    print(f"  {YELLOW}SKIP (no file) : {skip_count}{RESET}")

    if fail_count == 0 and skip_count == 0 and pass_count > 0:
        print(f"\n{GREEN}{BOLD}All verified sessions match! ✔{RESET}")
    else:
        if fail_count > 0:
            print(f"\n{RED}{BOLD}One or more sessions FAILED! ✘{RESET}")
        if skip_count > 0:
            print(f"\n{YELLOW}{BOLD}One or more sessions were SKIPPED! ✘{RESET}")
        sys.exit(1)


# ─────────────────────────────── entry point ────────────────────────────────

def main() -> None:
    parser = argparse.ArgumentParser(
        description=(
            "Flash Image Comparator – NOR & eMMC\n\n"
            "Compare individual image files against slices of a combined flash image\n"
            "using address information from a Flashcontainer XML descriptor.\n\n"
            "Device type is auto-detected from the <Device> tag in the XML:\n"
            "  NOR   – XML addresses are byte offsets\n"
            "  eMMC  – XML addresses are 512-byte LBA sector numbers\n\n"
            "Examples:\n"
            "  python3 compare_nor_emmc_flash_container.py Flashcontainer_32MB_NOR.xml nor_flash.img\n"
            "  python3 compare_nor_emmc_flash_container.py Flashcontainer_8GB_EMMC.xml emmc_flash.dataio\n"
            "  python3 compare_nor_emmc_flash_container.py /path/Flashcontainer.xml /path/flash.img --dir /path/imgs"
        ),
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.add_argument(
        "xml",
        help="Path to the Flashcontainer XML descriptor",
    )
    parser.add_argument(
        "flash",
        help="Path to the combined flash image (nor_flash.img / emmc_flash.dataio)",
    )
    parser.add_argument(
        "--dir",
        default=None,
        help="Directory containing individual .img files "
             "(default: directory of the flash image argument)",
    )
    args = parser.parse_args()

    args.xml   = os.path.abspath(args.xml)
    args.flash = os.path.abspath(args.flash)
    if args.dir is None:
        args.dir = os.path.dirname(args.flash)
    args.dir = os.path.abspath(args.dir)

    for label, path in [("XML", args.xml), ("Flash image", args.flash), ("IMG dir", args.dir)]:
        if not os.path.exists(path):
            print(f"{RED}ERROR – {label} not found: {path}{RESET}", file=sys.stderr)
            sys.exit(1)

    sessions, detected_device = parse_xml(args.xml)
    sector_size = SECTOR_SIZE.get(detected_device, 1)

    print(f"{BOLD}Flash Image Comparator{RESET}")
    print(f"  XML          : {args.xml}")
    print(f"  Flash image  : {args.flash}")
    print(f"  IMG dir      : {args.dir}")
    print(f"  Sessions     : {len(sessions)} found in XML")
    print(f"  Device type  : {detected_device}  (sector size = {sector_size} B/unit)")

    compare_sessions(args.flash, args.dir, sessions, sector_size, detected_device)


if __name__ == "__main__":
    main()
