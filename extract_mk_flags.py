#!/usr/bin/env python3
import re
import shlex
import argparse
from pathlib import Path

# ---------------------------
# Helpers: join Makefile line continuations ending with '\'
# ---------------------------
def join_continuations(lines):
    out = []
    buf = ""
    for line in lines:
        raw = line.rstrip("\n")
        if buf:
            raw = raw.lstrip()
            buf += " " + raw
        else:
            buf = raw

        if buf.rstrip().endswith("\\"):
            buf = buf.rstrip()
            buf = buf[:-1].rstrip()
            continue

        out.append(buf)
        buf = ""
    if buf:
        out.append(buf)
    return out

def read_logical_lines(p: Path):
    try:
        txt = p.read_text(encoding="utf-8", errors="ignore").splitlines(True)
    except Exception:
        return []
    return join_continuations(txt)

def banner(name, width=90):
    if len(name) + 2 >= width:
        return "=" * width
    return name.center(width, "=")

def rhs_without_from_annotation(line: str) -> str:
    """
    We add '    # from <file>' in extract.txt to indicate origin.
    For parsing unique flags, remove ONLY that annotation.
    This does NOT strip real Makefile comments.
    """
    return line.split("    # from ", 1)[0].rstrip()

def rhs_before_inline_comment_for_refscan(rhs: str) -> str:
    """
    For scanning $(VAR) references inside flag RHS:
    ignore trailing inline comments so comment text doesn't add fake $(VAR).
    This does NOT affect printing.
    """
    return rhs.split("#", 1)[0].strip()

# ---------------------------
# Regex patterns
# ---------------------------
RE_ASSIGN = re.compile(r'^\s*([A-Za-z_][A-Za-z0-9_]*)\s*([:+?]?=|\+=)\s*(.*)$')
RE_COMMENTED_ASSIGN = re.compile(r'^\s*#\s*([A-Za-z_][A-Za-z0-9_]*)\s*([:+?]?=|\+=)\s*(.*)$')

# Targets: CCFLAGS, CCFLAGS_*, LDFLAGS, LDFLAGS_*
FLAGVAR = r'(?:CCFLAGS|LDFLAGS)(?:_[A-Za-z0-9_]+)?'
RE_FLAGLINE = re.compile(r'^\s*(' + FLAGVAR + r')\s*\+=\s*(.*)$')
RE_COMMENTED_FLAGLINE = re.compile(r'^\s*#\s*(' + FLAGVAR + r')\s*\+=\s*(.*)$')

RE_VARREF = re.compile(
    r'\$\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)|\$\{\s*([A-Za-z_][A-Za-z0-9_]*)\s*\}'
)

RE_INCLUDE = re.compile(r'^\s*(-?s?include)\s+(.+?)\s*$')  # include, -include, sinclude

def resolve_include_targets(include_rhs: str, base_dir: Path):
    """
    Resolve literal include targets only.
    For include path resolution, ignore comment part, otherwise it tries to open 'file.mk # comment' as a filename.
    """
    rhs_for_paths = include_rhs.split("#", 1)[0].strip()
    if not rhs_for_paths:
        return []

    tokens = rhs_for_paths.split()
    targets = []
    for t in tokens:
        if "$" in t:
            continue  # dynamic include; not evaluated here
        t = t.strip('"').strip("'")
        inc = Path(t)
        if not inc.is_absolute():
            inc = (base_dir / inc).resolve()
        targets.append(inc)
    return targets

