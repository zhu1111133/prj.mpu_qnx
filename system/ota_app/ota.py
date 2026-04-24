#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
ota.py — Replace tokens in AUTOSAR ARXML files.

Features
--------
- Replaces tokens (default: UpdateFG -> PlatformFG).
- Accepts files and/or directories; directories scanned recursively for *.arxml.
- Dry-run mode to preview changes.
- Optional .bak backups (enabled by default, disable with --no-backup).
- Optional whole-word replacement (use --whole-word to avoid touching substrings).
- Clear per-file report + final summary.
- Returns non-zero exit if any file I/O error occurred.

Usage examples
--------------
# Default (UpdateFG -> PlatformFG) on predefined files:
python ota.py

# Custom tokens:
python ota.py --old "PlatformFG" --new "UpdateFG"

# Explicit inputs + dry-run:
python ota.py --dry-run customers/ppj_fvg4

# Disable backups and force whole-word replacement:
python ota.py --no-backup --whole-word

Integrating with CMake
----------------------
Use:
  COMMAND ${Python3_EXECUTABLE} ${PROJ_ROOT}/ota.py --old "${_OTA_OLD}" --new "${_OTA_NEW}" --no-backup ${OTA_ARXML_INPUTS}
"""

import argparse
import sys
import re
from pathlib import Path
from typing import Iterable, Tuple

ARXML_GLOB = "**/*.arxml"

# Default ARXML inputs (you can edit if needed)
DEFAULT_INPUTS = [
    "../../customers/ppj_fvg4/vrte_cfg/j6b_single_machine/executable/ota_app/ota_client/Exe_OTAClient_ExecutionManifest.arxml",
    "../../customers/ppj_fvg4/vrte_cfg/j6b_single_machine/executable/ota_app/pkg_manager/Exe_PkgManager_ExecutionManifest.arxml",
    "../../customers/ppj_fvg4/vrte_cfg/j6b_single_machine/executable/ota_app/vpkg_manager/Exe_VpkgManager_ExecutionManifest.arxml",
]


def discover_arxml_paths(inputs: Iterable[str]) -> Iterable[Path]:
    """Yield unique ARXML file paths from provided inputs (files or directories)."""
    seen = set()
    for p in inputs:
        path = Path(p)
        if path.is_dir():
            for f in path.glob(ARXML_GLOB):
                if f.is_file():
                    rp = f.resolve()
                    if rp not in seen:
                        seen.add(rp)
                        yield rp
        elif path.is_file():
            if path.suffix.lower() == ".arxml":
                rp = path.resolve()
                if rp not in seen:
                    seen.add(rp)
                    yield rp
            else:
                print(f"[skip] Not an .arxml file: {path}", file=sys.stderr)
        else:
            print(f"[warn] Path not found: {path}", file=sys.stderr)


def _read_text_with_fallback(path: Path) -> Tuple[str, str]:
    """
    Read file with UTF-8, then common fallbacks.
    Returns (text, encoding). Raises on failure.
    """
    encodings = ("utf-8", "utf-8-sig", "latin-1", "cp1252")
    last_err = None
    for enc in encodings:
        try:
            return path.read_text(encoding=enc), enc
        except Exception as e:
            last_err = e
    raise last_err  # type: ignore[misc]


def replace_in_file(
    path: Path,
    old_tok: str,
    new_tok: str,
    dry_run: bool,
    backup: bool,
    whole_word: bool,
) -> Tuple[int, int]:
    """
    Replace old_tok -> new_tok in the given file.
    Returns (replacements_count, error_flag).
    """
    try:
        text, encoding = _read_text_with_fallback(path)
    except Exception as e:
        print(f"[error] Failed reading {path}: {e}", file=sys.stderr)
        return 0, 1

    if whole_word:
        # \b matches word boundary; escape tokens for literal match
        pattern = re.compile(rf"\b{re.escape(old_tok)}\b")
        new_text, count = pattern.subn(new_tok, text)
    else:
        count = text.count(old_tok)
        new_text = text.replace(old_tok, new_tok) if count else text

    if count == 0:
        return 0, 0

    if not dry_run:
        try:
            if backup:
                bak = path.with_suffix(path.suffix + ".bak")
                if not bak.exists():
                    bak.write_text(text, encoding=encoding)
            path.write_text(new_text, encoding=encoding)
        except Exception as e:
            print(f"[error] Failed writing {path}: {e}", file=sys.stderr)
            return 0, 1

    return count, 0


def parse_args() -> argparse.Namespace:
    p = argparse.ArgumentParser(
        description="Replace tokens in ARXML files (default: UpdateFG -> PlatformFG)."
    )
    p.add_argument(
        "inputs",
        nargs="*",
        help="ARXML file(s) and/or directories to scan recursively. "
             "If omitted, built-in default file list is used.",
    )
    p.add_argument("--old", default="UpdateFG", help='Token to replace (default: "UpdateFG").')
    p.add_argument("--new", default="PlatformFG", help='Replacement token (default: "PlatformFG").')
    p.add_argument("--dry-run", action="store_true", help="Preview changes without modifying files.")
    p.add_argument("--no-backup", action="store_true", help="Do not create .bak backups.")
    p.add_argument(
        "--whole-word",
        action="store_true",
        help="Replace whole words only (avoids changing substrings).",
    )
    return p.parse_args()


def main() -> int:
    args = parse_args()

    # Default inputs if none provided
    inputs = args.inputs if args.inputs else DEFAULT_INPUTS

    files = list(discover_arxml_paths(inputs))
    if not files:
        print("[info] No ARXML files found in the given inputs.", file=sys.stderr)
        return 0  # Not an error; nothing to do.

    total_files = 0
    total_repl = 0
    errors = 0

    for f in sorted(files):
        count, err = replace_in_file(
            f,
            old_tok=args.old,
            new_tok=args.new,
            dry_run=args.dry_run,
            backup=not args.no_backup,
            whole_word=args.whole_word,
        )
        errors += err
        if count > 0:
            total_files += 1
            total_repl += count
            action = "would change" if args.dry_run else "changed"
            print(f"[{action}] {f}  (replacements: {count})")
        else:
            print(f"[skip] {f} (no occurrences)")

    # Summary
    mode = "DRY-RUN" if args.dry_run else "Done"
    print(f"\n[summary] {mode}: {total_files} file(s), {total_repl} replacement(s).")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())