# ---------------------------
# Collector: per file + literal includes
# ---------------------------
def collect_definitions(file_path: Path, follow_includes=True, max_depth=8):
    visited = set()

    # flag lines: flagvar -> [ "FLAGVAR += ..." ]
    flag_lines = {}
    commented_flag_lines = {}

    # referenced vars from all flag lines
    referenced_vars = set()

    # variable definitions: var -> [ "VAR op val    # from ..." ]
    defs = {}
    commented_defs = {}

    def add_def(target_dict, var, op, val, origin, keep_hash=False):
        if keep_hash:
            line = f"#{var} {op} {val}".rstrip()
        else:
            line = f"{var} {op} {val}".rstrip()
        target_dict.setdefault(var, []).append(f"{line}    # from {origin}")

    def add_flag_line(target_dict, flagvar, val, origin, commented=False):
        if commented:
            line = f"#{flagvar} += {val}".rstrip()
        else:
            line = f"{flagvar} += {val}".rstrip()
        target_dict.setdefault(flagvar, []).append(f"{line}    # from {origin}")

        # For $(VAR) reference extraction, ignore inline comments in RHS so comment doesn't add fake refs
        parse_val = rhs_before_inline_comment_for_refscan(val)
        for a, b in RE_VARREF.findall(parse_val):
            referenced_vars.add(a or b)

    def parse_one(p: Path, depth: int):
        if depth > max_depth:
            return
        rp = str(p.resolve())
        if rp in visited:
            return
        visited.add(rp)

        lines = read_logical_lines(p)
        base_dir = p.parent

        for line in lines:
            if not line.strip():
                continue

            # includes (literal only)
            m_inc = RE_INCLUDE.match(line)
            if follow_includes and m_inc:
                rhs = m_inc.group(2)
                for incp in resolve_include_targets(rhs, base_dir):
                    if incp.exists():
                        parse_one(incp, depth + 1)
                continue

            # commented flag lines
            m_cfl = RE_COMMENTED_FLAGLINE.match(line)
            if m_cfl:
                flagvar, val = m_cfl.group(1), m_cfl.group(2).rstrip()
                add_flag_line(commented_flag_lines, flagvar, val, p.name, commented=True)
                continue

            # active flag lines
            m_fl = RE_FLAGLINE.match(line)
            if m_fl:
                flagvar, val = m_fl.group(1), m_fl.group(2).rstrip()
                add_flag_line(flag_lines, flagvar, val, p.name, commented=False)
                continue

            # commented assignments (e.g. #DEBUG_SET = -D...)
            m_cas = RE_COMMENTED_ASSIGN.match(line)
            if m_cas:
                var, op, val = m_cas.group(1), m_cas.group(2), m_cas.group(3).rstrip()
                add_def(commented_defs, var, op, val, p.name, keep_hash=True)
                continue

            # active assignments
            m_as = RE_ASSIGN.match(line)
            if m_as:
                var, op, val = m_as.group(1), m_as.group(2), m_as.group(3).rstrip()
                add_def(defs, var, op, val, p.name, keep_hash=False)

    parse_one(file_path.resolve(), 0)
    return flag_lines, commented_flag_lines, referenced_vars, defs, commented_defs

# ---------------------------
# Write extract.txt
# ---------------------------
def write_extract(root: Path, extract_path: Path, follow_includes=True, max_depth=8,
                  show_commented_flags=False, show_all_defs=False):
    with extract_path.open("w", encoding="utf-8", errors="ignore") as out:
        files = list(root.rglob("*.mk")) + list(root.rglob("Makefile"))
        for mk in files:
            flag_lines, commented_flag_lines, ref_vars, defs, commented_defs = collect_definitions(
                mk, follow_includes=follow_includes, max_depth=max_depth
            )

            has_any_flags = bool(flag_lines) or (show_commented_flags and bool(commented_flag_lines))
            if not has_any_flags:
                continue

            module = mk.parent.name or mk.name
            out.write(f"{mk.as_posix()}\n")
            out.write(banner(module) + "\n")

            # Active flag lines
            if flag_lines:
                out.write("Flag lines:\n")
                for fv in sorted(flag_lines.keys()):
                    for line in flag_lines[fv]:
                        out.write(line + "\n")

            # Commented flag lines (optional)
            if show_commented_flags and commented_flag_lines:
                out.write("\nCommented-out flag lines:\n")
                for fv in sorted(commented_flag_lines.keys()):
                    for line in commented_flag_lines[fv]:
                        out.write(line + "\n")

            # Variables to resolve
            vars_to_print = sorted((defs.keys() | commented_defs.keys())) if show_all_defs else sorted(ref_vars)
            if vars_to_print:
                out.write("\nResolved variable definitions (active + commented):\n")
                for v in vars_to_print:
                    out.write(f"\n[{v}]\n")
                    printed = False

                    if v in defs:
                        for dline in defs[v]:
                            out.write(dline + "\n")
                        printed = True

                    if v in commented_defs:
                        if printed:
                            out.write("---- commented-out definitions ----\n")
                        for cdline in commented_defs[v]:
                            out.write(cdline + "\n")
                        printed = True

                    if not printed:
                        out.write("NOT FOUND (in this file or resolvable literal includes)\n")

            out.write("\n")  # separator between files

# ---------------------------
# Extract unique '-' flags from extract.txt -> unique_flag.txt
# ---------------------------
# def extract_unique_flags(extract_path: Path, unique_path: Path):
#     unique = set()

#     with extract_path.open("r", encoding="utf-8", errors="ignore") as f:
#         for line in f:
#             s = line.rstrip("\n")
#             if not s.strip():
#                 continue

#             # Skip banners/headers/path/module blocks
#             t = s.strip()
#             if set(t) <= {"="}:
#                 continue
#             if t.endswith(".mk"):
#                 continue
#             if t.startswith("Flag lines:") or t.startswith("Commented-out flag lines:") or t.startswith("Resolved variable definitions"):
#                 continue
#             if t.startswith("[") and t.endswith("]"):
#                 continue
#             if t.startswith("----"):
#                 continue

#             # Remove only our origin annotation for parsing
#             s_parse = rhs_without_from_annotation(s)

#             # Now extract tokens safely (keeps quoted stuff together)
#             # Do NOT strip makefile comments globally; but for unique flags,
#             # it's OK to ignore trailing inline comment to avoid picking words after '#'.
#             rhs = s_parse.split("#", 1)[0].strip()
#             if not rhs:
#                 continue

#             try:
#                 tokens = shlex.split(rhs, posix=True)
#             except ValueError:
#                 tokens = rhs.split()

#             for tok in tokens:
#                 if tok.startswith("-"):
#                     unique.add(tok)

#     with unique_path.open("w", encoding="utf-8", errors="ignore") as out:
#         for flag in sorted(unique):
#             out.write(flag + "\n")

#     return len(unique)

# ---------------------------
# Main
# ---------------------------
def main():
    ap = argparse.ArgumentParser(
        description="Generate extract.txt (flags + resolved vars) and unique_flag.txt (unique '-' flags)."
    )
    ap.add_argument("root", nargs="?", default="chipcode/j6b_sdk",
                    help="Root folder to traverse (default: chipcode/j6b_sdk)")
    ap.add_argument("--extract", default="extract.txt",
                    help="Output report file (default: extract.txt)")
    ap.add_argument("--unique", default="unique_flag.txt",
                    help="Output unique flags file (default: unique_flag.txt)")
    ap.add_argument("--no-includes", action="store_true",
                    help="Do not follow literal include/-include/sinclude lines")
    ap.add_argument("--max-depth", type=int, default=8,
                    help="Max include recursion depth (default: 8)")
    ap.add_argument("--show-commented-flags", action="store_true",
                    help="Also print commented-out flag lines (#CCFLAGS += / #LDFLAGS +=).")
    ap.add_argument("--show-all-defs", action="store_true",
                    help="Resolve/print ALL vars discovered (not only vars referenced by flags).")
    args = ap.parse_args()

    root = Path(args.root)
    if not root.exists():
        print(f"Root not found: {root}")
        return

    extract_path = Path(args.extract)
    unique_path = Path(args.unique)

    follow_includes = not args.no_includes

    # 1) write extract.txt
    write_extract(
        root=root,
        extract_path=extract_path,
        follow_includes=follow_includes,
        max_depth=args.max_depth,
        show_commented_flags=args.show_commented_flags,
        show_all_defs=args.show_all_defs,
    )

    # 2) extract unique '-' flags
    #count = extract_unique_flags(extract_path, unique_path)

    print(f"Wrote: {extract_path}")

if __name__ == "__main__":
    main()
