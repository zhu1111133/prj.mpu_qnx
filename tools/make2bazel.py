#!/usr/bin/env python3
"""
make2bazel.py - Convert Makefile-based projects to Bazel BUILD files.

A general-purpose tool that parses Makefiles to extract build information
and generates appropriate BUILD.bazel files.

Supports:
  - Standard GNU Makefile conventions (Makefile, common.mk, extra.mk, Makefile.in)
  - Recursive directory scanning
  - Multiple target types (binary, shared lib, static lib)
  - Source discovery from Makefile variables and filesystem
  - Include path, define, and library extraction
  - Kconfig dependency parsing (optional)

Usage:
  # Convert a single directory:
  python3 make2bazel.py /path/to/project

  # Convert recursively:
  python3 make2bazel.py /path/to/project --recursive

  # Dry-run (preview without writing):
  python3 make2bazel.py /path/to/project --dry-run

  # Verbose analysis:
  python3 make2bazel.py /path/to/project --verbose
"""

import argparse
import os
import re
import shlex
import subprocess
import sys
from pathlib import Path
import pathlib
from dataclasses import dataclass, field


# ═══════════════════════════════════════════════════════════════════════════════
# Registry of directories that are (or will be) Bazel packages in this run.
# Used instead of checking os.path.isfile(BUILD.bazel) on disk to ensure
# deterministic output regardless of pre-existing BUILD files.
_known_packages = set()  # absolute paths

def _is_bazel_package(abs_path):
    """Check if a directory is a Bazel package (has or will have a BUILD file)."""
    abs_path = os.path.normpath(abs_path)
    if abs_path in _known_packages:
        return True
    return (os.path.isfile(os.path.join(abs_path, "BUILD.bazel")) or
            os.path.isfile(os.path.join(abs_path, "BUILD")))

def _register_package(abs_path):
    """Register a directory as a Bazel package for this run."""
    _known_packages.add(os.path.normpath(abs_path))

# Data Model
# ═══════════════════════════════════════════════════════════════════════════════

@dataclass
class BuildTarget:
    """Represents a single build target extracted from a Makefile."""
    name: str = ""
    target_type: str = "library"  # library, binary, shared_library
    srcs: list = field(default_factory=list)
    hdrs: list = field(default_factory=list)
    includes: list = field(default_factory=list)
    defines: list = field(default_factory=list)
    copts: list = field(default_factory=list)
    linkopts: list = field(default_factory=list)
    libs: list = field(default_factory=list)
    deps: list = field(default_factory=list)
    exclude_srcs: list = field(default_factory=list)


# ═══════════════════════════════════════════════════════════════════════════════
# Makefile Parser
# ═══════════════════════════════════════════════════════════════════════════════

# Common variable names grouped by purpose
SRC_VARS = [
    'SRCS', 'SRC', 'SOURCES', 'SOURCE', 'CSRCS', 'CXXSRCS', 'CPPSRCS',
    'C_SRCS', 'CXX_SRCS', 'CPP_SRCS', 'OBJS', 'OBJ', 'OBJECTS',
    'C_FILES', 'CXX_FILES', 'CPP_FILES',
]
INC_VARS = [
    'INCLUDES', 'INCLUDE', 'INCS', 'INC', 'INCPATH', 'INCLUDE_DIRS',
    'EXTRA_INCVPATH', 'CPATH',
]
DEF_VARS = ['DEFINES', 'DEFS', 'CDEFINES', 'CPPDEFINES']
FLAG_VARS = ['CFLAGS', 'CXXFLAGS', 'CCFLAGS', 'CPPFLAGS', 'EXTRA_CFLAGS', 'CC_FLAGS', 'DEF_FLAGS']
LIB_VARS = ['LIBS', 'LDFLAGS', 'LDLIBS', 'EXTRA_LIBS', 'LINK_LIBS', 'LIBRARIES', 'LDADD']
NAME_VARS = ['NAME', 'TARGET', 'PROGRAM', 'BINARY', 'LIB_NAME', 'LIBNAME', 'MODULE_NAME', 'PROJECT', 'SONAME']
EXCLUDE_VARS = ['EXCLUDE_OBJS', 'EXCLUDE_SRCS', 'EXCLUDE_FILES', 'EXCLUDED']


def read_makefile(path):
    """Read a Makefile and join continuation lines."""
    text = Path(path).read_text(errors='replace') # Read with replacement to avoid decode errors
    text = re.sub(r'\\\n\s*', ' ', text)
    return text



def preprocess_ifdef(text):
    """Resolve ifdef/ifndef/else/endif blocks heuristically.

    For ifdef VAR: keep the ifdef-branch, discard else-branch (assume defined).
    For ifndef VAR: keep the else-branch, discard ifdef-branch (assume defined).
    Handles nested blocks by processing innermost first.
    """
    changed = True
    while changed:
        changed = False
        pat = re.compile(
            r'^[ \t]*(ifdef|ifndef)\s+\S+[^\n]*\n'
            r'((?:(?!ifdef|ifndef|endif).*\n)*?)'
            r'(?:^[ \t]*else[^\n]*\n'
            r'((?:(?!ifdef|ifndef|endif).*\n)*?))?'
            r'^[ \t]*endif[^\n]*\n?',
            re.MULTILINE
        )
        m = pat.search(text)
        if m:
            kind = m.group(1)
            block_a = m.group(2) or ''
            block_b = m.group(3) or ''
            if kind == 'ifdef':
                replacement = block_a
            else:
                replacement = block_b
            text = text[:m.start()] + replacement + text[m.end():]
            changed = True
    return text


def parse_var(text, varname):
    """Extract values assigned/appended to a Make variable."""
    values = []
    pattern = rf'^\s*{re.escape(varname)}\s*(?:\+|:|\?)?=\s*(.+)$' # Match VAR = value, VAR += value, VAR ?= value, VAR := value
    for m in re.finditer(pattern, text, re.M):
        raw = m.group(1).strip()
        raw = re.sub(r'\s*#.*$', '', raw)
        if raw and raw != f'$({varname})':
            values.extend(raw.split())
    return values


def parse_any_vars(text, var_list):
    """Try multiple variable names and return all values found."""
    results = []
    for var in var_list:
        results.extend(parse_var(text, var))
    return results


def extract_includes_from_flags(flags):
    """Extract -I<path> include paths from compiler flags."""
    includes = []
    i = 0
    while i < len(flags):
        flag = flags[i]
        if flag.startswith('-I'):
            path = flag[2:] if len(flag) > 2 else (flags[i+1] if i+1 < len(flags) else '') # Handle -I path or -I/path
            if path and not path.startswith('$'):
                includes.append(path)
            if len(flag) == 2: # Skip next token if -I is separate
                i += 1
        i += 1
    return includes


def extract_defines_from_flags(flags):
    """Extract -D<define> from compiler flags."""
    defines = []
    i = 0
    while i < len(flags):
        flag = flags[i]
        if flag == '-D' and i + 1 < len(flags):
            # Handle "-D NAME" with space
            d = flags[i + 1]
            if d and not d.startswith('$') and not d.startswith('-'):
                defines.append(d)
            i += 2
        elif flag.startswith('-D'):
            d = flag[2:]
            if d and not d.startswith('$'):
                defines.append(d)
            i += 1
        else:
            i += 1
    return defines


def extract_libs_from_flags(flags):
    """Extract -l<lib> from linker flags."""
    libs = []
    for flag in flags:
        if flag.startswith('-l') and len(flag) > 2:
            lib = flag[2:]
            if not lib.startswith('$'):
                libs.append(lib)
    return libs


def extract_copts_from_flags(flags):
    """Extract compiler flags that aren't -D, -I, -l, -L, or Make variables."""
    copts = []
    skip_next = False
    for i, flag in enumerate(flags):
        if skip_next:
            skip_next = False
            continue
        if flag.startswith('-D') or flag.startswith('-I'):
            if len(flag) == 2:
                skip_next = True
            continue
        if flag.startswith('-l') or flag.startswith('-L'):
            continue
        if flag.startswith('$(') or flag.startswith('${'):
            continue
        if flag in ('-shared', '-fPIC', '-c', '-o'):
            continue
        if flag.startswith('-'):
            copts.append(flag)
    return copts


def detect_target_type(text):
    """Detect whether the Makefile builds a library or binary."""
    if re.search(r'-shared|CFLAGS_DYNAMIC.*-shared|\.so\b.*:', text): # looks for shared library patterns like -shared flag or .so in target names
        return "shared_library"
    if re.search(r'\b(ar|AR)\s+(rcs|crs|rc)\b|\.a\b.*:.*\$\(OBJS\)', text): # looks for static library patterns like ar rcs libX.a $OBJS
        return "library"
    if re.search(r'\b(PROGRAM|BINARY|BIN)\s*[:+?]?=', text): # looks for variables that suggest a binary target like PROGRAM = foo or BINARY := bar
        return "binary"
    return "library"


def detect_target_name(text, dir_name):
    """Detect the target name from Makefile variables or directory name."""
    for var in NAME_VARS:
        vals = parse_var(text, var)
        if vals:
            name = vals[0]
            name = re.sub(r'^lib', '', name)
            name = re.sub(r'\.(so|a|dylib)(\.\d+)*$', '', name)
            if '$' not in name and name:
                return name
    # Fall back to directory name
    name = re.sub(r'^lib', '', dir_name)
    return name


def discover_sources_from_filesystem(comp_dir, src_dirs=None):
    """Discover source files from filesystem."""
    extensions = {'.c', '.cc', '.cpp', '.cxx', '.C'}
    sources = []
    comp_abs = os.path.abspath(comp_dir)

    if not src_dirs:
        src_dirs = ['.', 'src', 'source', 'sources']

    for src_dir in src_dirs:
        full_dir = os.path.join(comp_abs, src_dir) if not os.path.isabs(src_dir) else src_dir
        if not os.path.isdir(full_dir):
            continue
        for fname in sorted(os.listdir(full_dir)):
            _, ext = os.path.splitext(fname)
            if ext in extensions:
                rel = os.path.relpath(os.path.join(full_dir, fname), comp_abs)
                if rel not in sources:
                    sources.append(rel)
    return sources


def discover_headers(comp_dir):
    """Find header directories."""
    header_dirs = []
    comp_abs = os.path.abspath(comp_dir)
    for candidate in ['include', 'inc', 'hdr', 'headers', 'api']:
        if os.path.isdir(os.path.join(comp_abs, candidate)):
            header_dirs.append(candidate)
    return header_dirs


def resolve_wildcard(pattern, comp_dir):
    """Resolve $(wildcard ...) patterns."""
    import glob as globmod
    m = re.match(r'\$\(wildcard\s+(.+)\)', pattern)
    if m:
        pattern = m.group(1)
    base_dir = Path(comp_dir)
    matches = globmod.glob(str(base_dir / pattern))
    return [os.path.relpath(f, comp_dir) for f in sorted(matches)]


def parse_kconfig(path):
    """Parse Kconfig select statements for dependencies."""
    if not os.path.isfile(path):
        return []
    text = Path(path).read_text(errors='replace')
    deps = []
    for m in re.finditer(r'^\s*select\s+(\w+)', text, re.M):
        sym = m.group(1)
        if sym.startswith('HB_PKG_'):
            deps.append(sym.replace('HB_PKG_', '').lower())
    return deps


def resolve_kconfig_deps(target, comp_dir, ws_root):
    """Resolve raw Kconfig dep names to proper Bazel labels or drop them.

    Kconfig 'select HB_PKG_FOO_DEV' produces raw name 'foo_dev'.
    This function searches the workspace for a matching directory and
    converts it to a label like '//path/to/foo:foo_headers'.
    If the dep is already covered by an existing label, it is skipped.
    """
    resolved = []
    for dep in target.deps:
        # Already a proper Bazel label — keep as-is
        if dep.startswith('//') or dep.startswith(':'):
            resolved.append(dep)
            continue

        # Raw Kconfig name — try to resolve
        # Strip _dev suffix (dpkg packaging concept, not a real target)
        base = re.sub(r'_dev$', '', dep)
        # Try name variants: as-is, with hyphens, with lib prefix stripped
        variants = [base]
        if '_' in base:
            variants.append(base.replace('_', '-'))
        if base.startswith('lib'):
            variants.append(base[3:])

        # Search directories relative to the component
        search_roots = []
        # Sibling dirs (e.g. hbre/libefuse -> hbre/*)
        parent = os.path.dirname(comp_dir)
        if os.path.isdir(parent):
            search_roots.append(parent)
        # external/ sibling
        ext_dir = os.path.join(parent, '..', 'external')
        if os.path.isdir(ext_dir):
            search_roots.append(os.path.normpath(ext_dir))
        # Also search deeper (e.g. hbre/camsys/libvpf)
        grandparent = os.path.dirname(parent)
        if os.path.isdir(grandparent):
            search_roots.append(grandparent)

        label = None
        for variant in variants:
            for root in search_roots:
                # Direct child
                candidate = os.path.join(root, variant)
                if os.path.isdir(candidate):
                    rel = os.path.relpath(candidate, ws_root).replace(os.sep, '/')
                    pkg_name = os.path.basename(rel)
                    label = '//' + rel + ':' + pkg_name + '_headers'
                    break
                # Search one level deeper
                for sub in sorted(os.listdir(root)) if os.path.isdir(root) else []:
                    candidate = os.path.join(root, sub, variant)
                    if os.path.isdir(candidate):
                        rel = os.path.relpath(candidate, ws_root).replace(os.sep, '/')
                        pkg_name = os.path.basename(rel)
                        label = '//' + rel + ':' + pkg_name + '_headers'
                        break
                if label:
                    break
            if label:
                break

        if label:
            # Skip if already covered by an existing dep
            if label not in resolved:
                resolved.append(label)
        # else: unresolvable (external system lib like libssl) — silently drop

    target.deps = resolved


# ═══════════════════════════════════════════════════════════════════════════════
# Main Analysis
# ═══════════════════════════════════════════════════════════════════════════════

def find_makefiles(comp_dir):
    """Find all relevant Makefiles in a directory."""
    candidates = [
        'Makefile', 'makefile', 'GNUmakefile',
        'Makefile.qnx', 'Makefile.linux',
        'common.mk', 'extra.mk', 'Makefile.in',
    ]
    found = []
    for name in candidates:
        path = os.path.join(comp_dir, name)
        if os.path.isfile(path):
            found.append(path)
    return found


# QNX target uses ntoaarch64-gcc which lacks BSD-only typedefs (u_int8_t etc.)
# and gates many extensions behind _QNX_SOURCE. Map BSD type -> stdint.h type.
_QNX_BSD_TYPE_MAP = {
    'u_int8_t':  'uint8_t',
    'u_int16_t': 'uint16_t',
    'u_int32_t': 'uint32_t',
    'u_int64_t': 'uint64_t',
}
_QNX_TRIGGER_HEADERS = (
    'tee_client_api.h', 'sys/neutrino.h', 'sys/iofunc.h', 'sys/dispatch.h',
)
# Headers indicating QNX BSP (driver / kernel-helper) compilation.  Their
# definitions live under $QNX_TARGET/usr/include/devs/, which the toolchain
# wrapper only enables when this marker copt is present — otherwise the
# devs/sys/* headers would shadow libc's for ordinary userspace compiles.
_QNX_BSP_TRIGGER_HEADERS = (
    'sys/systm.h', 'sys/kernel.h', 'sys/mbuf.h', 'sys/io-ftype.h',
)

def _detect_qnx_portability_copts(comp_dir, srcs):
    """Scan source files; emit minimal QNX-portability defines when needed."""
    copts = []
    needs_qnx_source = False
    bsd_types_used = set()
    for s in srcs or []:
        path = os.path.join(comp_dir, s)
        if not os.path.isfile(path):
            continue
        try:
            text = Path(path).read_text(errors='replace')
        except Exception:
            continue
        for hdr in _QNX_TRIGGER_HEADERS:
            if hdr in text:
                needs_qnx_source = True
                break
        for bsd, _ in _QNX_BSD_TYPE_MAP.items():
            if re.search(r'\b' + bsd + r'\b', text):
                bsd_types_used.add(bsd)
    if needs_qnx_source:
        copts.append('-D_QNX_SOURCE')
    for bsd in sorted(bsd_types_used):
        copts.append('-D{}={}'.format(bsd, _QNX_BSD_TYPE_MAP[bsd]))
    return copts


def analyze_directory(comp_dir, target_type_override=None):
    """Analyze a directory's Makefiles and produce a BuildTarget."""
    comp_dir = os.path.abspath(comp_dir)
    dir_name = os.path.basename(comp_dir)

    makefiles = find_makefiles(comp_dir)
    if not makefiles:
        return None

    # Read all Makefiles
    all_text = ""
    for mf in makefiles:
        all_text += read_makefile(mf) + "\n"

    # Follow make -C delegation: if the Makefile delegates to a subdirectory,
    # read that subdirectory's Makefiles too (appending their content).
    delegated_dir = None
    for m in re.finditer(r'(?:\$[\(\{]MAKE[\)\}]|\bmake)\s+(?:[\w-]+\s+)*-C\s+(\S+)', all_text):
        sub = m.group(1)
        sub_abs = os.path.normpath(os.path.join(comp_dir, sub))
        if os.path.isdir(sub_abs):
            sub_makefiles = find_makefiles(sub_abs)
            if sub_makefiles:
                delegated_dir = sub_abs
                for mf in sub_makefiles:
                    all_text += read_makefile(mf) + "\n"
                break

    target = BuildTarget()

    # --- Target name ---
    # Preprocess ifdef/ifndef/else/endif (assume board vars defined)

    all_text = preprocess_ifdef(all_text)
    target.name = detect_target_name(all_text, dir_name)

    # --- Target type ---
    target.target_type = target_type_override if target_type_override else detect_target_type(all_text)

    # --- Sources ---
    raw_srcs = parse_any_vars(all_text, SRC_VARS)
    src_files = []

    for s in raw_srcs:
        if 'wildcard' in s:
            src_files.extend(resolve_wildcard(s, comp_dir))
        elif s.endswith('.o'):
            base = s[:-2]
            for ext in ['.c', '.cpp', '.cc', '.cxx']:
                candidate = base + ext
                # Check in component dir and common subdirs
                for prefix in ['', 'src/']:
                    full = os.path.join(comp_dir, prefix + candidate)
                    if os.path.isfile(full):
                        src_files.append(prefix + candidate)
                        break
        elif re.search(r'\.(c|cpp|cc|cxx)$', s) and not s.startswith('$'):
            # Resolve relative paths from delegated Makefile dir
            if delegated_dir and (s.startswith('./') or s.startswith('../')):
                abs_s = os.path.normpath(os.path.join(delegated_dir, s))
                if os.path.isfile(abs_s):
                    s = os.path.relpath(abs_s, comp_dir)
                elif not os.path.isfile(os.path.join(comp_dir, s)):
                    # Fallback: try resolving from comp_dir itself
                    # (handles cases where ../X from builds/sub/ means X at root)
                    basename = os.path.basename(s)
                    # Search for the file under comp_dir
                    for dp, _, fns in os.walk(comp_dir):
                        if basename in fns:
                            found = os.path.relpath(os.path.join(dp, basename), comp_dir)
                            s = found
                            break
            src_files.append(s)

    # Fallback: discover from filesystem
    srcvpath_includes = set()
    if not src_files:
        srcvpaths = parse_var(all_text, 'EXTRA_SRCVPATH')
        clean_paths = [re.sub(r'\$\([^)]+\)/?', '', p) for p in srcvpaths]
        clean_paths = [p for p in clean_paths if p and not p.startswith('$')]
        # Resolve EXTRA_SRCVPATH relative to delegated Makefile dir
        if delegated_dir and clean_paths:
            resolved = []
            for p in clean_paths:
                if p.startswith('/'):
                    resolved.append(p)
                else:
                    abs_p = os.path.normpath(os.path.join(delegated_dir, p))
                    rel_p = os.path.relpath(abs_p, comp_dir)
                    if os.path.isdir(abs_p):
                        resolved.append(rel_p)
            clean_paths = resolved if resolved else clean_paths
        src_files = discover_sources_from_filesystem(comp_dir, clean_paths)

    # Also add EXTRA_SRCVPATH directories as include paths
    # (QNX convention: source search paths are also header search paths)
    srcvpath_includes = set()
    srcvpaths_raw = parse_var(all_text, 'EXTRA_SRCVPATH')
    if srcvpaths_raw:
        for p in srcvpaths_raw:
            p = re.sub(r'\$\([^)]+\)/?', '', p)
            if p and not p.startswith('$'):
                abs_p = os.path.normpath(os.path.join(delegated_dir or comp_dir, p))
                if os.path.isdir(abs_p):
                    rel_p = os.path.relpath(abs_p, comp_dir)
                    if not rel_p.startswith('..'):
                        srcvpath_includes.add(rel_p)

    # --- Excludes ---
    excludes = parse_any_vars(all_text, EXCLUDE_VARS)
    exclude_stems = set()
    for ex in excludes:
        exclude_stems.add(os.path.splitext(os.path.basename(ex))[0])

    if exclude_stems:
        src_files = [s for s in src_files
                     if os.path.splitext(os.path.basename(s))[0] not in exclude_stems]
        target.exclude_srcs = sorted(exclude_stems)

    # Deduplicate sources while preserving order
    seen = set()
    deduped = []
    for s in src_files:
        if s not in seen:
            seen.add(s)
            deduped.append(s)
    target.srcs = deduped

    # --- Includes ---
    header_dirs = discover_headers(comp_dir)
    raw_incs = parse_any_vars(all_text, INC_VARS)
    raw_flags = parse_any_vars(all_text, FLAG_VARS)
    flag_includes = extract_includes_from_flags(raw_flags)

    all_includes = set()
    for inc in raw_incs + flag_includes:
        inc = re.sub(r'\$\([^)]+\)/?', '', inc)
        inc = re.sub(r'\$\{[^}]+\}/?', '', inc)
        if inc.startswith('-I'):
            inc = inc[2:]
        # Skip empty, variable refs, absolute paths, bare Make tokens
        if not inc or inc.startswith('$') or os.path.isabs(inc):
            continue
        if re.match(r'^[A-Z_]+=?$', inc) or inc in ('=', ':=', '+=', '?='):
            continue
        all_includes.add(inc)
    all_includes.add('.')
    for hd in header_dirs:
        all_includes.add(hd)
    if os.path.isdir(os.path.join(comp_dir, 'src')):
        all_includes.add('src')
    # Add EXTRA_SRCVPATH dirs as includes (QNX convention)
    if srcvpath_includes:
        for sp in srcvpath_includes:
            all_includes.add(sp)

    # Filter out include paths that don't exist in the component.
    # Sort by depth descending (deeper paths first) so when two includes
    # share a prefix and contain a same-named header (e.g. generic
    # `ser8250/variant.h` vs DW-specific `ser8250/aarch64/le.dw/variant.h`),
    # the more-specific path is searched first — matching how Make
    # listed `-I.../le.dw` before `-I.../ser8250` in the compile command.
    target.includes = sorted(
        (inc for inc in all_includes
         if inc == '.' or os.path.isdir(os.path.join(comp_dir, inc))),
        key=lambda x: (-x.count('/'), x)
    )

    # --- Defines ---
    raw_defs = parse_any_vars(all_text, DEF_VARS)
    flag_defines = extract_defines_from_flags(raw_flags)
    all_defines = []
    for d in raw_defs + flag_defines:
        if d.startswith('-D'):
            d = d[2:]
        if '$' in d:
            continue
        if d:
            all_defines.append(d)
    target.defines = sorted(set(all_defines))

    # --- Copts ---
    target.copts = sorted(set(extract_copts_from_flags(raw_flags)))

    # --- QNX portability copts (auto-injected for static-parsed BUILDs) ---
    # The j6b_sdk targets QNX (ntoaarch64-gcc); many Makefiles are written
    # with Linux-style BSD types. Inject minimal portability defines when
    # sources reference QNX-only headers or BSD-only typedefs that QNX omits.
    qnx_portability = _detect_qnx_portability_copts(comp_dir, target.srcs)
    if qnx_portability:
        existing = set(target.copts)
        for c in qnx_portability:
            if c not in existing:
                target.copts.append(c)
        target.copts = sorted(set(target.copts))

    # --- Libraries ---
    raw_libs = parse_any_vars(all_text, LIB_VARS)
    libs = extract_libs_from_flags(raw_libs)
    flag_libs = extract_libs_from_flags(raw_flags)
    target.libs = list(dict.fromkeys(libs + flag_libs))

    # --- Kconfig deps ---
    target.deps = parse_kconfig(os.path.join(comp_dir, 'Kconfig'))

    return target


# ═══════════════════════════════════════════════════════════════════════════════
# ═══════════════════════════════════════════════════════════════════════════════
# Post-Processing (external deps, linkopts, internal headers)
# ═══════════════════════════════════════════════════════════════════════════════

def _find_workspace_root(start_dir):
    """Find the workspace root using git, falling back to Bazel marker files."""
    try:
        result = subprocess.run(
            ['git', 'rev-parse', '--show-toplevel'],
            cwd=os.path.abspath(start_dir),
            capture_output=True, text=True, timeout=5
        )
        if result.returncode == 0:
            return result.stdout.strip()
    except (OSError, subprocess.TimeoutExpired):
        pass
    # Fallback: walk up looking for Bazel workspace markers
    d = os.path.abspath(start_dir)
    while True:
        for marker in ('MODULE.bazel', 'WORKSPACE', 'WORKSPACE.bazel'):
            if os.path.isfile(os.path.join(d, marker)):
                return d
        parent = os.path.dirname(d)
        if parent == d:
            return os.path.abspath(start_dir)
        d = parent


# Known header directory names (used to split package root from include subdir)
_HEADER_DIR_NAMES = {'include', 'inc', 'public', 'api', 'hdr', 'headers'}

# Standard libc/POSIX/QNX header names that, if present in a directory exported
# via cc_library `includes` (which becomes `-isystem`), would shadow the
# corresponding system headers and break consumers.  Used to prune unsafe
# subdirs from emitted `includes` lists and to keep per-consumer `-I` copts
# for explicit access.
_SYSTEM_HEADER_NAMES = {
    # C standard library headers (always present in any libc sysroot)
    'assert.h','complex.h','ctype.h','errno.h','fcntl.h','float.h','inttypes.h',
    'iso646.h','limits.h','locale.h','math.h','setjmp.h','signal.h','stdarg.h',
    'stdbool.h','stddef.h','stdint.h','stdio.h','stdlib.h','string.h','tgmath.h',
    'time.h','unistd.h','wchar.h','wctype.h',
    # POSIX top-level headers
    'aio.h','dirent.h','dlfcn.h','fnmatch.h','glob.h','grp.h','iconv.h',
    'mqueue.h','netdb.h','poll.h','pthread.h','pwd.h','regex.h','sched.h',
    'semaphore.h','strings.h','syslog.h','termios.h',
}


def _dir_has_shadow_header(pkg_abs, subdir):
    """Return True if `pkg_abs/subdir` directly contains any file whose name
    would shadow a known system/POSIX header when this dir is exported as
    -isystem."""
    if not pkg_abs:
        return False
    full = pkg_abs if subdir in (None, '.', '') else os.path.join(pkg_abs, subdir)
    if not os.path.isdir(full):
        return False
    try:
        for fn in sorted(os.listdir(full)):
            if fn in _SYSTEM_HEADER_NAMES:
                return True
    except OSError:
        return False
    return False


def _filter_shadow_prone(pkg_abs, inc_dirs):
    """Return inc_dirs with shadow-prone subdirs removed (keeps '.' always)."""
    safe = []
    for d in inc_dirs:
        if d == '.' or not _dir_has_shadow_header(pkg_abs, d):
            safe.append(d)
    return safe




def _find_sdk_lib_dirs():
    """Discover QNX SDK library directories from environment or common paths."""
    sdk_lib_dirs = []
    # Try QNX_TARGET env var first (set by QNX SDP)
    qnx_target = os.environ.get('QNX_TARGET', '')
    if qnx_target:
        for sub in ('aarch64le/lib', 'aarch64le/usr/lib', 'usr/lib'):
            d = os.path.join(qnx_target, sub)
            if os.path.isdir(d):
                sdk_lib_dirs.append(d)
    # Also scan conan2 QNX SDP paths
    conan_base = os.path.expanduser('~/.conan2/p')
    if os.path.isdir(conan_base):
        for entry in sorted(os.listdir(conan_base)):
            if not entry.startswith('qnx_'):
                continue
            qnx_pkg = os.path.join(conan_base, entry, 'p')
            if not os.path.isdir(qnx_pkg):
                continue
            for sdp_dir in sorted(os.listdir(qnx_pkg)):
                base = os.path.join(qnx_pkg, sdp_dir, 'target', 'qnx')
                for sub in ('aarch64le/lib', 'aarch64le/usr/lib', 'usr/lib'):
                    d = os.path.join(base, sub)
                    if os.path.isdir(d):
                        sdk_lib_dirs.append(d)
    return sdk_lib_dirs


# Cache SDK lib dirs + known system lib names at module level
_SDK_LIB_DIRS = None
_SDK_LIB_NAMES = None

# Cache the set of target names exposed by chipcode/j6b_sdk/install/BUILD.bazel
# (the hand-curated registry of prebuilt libraries the SDK exposes to Bazel).
# Resolved per ws_root because different workspaces may have different install
# packages.  Format: ws_root_abs -> set of target names.
_INSTALL_LIB_TARGETS_CACHE = {}


_BUILD_TARGETS_CACHE = {}  # pkg_abs -> set of target names

# Registry mapping a `cc_library`/`cc_binary` target name to the
# workspace-relative package path it lives in.  Built lazily by walking every
# BUILD.bazel under the workspace root the first time post_process_target
# needs to resolve a `-l<X>` link token.  Used to prefer source-built local
# targets (whose deps Bazel can propagate normally) over install/'s
# hand-curated cc_imports.  Stored as { ws_root_abs: { target_name -> pkg } }.
_LOCAL_TARGET_REGISTRY = {}
# Names that resolved to multiple packages — skip them to avoid choosing
# the wrong one (e.g. `secure_storage` lives in two src dirs).
_LOCAL_TARGET_AMBIGUOUS = {}


def _build_local_target_registry(ws_root):
    """Walk every BUILD.bazel under `ws_root` and build a target_name -> pkg
    map.  Skips _headers / _hdrs helper targets so we only resolve to real
    cc_library/cc_binary outputs.  Also skips chipcode/j6b_sdk/install BEFORE
    the duplicate-name check so an install/ cc_import doesn't crowd out the
    real source-built target with the same name.  Memoized per ws_root."""
    if not ws_root:
        return {}, set()
    ws_root = os.path.abspath(ws_root)
    cached = _LOCAL_TARGET_REGISTRY.get(ws_root)
    if cached is not None:
        return cached, _LOCAL_TARGET_AMBIGUOUS.get(ws_root, set())
    name_to_pkg = {}
    ambiguous = set()
    name_re = re.compile(r'^\s*name\s*=\s*"([^"]+)"', re.M)
    skip_dirs = {'.git', 'bazel-bin', 'bazel-out', 'bazel-testlogs',
                 'node_modules', '__pycache__', 'out'}
    install_pkg = 'chipcode/j6b_sdk/install'
    for dirpath, dirnames, filenames in os.walk(ws_root):
        dirnames[:] = [d for d in dirnames
                       if d not in skip_dirs and not d.startswith('bazel-')]
        for bname in ('BUILD.bazel', 'BUILD'):
            if bname not in filenames:
                continue
            bp = os.path.join(dirpath, bname)
            try:
                text = Path(bp).read_text(errors='replace')
            except OSError:
                continue
            pkg = os.path.relpath(dirpath, ws_root).replace(os.sep, '/')
            # Skip install/ entirely — those are cc_imports of prebuilt .so
            # files, not real source-built targets.  Keeping them would mark
            # every common lib name (alog, cjson, ...) ambiguous and force
            # the lib resolver to fall back to install/ instead of local.
            if pkg == install_pkg:
                break
            # Skip the baremetal googletest variant under unittest/ — its
            # API differs from the prebuilt `libgtest.so` that hardware
            # targets actually link against (Make's `-lgtest`), and using
            # it produces signature-mismatched link failures
            # (MakeAndRegisterTestInfo with `std::string` vs `const char*`).
            if pkg.startswith('unittest/common/googletest_baremetal'):
                break
            # Skip packages that depend on libqh (`-lqh` in linkopts) or
            # define their own `QH_LOG_USER_CONTEXT_NAME`.  These have a
            # per-component static `qh_log_user_context_` symbol that
            # Make-built `.so` files keep DSO-local but Bazel's static
            # cc_library would put into every consumer, causing
            # multiple-definition link errors.  Prefer the install/'s
            # prebuilt `.so` cc_import instead.
            if 'QH_LOG_USER_CONTEXT_NAME' in text or '"-lqh"' in text:
                break
            for m in name_re.finditer(text):
                tname = m.group(1)
                if tname.endswith('_headers') or tname.endswith('_hdrs'):
                    continue
                if tname in ambiguous:
                    continue
                prev = name_to_pkg.get(tname)
                if prev is None:
                    name_to_pkg[tname] = pkg
                elif prev != pkg:
                    # Same target name in two packages — drop both to avoid
                    # silently picking the wrong one.
                    ambiguous.add(tname)
                    name_to_pkg.pop(tname, None)
            break  # one BUILD per dir
    _LOCAL_TARGET_REGISTRY[ws_root] = name_to_pkg
    _LOCAL_TARGET_AMBIGUOUS[ws_root] = ambiguous
    return name_to_pkg, ambiguous

# Map of `target_name -> set of -lX names it itself links against`.
# Populated by a pre-scan of every build log in a --log-dir run so that when
# component A's link command says `-lsecure_storage`, the script can emit
# deps not just for `:secure_storage` but also for its transitive runtime
# requirements (`:hsm_crypto`, `:alog`).  Without this, install/'s prebuilt
# cc_imports — which don't declare their own transitive deps — cause linker
# errors like "libhsm_crypto.so.1, needed by libsecure_storage.so, not found".
_LIB_DIRECT_DEPS = {}


_LOG_SONAME_RE = re.compile(r'-Wl,-(?:soname|h),?lib([\w.+-]+?)\.so(?:\.\d+)*\b')
_LOG_ARCHIVE_RE = re.compile(r'\s-a\s+\S*/lib([\w.+-]+?)S?\.a\b')
_LOG_LIB_RE = re.compile(r'(?<!\w)-l([a-zA-Z][\w.+-]*)')


def _scan_log_for_link_deps(log_path):
    """For each shared/binary link line in a log, capture (target_name, -lX set)."""
    out = {}
    try:
        text = Path(log_path).read_text(errors='replace')
    except OSError:
        return out
    for line in text.splitlines():
        if not _COMPILER_RE.search(line):
            continue
        if ' -c ' in line:
            continue
        name = None
        m = _LOG_SONAME_RE.search(line)
        if m:
            name = m.group(1)
        if not name:
            m = _LOG_ARCHIVE_RE.search(line)
            if m:
                name = m.group(1)
        if not name and ' -o ' in line and ' -shared ' not in line:
            m = re.search(r'-o\s+(\S+)', line)
            if m:
                bn = os.path.basename(m.group(1))
                if not re.search(r'\.(so|a|o)(\.|$)', bn):
                    name = bn
        if not name:
            continue
        libs = set(_LOG_LIB_RE.findall(line))
        out.setdefault(name, set()).update(libs)
    return out


def _register_log_link_deps(log_path):
    """Merge a log's link-line data into the module-level direct-deps map."""
    if not log_path:
        return
    for name, libs in _scan_log_for_link_deps(log_path).items():
        _LIB_DIRECT_DEPS.setdefault(name, set()).update(libs)


def _transitive_install_deps(lib, install_targets, seen=None):
    """Return the closure of install/-resident libs that need to appear as
    Bazel deps when a target links `-l<lib>`.  Starts at lib, follows
    `_LIB_DIRECT_DEPS`, and filters down to those that have a target in
    install/BUILD.bazel.  Detects cycles via the `seen` accumulator."""
    if seen is None:
        seen = set()
    result = set()
    if lib in seen:
        return result
    seen.add(lib)
    for sub in _LIB_DIRECT_DEPS.get(lib, ()):
        if sub in install_targets and sub not in result:
            result.add(sub)
        result.update(_transitive_install_deps(sub, install_targets, seen))
    return result


def _build_has_target(pkg_abs, target_name):
    """Return True if the BUILD.bazel (or BUILD) at pkg_abs declares a
    target named target_name."""
    if not pkg_abs:
        return False
    pkg_abs = os.path.normpath(pkg_abs)
    cached = _BUILD_TARGETS_CACHE.get(pkg_abs)
    if cached is None:
        cached = set()
        for bname in ('BUILD.bazel', 'BUILD'):
            bp = os.path.join(pkg_abs, bname)
            if os.path.isfile(bp):
                try:
                    text = Path(bp).read_text(errors='replace')
                    for m in re.finditer(r'^\s*name\s*=\s*"([^"]+)"',
                                         text, re.M):
                        cached.add(m.group(1))
                except OSError:
                    pass
                break
        _BUILD_TARGETS_CACHE[pkg_abs] = cached
    return target_name in cached


def _get_install_lib_targets(ws_root):
    """Return the set of cc_library/cc_import target names defined in
    chipcode/j6b_sdk/install/BUILD.bazel for the given workspace.

    Used to map link-line tokens like `-lalog` to the prebuilt-lib Bazel
    target `//chipcode/j6b_sdk/install:alog`.  Returns an empty set if the
    install BUILD file is absent (e.g. in non-j6b_sdk workspaces)."""
    if not ws_root:
        return set()
    ws_root = os.path.abspath(ws_root)
    cached = _INSTALL_LIB_TARGETS_CACHE.get(ws_root)
    if cached is not None:
        return cached
    names = set()
    install_build = os.path.join(ws_root, 'chipcode', 'j6b_sdk', 'install',
                                 'BUILD.bazel')
    if os.path.isfile(install_build):
        try:
            text = Path(install_build).read_text(errors='replace')
            for m in re.finditer(r'^\s*name\s*=\s*"([^"]+)"', text, re.M):
                names.add(m.group(1))
        except OSError:
            pass
    _INSTALL_LIB_TARGETS_CACHE[ws_root] = names
    return names


def _is_system_lib(lib_name):
    """Check if lib<name>.so or lib<name>.a exists in any QNX SDK lib dir."""
    global _SDK_LIB_DIRS, _SDK_LIB_NAMES
    if _SDK_LIB_DIRS is None:
        _SDK_LIB_DIRS = _find_sdk_lib_dirs()
        _SDK_LIB_NAMES = set()
        for d in _SDK_LIB_DIRS:
            try:
                for f in sorted(os.listdir(d)):
                    if f.startswith('lib') and ('.' in f):
                        base = f.split('.')[0]  # libm.so -> libm
                        _SDK_LIB_NAMES.add(base[3:])  # libm -> m
            except OSError:
                continue
    return lib_name in _SDK_LIB_NAMES

def post_process_target(target, comp_dir, workspace_root):
    """Post-process a BuildTarget to resolve external includes as Bazel deps.

    - Splits includes into local (within package) vs external (with ../)
    - Resolves external includes to Bazel dep labels on header-only cc_library targets
    - Combines -L paths and -l libs into linkopts
    - Returns dict of dep packages: {pkg_ws_path: dep_info} for generating dep BUILD files
    """
    comp_dir = os.path.abspath(comp_dir)
    ws_root = os.path.abspath(workspace_root)

    local_includes = []
    dep_map = {}  # pkg_ws_path -> {label, target_name, inc_dirs, pkg_abs}
    # Track external includes in original order for -I copt generation
    target._orig_ext_includes = []

    for inc in target.includes:
        abs_path = os.path.normpath(os.path.join(comp_dir, inc))

        # Filter SDK/toolchain paths (already handled by Bazel toolchain config)
        if '.conan2' in abs_path or '/qos' in abs_path:
            continue

        if not inc.startswith('..'):
            local_includes.append(inc)
        elif os.path.isdir(abs_path):
            target._orig_ext_includes.append(inc)
            # External include path -> resolve to Bazel dep
            ws_rel = os.path.relpath(abs_path, ws_root).replace(os.sep, '/')

            parts = ws_rel.split('/')

            # If the path itself or any ancestor directory is already a
            # Bazel package (existing BUILD), prefer the DEEPEST such match.
            # This catches cases like `openssl-engine/include/openssl/...`
            # where `openssl-engine/include/` has its own BUILD that exports
            # the right headers — we want //openssl-engine/include, not
            # //openssl-engine.
            deepest_pkg_idx = None
            for _i in range(len(parts), 0, -1):
                _cand = os.path.join(ws_root, *parts[:_i])
                if _is_bazel_package(_cand):
                    deepest_pkg_idx = _i
                    break
            if deepest_pkg_idx is not None:
                pkg_parts = parts[:deepest_pkg_idx]
                _rem = parts[deepest_pkg_idx:]
                inc_subdir = '/'.join(_rem) if _rem else '.'
            # Detect known header dir patterns
            elif len(parts) >= 2 and parts[-2] == 'usr' and parts[-1] == 'include':
                pkg_parts = parts[:-2]
                inc_subdir = 'usr/include'
            elif parts[-1] in _HEADER_DIR_NAMES:
                pkg_parts = parts[:-1]
                inc_subdir = parts[-1]
            elif _is_bazel_package(abs_path):
                # The path is itself a Bazel package
                pkg_parts = parts
                inc_subdir = '.'
            elif any(p in _HEADER_DIR_NAMES for p in parts[:-1]):
                # An intermediate component is a known header dir (e.g.
                # `.../ion/include/common`).  Split at the deepest header-dir
                # name so the package is the parent of that dir, not the
                # leaf subdir (which isn't itself a Bazel package).
                _split_at = max(i for i, p in enumerate(parts)
                                if p in _HEADER_DIR_NAMES)
                pkg_parts = parts[:_split_at]
                inc_subdir = '/'.join(parts[_split_at:])
            else:
                # The path itself is the include dir of its parent
                pkg_parts = parts[:-1] if len(parts) > 1 else parts
                inc_subdir = parts[-1] if len(parts) > 1 else '.'

            # Walk UP from the initial guess until we hit a real Bazel package.
            # The heuristics above pick the most likely place but can stop on
            # an ordinary subdir (e.g. `.../pinctrl/pinctrl_client`) that has
            # source but no BUILD of its own.  Climb to the nearest dir that
            # actually has a BUILD so we emit a label Bazel can resolve.
            _try_pkg = os.path.join(ws_root, *pkg_parts) if pkg_parts else ws_root
            while pkg_parts and not _is_bazel_package(_try_pkg):
                inc_subdir = pkg_parts[-1] + (
                    '/' + inc_subdir if inc_subdir and inc_subdir != '.'
                    else '')
                pkg_parts = pkg_parts[:-1]
                _try_pkg = os.path.join(ws_root, *pkg_parts) if pkg_parts else ws_root

            pkg_path = '/'.join(pkg_parts)
            pkg_name = pkg_parts[-1] if pkg_parts else 'headers'
            target_name = pkg_name + '_headers'
            # Some packages get parent-prefixed _headers names from a prior
            # split-target run (e.g. hardware/ide/stl exports
            # `ide_stl_headers`, not `stl_headers`).  If the default name
            # doesn't exist in the dep package's BUILD but some other
            # `<X>_headers` target does, use that instead.
            _pkg_abs = os.path.join(ws_root, pkg_path)
            if not _build_has_target(_pkg_abs, target_name):
                _existing = _BUILD_TARGETS_CACHE.get(os.path.normpath(_pkg_abs))
                if _existing is None:
                    _build_has_target(_pkg_abs, target_name)
                    _existing = _BUILD_TARGETS_CACHE.get(
                        os.path.normpath(_pkg_abs), set())
                _alt = sorted(n for n in _existing if n.endswith('_headers'))
                if _alt:
                    target_name = _alt[0]
            label = '//' + pkg_path + ':' + target_name

            if pkg_path not in dep_map:
                dep_map[pkg_path] = {
                    'label': label,
                    'target_name': target_name,
                    'inc_dirs': [inc_subdir],
                    'pkg_abs': os.path.join(ws_root, pkg_path),
                }
            elif inc_subdir not in dep_map[pkg_path]['inc_dirs']:
                dep_map[pkg_path]['inc_dirs'].append(inc_subdir)

    # Merge child packages into parent packages.
    # When osal/ and osal/common/ are both in dep_map, keep only osal/ and
    # add common/inc to its inc_dirs.  This avoids creating a sub-package
    # BUILD in osal/common/ that would block the parent's **/*.h glob.
    # Sort deepest first so children merge into parents bottom-up.
    # This ensures multi-level merges cascade correctly
    # (e.g. camsys/libvpf/src/vpf -> camsys/libvpf/src -> camsys/libvpf -> camsys)
    sorted_pkgs = sorted(dep_map.keys(), key=lambda p: p.count('/'), reverse=True)
    for pkg in sorted_pkgs:
        if pkg not in dep_map:
            continue
        # Don't merge if the child path is already a Bazel package (has BUILD file)
        child_abs = os.path.join(ws_root, pkg)
        if _is_bazel_package(child_abs):
            continue
        parts = pkg.split('/')
        for depth in range(len(parts) - 1, 0, -1):
            parent = '/'.join(parts[:depth])
            if parent in dep_map and parent != pkg:
                rel = pkg[len(parent) + 1:]
                for inc_dir in dep_map[pkg]['inc_dirs']:
                    merged = rel + '/' + inc_dir if inc_dir != '.' else rel
                    if merged not in dep_map[parent]['inc_dirs']:
                        dep_map[parent]['inc_dirs'].append(merged)
                del dep_map[pkg]
                break

    target.includes = local_includes

    # External -I dirs that map to a dep header-lib are now reached via
    # implementation_deps (Bazel injects -isystem); emitting both -I copts and
    # the dep would duplicate the same include path. Only keep -I copts for
    # external paths that did NOT resolve to any dep_map entry.
    dep_pkg_abs = {info['pkg_abs'] for info in dep_map.values()}
    ext_inc_copts = []
    for inc in getattr(target, '_orig_ext_includes', []):
        abs_path = os.path.normpath(os.path.join(comp_dir, inc))
        ws_rel = os.path.relpath(abs_path, ws_root).replace(os.sep, '/')
        if ws_rel.startswith('..'):
            continue
        # Drop if this include path is already covered by a dep package's
        # exported `includes`.  We must KEEP the -I copt when the path
        # points to a subdir of a covered package whose subdir contains a
        # shadow-prone header (math.h, ioctl.h, ...) that we deliberately
        # excluded from the dep's exported `includes` to avoid system-header
        # shadowing.  In that case the consumer still needs explicit access.
        covered = False
        for pkg_abs in dep_pkg_abs:
            try:
                rel = os.path.relpath(abs_path, pkg_abs)
            except ValueError:
                continue
            if rel.startswith('..'):
                continue
            # Same path as the package root -> always covered
            if rel == '.':
                covered = True
                break
            # Subdir of the package -> covered only if that subdir is NOT
            # shadow-prone (i.e. would have been exported via `includes`)
            if not _dir_has_shadow_header(pkg_abs, rel):
                covered = True
            break
        if not covered:
            # Use -idirafter so the external dir is searched AFTER libc's
            # standard system paths AND after Bazel's `-isystem` deps.
            # This keeps the target's own `cc_library.includes` (-isystem,
            # emitted by Bazel BEFORE copts) winning over an external
            # `osal/linux_compat/ioctl.h` for headers the target itself
            # defines (e.g. ion's `include/common/ioctl.h`).  Mailbox's
            # `<ratelimit.h>` falls through to here because libc has no
            # `ratelimit.h`; install/'s stub is intentionally NOT exposed
            # via install_headers.includes for files that have workspace
            # counterparts (see install/ BUILD).
            ext_inc_copts.append('-idirafter')
            ext_inc_copts.append(ws_rel)
    # When an external `-I` is `osal/linux_compat`, drop it from copts
    # and inject `//osal:linux_compat_headers` as a dep instead.  Bazel
    # propagates that dep's `-isystem` BEFORE `install_headers`, so the
    # workspace `osal/linux_compat/<X>.h` wins over `install/usr/include/<X>.h`
    # in `-isystem` search order — matching how Make's `-I.../osal/
    # linux_compat/` listed BEFORE `-I.../install/usr/include/` made
    # `<ratelimit.h>`, `<regmap.h>`, etc. resolve to the real workspace
    # versions rather than install/'s prebuilt stubs.
    _LINUX_COMPAT_WS = 'chipcode/j6b_sdk/hardware/osal/linux_compat'
    _LINUX_COMPAT_DEP = '//chipcode/j6b_sdk/hardware/osal:linux_compat_headers'
    filtered_ext_inc = []
    needs_linux_compat = False
    skip_next = False
    for tok in ext_inc_copts:
        if skip_next:
            skip_next = False
            if tok == _LINUX_COMPAT_WS:
                needs_linux_compat = True
                continue
            filtered_ext_inc.append(tok)
            continue
        if tok == '-idirafter':
            skip_next = True
            filtered_ext_inc.append(tok)
            continue
        if tok == '-I' + _LINUX_COMPAT_WS:
            needs_linux_compat = True
            continue
        filtered_ext_inc.append(tok)
    # Drop dangling `-idirafter` with no path.
    if filtered_ext_inc and filtered_ext_inc[-1] == '-idirafter':
        filtered_ext_inc.pop()
    ext_inc_copts = filtered_ext_inc

    if needs_linux_compat and _LINUX_COMPAT_DEP not in target.deps:
        # Insert BEFORE install_headers if present, otherwise append.
        install_dep = '//chipcode/j6b_sdk/install:install_headers'
        if install_dep in target.deps:
            idx = target.deps.index(install_dep)
            target.deps.insert(idx, _LINUX_COMPAT_DEP)
        else:
            target.deps.append(_LINUX_COMPAT_DEP)
        # Ensure `linux_compat_headers` exists in osal/BUILD.bazel.  The
        # script auto-generates `osal_headers` via the dep-stub path when
        # other packages reference it, but the linux_compat sibling needs
        # an explicit cc_library that exports the `osal/linux_compat/*.h`
        # headers via `-isystem`.  Append it once per osal BUILD.
        _osal_build = os.path.join(ws_root, 'chipcode/j6b_sdk/hardware/osal/BUILD.bazel')
        if os.path.isfile(_osal_build):
            try:
                _osal_text = Path(_osal_build).read_text(errors='replace')
                if 'name = "linux_compat_headers"' not in _osal_text:
                    _snippet = '''
# Optional opt-in library exposing osal/linux_compat/*.h via -isystem.
# Added by make2bazel for consumers whose Make compile had
# -I.../osal/linux_compat/ (e.g. ratelimit.h, regmap.h).  Declared
# BEFORE //install:install_headers so workspace headers win the
# -isystem search over install/'s prebuilt stubs.  NOT in osal_headers
# because the dir also contains math.h/ioctl.h/types.h shadows.
cc_library(
    name = "linux_compat_headers",
    hdrs = glob(["linux_compat/*.h"], allow_empty = True),
    includes = ["linux_compat"],
    visibility = ["//visibility:public"],
)
'''
                    Path(_osal_build).write_text(_osal_text + _snippet)
            except OSError:
                pass

    if ext_inc_copts:
        target.copts = ext_inc_copts + list(target.copts)

    # Resolve raw Kconfig dep names to proper Bazel labels
    resolve_kconfig_deps(target, comp_dir, ws_root)

    # Add dep labels
    for info in sorted(dep_map.values(), key=lambda x: x['label']):
        if info['label'] not in target.deps:
            target.deps.append(info['label'])



    # Scan source files for `#include "../sibling/foo.h"` and
    # `#include "../subdir/foo.h"` patterns:
    #   - cross-package refs -> add dep on sibling pkg's _headers target
    #   - in-package refs    -> add the resolved file's parent dir to
    #                           `includes` so Bazel sandboxes the referenced
    #                           dir (the original `-I` path from the log
    #                           often points to a sibling subdir that has
    #                           no headers of its own, so Bazel never
    #                           creates that dir in the sandbox).
    _src_xpkg_deps, _src_extra_incs = _scan_source_relative_refs(
        target.srcs, comp_dir, ws_root)
    for _xlabel in _src_xpkg_deps:
        if _xlabel not in target.deps:
            target.deps.append(_xlabel)
    for _inc in _src_extra_incs:
        if _inc not in target.includes:
            target.includes.append(_inc)

    # Resolve every -l<X> from the link command:
    #   1. System lib (in QNX SDK)                  -> keep as linkopts -l<X>
    #   2. Local source-built target //pkg:<X>      -> emit that dep
    #   3. Target in install/BUILD.bazel            -> emit //install:<X>
    #      (plus its transitive install/ closure)
    #   4. Otherwise                                -> silently drop
    # Preferring (2) over (3) lets Bazel propagate the cc_library's own deps
    # transitively, so consumers don't need separate `make` to populate
    # install/ first.  install/'s prebuilt cc_imports remain a fallback for
    # libs nobody in the workspace generates (third-party blobs).
    linkopts = []
    install_targets = _get_install_lib_targets(ws_root)
    local_targets, _local_ambig = _build_local_target_registry(ws_root)
    # Libs that resolved to a Bazel dep — strip them from target.libs at the
    # end so the downstream fallback emitter in _generate_single_target
    # doesn't redundantly add them as -l<X> linkopts.
    resolved_libs = set()
    for lib in target.libs:
        # Always prefer a source-built local cc_library target if one exists.
        # The toolchain wrapper auto-adds -lm/-lc/-lgcc_s on link steps, so
        # the implicit qcc-spec linkage that prebuilt cc_imports rely on is
        # also available to local cc_libraries.  install/ remains a fallback
        # for libs without local source (ffmpeg, gdcbin, ...) or local source
        # without a real cc_library target (gpio_client only ships _headers).
        if lib in local_targets:
            pkg = local_targets[lib]
            label = '//' + pkg + ':' + lib
            if label not in target.deps:
                target.deps.append(label)
            resolved_libs.add(lib)
            continue
        if lib in install_targets:
            label = '//chipcode/j6b_sdk/install:' + lib
            if label not in target.deps:
                target.deps.append(label)
            # install/'s bare cc_imports don't declare transitive deps —
            # walk the link-line registry to emit each lib's transitive
            # install/ closure too, so the final link still resolves.
            for tdep in sorted(_transitive_install_deps(lib, install_targets)):
                tlabel = '//chipcode/j6b_sdk/install:' + tdep
                if tlabel not in target.deps:
                    target.deps.append(tlabel)
            resolved_libs.add(lib)
            continue
        if _is_system_lib(lib):
            linkopts.append('-l' + lib)
            resolved_libs.add(lib)
            continue
        # Unresolvable lib — silently drop (was old behavior).
        resolved_libs.add(lib)
    if resolved_libs:
        target.libs = [l for l in target.libs if l not in resolved_libs]
    # Drop all -L workspace paths (Bazel sandbox does not have them).
    # SDK -L paths are already set by toolchain default_link_flags.
    # Preserve any linkopts already set on the target (e.g. `-r`, `-Bstatic`,
    # `-nostartfiles`, `-Wl,-u_start` for QNX partial-link binaries captured
    # by parse_build_log) — prepend the system -l<lib> options to those.
    if linkopts:
        if target.linkopts:
            target.linkopts = list(target.linkopts) + linkopts
        else:
            target.linkopts = linkopts


    return dep_map



def _discover_header_subdirs(pkg_abs, subpkgs):
    """Return a list of relative subdirectories (within pkg_abs) that contain
    .h/.hpp files, excluding subpackages.  Used to populate `includes` so that
    sibling-relative #include paths resolve."""
    if not os.path.isdir(pkg_abs):
        return []
    found = set()
    skip = set(subpkgs or [])
    for dirpath, dirnames, filenames in os.walk(pkg_abs):
        rel = os.path.relpath(dirpath, pkg_abs).replace(os.sep, '/')
        # Skip anything under a subpackage
        first = rel.split('/', 1)[0] if rel != '.' else ''
        if first and first in skip:
            dirnames[:] = []
            continue
        # Prune subpackages from descent
        dirnames[:] = [d for d in dirnames if not (
            os.path.isfile(os.path.join(dirpath, d, 'BUILD.bazel')) or
            os.path.isfile(os.path.join(dirpath, d, 'BUILD')))]
        if any(fn.endswith('.h') or fn.endswith('.hpp') for fn in filenames):
            found.add(rel if rel != '.' else '.')
    return sorted(found)


_REL_INC_RE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.MULTILINE)


def _scan_source_relative_refs(srcs, comp_dir, ws_root):
    """Scan each source file for `#include "../X/foo.h"` patterns.

    For each one:
      - resolve the referenced file by walking up from the source dir and
        then from comp_dir (matching gcc's -I + relative-include behavior);
      - if the resolved file is OUTSIDE comp_dir, return a Bazel label for
        the owning package's _headers target;
      - if the resolved file is INSIDE comp_dir, return its parent dir as
        an extra `includes` entry — this is needed because Bazel only
        populates sandbox directories that actually contain input files,
        and the original -I path from the log often points to a sibling
        subdir without headers (e.g. .../scmi/common/src/) that ends up
        missing from the sandbox.

    Returns (list of dep labels, list of relative include dirs).
    """
    if not srcs or not comp_dir or not ws_root:
        return [], []
    comp_abs = os.path.abspath(comp_dir)
    ws_root = os.path.abspath(ws_root)
    xpkg_deps = {}
    extra_incs = {}
    for s in srcs:
        if s.startswith('//') or s.startswith(':'):
            continue
        src_path = os.path.normpath(os.path.join(comp_abs, s))
        if not os.path.isfile(src_path):
            continue
        try:
            text = Path(src_path).read_text(errors='replace')
        except OSError:
            continue
        src_dir = os.path.dirname(src_path)
        for m in _REL_INC_RE.finditer(text):
            inc = m.group(1)
            if not inc.startswith('..'):
                continue
            # Try resolving from the source dir, comp_dir, and every
            # intermediate ancestor of the source dir up to comp_dir.  gcc
            # finds the file by trying each -I path; we don't have that
            # explicit list here, but Make's typical -I list points into
            # the package's own subdirs, so any ancestor of the source
            # file under comp_dir is a reasonable candidate.
            _bases = []
            _bases.append(src_dir)
            _bases.append(comp_abs)
            _cur = src_dir
            while _cur and _cur != comp_abs and _cur.startswith(comp_abs):
                _cur = os.path.dirname(_cur)
                if _cur and _cur not in _bases:
                    _bases.append(_cur)
            resolved = None
            for base in _bases:
                _cand = os.path.normpath(os.path.join(base, inc))
                if os.path.isfile(_cand):
                    resolved = _cand
                    break
            if resolved is None:
                continue
            if resolved.startswith(comp_abs + os.sep) or resolved == comp_abs:
                # In-package ref.  gcc needs an existing-in-sandbox `-I X`
                # so that `X/<inc>` resolves to the actual file.  Add EVERY
                # intermediate directory (between resolved file and
                # comp_dir, plus every subdir of comp_dir that is an
                # ancestor of the resolved file) — Bazel only mirrors
                # directories that contain real input files, so we list
                # enough candidates that at least one ends up in the
                # sandbox at the right depth for gcc's `..` traversal.
                rel_dir = os.path.relpath(os.path.dirname(resolved), comp_abs)
                rel_dir = rel_dir.replace(os.sep, '/')
                if rel_dir and rel_dir != '.':
                    extra_incs.setdefault(rel_dir, True)
                # Also add ALL existing subdirs of comp_dir (one level deep)
                # that contain real files so gcc has a `..` jump-off point
                # for files at the package root.
                try:
                    for _entry in os.listdir(comp_abs):
                        _ep = os.path.join(comp_abs, _entry)
                        if (os.path.isdir(_ep)
                                and not _entry.startswith('.')
                                and not os.path.isfile(
                                    os.path.join(_ep, 'BUILD.bazel'))):
                            extra_incs.setdefault(_entry, True)
                except OSError:
                    pass
                continue
            ws_rel, pkg_name = _resolve_owning_pkg(resolved, ws_root)
            if not ws_rel:
                continue
            if os.path.join(ws_root, ws_rel) == comp_abs:
                continue
            label = '//' + ws_rel + ':' + pkg_name + '_headers'
            xpkg_deps.setdefault(label, True)
    return sorted(xpkg_deps.keys()), sorted(extra_incs.keys())


def _resolve_owning_pkg(abs_path, ws_root):
    """Given an absolute path to a header or source file, return
    (pkg_ws_path, pkg_name) of the owning Bazel package, or (None, None)
    if not resolvable.  Walks up out of header-dir-named ancestors AND keeps
    walking up until a directory with a BUILD file is found (or the
    immediate-parent fallback for trees that haven't been generated yet)."""
    if not abs_path.startswith(ws_root + os.sep):
        return None, None
    owner = os.path.dirname(abs_path)
    # Walk up out of pure header dirs (include/, inc/, public/, ...) to the
    # package home.  Stop at first non-header-named ancestor or at ws_root.
    while True:
        if owner == ws_root or os.path.dirname(owner) == ws_root:
            return None, None
        base = os.path.basename(owner)
        if base in _HEADER_DIR_NAMES:
            owner = os.path.dirname(owner)
            continue
        break
    # Now keep walking up to find an ancestor that's already a Bazel
    # package.  This handles nested source layouts like
    # `mailbox/ipc/common/foo.c` where only `mailbox/` has a BUILD file
    # (not `mailbox/ipc` or `mailbox/ipc/common`).  Without this, we'd
    # emit a label pointing at a non-package and Bazel would reject it.
    candidate = owner
    while candidate != ws_root and os.path.dirname(candidate) != ws_root:
        if _is_bazel_package(candidate):
            owner = candidate
            break
        candidate = os.path.dirname(candidate)
    ws_rel = os.path.relpath(owner, ws_root).replace(os.sep, '/')
    if ws_rel.startswith('..'):
        return None, None
    return ws_rel, os.path.basename(owner)


def _scan_cross_pkg_deps(pkg_abs, ws_root, subpkgs):
    """Scan headers in `pkg_abs` for relative cross-package #include paths
    and return a sorted list of unique (pkg_ws_path, pkg_name) tuples for
    each owning package referenced (excluding pkg itself)."""
    if not os.path.isdir(pkg_abs):
        return []
    pkg_abs_norm = os.path.normpath(pkg_abs)
    self_ws_rel = os.path.relpath(pkg_abs_norm, ws_root).replace(os.sep, '/')
    cross = {}
    skip = set(subpkgs or [])
    for dirpath, dirnames, filenames in os.walk(pkg_abs_norm):
        rel = os.path.relpath(dirpath, pkg_abs_norm).replace(os.sep, '/')
        first = rel.split('/', 1)[0] if rel != '.' else ''
        if first and first in skip:
            dirnames[:] = []
            continue
        dirnames[:] = [d for d in dirnames if not (
            os.path.isfile(os.path.join(dirpath, d, 'BUILD.bazel')) or
            os.path.isfile(os.path.join(dirpath, d, 'BUILD')))]
        for fn in filenames:
            if not (fn.endswith('.h') or fn.endswith('.hpp')):
                continue
            fpath = os.path.join(dirpath, fn)
            try:
                text = pathlib.Path(fpath).read_text(errors='replace')
            except Exception:
                continue
            for m in _REL_INC_RE.finditer(text):
                inc = m.group(1)
                if not inc.startswith('..'):
                    continue
                resolved = os.path.normpath(os.path.join(dirpath, inc))
                if not os.path.isfile(resolved):
                    continue
                # Skip if still inside this package
                if resolved == pkg_abs_norm or resolved.startswith(pkg_abs_norm + os.sep):
                    continue
                ws_rel, pkg_name = _resolve_owning_pkg(resolved, ws_root)
                if not ws_rel or ws_rel == self_ws_rel:
                    continue
                cross[ws_rel] = pkg_name
    return sorted(cross.items())



def _make_headers_lib_snippet(name, comp_dir, indent='', mirror_includes=None):
    """Return text for a header-only cc_library named `name` rooted at
    comp_dir.  Only the directories explicitly passed in `mirror_includes`
    (typically the parent target's `includes`) are exported, plus '.'.
    This avoids shadowing system headers via `-isystem` on auto-discovered
    subdirs that happen to contain libc-named files (math.h, ioctl.h, ...).
    No deps -> no cycle risk for consumers."""
    subpkgs = _find_subpackages(comp_dir) if comp_dir and os.path.isdir(comp_dir) else []
    subpkg_excludes = [f'"{sp}/**"' for sp in subpkgs]
    excl_str = ', exclude = [' + ', '.join(subpkg_excludes) + ']' if subpkg_excludes else ''
    inc_dirs = ['.']
    if mirror_includes:
        for d in mirror_includes:
            if d and d not in inc_dirs and not any(d == sp or d.startswith(sp + '/') for sp in subpkgs):
                inc_dirs.append(d)
    inc_dirs = _filter_shadow_prone(comp_dir, inc_dirs)
    lines = []
    lines.append('cc_library(')
    lines.append('    name = "' + name + '",')
    lines.append('    hdrs = glob(["**/*.h", "**/*.hpp", "**/*.inl"]' + excl_str + ', allow_empty = True),')
    lines.append('    includes = [')
    for d in inc_dirs:
        lines.append('        "' + d + '",')
    lines.append('    ],')
    lines.append('    visibility = ["//visibility:public"],')
    lines.append(')')
    return '\n'.join(lines) + '\n'


def _extract_target_includes(target):
    """Return the includes list a target ended up with after post-processing."""
    return list(getattr(target, 'includes', []) or [])

def generate_dep_build_file(dep_info, ws_root=None):
    """Generate a header-only cc_library BUILD.bazel for an external dependency."""
    lines = []
    lines.append('load("@rules_cc//cc:defs.bzl", "cc_library")')
    lines.append('')
    lines.append('cc_library(')
    lines.append('    name = "' + dep_info['target_name'] + '",')

    # Detect subpackages to exclude from globs
    pkg_abs = dep_info.get('pkg_abs', '')
    subpkgs = _find_subpackages(pkg_abs) if pkg_abs and os.path.isdir(pkg_abs) else []
    subpkg_excludes = [f'"{sp}/**"' for sp in subpkgs]
    excl_str = ', exclude = [' + ', '.join(subpkg_excludes) + ']' if subpkg_excludes else ''

    # hdrs glob — always glob ALL headers in the package so that
    # relative includes between sibling subdirs (e.g. ../common/inc/) resolve
    lines.append('    hdrs = glob(["**/*.h", "**/*.hpp", "**/*.inl"]' + excl_str + ', allow_empty = True),')
    # textual_hdrs — make .c files available for #include "../../foo.c" patterns
    # without compiling them; only needed for targets with srcs
    if dep_info.get('srcs'):
        lines.append('    textual_hdrs = glob(["**/*.c", "**/*.inl", "**/*.ci", "**/*.S", "**/*.s"]' + excl_str + ', allow_empty = True),')

    # includes — always add "." (package root) so ../sibling/ paths resolve,
    # plus the originally discovered subdirectories.  We deliberately do NOT
    # auto-discover all header-bearing subdirs here because exporting a dir
    # like `linux_compat/` as -isystem would shadow QNX system headers
    # (math.h, ioctl.h, ...).  Subdirs only end up here if a -I path in the
    # build log explicitly referenced them.
    inc_dirs = list(dep_info['inc_dirs'])
    if '.' not in inc_dirs:
        inc_dirs.insert(0, '.')
    # Filter includes that point into subpackages
    inc_dirs = [d for d in inc_dirs
                if not any(d == sp or d.startswith(sp + '/') for sp in subpkgs)]
    # Drop subdirs that would shadow system headers when exported via -isystem
    inc_dirs = _filter_shadow_prone(pkg_abs, inc_dirs)
    lines.append('    includes = [')
    for inc_dir in inc_dirs:
        lines.append('        "' + inc_dir + '",')
    lines.append('    ],')

    # deps — cross-package relative #include "../../other/foo.h" patterns
    # require an explicit Bazel dep on the owning package's _headers target.
    cross_deps = []
    if pkg_abs and ws_root:
        for ws_rel, pkg_name in _scan_cross_pkg_deps(pkg_abs, ws_root, subpkgs):
            cross_deps.append('//' + ws_rel + ':' + pkg_name + '_headers')
    if cross_deps:
        lines.append('    deps = [')
        for d in sorted(set(cross_deps)):
            lines.append('        "' + d + '",')
        lines.append('    ],')

    lines.append('    visibility = ["//visibility:public"],')
    lines.append(')')
    lines.append('')
    return '\n'.join(lines)


def _find_subpackages(comp_dir):
    """Find immediate subdirs that are Bazel subpackages (have BUILD.bazel or BUILD)."""
    subpkgs = []
    comp_abs = os.path.abspath(comp_dir)
    for entry in sorted(os.listdir(comp_abs)):
        full = os.path.join(comp_abs, entry)
        if os.path.isdir(full):
            if _is_bazel_package(full):
                subpkgs.append(entry)
    return subpkgs


def _find_internal_header_dirs(comp_dir):
    """Find subdirectories containing .h files (for glob in srcs)."""
    comp_abs = os.path.abspath(comp_dir)
    hdr_dirs = []

    # Standard public header dirs (go in hdrs, not srcs)
    skip_dirs = {'include', 'inc', 'hdr', 'headers', 'api'}

    for subdir in sorted(os.listdir(comp_abs)):
        full = os.path.join(comp_abs, subdir)
        if not os.path.isdir(full):
            continue
        if subdir.startswith('.') or subdir in skip_dirs:
            continue
        if subdir in ('build', 'out', 'obj', '.git'):
            continue

        # Check if any .h files exist under this subdir
        has_h = False
        for dirpath, _, filenames in os.walk(full):
            if any(fn.endswith('.h') or fn.endswith('.hpp') for fn in filenames):
                has_h = True
                break
        if has_h:
            hdr_dirs.append(subdir)

    return hdr_dirs


# ═══════════════════════════════════════════════════════════════════════════════
# BUILD.bazel Generator
# ═══════════════════════════════════════════════════════════════════════════════


def _find_ws_root(start_dir):
    """Walk up from start_dir to find Bazel workspace root."""
    cand = os.path.abspath(start_dir)
    while cand and cand != os.path.dirname(cand):
        if (os.path.isfile(os.path.join(cand, 'MODULE.bazel')) or
                os.path.isfile(os.path.join(cand, 'WORKSPACE')) or
                os.path.isfile(os.path.join(cand, 'WORKSPACE.bazel'))):
            return cand
        cand = os.path.dirname(cand)
    return None

def generate_build_file(target_or_targets, comp_dir):
    """Generate BUILD.bazel content from one or more BuildTargets."""
    if isinstance(target_or_targets, list):
        targets = target_or_targets
    else:
        targets = [target_or_targets]

    # Collect all needed rules
    rules_needed = set()
    for t in targets:
        if t.target_type == "binary":
            rules_needed.add("cc_binary")
        else:
            rules_needed.add("cc_library")
    rules_load = ', '.join(f'"{r}"' for r in sorted(rules_needed))

    all_sections = []
    all_sections.append(f'load("@rules_cc//cc:defs.bzl", {rules_load})')
    all_sections.append('')

    for target in targets:
        all_sections.extend(_generate_single_target(target, comp_dir))

    return '\n'.join(all_sections)


def _ensure_exports_files(pkg_dir, file_rel):
    """Ensure exports_files() for a file in a Bazel package BUILD.

    Handles subpackage boundaries: if file_rel crosses into a subdirectory
    that has its own BUILD file, adds exports_files there instead.
    Returns (actual_pkg_dir, actual_file_rel) so the caller can compute
    the correct Bazel label.
    """
    # Walk the file path to find the innermost subpackage
    parts = file_rel.replace(os.sep, '/').split('/')
    actual_pkg_dir = pkg_dir
    for i in range(len(parts) - 1):  # Don't check the filename itself
        subdir = os.path.join(pkg_dir, *parts[:i+1])
        if _is_bazel_package(subdir):
            actual_pkg_dir = subdir

    actual_file_rel = os.path.relpath(
        os.path.join(pkg_dir, file_rel), actual_pkg_dir).replace(os.sep, '/')

    for bname in ('BUILD.bazel', 'BUILD'):
        bp = os.path.join(actual_pkg_dir, bname)
        if os.path.isfile(bp):
            content = Path(bp).read_text(errors='replace')
            # Check if this file is already inside ANY exports_files(...)
            # block.  We can't just do `file_rel in content` because the
            # filename also appears in this package's own `srcs = [...]`
            # list, which doesn't satisfy cross-package visibility.
            already_exported = False
            for _m in re.finditer(r'exports_files\(\s*\[([^\]]*)\]', content):
                if ('"' + actual_file_rel + '"') in _m.group(1):
                    already_exported = True
                    break
            if not already_exported:
                for _m in re.finditer(r'exports_files\(\s*"([^"]+)"', content):
                    if _m.group(1) == actual_file_rel:
                        already_exported = True
                        break
            if already_exported:
                return actual_pkg_dir, actual_file_rel
            content += '\nexports_files(["' + actual_file_rel + '"])\n'
            Path(bp).write_text(content)
            return actual_pkg_dir, actual_file_rel

    # No BUILD file exists — create a minimal one with exports_files
    bp = os.path.join(actual_pkg_dir, 'BUILD.bazel')
    if os.path.isdir(actual_pkg_dir):
        Path(bp).write_text('exports_files(["' + actual_file_rel + '"])\n')
    return actual_pkg_dir, actual_file_rel


def _generate_single_target(target, comp_dir):
    """Generate BUILD.bazel lines for a single target."""
    lines = []

    # Determine rule
    if target.target_type == "binary":
        rule = "cc_binary"
    else:
        rule = "cc_library"

    # Target
    lines.append(f'{rule}(')
    lines.append(f'    name = "{target.name}",')

    # Sources - use glob if many files in same directory
    # Also include internal headers (in src/, aarch64/, etc.) so Bazel sandbox sees them
    # Detect subpackages to exclude from globs (Bazel can't cross BUILD boundaries)
    subpkgs = _find_subpackages(comp_dir)
    internal_hdr_dirs = _find_internal_header_dirs(comp_dir)
    hdr_patterns = []
    for hd in internal_hdr_dirs:
        if hd not in subpkgs:
            hdr_patterns.append(f'"{hd}/**/*.h"')

    # For cc_binary: also add public header dirs to srcs (since hdrs attr is not available)
    # Always include all .h/.hpp files so they're in the sandbox for #include resolution
    if rule == "cc_binary":
        hdr_patterns.append('"**/*.h"')
        hdr_patterns.append('"**/*.hpp"')

    # Build subpackage exclude patterns for broad globs (e.g. "**/*.c")
    subpkg_excludes = []
    for sp in subpkgs:
        subpkg_excludes.append(f'"{sp}/**"')

    # Filter explicit srcs that fall inside subpackages.  Each subpkg src
    # is converted to a cross-package label `//subpkg:rel/path/foo.c` so
    # the parent target can still compile its own `main()` and other
    # sources directly — Bazel auto-emits `exports_files` later via
    # `_fix_stale_exports_files` for the referenced files.  This mirrors
    # how Make's recursive build flattened these .c files into the parent
    # binary's link command instead of going through a sibling .so/.a.
    if subpkgs:
        # Mirror the src-filter for INCLUDES: if a target.includes path
        # falls inside a subpackage, Bazel forbids exposing it via
        # `cc_library.includes` (cross-package).  Add a dep on the
        # subpackage's `_headers` target so the headers are reachable
        # via the dep's `-isystem` propagation, and drop the include
        # entry to keep `cc_library.includes` clean.
        _ws_root_local = _find_workspace_root(comp_dir)
        kept_includes = []
        for inc in target.includes:
            inc_abs = os.path.normpath(os.path.join(comp_dir, inc))
            if not _ws_root_local or not inc_abs.startswith(comp_dir + os.sep):
                kept_includes.append(inc)
                continue
            rel_inside = os.path.relpath(inc_abs, comp_dir).replace(os.sep, '/')
            if rel_inside == '.' or rel_inside.startswith('..'):
                kept_includes.append(inc)
                continue
            in_subpkg = None
            for sp in subpkgs:
                if rel_inside == sp or rel_inside.startswith(sp + '/'):
                    in_subpkg = sp
                    break
            if not in_subpkg:
                kept_includes.append(inc)
                continue
            # Walk down to deepest Bazel pkg containing the include.
            parts = rel_inside.split('/')
            deepest_abs = os.path.join(comp_dir, in_subpkg)
            for i in range(2, len(parts) + 1):
                cand = os.path.join(comp_dir, *parts[:i])
                if _is_bazel_package(cand):
                    deepest_abs = cand
            primary = os.path.basename(deepest_abs)
            sub_build = os.path.join(deepest_abs, 'BUILD.bazel')
            if os.path.isfile(sub_build):
                try:
                    sb_text = Path(sub_build).read_text(errors='replace')
                    if ('name = "' + primary + '_headers"') in sb_text:
                        hdr_lbl = ('//' + os.path.relpath(
                            deepest_abs, _ws_root_local).replace(os.sep, '/')
                                   + ':' + primary + '_headers')
                        if hdr_lbl not in target.deps:
                            target.deps.append(hdr_lbl)
                except OSError:
                    pass
        target.includes = kept_includes

        filtered_srcs = []
        cross_pkg_src_labels = []
        for s in target.srcs:
            in_subpkg = None
            for sp in subpkgs:
                if s.startswith(sp + '/'):
                    in_subpkg = sp
                    break
            if not in_subpkg:
                filtered_srcs.append(s)
                continue
            if re.search(r'\.(h|hpp|inl)$', s):
                continue
            if not _ws_root_local:
                continue
            parts = s.split('/')
            deepest_pkg_abs = os.path.join(comp_dir, in_subpkg)
            for i in range(2, len(parts)):
                cand = os.path.join(comp_dir, *parts[:i])
                if _is_bazel_package(cand):
                    deepest_pkg_abs = cand
            pkg_ws_rel = os.path.relpath(
                deepest_pkg_abs, _ws_root_local).replace(os.sep, '/')
            file_abs = os.path.normpath(os.path.join(comp_dir, s))
            file_rel = os.path.relpath(
                file_abs, deepest_pkg_abs).replace(os.sep, '/')
            cross_pkg_src_labels.append('//' + pkg_ws_rel + ':' + file_rel)
            _ensure_exports_files(deepest_pkg_abs, file_rel)
            # Add `_headers` deps for EVERY Bazel package along the chain
            # from comp_dir down to the deepest containing package.  The
            # .c file might `#include` siblings or parent-relative headers
            # that live in the deepest subpkg, but it may also pull in
            # headers from intermediate packages (e.g. tee-supplicant's
            # rpmb.c includes `<linux/types.h>` from `optee_client/inc/`,
            # which is exposed by `//optee_client:optee_client_headers`).
            chain_abs = comp_dir
            chain_parts = []
            for i in range(2, len(parts)):
                chain_parts.append(parts[i - 2])
                chain_abs = os.path.join(comp_dir, *parts[:i - 1])
                if not _is_bazel_package(chain_abs):
                    continue
                primary_pkg_name = os.path.basename(chain_abs)
                hdr_lbl = ('//' + os.path.relpath(
                    chain_abs, _ws_root_local).replace(os.sep, '/')
                           + ':' + primary_pkg_name + '_headers')
                sub_build = os.path.join(chain_abs, 'BUILD.bazel')
                if os.path.isfile(sub_build):
                    try:
                        sb_text = Path(sub_build).read_text(errors='replace')
                        if ('name = "' + primary_pkg_name + '_headers"') in sb_text:
                            if hdr_lbl not in target.deps:
                                target.deps.append(hdr_lbl)
                    except OSError:
                        pass
            # Also the deepest pkg's _headers.
            primary_pkg_name = os.path.basename(deepest_pkg_abs)
            hdr_lbl = '//' + pkg_ws_rel + ':' + primary_pkg_name + '_headers'
            sub_build = os.path.join(deepest_pkg_abs, 'BUILD.bazel')
            if os.path.isfile(sub_build):
                try:
                    sb_text = Path(sub_build).read_text(errors='replace')
                    if ('name = "' + primary_pkg_name + '_headers"') in sb_text:
                        if hdr_lbl not in target.deps:
                            target.deps.append(hdr_lbl)
                except OSError:
                    pass
        target.srcs = filtered_srcs
        if cross_pkg_src_labels:
            existing = getattr(target, '_extra_src_labels', None) or []
            target._extra_src_labels = sorted(set(
                existing + cross_pkg_src_labels))

    # Handle out-of-package sources (paths with "..") — convert to Bazel labels
    external_src_labels = []
    in_pkg_srcs = []
    for s in target.srcs:
        parts = s.replace(os.sep, '/').split('/')
        if '..' in parts:
            abs_src = os.path.normpath(os.path.join(comp_dir, s))
            ws_root = _find_workspace_root(comp_dir)
            ws_root_abs = os.path.abspath(ws_root) if ws_root else ''
            # Find Bazel package containing this source (stop at workspace root)
            pkg_dir = os.path.dirname(abs_src)
            found_build = False
            while pkg_dir and pkg_dir != os.path.dirname(pkg_dir):
                if ws_root_abs and len(pkg_dir) < len(ws_root_abs):
                    break
                if _is_bazel_package(pkg_dir):
                    found_build = True
                    break
                pkg_dir = os.path.dirname(pkg_dir)
            # If no BUILD found, use the source's directory as package
            if not found_build:
                pkg_dir = os.path.dirname(abs_src)
            if pkg_dir and ws_root:
                pkg_rel = os.path.relpath(pkg_dir, ws_root).replace(os.sep, '/')
                file_rel = os.path.relpath(abs_src, pkg_dir).replace(os.sep, '/')
                label = '//' + pkg_rel + ':' + file_rel
                # Ensure exports_files in dep package BUILD (may redirect to subpackage)
                actual_pkg_dir, actual_file_rel = _ensure_exports_files(pkg_dir, file_rel)
                if actual_pkg_dir != pkg_dir:
                    pkg_rel = os.path.relpath(actual_pkg_dir, ws_root).replace(os.sep, '/')
                    label = '//' + pkg_rel + ':' + actual_file_rel
                external_src_labels.append(label)
            else:
                in_pkg_srcs.append(s)
        else:
            in_pkg_srcs.append(s)
    target.srcs = in_pkg_srcs

    # Merge cross-package src labels stashed earlier by the subpkg-filter
    # path (where srcs that fell inside `optee_client/tee-supplicant/src/`
    # etc. were converted to `//subpkg:file.c` labels).
    extra_labels = getattr(target, '_extra_src_labels', None) or []
    for _lbl in extra_labels:
        if _lbl not in external_src_labels:
            external_src_labels.append(_lbl)

    if target.srcs:
        src_dirs = set(os.path.dirname(s) or '.' for s in target.srcs)
        exts = set(os.path.splitext(s)[1] for s in target.srcs)

        if len(target.srcs) > 3 and len(src_dirs) <= 3:
            # Use glob for sources
            src_patterns = []
            for d in sorted(src_dirs):
                prefix = f'{d}/' if d != '.' else ''
                for ext in sorted(exts):
                    src_patterns.append(f'"{prefix}*{ext}"')
            all_patterns = src_patterns + hdr_patterns

            # Compute exclude list: source files in globbed dirs NOT in the
            # compiled source list (prevents unused .c files from being compiled)
            src_relpaths = set(target.srcs)
            src_excludes = []
            for d in sorted(src_dirs):
                abs_d = os.path.join(comp_dir, d) if d != '.' else comp_dir
                if os.path.isdir(abs_d):
                    for fn in sorted(os.listdir(abs_d)):
                        if re.search(r'\.(c|cc|cpp|cxx|C|S|s)$', fn):
                            rel = f'{d}/{fn}' if d != '.' else fn
                            if rel not in src_relpaths:
                                prefix = f'{d}/' if d != '.' else ''
                                src_excludes.append(f'"{prefix}{fn}"')
            all_excludes = subpkg_excludes + src_excludes
            if external_src_labels:
                ext_items = ', '.join(f'"{lbl}"' for lbl in sorted(external_src_labels))
                if all_excludes:
                    lines.append(f'    srcs = [{ext_items}] + glob([{", ".join(all_patterns)}], exclude = [{", ".join(all_excludes)}], allow_empty = True),')
                else:
                    lines.append(f'    srcs = [{ext_items}] + glob([{", ".join(all_patterns)}], allow_empty = True),')
            elif all_excludes:
                lines.append(f'    srcs = glob([{", ".join(all_patterns)}], exclude = [{", ".join(all_excludes)}], allow_empty = True),')
            else:
                lines.append(f'    srcs = glob([{", ".join(all_patterns)}], allow_empty = True),')
        else:
            # Explicit source list
            lines.append('    srcs = [')
            for lbl in sorted(external_src_labels):
                lines.append(f'        "{lbl}",')
            for s in sorted(target.srcs):
                lines.append(f'        "{s}",')
            if hdr_patterns:
                lines.append('    ] + glob([' + ', '.join(hdr_patterns) + '], allow_empty = True),')
            else:
                lines.append('    ],')
    elif external_src_labels:
        # target.srcs is empty but we have cross-package src labels (every
        # in-pkg source got rewritten because all .c files lived under a
        # subpackage — the tee-supplicant binary case).  Emit them as the
        # explicit srcs list plus the header glob.
        lines.append('    srcs = [')
        for lbl in sorted(external_src_labels):
            lines.append(f'        "{lbl}",')
        if hdr_patterns:
            lines.append('    ] + glob([' + ', '.join(hdr_patterns) + '], allow_empty = True),')
        else:
            lines.append('    ],')
    elif hdr_patterns:
        lines.append(f'    srcs = glob([{", ".join(hdr_patterns)}], allow_empty = True),')

    # Public headers and textual_hdrs (cc_library only; cc_binary doesn't support these)
    if rule == "cc_library":
        pub_hdr_dirs = discover_headers(comp_dir)
        if pub_hdr_dirs:
            patterns = []
            for hd in pub_hdr_dirs:
                patterns.append(f'"{hd}/**/*.h"')
                patterns.append(f'"{hd}/**/*.hpp"')
                patterns.append(f'"{hd}/**/*.inl"')
            if subpkg_excludes:
                lines.append(f'    hdrs = glob([{", ".join(patterns)}], exclude = [{", ".join(subpkg_excludes)}], allow_empty = True),')
            else:
                lines.append(f'    hdrs = glob([{", ".join(patterns)}], allow_empty = True),')
        else:
            # No standard header dirs — expose all headers for dependents
            if subpkg_excludes:
                lines.append(f'    hdrs = glob(["**/*.h", "**/*.hpp", "**/*.inl"], exclude = [{", ".join(subpkg_excludes)}], allow_empty = True),')
            else:
                lines.append('    hdrs = glob(["**/*.h", "**/*.hpp", "**/*.inl"], allow_empty = True),')
        # textual_hdrs — make .c/.inl files available for #include "../../foo.c" patterns
        if subpkg_excludes:
            lines.append(f'    textual_hdrs = glob(["**/*.c", "**/*.inl", "**/*.ci", "**/*.S", "**/*.s"], exclude = [{", ".join(subpkg_excludes)}], allow_empty = True),')
        else:
            lines.append('    textual_hdrs = glob(["**/*.c", "**/*.inl", "**/*.ci", "**/*.S", "**/*.s"], allow_empty = True),')

    # Includes (local only — external ones are resolved to deps by post_process_target)
    if target.includes:
        filtered_incs = [inc for inc in target.includes
                         if not any(inc == sp or inc.startswith(sp + '/') for sp in subpkgs)]
        if filtered_incs:
            lines.append('    includes = [')
            for inc in filtered_incs:
                lines.append(f'        "{inc}",')
            lines.append('    ],')

    # Separate string-valued defines (with quotes) from plain defines.
    # String-valued ones go into copts as -D flags because Bazel's
    # defines attribute strips backslash escapes.
    plain_defines = []
    string_define_copts = []
    if target.defines:
        for d in target.defines:
            if '="' in d and d.endswith('"'):
                # e.g. QH_LOG_USER_CONTEXT_NAME="libfusa-driver"
                # Escape inner quotes so they survive Bazel's shell quoting:
                # BUILD file gets '-DFOO=\"bar\"' which passes -DFOO="bar"
                # to the compiler, giving a proper string literal.
                eq_pos = d.index('="')
                name_part = d[:eq_pos]
                val_part = d[eq_pos+2:-1]  # strip =" and trailing "
                string_define_copts.append('-D' + name_part + '=\\\\"' + val_part + '\\\\"')
            elif '=\\"' in d and d.endswith('\\"'):
                # e.g. BINARY_PREFIX=\"LT\" (backslash-escaped quotes from Makefile)
                eq_pos = d.index('=\\"')
                name_part = d[:eq_pos]
                val_part = d[eq_pos+3:-2]  # strip =\" and trailing \"
                string_define_copts.append('-D' + name_part + '=\\\\"' + val_part + '\\\\"')
            else:
                plain_defines.append(d)
    if plain_defines:
        lines.append('    defines = [')
        for d in plain_defines:
            if '"' in d:
                lines.append(f"        '{d}',")
            else:
                lines.append(f'        "{d}",')
        lines.append('    ],')

    # Copts (includes string-valued -D defines that need quote preservation)
    # Prepend -iquote for every local include dir so that #include "foo.h"
    # finds package-internal headers BEFORE any -I copt that might point to
    # a shadow-prone external dir (e.g. install/usr/include).  -iquote dirs
    # are always searched before -I dirs by gcc, regardless of cmd-line order.
    iquote_copts = []
    try:
        ws_root_local = _find_ws_root(comp_dir)
    except Exception:
        ws_root_local = None
    if ws_root_local and target.includes:
        pkg_rel = os.path.relpath(comp_dir, ws_root_local).replace(os.sep, '/')
        for inc in target.includes:
            if any(inc == sp or inc.startswith(sp + '/') for sp in subpkgs):
                continue
            full = pkg_rel if inc == '.' else (pkg_rel + '/' + inc)
            iquote_copts.append('-iquote')
            iquote_copts.append(full)
    all_copts = iquote_copts + list(target.copts) + string_define_copts
    if all_copts:
        lines.append('    copts = [')
        for c in all_copts:
            if '"' in c:
                lines.append(f"        '{c}',")
            else:
                lines.append(f'        "{c}",')
        lines.append('    ],')

    # Deps — for cc_library use implementation_deps to prevent transitive
    # include leaking (e.g., a dep's install headers contaminating consumers).
    if target.deps:
        dep_attr = 'implementation_deps' if rule == 'cc_library' else 'deps'
        lines.append(f'    {dep_attr} = [')
        for dep in target.deps:
            lines.append(f'        "{dep}",')
        lines.append('    ],')

    # Linkopts (post_process_target combines -L paths and -l libs)
    if target.linkopts:
        lines.append('    linkopts = [')
        for lo in target.linkopts:
            lines.append(f'        "{lo}",')
        lines.append('    ],')
    elif target.libs:
        # Fallback: only emit system libs (static analysis mode without post-processing)
        sys_libs = [lib for lib in target.libs if _is_system_lib(lib)]
        if sys_libs:
            lines.append('    linkopts = [')
            for lib in sys_libs:
                lines.append(f'        "-l{lib}",')
            lines.append('    ],')


    # Visibility
    lines.append('    visibility = ["//visibility:public"],')

    lines.append(')')
    lines.append('')
    return lines


# ═══════════════════════════════════════════════════════════════════════════════
# Directory Walker (recursive mode)
# ═══════════════════════════════════════════════════════════════════════════════

def _delegation_targets(dirpath):
    """If the Makefile in dirpath only delegates building to subdirectories
    (no local source files to compile), return the list of subdir names it
    delegates to. Otherwise return [].

    The component's BUILD.bazel should live at the parent (delegating) level
    rather than inside each delegated subdir, since the parent represents the
    logical component.
    """
    # If the directory has any local C/C++ sources, it's a real build dir
    try:
        for f in sorted(os.listdir(dirpath)):
            if f.endswith(('.c', '.cpp', '.cc', '.cxx', '.S', '.s')):
                return []
    except OSError:
        return []

    text = ''
    for mf_name in ('Makefile', 'makefile', 'GNUmakefile'):
        mf_path = os.path.join(dirpath, mf_name)
        if os.path.isfile(mf_path):
            try:
                text += Path(mf_path).read_text(errors='replace') + '\n'
            except Exception:
                pass

    if not text:
        return []

    targets = set()
    # "$(MAKE) -C <subdir>" or "${MAKE} -C <subdir>"
    for m in re.finditer(r'\$[\(\{]MAKE[\)\}]\s+(?:[\w=\-]+\s+)*-C\s+(\S+)', text):
        sub = m.group(1).strip().rstrip('/')
        # Skip variable references
        if sub and not sub.startswith('$') and not sub.startswith('-'):
            targets.add(sub)

    # SUBDIRS/EARLY_DIRS/LATE_DIRS = a b c   (with recurse.mk)
    if 'recurse.mk' in text or '$(MAKE)' in text or '${MAKE}' in text:
        for m in re.finditer(
            r'^\s*(?:SUB(?:_)?DIRS|EARLY_DIRS|LATE_DIRS|DIRS)\s*[:+]?=\s*([^\n#]+)',
            text, re.MULTILINE):
            for tok in m.group(1).split():
                tok = tok.strip().rstrip('/')
                if tok and not tok.startswith('$') and not tok.startswith('-'):
                    targets.add(tok)

    # Only treat as delegating if the listed subdirs actually exist
    valid = []
    for t in sorted(targets):
        sub_path = os.path.join(dirpath, t)
        if os.path.isdir(sub_path):
            valid.append(t)
    return valid


def find_makefile_dirs(root_dir):
    """Find directories containing Makefiles under root_dir.

    When a directory's Makefile only delegates to subdirectories (e.g.
    "$(MAKE) -C src"), keep the PARENT (component-level) directory and
    SKIP the delegated subdirectories. This keeps one BUILD.bazel per
    logical component rather than one per Makefile.
    """
    makefile_names = {'Makefile', 'makefile', 'GNUmakefile', 'Makefile.qnx',
                     'common.mk', 'Makefile.in'}
    dirs = []
    skip_paths = set()
    for dirpath, dirnames, filenames in os.walk(root_dir):
        base = os.path.basename(dirpath)
        if base in ('out', 'build', '.git', 'DEBIAN', '__pycache__', 'node_modules'):
            dirnames[:] = []
            continue
        if makefile_names.intersection(filenames):
            dirs.append(dirpath)
            # If this dir delegates to subdirs, mark them for skipping
            for sub in _delegation_targets(dirpath):
                skip_paths.add(os.path.abspath(os.path.join(dirpath, sub)))
    # Filter out delegated subdirs (and any deeper dirs under them)
    filtered = []
    for d in dirs:
        d_abs = os.path.abspath(d)
        if any(d_abs == sp or d_abs.startswith(sp + os.sep) for sp in skip_paths):
            continue
        filtered.append(d)
    return sorted(filtered)


# ═══════════════════════════════════════════════════════════════════════════════
# Output & Main
# ═══════════════════════════════════════════════════════════════════════════════

def print_analysis(target, comp_dir):
    """Print analysis of what was found."""
    print(f"\n{'=' * 60}")
    print(f"  Directory: {comp_dir}")
    print(f"  Target:    {target.name} ({target.target_type})")
    print(f"{'=' * 60}")
    print(f"  Sources ({len(target.srcs)}):")
    for s in target.srcs[:10]:
        print(f"    - {s}")
    if len(target.srcs) > 10:
        print(f"    ... and {len(target.srcs) - 10} more")
    print(f"  Includes:  {target.includes}")
    print(f"  Defines:   {target.defines[:5]}{'...' if len(target.defines) > 5 else ''}")
    print(f"  Copts:     {target.copts}")
    print(f"  Libs:      {target.libs}")
    if target.deps:
        print(f"  Kconfig:   {target.deps}")
    if target.exclude_srcs:
        print(f"  Excluded:  {target.exclude_srcs}")
    print()




# ═══════════════════════════════════════════════════════════════════════════════
# Build Log Parser
# ═══════════════════════════════════════════════════════════════════════════════

# Compiler binary patterns to recognize compile/link commands
_COMPILER_RE = re.compile(
    r'(?:ccache\s+)?'
    r'(?:\S+/)?'
    r'(gcc|g\+\+|cc|c\+\+|clang|clang\+\+|'
    r'aarch64[\w-]*-gcc|aarch64[\w-]*-g\+\+|'
    r'arm[\w-]*-gcc|arm[\w-]*-g\+\+|'
    r'[\w-]*-gcc|[\w-]*-g\+\+|'
    r'qcc|q\+\+|nto[\w-]*-gcc|nto[\w-]*-g\+\+)'
    r'\s',
    re.IGNORECASE
)

# Archive command pattern
_AR_RE = re.compile(
    r'(?:\S+/)?(ar|aarch64[\w-]*-ar|arm[\w-]*-ar|[\w-]*-ar)\s+'
    r'-?[rcs]{2,}',
    re.IGNORECASE
)


def parse_build_log(output, comp_dir):
    """Parse build log output to extract build info for a component.

    Returns a list of BuildTarget when multiple link outputs are detected,
    or a single BuildTarget for backward compatibility when there is only one.
    """
    comp_dir = os.path.abspath(comp_dir)
    dir_name = os.path.basename(comp_dir)

    all_srcs = []
    all_includes = set()
    all_defines = set()
    all_copts = set()

    # Track per-source info: source_path -> obj_basename (without .o)
    src_to_obj = {}
    # Track per-source compile flags (used by multi-target assignment so each
    # link output only inherits the -I/-D/-W flags from its own compile lines).
    # source_path -> {'inc': set, 'def': set, 'co': set}
    src_to_flags = {}

    # Collect link outputs: list of (name, type, obj_basenames, libs, link_dirs)
    link_outputs = []
    _link_out_paths = {}  # (name, type) -> output path from `-o ...`

    # Track Makefile directory context (from "Entering directory" markers)
    make_dir_context = comp_dir  # current Make working directory
    # Map: make_dir_context -> set of source paths compiled in that context
    context_srcs = {}

    for line in output.splitlines():
        line = line.strip()
        if not line:
            continue

        # Track Make directory changes
        m_enter = re.search(r"Entering directory '([^']+)'", line)
        if m_enter:
            make_dir_context = m_enter.group(1)
            continue

        # --- Compile command ---
        if _COMPILER_RE.search(line) and ' -c ' in line:
            prev_count = len(all_srcs)
            # Parse into per-line sets so we can attribute flags to the
            # specific source compiled on this line, then fold into the
            # log-wide union for the single-target code path.
            cur_inc, cur_def, cur_co = set(), set(), set()
            _parse_compile_line(line, comp_dir, all_srcs, cur_inc,
                                cur_def, cur_co)
            all_includes |= cur_inc
            all_defines |= cur_def
            all_copts |= cur_co
            # Map newly added sources to their .o basename and directory context
            if len(all_srcs) > prev_count:
                src = all_srcs[-1]
                obj_base = os.path.splitext(os.path.basename(src))[0]
                src_to_obj[src] = obj_base
                context_srcs.setdefault(make_dir_context, set()).add(src)
                src_to_flags[src] = {
                    'inc': cur_inc,
                    'def': cur_def,
                    'co': cur_co,
                }

        # --- Shared link command ---
        elif _COMPILER_RE.search(line) and (' -shared ' in line or '-Wl,-soname' in line or '-Wl,-h' in line):
            libs = []
            link_dirs = []
            _parse_link_line(line, libs, link_dirs, comp_dir)
            name = ''
            # Accept both `-Wl,-h,libX.so.N` and `-Wl,-hlibX.so.N` (qcc emits
            # the latter; `,?` makes the comma after the option name optional).
            m = re.search(r'-Wl,-(?:soname|h),?([\w.+-]+)', line)
            if m:
                soname = m.group(1)
                name = re.sub(r'^lib', '', soname)
                name = re.sub(r'\.so(\.\d+)*$', '', name)
            if not name:
                m = re.search(r'-o\s+(\S+)', line)
                if m:
                    bn = os.path.basename(m.group(1))
                    name = re.sub(r'^lib', '', bn)
                    name = re.sub(r'\.so(\.\d+)*$', '', name)
            obj_names = set(re.sub(r'\.o$', '', t) for t in line.split() if t.endswith('.o'))
            link_outputs.append((name, 'shared_library', obj_names, libs, link_dirs, []))

        # --- Static archive command ---
        elif _AR_RE.search(line):
            name = ''
            m = re.search(r'\s(\S+\.a)\b', line)
            if m:
                bn = os.path.basename(m.group(1))
                name = re.sub(r'^lib', '', bn)
                name = re.sub(r'S?\.a$', '', name)
            obj_names = set(re.sub(r'\.o$', '', t) for t in line.split() if t.endswith('.o'))
            link_outputs.append((name, 'library', obj_names, [], [], []))

        # --- QNX qcc static archive (qcc -a libX.a obj...) ---
        elif _COMPILER_RE.search(line) and ' -a ' in line and ' -c ' not in line:
            pass  # rare, skip

        # --- Binary link (no -shared, no -c, has -o) ---
        elif (_COMPILER_RE.search(line) and ' -o ' in line
              and ' -c ' not in line and ' -shared ' not in line):
            libs = []
            link_dirs = []
            _parse_link_line(line, libs, link_dirs, comp_dir)
            name = ''
            out_path = ''
            m = re.search(r'-o\s+(\S+)', line)
            if m:
                out_path = m.group(1)
                bn = os.path.basename(out_path)
                if not re.search(r'\.(so|a|o)(\.|$)', bn):
                    name = bn
            obj_names = set(re.sub(r'\.o$', '', t) for t in line.split() if t.endswith('.o'))
            # Capture special link flags that survive to Bazel linkopts.
            # QNX startup binaries link with `-r -Bstatic -nostartup -Wl,-u_start`.
            # `-nostartup` is a qcc-spec flag — translate to gcc equivalents.
            extra_lo = []
            for tok in line.split():
                if tok in ('-r', '-Bstatic', '-nostartfiles', '-nostdlib'):
                    if tok not in extra_lo:
                        extra_lo.append(tok)
                elif tok == '-nostartup':
                    for _eq in ('-nostartfiles', '-nostdlib'):
                        if _eq not in extra_lo:
                            extra_lo.append(_eq)
                elif tok.startswith('-Wl,-u') or tok.startswith('-Wl,--undefined'):
                    if tok not in extra_lo:
                        extra_lo.append(tok)
            link_outputs.append((name, 'binary', obj_names, libs, link_dirs, extra_lo))
            # Track the link's output path so the candidate-source picker
            # can disambiguate duplicate-basename sources by checking which
            # candidate's source dir is a prefix of the binary's output
            # path (e.g. for `-o .../gpio/test/aarch64/le/gpio_test`, the
            # `test/main.cpp` candidate wins over `debug/main.c` and
            # `resmgr/main.c`).
            if name and out_path:
                _link_out_paths[(name, 'binary')] = out_path

    # QNX Makefiles often link the same target twice (once under `install`,
    # once under `all`).  Dedup by (name, type) so we don't emit duplicate
    # Bazel targets.  Merge their libs/link_dirs into the kept entry.
    if len(link_outputs) > 1:
        _dedup = {}
        _order = []
        for _nm, _tp, _objs, _libs, _ld, _xlo in link_outputs:
            _key = (_nm, _tp)
            if _key not in _dedup:
                _dedup[_key] = [_nm, _tp, set(_objs), list(_libs), list(_ld), list(_xlo)]
                _order.append(_key)
            else:
                _dedup[_key][2] |= set(_objs)
                for _l in _libs:
                    if _l not in _dedup[_key][3]:
                        _dedup[_key][3].append(_l)
                for _l in _ld:
                    if _l not in _dedup[_key][4]:
                        _dedup[_key][4].append(_l)
                for _l in _xlo:
                    if _l not in _dedup[_key][5]:
                        _dedup[_key][5].append(_l)
        link_outputs = [
            (e[0], e[1], e[2], e[3], e[4], e[5]) for k in _order for e in (_dedup[k],)
        ]

    # Resolve name collisions between sibling link outputs in the same log.
    # QNX commonly produces a `libfoo.so` (target name `foo`) AND a `foo`
    # binary in the same Makefile (e.g. hardware/camsys → libcamsys.so +
    # sbin/camsys).  Both would land as Bazel targets named `foo`, which
    # Bazel rejects.  Rename the conflicting binary with a `_bin` suffix.
    _seen_lib_names = set()
    _seen_bin_names = set()
    for _i, _lo in enumerate(link_outputs):
        _nm, _tp, _objs, _libs, _ld, _xlo = _lo
        if _tp in ('shared_library', 'library'):
            _seen_lib_names.add(_nm)
        elif _tp == 'binary':
            _seen_bin_names.add(_nm)
    if _seen_lib_names & _seen_bin_names:
        _collide = _seen_lib_names & _seen_bin_names
        for _i, _lo in enumerate(link_outputs):
            _nm, _tp, _objs, _libs, _ld, _xlo = _lo
            if _tp == 'binary' and _nm in _collide:
                link_outputs[_i] = (_nm + '_bin', _tp, _objs, _libs, _ld, _xlo)

    # ---- Build targets from link outputs ----
    if len(link_outputs) <= 1:
        # Single target - original behavior
        target_name = ''
        target_type = 'library'
        all_libs_list = []
        all_link_dirs_list = []
        single_obj_names = set()
        single_extra_lo = []
        if link_outputs:
            lo = link_outputs[0]
            target_name, target_type = lo[0], lo[1]
            single_obj_names = lo[2]
            all_libs_list, all_link_dirs_list = lo[3], lo[4]
            single_extra_lo = lo[5]
        if not target_name:
            target_name = re.sub(r'^lib', '', dir_name)
        target = BuildTarget()
        target.name = target_name
        target.target_type = target_type
        # If the link command lists explicit `.o` inputs AND that set is a
        # proper subset of the .c files we compiled, only include sources
        # matching those .o names.  This is critical for QNX startup-style
        # packages where Make compiles many .c files but the binary's
        # partial link uses only a handful — listing the rest would create
        # multiple-definition errors against the prebuilt static archive
        # the binary links against (libstartup.a etc.).
        all_obj_basenames = set(
            os.path.splitext(os.path.basename(s))[0] for s in all_srcs
        )
        if (single_obj_names
                and single_obj_names < all_obj_basenames):
            # Build obj_basename -> ordered list of srcs.  When multiple
            # sources share an obj name (QNX EXTRA_SRCVPATH override
            # pattern, e.g. board-specific `init_cpuinfo.c` overriding the
            # generic lib version) Make's last-compile-wins behavior takes
            # the LATER source, so we do the same here.
            _obj_srcs = {}
            for _s in all_srcs:
                _ob = os.path.splitext(os.path.basename(_s))[0]
                _obj_srcs.setdefault(_ob, []).append(_s)
            filtered = []
            for _ob in single_obj_names:
                _cands = _obj_srcs.get(_ob)
                if _cands:
                    filtered.append(_cands[-1])
            target.srcs = _resolve_srcs_against_disk(_dedupe(filtered), comp_dir)
        else:
            target.srcs = _resolve_srcs_against_disk(_dedupe(all_srcs), comp_dir)
        # Sort includes by depth descending (deeper paths first) so a
        # specific path's same-named header shadows a generic one — see
        # `target.includes` sort above for the variant.h rationale.
        target.includes = sorted(all_includes, key=lambda x: (-x.count('/'), x))
        target.defines = sorted(all_defines)
        target.copts = sorted(all_copts)
        target.libs = _dedupe(all_libs_list)
        target.link_dirs = _dedupe(all_link_dirs_list)
        if single_extra_lo:
            target.linkopts = list(single_extra_lo)
        return target

    # Multiple targets: assign sources to link outputs by matching .o basenames.
    # Use Make directory context (from "Entering directory" markers) to
    # correctly identify which sources were compiled for each link output.
    targets = []
    assigned_srcs = set()

    # Build reverse map: obj_basename -> [source_paths]
    obj_to_srcs = {}
    for src in all_srcs:
        obj_base = src_to_obj.get(src, os.path.splitext(os.path.basename(src))[0])
        obj_to_srcs.setdefault(obj_base, []).append(src)

    # Build per-link-output context: which sources were compiled in
    # directories matching each link output name
    link_context_srcs = {}
    # Collect all link output names for exclusion
    all_lnames = set(ln for (ln, _, _, _, _, _) in link_outputs if ln)
    for (lname, ltype, obj_names, libs, link_dirs, extra_lo) in link_outputs:
        ctx_srcs = set()
        for ctx_dir, srcs_set in sorted(context_srcs.items()):
            # Match context dir to link output name, but exclude dirs
            # that contain another link output's name as a deeper subdir.
            ctx_norm = ctx_dir.replace(os.sep, '/')
            if not lname:
                continue
            if '/' + lname + '/' in ctx_norm + '/' or ctx_norm.endswith('/' + lname):
                # Check that no OTHER link output name appears deeper
                # e.g. for "hrut_ddr_ecc", reject ".../hrut_ddr_ecc/hrut_ddr_misc/..."
                idx = ctx_norm.rfind('/' + lname + '/')
                if idx < 0:
                    idx = ctx_norm.rfind('/' + lname)
                remainder = ctx_norm[idx + len('/' + lname):]
                other_match = False
                for other_ln in all_lnames:
                    if other_ln != lname and ('/' + other_ln + '/' in remainder + '/' or
                                              remainder.endswith('/' + other_ln)):
                        other_match = True
                        break
                if not other_match:
                    ctx_srcs |= srcs_set
        link_context_srcs[lname] = ctx_srcs

    for (lname, ltype, obj_names, libs, link_dirs, extra_lo) in link_outputs:
        srcs_for_target = []
        ctx_srcs = link_context_srcs.get(lname, set())
        link_out_path = _link_out_paths.get((lname, ltype), '').replace(os.sep, '/')
        for obj_base in sorted(obj_names):
            candidates = obj_to_srcs.get(obj_base, [])
            if len(candidates) == 1:
                srcs_for_target.append(candidates[0])
                assigned_srcs.add(candidates[0])
            elif len(candidates) > 1:
                # Strategy 0: prefer the candidate whose source directory
                # appears as a path segment in the link's output path.
                # E.g. gpio_test's `-o .../gpio/test/aarch64/le/gpio_test`
                # contains `/test/` — so among `debug/main.c`,
                # `resmgr/main.c`, `test/main.cpp`, only `test/main.cpp`
                # wins.  This disambiguates QNX's recursive Make layout
                # where each variant subdir contains a `main.{c,cpp}`.
                if link_out_path:
                    path_matches = []
                    for src in candidates:
                        src_dir = (os.path.dirname(src) or '').replace(os.sep, '/')
                        if not src_dir:
                            continue
                        # Match the deepest path segment (e.g. `test` from
                        # `test/main.cpp`) against the link output's path.
                        tail = src_dir.rsplit('/', 1)[-1]
                        if tail and ('/' + tail + '/') in link_out_path:
                            path_matches.append(src)
                    if len(path_matches) == 1:
                        srcs_for_target.append(path_matches[0])
                        assigned_srcs.add(path_matches[0])
                        continue

                # Strategy 1: use context_srcs — only pick candidates that
                # were compiled in this link output's Make directory context
                ctx_matches = [s for s in candidates if s in ctx_srcs]
                if len(ctx_matches) == 1:
                    srcs_for_target.append(ctx_matches[0])
                    assigned_srcs.add(ctx_matches[0])
                    continue

                # Strategy 2: match source directory to link output name
                matched = False
                for src in candidates:
                    src_dir = os.path.dirname(src) or '.'
                    if lname and (src_dir == lname or src_dir.endswith('/' + lname)):
                        srcs_for_target.append(src)
                        assigned_srcs.add(src)
                        matched = True
                        break
                if not matched:
                    # Fallback: add all candidates (old behavior)
                    for src in candidates:
                        srcs_for_target.append(src)
                        assigned_srcs.add(src)
        # Union of compile flags from THIS target's sources only — avoids
        # cross-contamination between sibling targets in the same log.
        t_inc, t_def, t_co = set(), set(), set()
        for s in srcs_for_target:
            fl = src_to_flags.get(s)
            if not fl:
                continue
            t_inc |= fl['inc']
            t_def |= fl['def']
            t_co |= fl['co']
        # Fallback: if we have no per-source flags (e.g. parser failed to
        # attribute any), use the log-wide union so we don't emit an empty
        # target.
        if not (t_inc or t_def or t_co) and srcs_for_target:
            t_inc, t_def, t_co = all_includes, all_defines, all_copts

        t = BuildTarget()
        t.name = lname if lname else re.sub(r'^lib', '', dir_name)
        t.target_type = ltype
        t.srcs = _resolve_srcs_against_disk(_dedupe(srcs_for_target), comp_dir)
        t.includes = sorted(t_inc, key=lambda x: (-x.count('/'), x))
        t.defines = sorted(t_def)
        t.copts = sorted(t_co)
        t.libs = _dedupe(libs)
        t.link_dirs = _dedupe(link_dirs)
        targets.append(t)

    # Any unassigned sources go into the first target. Also fold their
    # per-source flags into that target so we don't lose includes/defines
    # from compile lines whose .o couldn't be matched to a link output.
    unassigned = [s for s in all_srcs if s not in assigned_srcs]
    if unassigned and targets:
        targets[0].srcs = _dedupe(targets[0].srcs + unassigned)
        u_inc, u_def, u_co = set(targets[0].includes), set(targets[0].defines), set(targets[0].copts)
        for s in unassigned:
            fl = src_to_flags.get(s)
            if not fl:
                continue
            u_inc |= fl['inc']
            u_def |= fl['def']
            u_co |= fl['co']
        targets[0].includes = sorted(u_inc, key=lambda x: (-x.count('/'), x))
        targets[0].defines = sorted(u_def)
        targets[0].copts = sorted(u_co)

    return targets

def _parse_compile_line(line, comp_dir, srcs, includes, defines, copts):
    """Extract source file, includes, defines, flags from a compile command."""
    try:
        tokens = shlex.split(line)
    except ValueError:
        tokens = line.split()

    skip_next = False
    found_src = False
    for i, tok in enumerate(tokens):
        if skip_next:
            skip_next = False
            continue

        if tok == '-c' and i + 1 < len(tokens):
            src = tokens[i + 1]
            src = _make_relative(src, comp_dir)
            if src and re.search(r'\.(c|cc|cpp|cxx|C|S|s)$', src):
                srcs.append(src)
                found_src = True
            skip_next = True
            continue

        if tok.startswith('-I'):
            path = tok[2:] if len(tok) > 2 else (tokens[i+1] if i+1 < len(tokens) else '')
            if len(tok) == 2:
                skip_next = True
            path = _make_relative(path, comp_dir)
            if path and not path.startswith('/'):
                # Filter SDK/toolchain paths (handled by Bazel toolchain)
                abs_inc = os.path.normpath(os.path.join(comp_dir, path))
                if '.conan2' in abs_inc or '/qos' in abs_inc:
                    continue
                includes.add(path)
            continue

        if tok.startswith('-D'):
            d = tok[2:] if len(tok) > 2 else (tokens[i+1] if i+1 < len(tokens) else '')
            if len(tok) == 2:
                skip_next = True
            # Skip QNX build-system noise defines
            if d and d not in ("VARIANT_so", "VARIANT_le", "BUILDENV_qss"):
                defines.add(d)
            continue

        if tok == '-o':
            skip_next = True
            continue

        if tok.startswith('-W') or tok.startswith('-O') or tok.startswith('-f') or tok.startswith('-m'):
            if tok in ('-fPIC',):
                continue
            # Translate QNX qcc -Wc,-<flag> to gcc -<flag>
            m = re.match(r'^-Wc,(.+)$', tok)
            if m:
                inner = m.group(1)
                # Skip dep-tracking flags
                if inner.startswith('-MF,') or inner.startswith('-MT,'):
                    continue
                if inner in ('-MMD', '-MP'):
                    continue
                copts.add(inner)
                continue
            # Normalize -Wa,-I<path> assembler include paths the same way
            # we normalize -I: drop SDK/toolchain paths, make absolute
            # workspace paths workspace-relative so the BUILD is portable.
            m = re.match(r'^-Wa,-I(.+)$', tok)
            if m:
                asm_inc = m.group(1)
                if '.conan2' in asm_inc or '/qos' in asm_inc:
                    continue
                if os.path.isabs(asm_inc):
                    ws = _find_ws_root(comp_dir)
                    if ws:
                        try:
                            rel = os.path.relpath(asm_inc, ws)
                            if rel and not rel.startswith('..') and not os.path.isabs(rel):
                                asm_inc = rel.replace(os.sep, '/')
                        except ValueError:
                            pass
                copts.add('-Wa,-I' + asm_inc)
                continue
            copts.add(tok)

    # QNX qcc: source file may be the last token
    if not found_src and tokens:
        # The `-c` token wasn't directly followed by the source (QNX qcc
        # commonly places `-c` early and the source at the end of the line).
        # Scan all tokens for any source-file-shaped path, including
        # assembly `.S` / `.s` files which the primary path also misses.
        for tok in tokens:
            cand = _make_relative(tok, comp_dir)
            if cand and re.search(r'\.(c|cc|cpp|cxx|C|S|s)$', cand):
                srcs.append(cand)
                break


def _parse_link_line(line, libs, link_dirs=None, comp_dir=None):
    """Extract library names and library search paths from a link command."""
    try:
        tokens = shlex.split(line)
    except ValueError:
        tokens = line.split()

    for tok in tokens:
        if tok.startswith('-l') and len(tok) > 2:
            lib = tok[2:]
            if lib not in libs:
                libs.append(lib)
        elif tok.startswith('-L') and len(tok) > 2 and link_dirs is not None:
            ld = tok[2:]
            if comp_dir:
                ld = _make_relative(ld, comp_dir)
            if ld and ld not in link_dirs:
                link_dirs.append(ld)


def _make_relative(path, comp_dir):
    """Convert an absolute path to relative if under comp_dir."""
    if not path:
        return ''
    if os.path.isabs(path):
        try:
            return os.path.relpath(path, comp_dir)
        except ValueError:
            return ''
    return path


def _dedupe(items):
    """Remove duplicates preserving order."""
    seen = set()
    result = []
    for item in items:
        if item not in seen:
            seen.add(item)
            result.append(item)
    return result


_RESOLVE_SRC_CACHE = {}


def _resolve_srcs_against_disk(srcs, comp_dir):
    """Ensure every src path in `srcs` exists on disk relative to comp_dir.

    The QNX Make build often compiles a source from a deep build subdirectory
    (e.g. `<comp>/sdmmc/aarch64/le/sim_bs.c`) but the compile command in the
    log writes only the bare filename `sim_bs.c`, with the build subdir as
    the working directory.  The script doesn't track per-compile cwd, so the
    captured src path is wrong.  Fix it here:
      * if comp_dir/src exists, keep as-is;
      * else os.walk comp_dir for a file matching the basename and use the
        first hit (cached by basename);
      * else drop the src — it would break the Bazel build otherwise.
    """
    comp_abs = os.path.abspath(comp_dir)
    resolved = []
    for src in srcs:
        if not src:
            continue
        full = os.path.join(comp_abs, src)
        if os.path.isfile(full):
            resolved.append(src)
            continue
        # Try to locate by basename.
        bn = os.path.basename(src)
        cache_key = (comp_abs, bn)
        found = _RESOLVE_SRC_CACHE.get(cache_key)
        if found is None:
            found = ''
            for dp, dns, fns in os.walk(comp_abs):
                if bn in fns:
                    rel = os.path.relpath(os.path.join(dp, bn), comp_abs)
                    found = rel.replace(os.sep, '/')
                    break
            _RESOLVE_SRC_CACHE[cache_key] = found
        if found:
            resolved.append(found)
        # else: drop — file isn't anywhere under comp_dir
    return resolved


def _normalize_targets(result):
    """Normalize parse_build_log return to always be a list."""
    if isinstance(result, list):
        return result
    return [result]


def _normalize_targets(result):
    """Normalize parse_build_log return to always be a list."""
    if isinstance(result, list):
        return result
    return [result]



def _find_source_dir(log_path, log_ts_dir, src_root):
    """Map a log file path back to the source component directory.

    Log paths mirror the source tree:
      <log_ts_dir>/chipcode/j6b_sdk/hbre/libfoo/libfoo.log
    maps to:
      <src_root>/hbre/libfoo/

    A log file legitimately belongs to src_root's tree when its rel-path
    under log_ts_dir is a suffix of src_root's absolute path, or when the
    rel-path joined to src_root is an existing directory.  Otherwise the
    log refers to a different component, e.g. `hbre/stl/stl.log` is not in
    scope when src_root is `.../devc` even though both happen to contain a
    sub-dir named `stl/`.
    """
    rel = os.path.relpath(os.path.dirname(log_path), log_ts_dir)
    rel_norm = rel.replace(os.sep, '/').strip('/')
    if not rel_norm:
        return ''
    candidate = os.path.join(src_root, rel)
    if os.path.isdir(candidate):
        return candidate
    src_root_abs = os.path.abspath(src_root).replace(os.sep, '/').rstrip('/')
    # If src_root itself IS the component the log describes, src_root's
    # absolute path ends with the rel path.  Accept src_root in that case.
    if src_root_abs == '/' + rel_norm or src_root_abs.endswith('/' + rel_norm):
        if os.path.isdir(src_root):
            return src_root
    # Otherwise: try stripping leading components of rel and looking under
    # src_root.  Accept only when the stripped prefix matches the
    # workspace prefix that separates src_root from rel.  Concretely: the
    # candidate's absolute path must end in the full rel-path tail.
    parts = rel_norm.split('/')
    for i in range(1, len(parts)):
        sub_parts = parts[i:]
        candidate = os.path.join(src_root, *sub_parts)
        if not os.path.isdir(candidate):
            continue
        sub_norm = '/'.join(sub_parts)
        # The candidate is acceptable when its absolute path's suffix
        # matches the FULL rel (so the stripped prefix `parts[:i]` is a
        # real ancestor of the matched dir, not an unrelated workspace
        # sibling).  Without this check, `chipcode/j6b_sdk/hbre/stl` would
        # match `<devc-src_root>/stl/` since both end in `stl/`.
        cand_abs = os.path.abspath(candidate).replace(os.sep, '/')
        if cand_abs.endswith('/' + rel_norm):
            return candidate
    return ''


def _fix_stale_exports_files(ws_root, primary_comp_dirs=None):
    """Fix exports_files() entries that reference files inside subpackages.

    After batch generation, some BUILD files may have exports_files()
    with paths that cross into directories that now have their own BUILD
    files (subpackages). This function:
    1. Moves exports_files to the correct subpackage BUILD
    2. Fixes labels in all BUILD files that reference the old path
    """
    # Collect all label rewrites needed: (old_label, new_label)
    label_rewrites = []

    for dirpath, dirnames, filenames in os.walk(ws_root):
        for bname in ('BUILD.bazel', 'BUILD'):
            bp = os.path.join(dirpath, bname)
            if not os.path.isfile(bp):
                continue
            text = Path(bp).read_text(errors='replace')
            if 'exports_files' not in text:
                continue

            new_text = text
            for m in re.finditer(r'^exports_files\(\["([^"]+)"\]\)$', text, re.MULTILINE):
                file_rel = m.group(1)
                parts = file_rel.split('/')
                # Check if any intermediate dir is a subpackage
                actual_pkg = dirpath
                for i in range(len(parts) - 1):
                    subdir = os.path.join(dirpath, *parts[:i+1])
                    if _is_bazel_package(subdir):
                        actual_pkg = subdir

                if actual_pkg != dirpath:
                    # Move exports_files to the subpackage
                    new_file_rel = os.path.relpath(
                        os.path.join(dirpath, file_rel), actual_pkg).replace(os.sep, '/')
                    for sbname in ('BUILD.bazel', 'BUILD'):
                        sbp = os.path.join(actual_pkg, sbname)
                        if os.path.isfile(sbp):
                            sub_text = Path(sbp).read_text(errors='replace')
                            if new_file_rel not in sub_text or 'exports_files' not in sub_text:
                                sub_text += '\nexports_files(["' + new_file_rel + '"])\n'
                                Path(sbp).write_text(sub_text)
                            break
                    # Remove from parent
                    new_text = new_text.replace(m.group(0) + '\n', '')

                    # Compute label rewrite
                    old_pkg_rel = os.path.relpath(dirpath, ws_root).replace(os.sep, '/')
                    new_pkg_rel = os.path.relpath(actual_pkg, ws_root).replace(os.sep, '/')
                    old_label = '//' + old_pkg_rel + ':' + file_rel
                    new_label = '//' + new_pkg_rel + ':' + new_file_rel
                    label_rewrites.append((old_label, new_label))

            if new_text != text:
                Path(bp).write_text(new_text)

    # Apply label rewrites across all BUILD files
    if label_rewrites:
        for dirpath, dirnames, filenames in os.walk(ws_root):
            for bname in ('BUILD.bazel', 'BUILD'):
                bp = os.path.join(dirpath, bname)
                if not os.path.isfile(bp):
                    continue
                text = Path(bp).read_text(errors='replace')
                changed = False
                for old_label, new_label in label_rewrites:
                    if old_label in text:
                        text = text.replace(old_label, new_label)
                        changed = True
                if changed:
                    Path(bp).write_text(text)

    # After exports_files migration, fix deps: when a BUILD file has an -I copt
    # pointing to a directory that now has its own BUILD file (subpackage), add
    # a dep on that subpackage's _headers target.
    # Skip BUILD files inside split component dirs — their sub-targets already
    # have correct deps from _write_split_builds. Only skip dirs that contain
    # sub-BUILD files (indicating they were split).
    _split_roots = set()
    if primary_comp_dirs:
        for pcd in primary_comp_dirs:
            # A split root has sub-dirs with BUILD files
            for sub in sorted(os.listdir(pcd)):
                sub_path = os.path.join(pcd, sub)
                if os.path.isdir(sub_path) and (
                    _is_bazel_package(sub_path)):
                    _split_roots.add(pcd)
                    break
    for dirpath, dirnames, filenames in os.walk(ws_root):
        for bname in ('BUILD.bazel', 'BUILD'):
            bp = os.path.join(dirpath, bname)
            if not os.path.isfile(bp):
                continue
            # Skip if this BUILD is inside a split component dir
            dp_abs = os.path.realpath(dirpath)
            if any(dp_abs == sr or dp_abs.startswith(sr + os.sep) for sr in _split_roots):
                continue
            text = Path(bp).read_text(errors='replace')
            if '-I' not in text:
                continue
            changed = False
            for m in re.finditer(r'"-I([^"]+)"', text):
                inc_path = m.group(1)
                inc_abs = os.path.join(ws_root, inc_path)
                if not os.path.isdir(inc_abs):
                    continue
                # Check if this include dir has its own BUILD file
                if not _is_bazel_package(inc_abs):
                    continue
                # Check if it's a subpackage of any dep we already depend on
                pkg_rel = os.path.relpath(inc_abs, ws_root).replace(os.sep, '/')
                pkg_name = os.path.basename(pkg_rel)
                dep_label = '//' + pkg_rel + ':' + pkg_name + '_headers'
                # Skip self-references
                build_pkg_rel = os.path.relpath(dirpath, ws_root).replace(os.sep, '/')
                self_name = os.path.basename(build_pkg_rel)
                self_label = '//' + build_pkg_rel + ':' + self_name + '_headers'
                if dep_label == self_label:
                    continue
                if dep_label not in text:
                    # Add dep to implementation_deps or deps
                    for dep_attr in ('implementation_deps', 'deps'):
                        dep_m = re.search(dep_attr + r'\s*=\s*\[', text)
                        if dep_m:
                            insert_pos = dep_m.end()
                            text = text[:insert_pos] + '\n        "' + dep_label + '",' + text[insert_pos:]
                            changed = True
                            break
            if changed:
                Path(bp).write_text(text)

    # Fix inline source paths in srcs that cross into subpackages.
    # E.g. "subdir/foo.c" where subdir has a BUILD file -> "//pkg/subdir:foo.c"
    for dirpath, dirnames, filenames in os.walk(ws_root):
        for bname in ('BUILD.bazel', 'BUILD'):
            bp = os.path.join(dirpath, bname)
            if not os.path.isfile(bp):
                continue
            text = Path(bp).read_text(errors='replace')
            if 'srcs' not in text:
                continue
            changed = False
            # Find subpackages within this directory
            subpkgs = set()
            for sd in sorted(os.listdir(dirpath)):
                sd_full = os.path.join(dirpath, sd)
                if os.path.isdir(sd_full) and sd_full != dirpath:
                    if _is_bazel_package(sd_full):
                        subpkgs.add(sd)
            if not subpkgs:
                continue

            # Find inline source paths that cross into subpackages
            new_text = text
            for sp in sorted(subpkgs):
                # Match "subpkg/path/to/file.c" (quoted literal, not glob)
                pattern = r'"(' + re.escape(sp) + r'/[^"*?\[]+\.(?:c|cc|cpp|h|hpp|inl|S|s|asm))"'
                for m in re.finditer(pattern, new_text):
                    src_path = m.group(1)
                    # Skip if it looks like a glob pattern
                    if '*' in src_path or '?' in src_path:
                        continue
                    # Rewrite to label
                    # Find the innermost BUILD file
                    actual_pkg = dirpath
                    parts = src_path.split('/')
                    for i in range(len(parts) - 1):
                        subdir = os.path.join(dirpath, *parts[:i+1])
                        if _is_bazel_package(subdir):
                            actual_pkg = subdir
                    file_rel = os.path.relpath(
                        os.path.join(dirpath, src_path), actual_pkg).replace(os.sep, '/')
                    pkg_rel = os.path.relpath(actual_pkg, ws_root).replace(os.sep, '/')
                    label = '//' + pkg_rel + ':' + file_rel
                    new_text = new_text.replace('"' + src_path + '"', '"' + label + '"')
                    # Ensure exports_files in the subpackage
                    for sbname in ('BUILD.bazel', 'BUILD'):
                        sbp = os.path.join(actual_pkg, sbname)
                        if os.path.isfile(sbp):
                            sub_text = Path(sbp).read_text(errors='replace')
                            if file_rel not in sub_text or 'exports_files' not in sub_text:
                                sub_text += '\nexports_files(["' + file_rel + '"])\n'
                                Path(sbp).write_text(sub_text)
                            break
                    changed = True

            # Also fix glob patterns referencing subpackages — add excludes
            for sp in sorted(subpkgs):
                # Check if any glob pattern would match inside the subpackage
                for gm in re.finditer(r'glob\(\[([^\]]+)\]', new_text):
                    glob_str = gm.group(1)
                    if sp + '/' in glob_str or '**/' in glob_str:
                        # Add exclude for this subpackage if not already excluded
                        exclude_pat = '"' + sp + '/**"'
                        # Find if there's already an exclude
                        pos = gm.end()
                        rest = new_text[pos:pos+200]
                        if 'exclude' in rest:
                            # Check if this specific exclude is already there
                            if exclude_pat not in rest:
                                # Add to existing exclude list
                                excl_m = re.search(r'exclude\s*=\s*\[', rest)
                                if excl_m:
                                    insert_pos = pos + excl_m.end()
                                    new_text = new_text[:insert_pos] + exclude_pat + ', ' + new_text[insert_pos:]
                                    changed = True
                        # Don't add new exclude clauses — too complex

            if changed and new_text != text:
                Path(bp).write_text(new_text)


def process_log_dir(log_dir, src_root, args):
    """Process all per-component logs to generate BUILD files.

    Scans ALL timestamp directories, prefers latest log per component.
    Only processes logs that contain actual compile commands (gcc/qcc/ar).

    Recommended workflow:
      1. Run: ./build.sh clean && ./build.sh all
      2. Run: python3 make2bazel.py <src_root> --log-dir out/debug-qnx-64/log --dry-run
    """
    log_dir = os.path.abspath(log_dir)
    src_root = os.path.abspath(src_root)

    # Gather all timestamped subdirs, newest first
    ts_dirs = []
    for entry in sorted(os.listdir(log_dir), reverse=True):
        full = os.path.join(log_dir, entry)
        if os.path.isdir(full):
            ts_dirs.append(full)

    if not ts_dirs:
        print("ERROR: No timestamped log directories in " + log_dir, file=sys.stderr)
        return

    # Collect logs with compile commands, preferring newest per component
    log_files = []
    seen_comps = set()

    for ts_dir in ts_dirs:
        for dirpath, _, filenames in os.walk(ts_dir):
            for fn in filenames:
                if fn.endswith('.log') and not fn.endswith('_err.log'):
                    comp_name = os.path.splitext(fn)[0]
                    if comp_name in seen_comps:
                        continue
                    full_path = os.path.join(dirpath, fn)
                    try:
                        snippet = open(full_path, 'r', errors='replace').read(50000)
                        if _COMPILER_RE.search(snippet) or _AR_RE.search(snippet):
                            log_files.append((full_path, ts_dir))
                            seen_comps.add(comp_name)
                    except OSError:
                        pass

    print("Found {} component logs with compile commands (from {} timestamp dirs)\n".format(
        len(log_files), len(ts_dirs)))

    # Pre-resolve source directories and filter out parent dirs that contain
    # child components (e.g. camsys/ containing libcam/, libvio/, etc.)
    resolved_dirs = {}  # comp_dir -> (log_path, ts_dir)
    for log_path, ts_dir in sorted(log_files):
        comp_dir = _find_source_dir(log_path, ts_dir, src_root)
        if comp_dir and os.path.isdir(comp_dir):
            comp_abs = os.path.abspath(comp_dir)
            resolved_dirs[comp_abs] = (log_path, ts_dir)

    # Remove group dirs: if dir A contains dir B and both are in the set,
    # skip A ONLY if A has no source files outside its child component dirs
    # (i.e. A is just a group/container, not a real component).
    parent_dirs = set()
    all_comp_abs = sorted(resolved_dirs.keys())
    for i, d1 in enumerate(all_comp_abs):
        children = [d2 for d2 in all_comp_abs[i+1:]
                    if d2.startswith(d1 + os.sep)]
        if not children:
            continue
        # Check if d1 has its own .c/.cpp files outside child dirs
        has_own_sources = False
        for dp, _, fnames in os.walk(d1):
            if any(dp.startswith(c + os.sep) or dp == c for c in children):
                continue  # Inside a child component
            for f in fnames:
                if f.endswith(('.c', '.cpp', '.cc')):
                    has_own_sources = True
                    break
            if has_own_sources:
                break
        if not has_own_sources:
            parent_dirs.add(d1)

    if parent_dirs:
        for pd in parent_dirs:
            del resolved_dirs[pd]
        print("  Filtered {} parent/group directories\n".format(len(parent_dirs)))

    # Register all component directories as known packages for deterministic
    # dep resolution regardless of processing order.
    for comp_abs in resolved_dirs:
        _register_package(comp_abs)
    
    # Also scan for pre-existing BUILD files under src_root
    for _dp, _dns, _fns in os.walk(src_root):
        if 'BUILD.bazel' in _fns or 'BUILD' in _fns:
            _register_package(_dp)
    
    # Pre-create empty BUILD stubs for all component directories so that
    # dep resolution can detect them as Bazel packages (prevents incorrect
    # child-into-parent merging due to alphabetical processing order).
    if not args.dry_run:
        for comp_abs in resolved_dirs:
            stub_path = os.path.join(comp_abs, 'BUILD.bazel')
            if not os.path.isfile(stub_path):
                Path(stub_path).write_text('# placeholder\n')
                _register_package(comp_abs)

    created = 0
    skipped_no_compile = 0
    skipped_exists = 0
    all_dep_builds = {}  # pkg_path -> dep_info for header-only BUILD files
    primary_comp_dirs = {}  # abs_dir -> None, dirs with primary BUILD files
    generated_targets = []  # (bazel_label, target_name) for root BUILD

    # Resolve workspace root for dep label computation
    ws_root = args.workspace_root
    if not ws_root:
        ws_root = _find_workspace_root(src_root)

    # Pre-scan every per-component log under log_dir (NOT just the ones we
    # plan to regenerate this run) to record each link output's direct -l
    # deps.  Needed for two things:
    #   1. Expanding `-l<install_lib>` into the install/ transitive closure
    #      (e.g. -lsecure_storage -> :alog + :hsm_crypto).
    #   2. Telling post_process_target which local targets have FRESH log
    #      info so it can confidently prefer them over install/ cc_imports
    #      (libs whose log is missing keep using install/).
    for _ts_dir in ts_dirs:
        for _dp, _, _fns in os.walk(_ts_dir):
            for _fn in _fns:
                if _fn.endswith('.log') and not _fn.endswith('_err.log'):
                    _register_log_link_deps(os.path.join(_dp, _fn))

    for comp_abs, (log_path, ts_dir) in sorted(resolved_dirs.items()):
        comp_dir = comp_abs
        comp_name = os.path.splitext(os.path.basename(log_path))[0]
        log_text = Path(log_path).read_text(errors='replace')

        # Skip if BUILD already exists
        if not args.overwrite and (
            _is_bazel_package(comp_dir)
        ):
            skipped_exists += 1
            if args.verbose:
                print("  SKIP: {} (BUILD already exists)".format(comp_dir))
            continue

        targets = _normalize_targets(parse_build_log(log_text, comp_dir))

        if args.target_type:
            for t in targets:
                t.target_type = args.target_type

        targets = [t for t in targets if t.srcs]
        if not targets:
            skipped_no_compile += 1
            if args.verbose:
                print("  SKIP: {} (no sources extracted)".format(comp_name))
            continue

        # Use _write_build with skip_deps=True so dep processing
        # happens in one batch at the end (avoids cross-overwrites).
        result = _write_build(targets, comp_dir, args, skip_deps=True)
        if isinstance(result, dict):
            # Merge inc_dirs across components; do NOT overwrite via dict.update
            # (would lose include paths discovered by earlier components).
            for _k, _v in result.items():
                if _k in all_dep_builds:
                    _existing = all_dep_builds[_k]
                    for _d in _v.get('inc_dirs', []):
                        if _d not in _existing.get('inc_dirs', []):
                            _existing.setdefault('inc_dirs', []).append(_d)
                else:
                    all_dep_builds[_k] = _v
            created += 1
        elif result is True:
            created += 1

        # Track this comp_dir and all its split sub-dirs as protected
        if result:
            comp_abs = os.path.abspath(comp_dir)
            # Record for root BUILD generation
            pkg_rel = os.path.relpath(comp_dir, ws_root).replace(os.sep, '/')
            generated_targets.append(('//' + pkg_rel, targets[0].name))
            primary_comp_dirs[comp_abs] = None
            # Also protect split sub-dirs (BUILD.bazel files in subdirs)
            for dirpath, _, filenames in os.walk(comp_abs):
                if 'BUILD.bazel' in filenames and dirpath != comp_abs:
                    primary_comp_dirs[dirpath] = None
        else:
            skipped_no_compile += 1
            if args.verbose:
                print("  SKIP: {} (BUILD generation failed)".format(comp_name))

    # Recursively process deps: full BUILD if build log exists, header-only otherwise
    # Use the first timestamp dir as the log base for dep log lookups
    # Try ALL timestamp dirs for dep log lookup (not just newest)
    log_ts_dir = ts_dirs[0] if ts_dirs else ''
    all_ts_dirs = ts_dirs  # Used by _find_dep_log_multi below
    # Pre-populate 'processed' with all primary component dirs (and split
    # sub-dirs) to prevent dep processing from overwriting them.
    processed = dict(primary_comp_dirs)

    dep_created = 0
    for pkg_path, dep_info in sorted(all_dep_builds.items()):
        dep_dir = dep_info['pkg_abs']
        if dep_dir in processed:
            continue
        # Skip if dep_dir is inside any primary component dir — creating
        # a BUILD there would make it a subpackage, breaking the parent.
        dep_abs = os.path.abspath(dep_dir)
        inside_primary = False
        for pdir in primary_comp_dirs:
            if dep_abs.startswith(pdir + os.sep) and dep_abs != pdir:
                inside_primary = True
                break
        if inside_primary:
            processed[dep_dir] = dep_info
            continue
        # Try each timestamp dir until we find one with a dep log
        found_dep = False
        for try_ts_dir in all_ts_dirs:
            if _find_dep_log(pkg_path, try_ts_dir):
                if _process_dep_recursive(pkg_path, dep_info, try_ts_dir, ws_root,
                                          args, processed):
                    found_dep = True
                    dep_created += 1
                    break
                else:
                    dep_created += 1
                    found_dep = True
                    break
        if not found_dep:
            # No log in any ts dir — use primary ts dir (will fall to static/headers)
            if _process_dep_recursive(pkg_path, dep_info, log_ts_dir, ws_root,
                                      args, processed):
                dep_created += 1
            else:
                dep_created += 1

    # Fix any exports_files that reference files now inside subpackages
    if not args.dry_run:
        _fix_stale_exports_files(ws_root, primary_comp_dirs)

    action = "would be created" if args.dry_run else "created"
    print("\nDone: {} BUILD files {}, {} dep BUILD files, {} skipped (exist), {} skipped (no compile cmds)".format(
        created, action, dep_created, skipped_exists, skipped_no_compile))


# ═══════════════════════════════════════════════════════════════════════════════
# Main
# ═══════════════════════════════════════════════════════════════════════════════

# ─── Filegroup fallback for non-code packaging dirs ──────────────────────
_PACKAGING_HINT_DIRS = (
    'hb-configs', 'hb-init-scripts', 'configs', 'config', 'scripts',
    'systemd', 'etc', 'DEBIAN', 'debian', 'packaging',
)
_PACKAGING_HINT_EXTS = (
    '.service', '.conf', '.yaml', '.yml', '.json', '.sh', '.cfg',
    '.rules', '.target', '.mount', '.timer', '.socket',
)

def _has_packaging_content(comp_dir):
    """True if comp_dir has packaging/config files but no compilable sources."""
    if not os.path.isdir(comp_dir):
        return False
    has_packaging = False
    for entry in sorted(os.listdir(comp_dir)):
        full = os.path.join(comp_dir, entry)
        if os.path.isdir(full) and entry in _PACKAGING_HINT_DIRS:
            has_packaging = True
            break
    if not has_packaging:
        # Scan one level for hint files
        for dp, _, fns in os.walk(comp_dir):
            for fn in fns:
                if fn.endswith(_PACKAGING_HINT_EXTS):
                    has_packaging = True
                    break
            if has_packaging:
                break
            # Limit walk depth
            if dp != comp_dir and os.path.relpath(dp, comp_dir).count(os.sep) >= 1:
                pass
    return has_packaging


def _write_filegroup_build(comp_dir, args):
    """Emit a filegroup-only BUILD.bazel for a packaging-only directory."""
    out_path = os.path.join(comp_dir, 'BUILD.bazel')
    if os.path.isfile(out_path) and not args.overwrite:
        if args.verbose:
            print("  SKIP: {} (BUILD.bazel exists)".format(comp_dir))
        return False
    pkg_name = os.path.basename(comp_dir.rstrip(os.sep))
    # Discover top-level subdirs to expose as individual filegroups
    subdirs = sorted(
        d for d in sorted(os.listdir(comp_dir))
        if os.path.isdir(os.path.join(comp_dir, d)) and not d.startswith('.')
    )
    lines = [
        '# Auto-generated filegroup-only BUILD for packaging-only directory.',
        '# No compilable C/C++ sources detected. Files exposed for downstream',
        '# packaging consumers (systemd units, configs, init scripts, etc.).',
        '',
    ]
    sub_labels = []
    for sd in subdirs:
        label = re.sub(r'[^A-Za-z0-9_]', '_', sd)
        lines += [
            'filegroup(',
            '    name = "{}",'.format(label),
            '    srcs = glob(["{}/**"], exclude = ["**/Makefile", "**/*.mk", "**/Kconfig"]),'.format(sd),
            '    visibility = ["//visibility:public"],',
            ')',
            '',
        ]
        sub_labels.append(':' + label)
    # Aggregate filegroup
    if sub_labels:
        lines += [
            'filegroup(',
            '    name = "{}",'.format(pkg_name),
            '    srcs = [' + ', '.join('"' + s + '"' for s in sub_labels) + '],',
            '    visibility = ["//visibility:public"],',
            ')',
            '',
        ]
    else:
        lines += [
            'filegroup(',
            '    name = "{}",'.format(pkg_name),
            '    srcs = glob(["**/*"], exclude = ["BUILD.bazel", "**/Makefile", "**/*.mk", "**/Kconfig"]),',
            '    visibility = ["//visibility:public"],',
            ')',
            '',
        ]
    if args.dry_run:
        print("--- Would write: " + out_path + " ---")
        print('\n'.join(lines))
        print("--- End ---")
        return True
    Path(out_path).write_text('\n'.join(lines))
    print("  CREATED (filegroup): " + out_path)
    return True


def process_directory(comp_dir, args):
    """Process a single directory. Returns True if BUILD was generated."""
    comp_dir = os.path.abspath(comp_dir)

    # Build log file for single component
    build_log = getattr(args, 'build_log', None)
    if build_log:
        log_path = build_log if os.path.isabs(build_log) else os.path.join(os.getcwd(), build_log)
        if not os.path.isfile(log_path):
            print("  ERROR: Log file not found: " + log_path, file=sys.stderr)
            return False
        output = Path(log_path).read_text(errors='replace')
        print("  Parsing build log: " + log_path)
        targets = _normalize_targets(parse_build_log(output, comp_dir))
        if args.target_type:
            for t in targets:
                t.target_type = args.target_type
        targets = [t for t in targets if t.srcs]
        if not targets:
            if args.verbose:
                print("  SKIP: {} (no compile commands in log)".format(comp_dir))
            return False
        return _write_build(targets, comp_dir, args)

    # Static Makefile parsing (default)
    target = analyze_directory(comp_dir, args.target_type)
    if target is None:
        if args.verbose:
            print("  SKIP: {} (no Makefile found)".format(comp_dir))
        return False
    if not target.srcs:
        if args.verbose:
            print("  SKIP: {} (no sources found)".format(comp_dir))
        return False
    return _write_build(target, comp_dir, args)



def _infer_log_ts_dir(build_log_path):
    """Infer the timestamp log directory from a single --build-log path.

    Given a log path like:
      .../out/debug-qnx-64/log/20260422-07-44/chipcode/j6b_sdk/hbre/libhbmem/libhbmem.log
    Walk up to find the timestamp directory (the one under log/).
    """
    p = os.path.abspath(build_log_path)
    # Walk up looking for a parent named 'log'
    while True:
        parent = os.path.dirname(p)
        if parent == p:
            return ''
        grandparent = os.path.dirname(parent)
        if os.path.basename(grandparent) == 'log':
            return parent  # parent is the timestamp dir
        p = parent


def _find_dep_log(dep_ws_path, log_ts_dir):
    """Find a dependency's build log given its workspace-relative path.

    Tries in order:
      1) <log_ts_dir>/<dep_ws_path>/<dir_name>.log  (name matches directory)
      2) Largest non-error .log file in the log directory
    """
    if not log_ts_dir:
        return ''
    dep_name = os.path.basename(dep_ws_path)
    log_dir = os.path.join(log_ts_dir, dep_ws_path)

    # Try exact match first: dir_name.log
    exact = os.path.join(log_dir, dep_name + '.log')
    if os.path.isfile(exact):
        return exact

    # Fallback: find the largest non-error .log file in the directory
    if not os.path.isdir(log_dir):
        return ''
    candidates = []
    for f in sorted(os.listdir(log_dir)):
        if f.endswith('.log') and not f.endswith('_err.log'):
            candidates.append(os.path.join(log_dir, f))
    if not candidates:
        return ''
    # Pick the largest file (most likely to have compile commands)
    return max(candidates, key=os.path.getsize)



def _process_dep_recursive(dep_ws_path, dep_info, log_ts_dir, ws_root, args,
                           processed):
    """Recursively process a dependency.

    Tries, in order:
      1) Build-log parsing (full target)
      2) Static Makefile analysis (full target)
      3) Header-only stub

    Returns True if a full BUILD was generated, False if header-only or skipped.
    """
    dep_dir = dep_info['pkg_abs']
    dep_build_path = os.path.join(dep_dir, 'BUILD.bazel')

    # Already processed — but allow inc_dirs updates for header-only stubs
    if dep_dir in processed:
        prev = processed[dep_dir]
        if prev is not None:
            # Check if new dep_info has additional inc_dirs to merge
            new_dirs = [d for d in dep_info.get('inc_dirs', [])
                        if d not in prev.get('inc_dirs', [])]
            if new_dirs:
                prev['inc_dirs'].extend(new_dirs)
                # Rewrite header-only stub with updated includes
                _write_dep_stub(prev, args)
        return False
    processed[dep_dir] = dep_info

    if _is_bazel_package(dep_dir):
        # Never overwrite existing dep BUILD files -- --overwrite only
        # applies to the primary component being explicitly processed.
        return False

    if not os.path.isdir(dep_dir):
        return False

    def _try_static_full_dep():
        """Try full dep generation via static Makefile analysis."""
        static_target = analyze_directory(dep_dir, getattr(args, 'target_type', None))
        if static_target is None or not static_target.srcs:
            return False
        # Reject Linux kernel sources: a hardware/ dir may contain both a
        # QNX driver subdir and Linux kernel sources at the top level.
        # Without a build log we can't tell which Make actually built; if
        # the top-level .c files use `<linux/...>` headers, they're kernel
        # code that won't compile in our QNX userspace toolchain.  Skip the
        # full BUILD and let the caller fall back to a header-only stub.
        for _src in static_target.srcs:
            _sp = os.path.join(dep_dir, _src)
            if not os.path.isfile(_sp):
                continue
            try:
                _t = Path(_sp).read_text(errors='replace')[:4000]
            except OSError:
                continue
            if re.search(r'#\s*include\s+<linux/', _t):
                return False

        sub_dep_map = post_process_target(static_target, dep_dir, ws_root)

        if args.verbose or args.dry_run:
            print_analysis(static_target, dep_dir)

        content = generate_build_file(static_target, dep_dir)

        expected_name = dep_info['target_name']
        if expected_name != static_target.name:
            content += '\n' + _make_headers_lib_snippet(expected_name, dep_dir, mirror_includes=_extract_target_includes(static_target))

        if args.dry_run:
            print("--- Would write dep (full-static): {}/BUILD.bazel ---".format(dep_dir))
            print(content)
            print("--- End ---\n")
        else:
            Path(dep_build_path).write_text(content)
            _register_package(os.path.dirname(dep_build_path))
            print("  CREATED DEP (full-static): " + dep_build_path)

        # Recursively process this dep's own dependencies
        for sub_pkg, sub_info in sorted(sub_dep_map.items()):
            _process_dep_recursive(sub_pkg, sub_info, log_ts_dir, ws_root,
                                   args, processed)
        return True

    # Try to find a build log for this dep
    dep_log = _find_dep_log(dep_ws_path, log_ts_dir)

    if dep_log:
        # Full recursive processing with build log
        log_text = Path(dep_log).read_text(errors='replace')
        if not _COMPILER_RE.search(log_text) and not _AR_RE.search(log_text):
            # No compile commands - try static analysis before header-only
            if _try_static_full_dep():
                return True
            return _write_dep_stub(dep_info, args)

        targets = _normalize_targets(parse_build_log(log_text, dep_dir))
        targets = [t for t in targets if t.srcs]
        if not targets:
            if _try_static_full_dep():
                return True
            return _write_dep_stub(dep_info, args)

        # Post-process each dep target (may discover further deps)
        sub_dep_map = {}
        for t in targets:
            sub_dep_map.update(post_process_target(t, dep_dir, ws_root))

        if args.verbose or args.dry_run:
            print_analysis(targets[0], dep_dir)

        content = generate_build_file(targets, dep_dir)

        target = targets[0]
        expected_name = dep_info['target_name']
        if expected_name != target.name:
            content += '\n' + _make_headers_lib_snippet(expected_name, dep_dir, mirror_includes=_extract_target_includes(target))

        if args.dry_run:
            print("--- Would write dep (full): {}/BUILD.bazel ---".format(dep_dir))
            print(content)
            print("--- End ---\n")
        else:
            Path(dep_build_path).write_text(content)
            _register_package(os.path.dirname(dep_build_path))
            print("  CREATED DEP (full): " + dep_build_path)

        # Recursively process this dep's own dependencies
        for sub_pkg, sub_info in sorted(sub_dep_map.items()):
            _process_dep_recursive(sub_pkg, sub_info, log_ts_dir, ws_root,
                                   args, processed)
        return True

    # No build log - try static analysis before header-only stub
    if _try_static_full_dep():
        return True
    return _write_dep_stub(dep_info, args)

def _write_dep_stub(dep_info, args, ws_root=None):
    """Write a header-only BUILD.bazel stub for a dependency."""
    dep_dir = dep_info['pkg_abs']
    dep_build_path = os.path.join(dep_dir, 'BUILD.bazel')
    if not os.path.isdir(dep_dir):
        return False
    # Infer ws_root from pkg_abs if not provided (climb until MODULE.bazel)
    if ws_root is None:
        cand = dep_dir
        while cand and cand != os.path.dirname(cand):
            if (os.path.isfile(os.path.join(cand, 'MODULE.bazel')) or
                    os.path.isfile(os.path.join(cand, 'WORKSPACE')) or
                    os.path.isfile(os.path.join(cand, 'WORKSPACE.bazel'))):
                ws_root = cand
                break
            cand = os.path.dirname(cand)
    # Merge includes from existing BUILD file so that cross-invocation
    # dep stubs accumulate all needed include subdirs.
    if os.path.isfile(dep_build_path):
        existing_text = Path(dep_build_path).read_text(errors='replace')
        m = re.search(r'includes\s*=\s*\[([^\]]*)\]', existing_text)
        if m:
            existing_incs = re.findall(r'"([^"]*)"', m.group(1))
            cur_incs = dep_info.get('inc_dirs', [])
            for ei in existing_incs:
                if ei not in cur_incs:
                    cur_incs.append(ei)
            dep_info['inc_dirs'] = cur_incs
    dep_content = generate_dep_build_file(dep_info, ws_root=ws_root)
    # Ensure cross-package deps referenced in dep_content have BUILD.bazel
    if ws_root:
        for label in re.findall(r'"//([^":]+):([^"]+_headers)"', dep_content):
            pkg_rel, tgt_name = label
            sub_pkg_abs = os.path.join(ws_root, pkg_rel)
            sub_build = os.path.join(sub_pkg_abs, 'BUILD.bazel')
            if (not _is_bazel_package(sub_pkg_abs)
                    and os.path.isdir(sub_pkg_abs)):
                sub_info = {
                    'label': '//' + pkg_rel + ':' + tgt_name,
                    'target_name': tgt_name,
                    'inc_dirs': ['.'],
                    'pkg_abs': sub_pkg_abs,
                }
                sub_content = generate_dep_build_file(sub_info, ws_root=ws_root)
                if not getattr(args, 'dry_run', False):
                    Path(sub_build).write_text(sub_content)
                    _register_package(os.path.dirname(sub_build))
                    print("  CREATED DEP (cross-pkg): " + sub_build)
    # Preserve any exports_files() from existing BUILD (may have been added
    # by _ensure_exports_files for cross-package source references).
    if os.path.isfile(dep_build_path):
        existing = Path(dep_build_path).read_text(errors='replace')
        for m in re.finditer(r'^exports_files\(.*\)$', existing, re.MULTILINE):
            if m.group(0) not in dep_content:
                dep_content += '\n' + m.group(0) + '\n'
    if args.dry_run:
        print("--- Would write dep (headers): {} ---".format(dep_build_path))
        print(dep_content)
        print("--- End ---\n")
    else:
        Path(dep_build_path).write_text(dep_content)
        _register_package(os.path.dirname(dep_build_path))
        print("  CREATED DEP (headers): " + dep_build_path)
    return False



def _find_target_home_dir(target):
    """Find the source directory that 'belongs' to this target.

    Looks for a directory whose basename matches the target name.
    Falls back to common prefix of all source directories.
    """
    if not target.srcs:
        return '.'
    for s in target.srcs:
        d = os.path.dirname(s)
        if os.path.basename(d) == target.name:
            return d
    # Fallback: common prefix of all source dirs
    dirs = list(set(os.path.dirname(s) for s in target.srcs if os.path.dirname(s)))
    if not dirs:
        return '.'
    if len(dirs) == 1:
        return dirs[0]
    prefix = os.path.commonprefix(dirs).rstrip('/')
    return prefix if prefix else '.'


def _should_split_targets(targets):
    """Return True if multi-target should be split into separate BUILD files.

    Split when targets have sources in distinct subdirectories (each target
    has its own directory, e.g. libcam's deserializer/sensor/txser plugins).
    Don't split when all targets share the same source directory.
    """
    if len(targets) <= 1:
        return False
    home_dirs = set()
    for t in targets:
        home_dirs.add(_find_target_home_dir(t))
    return len(home_dirs) > 1


def _write_split_builds(targets, comp_dir, args, skip_deps=False):
    """Write separate BUILD.bazel files when targets live in distinct subdirs.

    1. Identifies shared source dirs (used by >1 target, not matching any
       target name) and creates cc_library targets for them.
    2. Writes ALL sub-target BUILD files first.
    3. Then does dep processing with all split dirs already processed.
    """
    ws_root = getattr(args, 'workspace_root', None)
    if not ws_root:
        ws_root = _find_workspace_root(comp_dir)

    all_target_names = set(t.name for t in targets)

    # Find shared source dirs: dirs that appear in >1 target and whose
    # basename doesn't match any target name
    dir_to_targets = {}
    for t in targets:
        for s in t.srcs:
            d = os.path.dirname(s)
            if d:
                dir_to_targets.setdefault(d, set()).add(t.name)

    shared_dirs = {}  # dir_path -> set of target names using it
    for d, tnames in sorted(dir_to_targets.items()):
        basename = os.path.basename(d)
        if len(tnames) > 1 and basename not in all_target_names:
            shared_dirs[d] = tnames

    # Group targets by home dir
    root_targets = []  # targets staying in root BUILD
    sub_targets = {}   # home_dir -> list of targets

    for t in targets:
        home = _find_target_home_dir(t)
        if home == '.' or home.count('/') <= 1:
            root_targets.append(t)
        else:
            sub_targets.setdefault(home, []).append(t)

    # If nothing actually splits, fall back to single BUILD
    if not sub_targets:
        return False

    # Only split when enough sub-targets to justify the complexity
    # (e.g. libcam with 30 sub-targets, not libvpf with just 2)
    if len(sub_targets) < 5:
        return False
    # Also require at least one sub-target to have a non-trivial number
    # of sources.  Packages like `hbre/stl` have 7 sub-targets but each
    # contains a single `.c` file — those are better expressed as a flat
    # list of targets in one BUILD file rather than split into 7 separate
    # packages (which forces every consumer to update its labels and
    # breaks cross-package include resolution for the shared headers).
    max_sub_srcs = max(
        (len([s for s in t.srcs if not s.endswith(('.h', '.hpp', '.inl'))])
         for tlist in sub_targets.values() for t in tlist),
        default=0)
    if max_sub_srcs < 3:
        return False

    # Collect ALL split directory abs paths (to prevent dep processing
    # from overwriting them)
    all_split_abs = set()
    all_split_abs.add(os.path.abspath(comp_dir))
    for sdir in shared_dirs:
        all_split_abs.add(os.path.abspath(os.path.join(comp_dir, sdir)))
    for home in sub_targets:
        all_split_abs.add(os.path.abspath(os.path.join(comp_dir, home)))

    # Snapshot the union of original (pre-post-processed) flags across every
    # parsed target. The split-package root acts as the catch-all library
    # that sub-targets depend on for shared headers, so it needs the broad
    # flag set; sub-targets keep their narrow per-source flags from
    # parse_build_log. Capture this BEFORE Phase 2 rebases sub-target
    # includes/copts.
    _union_inc = set()
    _union_def = set()
    _union_co = set()
    for _t in targets:
        _union_inc.update(_t.includes or [])
        _union_def.update(_t.defines or [])
        _union_co.update(_t.copts or [])

    # --- Phase 1: Create shared-dir cc_library targets ---
    shared_labels = {}  # dir_path -> Bazel label
    for sdir in sorted(shared_dirs.keys()):
        sdir_abs = os.path.join(comp_dir, sdir)
        if not os.path.isdir(sdir_abs):
            continue
        sdir_name = os.path.basename(sdir)
        lib_name = sdir_name

        # Compute Bazel package path
        pkg_rel = os.path.relpath(sdir_abs, ws_root).replace(os.sep, '/')
        shared_labels[sdir] = '//' + pkg_rel + ':' + lib_name

        # Defer BUILD file writing to Phase 2.5 (after sub-targets
        # are post-processed so we can copy their resolved deps)

    # --- Phase 2: Prepare and write ALL sub-target BUILD files ---
    # Do all source rewriting first, write all files, THEN dep-process.
    sub_dep_maps = {}  # home -> dep_map
    for home, tlist in sorted(sub_targets.items()):
        home_abs = os.path.join(comp_dir, home)
        if not os.path.isdir(home_abs):
            continue

        for t in tlist:
            own_srcs = []
            shared_deps = set()
            for s in t.srcs:
                d = os.path.dirname(s)
                if d == home or s.startswith(home + '/'):
                    own_srcs.append(os.path.relpath(s, home))
                elif d in shared_dirs and d in shared_labels:
                    shared_deps.add(shared_labels[d])
                else:
                    own_srcs.append(os.path.relpath(s, home))

            t.srcs = own_srcs

            # Rebase includes relative to home dir
            depth = home.count('/') + 1
            rebased_incs = []
            for inc in t.includes:
                if inc == '.':
                    rebased_incs.append('/'.join(['..'] * depth))
                else:
                    rebased_incs.append('/'.join(['..'] * depth) + '/' + inc)
            t.includes = rebased_incs

            for dep in sorted(shared_deps):
                if dep not in t.deps:
                    t.deps.append(dep)

        # Sub-targets need access to headers from the root package
        # (src/inc/, include/, etc.) which are outside their subpackage.
        if root_targets:
            root_pkg_rel = os.path.relpath(comp_dir, ws_root).replace(os.sep, '/')
            root_label = '//' + root_pkg_rel + ':' + root_targets[0].name
            for t in tlist:
                if root_label not in t.deps:
                    t.deps.append(root_label)

        dep_map = {}
        for t in tlist:
            dep_map.update(post_process_target(t, home_abs, ws_root))
        sub_dep_maps[home] = dep_map

        content = generate_build_file(tlist, home_abs)

        # Add _headers target for each sub-target (header-only cc_library,
        # NOT an alias to the full cc_library, to avoid dep cycles among siblings)
        for t in tlist:
            h_alias = t.name + '_headers'
            if ('name = "' + h_alias + '"') not in content:
                content += '\ncc_library(\n'
                content += '    name = "' + h_alias + '",\n'
                content += '    hdrs = glob(["**/*.h", "**/*.hpp", "**/*.inl"], allow_empty = True),\n'
                content += '    includes = ["."],\n'
                content += '    visibility = ["//visibility:public"],\n'
                content += ')\n'

        build_path = os.path.join(home_abs, 'BUILD.bazel')
        if not args.dry_run:
            Path(build_path).write_text(content)
            _register_package(os.path.dirname(build_path))
            print("  CREATED (sub): " + build_path)
        else:
            print("--- Would write (sub): {} ---".format(build_path))

    # --- Phase 2.5: Write shared-dir BUILD files ---
    # Now that sub-targets are post-processed, we can use their deps.
    for sdir in sorted(shared_dirs.keys()):
        sdir_abs = os.path.join(comp_dir, sdir)
        if not os.path.isdir(sdir_abs) or sdir not in shared_labels:
            continue
        lib_name = os.path.basename(sdir)

        # Find a post-processed sub-target that uses this shared dir
        ref_target = None
        for home, tlist in sorted(sub_targets.items()):
            for t in tlist:
                label = shared_labels[sdir]
                if label in t.deps:
                    ref_target = t
                    break
            if ref_target:
                break

        lines = []
        lines.append('load("@rules_cc//cc:defs.bzl", "cc_library")')
        lines.append('')
        lines.append('cc_library(')
        lines.append('    name = "' + lib_name + '",')
        lines.append('    srcs = glob(["*.c", "*.cc", "*.cpp"], allow_empty = True),')
        lines.append('    hdrs = glob(["**/*.h", "**/*.hpp", "**/*.inl"], allow_empty = True),')
        lines.append('    textual_hdrs = glob(["**/*.c", "**/*.inl", "**/*.ci", "**/*.S", "**/*.s"], allow_empty = True),')

        # Use -I copts from the post-processed ref_target (workspace-relative)
        if ref_target and ref_target.copts:
            lines.append('    copts = [')
            for c in ref_target.copts:
                if '"' in c:
                    lines.append("        '" + c + "',")
                else:
                    lines.append('        "' + c + '",')
            lines.append('    ],')

        if ref_target and ref_target.defines:
            lines.append('    defines = [')
            for d in ref_target.defines:
                if '"' in d:
                    lines.append("        '" + d + "',")
                else:
                    lines.append('        "' + d + '",')
            lines.append('    ],')

        # Use the ref_target's resolved deps (which include ext header deps)
        shared_deps_list = []
        if ref_target and ref_target.deps:
            for dep in ref_target.deps:
                # Skip self-reference (the shared lib itself)
                if dep != shared_labels[sdir]:
                    shared_deps_list.append(dep)
        if shared_deps_list:
            lines.append('    implementation_deps = [')
            for dep in shared_deps_list:
                lines.append('        "' + dep + '",')
            lines.append('    ],')

        lines.append('    visibility = ["//visibility:public"],')
        lines.append(')')
        lines.append('')
        lines.append('cc_library(')
        lines.append('    name = "' + lib_name + '_headers",')
        lines.append('    hdrs = glob(["**/*.h", "**/*.hpp", "**/*.inl"], allow_empty = True),')
        lines.append('    includes = ["."],')
        lines.append('    visibility = ["//visibility:public"],')
        lines.append(')')
        lines.append('')

        content = '\n'.join(lines)
        build_path = os.path.join(sdir_abs, 'BUILD.bazel')
        if not args.dry_run:
            Path(build_path).write_text(content)
            _register_package(os.path.dirname(build_path))
            print("  CREATED (shared): " + build_path)

    # --- Phase 3: Write root BUILD for root_targets ---
    if root_targets:
        # Widen each root target to the original union of all parsed targets'
        # flags (captured above before Phase 2 mutated them). This restores
        # the catch-all behavior sub-targets rely on without leaking those
        # flags into the narrow sub-target BUILDs.
        for t in root_targets:
            t.includes = sorted(set(t.includes or []) | _union_inc,
                                 key=lambda x: (-x.count('/'), x))
            t.defines = sorted(set(t.defines or []) | _union_def)
            t.copts = sorted(set(t.copts or []) | _union_co)

        dep_map = {}
        for t in root_targets:
            dep_map.update(post_process_target(t, comp_dir, ws_root))

        content = generate_build_file(root_targets, comp_dir)

        primary = root_targets[0]
        headers_alias = primary.name + '_headers'
        if not primary.name.endswith('_headers') and headers_alias not in content:
            content += '\n' + _make_headers_lib_snippet(headers_alias, comp_dir, mirror_includes=_extract_target_includes(primary))

        dir_name = os.path.basename(comp_dir)
        dir_headers_alias = dir_name + '_headers'
        if dir_name != primary.name and dir_headers_alias not in content:
            content += '\n' + _make_headers_lib_snippet(dir_headers_alias, comp_dir, mirror_includes=_extract_target_includes(primary))

        build_path = os.path.join(comp_dir, 'BUILD.bazel')
        if not args.dry_run:
            Path(build_path).write_text(content)
            _register_package(os.path.dirname(build_path))
            print("  CREATED (root): " + build_path)
        else:
            print("--- Would write (root): {} ---".format(build_path))

        # Root dep processing: merge all deps, skip split dirs
        all_dep_map = dict(dep_map)
        for dm in sub_dep_maps.values():
            for k, v in dm.items():
                if k not in all_dep_map:
                    all_dep_map[k] = v
    else:
        build_path = os.path.join(comp_dir, 'BUILD.bazel')
        content = '# Root package -- sub-targets in subdirectories\n'
        if not args.dry_run:
            Path(build_path).write_text(content)
            _register_package(os.path.dirname(build_path))
            print("  CREATED (root marker): " + build_path)

        all_dep_map = {}
        for dm in sub_dep_maps.values():
            for k, v in dm.items():
                if k not in all_dep_map:
                    all_dep_map[k] = v

    # --- Phase 4: Dep processing (once, with all split dirs protected) ---
    if skip_deps:
        return all_dep_map

    build_log = getattr(args, 'build_log', None)
    log_ts_dir = _infer_log_ts_dir(build_log) if build_log else ''
    processed = {p: None for p in all_split_abs}
    for pkg_path, dep_info in sorted(all_dep_map.items()):
        dep_abs = os.path.abspath(os.path.join(ws_root, pkg_path))
        if dep_abs in all_split_abs:
            continue
        _process_dep_recursive(pkg_path, dep_info, log_ts_dir, ws_root,
                               args, processed)

    return True


def _write_build(target_or_targets, comp_dir, args, skip_deps=False):
    """Generate and write BUILD.bazel for one or more targets.

    If skip_deps=True, returns dep_map dict instead of processing deps
    (for batch mode where caller handles dep processing).
    """
    if isinstance(target_or_targets, list):
        targets = target_or_targets
    else:
        targets = [target_or_targets]

    # Auto-split: when multiple targets have sources in distinct subdirectories,
    # write separate BUILD files instead of one monolithic file.
    if len(targets) > 1 and _should_split_targets(targets):
        result = _write_split_builds(targets, comp_dir, args, skip_deps=skip_deps)
        if result is True:
            return True
        if isinstance(result, dict):
            # skip_deps mode: split returned dep_map
            return result
        # Fall through to single-BUILD path if split wasn't applicable

    # Post-process if workspace root is available (build log mode)
    ws_root = getattr(args, 'workspace_root', None)
    if not ws_root:
        ws_root = _find_workspace_root(comp_dir)
    dep_map = {}
    for t in targets:
        dep_map.update(post_process_target(t, comp_dir, ws_root))

    if args.verbose or args.dry_run:
        print_analysis(targets[0], comp_dir)
    content = generate_build_file(targets, comp_dir)

    # Emit a header-only cc_library named `*_headers` so that consumers can
    # depend on just the headers without pulling in implementation_deps
    # (which would create cycles in cross-package include scenarios).
    primary = targets[0]
    headers_alias = primary.name + '_headers'
    if not primary.name.endswith('_headers') and headers_alias not in content:
        content += '\n' + _make_headers_lib_snippet(headers_alias, comp_dir, mirror_includes=_extract_target_includes(primary))

    dir_name = os.path.basename(comp_dir)
    dir_headers_alias = dir_name + '_headers'
    if dir_name != primary.name and dir_headers_alias not in content:
        content += '\n' + _make_headers_lib_snippet(dir_headers_alias, comp_dir, mirror_includes=_extract_target_includes(primary))

    # If the package contains `.ci` files (QNX inline header pattern), Bazel
    # won't include them via cc_binary srcs (extension is rejected) and they
    # won't propagate via cc_library hdrs.  Emit a sidecar cc_library with
    # textual_hdrs = .ci files; any cc_binary in this package gets it as a
    # dep so the .ci files appear in its compile sandbox.
    _has_ci_files = False
    for _dp, _dns, _fns in os.walk(comp_dir):
        if any(_fn.endswith('.ci') for _fn in _fns):
            _has_ci_files = True
            break
    _has_binary = any(t.target_type == 'binary' for t in targets)
    if _has_ci_files and _has_binary:
        _ci_name = dir_name + '_ci'
        if ('name = "' + _ci_name + '"') not in content:
            _ci_snippet = (
                '\ncc_library(\n'
                '    name = "' + _ci_name + '",\n'
                '    textual_hdrs = glob(["**/*.ci"], allow_empty = True),\n'
                '    visibility = ["//visibility:public"],\n'
                ')\n'
            )
            content += _ci_snippet
            # Inject `:<dir>_ci` into each cc_binary's deps list in the
            # already-generated content.  Simple textual splice — looks
            # for the `deps = [` of each cc_binary section.  If there's no
            # deps attr yet, insert one.
            _ci_dep_line = '        ":' + _ci_name + '",\n'
            # Build a regex that matches each cc_binary block start through
            # to its closing parenthesis.
            new_content_parts = []
            _pos = 0
            for _m in re.finditer(r'^cc_binary\(\n(?:.*\n)*?\)$', content, re.MULTILINE):
                _block = _m.group(0)
                if 'deps = [' in _block:
                    _new_block = _block.replace(
                        'deps = [\n', 'deps = [\n' + _ci_dep_line, 1)
                else:
                    # Insert a new deps section just before visibility =
                    _new_block = _block.replace(
                        '    visibility = [',
                        '    deps = [\n' + _ci_dep_line + '    ],\n    visibility = [',
                        1)
                new_content_parts.append(content[_pos:_m.start()])
                new_content_parts.append(_new_block)
                _pos = _m.end()
            new_content_parts.append(content[_pos:])
            content = ''.join(new_content_parts)

    out_path = os.path.join(comp_dir, 'BUILD.bazel')
    # Preserve any exports_files() entries already in the existing BUILD —
    # they may have been added by _ensure_exports_files when a sibling
    # component (processed earlier) referenced our sources via a cross-package
    # label.  Overwriting would orphan those refs.
    if os.path.isfile(out_path):
        try:
            _existing = Path(out_path).read_text(errors='replace')
            for _m in re.finditer(r'^exports_files\([^\n]*\)$', _existing, re.MULTILINE):
                if _m.group(0) not in content:
                    content += '\n' + _m.group(0) + '\n'
        except OSError:
            pass

    if args.dry_run:
        print("--- Would write: {}/BUILD.bazel ---".format(comp_dir))
        print(content)
        print("--- End ---\n")
    else:
        Path(out_path).write_text(content)
        print("  CREATED: " + out_path)

    if skip_deps:
        return dep_map

    # Infer log timestamp dir for recursive dep processing
    build_log = getattr(args, 'build_log', None)
    log_ts_dir = _infer_log_ts_dir(build_log) if build_log else ''

    # Recursively process deps: full BUILD if build log exists, header-only otherwise
    processed = {os.path.abspath(comp_dir): None}
    for pkg_path, dep_info in sorted(dep_map.items()):
        _process_dep_recursive(pkg_path, dep_info, log_ts_dir, ws_root,
                               args, processed)

    return True


# ═══════════════════════════════════════════════════════════════════════════════
# Kbuild support (obj-y += foo.o / obj-y += subdir/)
# ═══════════════════════════════════════════════════════════════════════════════

# Matches:  obj-y += ... | obj-m += ... | obj-$(CONFIG_X) += ... | obj-${CONFIG_X} += ...
_KBUILD_OBJ_RE = re.compile(
    r'^\s*(?:obj|objs|mobjs|libs|core|init|drivers|net|virt)-'
    r'(?:y|m|n|\$\([^)]+\)|\$\{[^}]+\})\s*(?:\+|:|\?)?=\s*(.+?)\s*$',
    re.MULTILINE,
)


def _kbuild_strip(text):
    """Strip comments and join continuation lines for Kbuild parsing."""
    text = re.sub(r'\\\n\s*', ' ', text)
    text = re.sub(r'#.*$', '', text, flags=re.MULTILINE)
    return text


def parse_kbuild_makefile(mf_path):
    """Parse one Kbuild Makefile.

    Returns (object_stems, subdir_names) where:
      - object_stems: list of basenames without .o (need to be resolved to .c/.cpp/.S)
      - subdir_names: list of subdirectory names (Kbuild recurse targets)
    Conditional obj-$(CONFIG_X) lines are treated as if CONFIG_X is set
    (inclusive policy, matching preprocess_ifdef philosophy).
    """
    try:
        text = Path(mf_path).read_text(errors='replace')
    except OSError:
        return [], []
    text = _kbuild_strip(text)

    objects = []
    subdirs = []
    mf_dir = os.path.dirname(mf_path)
    for m in _KBUILD_OBJ_RE.finditer(text):
        for tok in m.group(1).split():
            tok = tok.strip()
            if not tok or tok.startswith('$') or tok.startswith('-'):
                continue
            if tok.endswith('/'):
                subdirs.append(tok.rstrip('/'))
            elif tok.endswith('.o'):
                objects.append(tok[:-2])
            elif os.path.isdir(os.path.join(mf_dir, tok)):
                # bare name referring to an existing subdir (kernel-style top-level)
                subdirs.append(tok)
    return objects, subdirs


def is_kbuild_tree(root_dir):
    """Return True if any Makefile under root_dir uses obj-y / obj-m / obj-$(...) syntax."""
    pattern = re.compile(r'^\s*obj-(?:y|m|n|\$)', re.MULTILINE)
    for dirpath, dirnames, filenames in os.walk(root_dir):
        dirnames[:] = [d for d in dirnames
                       if d not in ('out', 'build', '.git', '__pycache__', 'node_modules')]
        for fn in filenames:
            if fn in ('Makefile', 'makefile', 'GNUmakefile'):
                try:
                    snippet = Path(os.path.join(dirpath, fn)).read_text(errors='replace')
                except OSError:
                    continue
                if pattern.search(snippet):
                    return True
    return False


def _kbuild_resolve_obj(comp_dir, stem):
    """Resolve a Kbuild .o stem to a real source file path relative to comp_dir.

    Stems may include relative paths, e.g. 'subdir/foo'. Tries common C/C++/asm
    extensions in priority order.
    """
    for ext in ('.c', '.cpp', '.cc', '.cxx', '.S', '.s'):
        candidate = stem + ext
        if os.path.isfile(os.path.join(comp_dir, candidate)):
            return candidate
    return None


def analyze_kbuild_directory(comp_dir):
    """Analyze a single Kbuild Makefile dir and return a BuildTarget.

    - srcs from `obj-y += foo.o`
    - deps from `obj-y += subdir/`  (as ':subdir' Bazel labels)
    Returns None if no Kbuild Makefile is present.
    """
    comp_dir = os.path.abspath(comp_dir)
    dir_name = os.path.basename(comp_dir)

    mfs = []
    for cand in ('Makefile', 'makefile', 'GNUmakefile'):
        p = os.path.join(comp_dir, cand)
        if os.path.isfile(p):
            mfs.append(p)
    if not mfs:
        return None

    all_objs = []
    all_subs = []
    for mf in mfs:
        objs, subs = parse_kbuild_makefile(mf)
        all_objs.extend(objs)
        all_subs.extend(subs)

    if not all_objs and not all_subs:
        return None

    target = BuildTarget()
    target.name = dir_name
    target.target_type = 'library'

    srcs = []
    for stem in all_objs:
        resolved = _kbuild_resolve_obj(comp_dir, stem)
        if resolved:
            srcs.append(resolved)
    target.srcs = _dedupe(srcs)

    deps = []
    for sub in _dedupe(all_subs):
        if os.path.isdir(os.path.join(comp_dir, sub)):
            deps.append(':' + sub)
    target.deps = deps

    return target



def _kbuild_local_includes(pkg_dir):
    """Return list of 'include'/'inc' (and their immediate subdirs) under pkg_dir."""
    out = []
    for cand in ('include', 'inc'):
        full = os.path.join(pkg_dir, cand)
        if os.path.isdir(full):
            out.append(cand)
            try:
                for sub in sorted(os.listdir(full)):
                    if os.path.isdir(os.path.join(full, sub)):
                        out.append(cand + '/' + sub)
            except OSError:
                pass
    return out


def _kbuild_emit_target(target, comp_dir, header_dep_label=None, pkg_prefix=None):
    """Emit BUILD.bazel content for a single Kbuild target.

    pkg_prefix: workspace-relative path of comp_dir (e.g. 'chipcode/j6b_sdk/hbbin/ddr/drivers').
                When provided, ':subdir' deps are rewritten to '//pkg_prefix/subdir:subdir'
                because every Makefile dir becomes its own Bazel package.
    """
    lines = []
    lines.append('load("@rules_cc//cc:defs.bzl", "cc_library")')
    lines.append('')
    lines.append('cc_library(')
    lines.append('    name = "' + target.name + '",')

    if target.srcs:
        # If listing every Kbuild-mentioned source, just be explicit; this is
        # accurate (no glob over-collection of unused .c files).
        lines.append('    srcs = [')
        for s in sorted(target.srcs):
            lines.append('        "' + s + '",')
        lines.append('    ],')

    deps_full = []
    if header_dep_label:
        deps_full.append(header_dep_label)
    for d in target.deps:
        if d.startswith(':') and pkg_prefix:
            sub = d[1:]
            deps_full.append('//' + pkg_prefix + '/' + sub + ':' + sub)
        else:
            deps_full.append(d)
    if deps_full:
        lines.append('    deps = [')
        for d in deps_full:
            lines.append('        "' + d + '",')
        lines.append('    ],')

    lines.append('    visibility = ["//visibility:public"],')
    lines.append(')')
    lines.append('')
    return '\n'.join(lines)


def _kbuild_emit_header_lib(root_dir, header_dirs, lib_name, extra_deps=None):
    """Emit a header-only cc_library covering root header dirs + subpackage header libs."""
    if not header_dirs and not extra_deps:
        return ''
    parts = ['cc_library(', '    name = "' + lib_name + '",']
    if header_dirs:
        parts.append('    hdrs = glob(["**/*.h"], allow_empty = True),')
        parts.append('    includes = [')
        for h in header_dirs:
            parts.append('        "' + h + '",')
        parts.append('    ],')
    if extra_deps:
        parts.append('    deps = [')
        for d in extra_deps:
            parts.append('        "' + d + '",')
        parts.append('    ],')
    parts.append('    visibility = ["//visibility:public"],')
    parts.append(')')
    parts.append('')
    return '\n'.join(parts) + '\n'



def process_kbuild_tree(root_dir, args):
    """Walk a Kbuild tree and generate one BUILD.bazel per Makefile dir.

    Output structure:
      <root>/BUILD.bazel       header-only lib + top cc_library aggregating children
      <root>/<sub>/BUILD.bazel cc_library with srcs + deps to grand-children
      ...
    """
    root_dir = os.path.abspath(root_dir)
    root_name = os.path.basename(root_dir)

    # Resolve workspace root for the header-lib label
    ws_root = getattr(args, 'workspace_root', None) or _find_workspace_root(root_dir)

    # Find every header directory anywhere in the tree, plus their
    # immediate subdirs (Kbuild/Linux convention: <foo.h> may live in
    # include/foo/foo.h served via -Iinclude/foo).
    header_dirs = []
    for dirpath, dirnames, _ in os.walk(root_dir):
        dirnames[:] = [d for d in dirnames
                       if d not in ('out', 'build', '.git', '__pycache__', 'node_modules')]
        for d in list(dirnames):
            if d in ('include', 'inc'):
                full = os.path.join(dirpath, d)
                rel_h = os.path.relpath(full, root_dir).replace(os.sep, '/')
                header_dirs.append(rel_h)
                # add immediate subdirs too
                try:
                    for sub in sorted(os.listdir(full)):
                        sp = os.path.join(full, sub)
                        if os.path.isdir(sp):
                            header_dirs.append(rel_h + '/' + sub)
                except OSError:
                    pass
    header_dirs = _dedupe(header_dirs)
    header_lib_name = root_name + '_headers'
    header_lib_label = None
    if header_dirs:
        rel = os.path.relpath(root_dir, ws_root).replace(os.sep, '/')
        header_lib_label = '//' + rel + ':' + header_lib_name

    # Collect every Kbuild Makefile dir + its target
    targets_by_dir = {}
    for dirpath, dirnames, filenames in os.walk(root_dir):
        dirnames[:] = [d for d in dirnames
                       if d not in ('out', 'build', '.git', '__pycache__', 'node_modules')]
        if not any(fn in filenames for fn in ('Makefile', 'makefile', 'GNUmakefile')):
            continue
        target = analyze_kbuild_directory(dirpath)
        if target is not None:
            targets_by_dir[os.path.abspath(dirpath)] = target

    if not targets_by_dir:
        print('ERROR: No Kbuild Makefiles found under ' + root_dir, file=sys.stderr)
        return False

    # Discover per-subpackage header libs to aggregate into root ddr_headers
    sub_hdr_labels = []
    sub_hdr_blocks = {}  # pkg_dir -> extra cc_library text to append to its BUILD
    for d in sorted(targets_by_dir.keys()):
        if d == root_dir:
            continue
        local_inc = _kbuild_local_includes(d)
        if not local_inc:
            continue
        rel_pkg = os.path.relpath(d, ws_root).replace(os.sep, '/')
        hdr_name = os.path.basename(d) + '_hdrs'
        sub_hdr_labels.append('//' + rel_pkg + ':' + hdr_name)
        block = ['', 'cc_library(', '    name = "' + hdr_name + '",',
                 '    hdrs = glob([' + ', '.join('"' + h + '/**/*.h"' for h in local_inc) + '], allow_empty = True),',
                 '    includes = [']
        for h in local_inc:
            block.append('        "' + h + '",')
        block += ['    ],', '    visibility = ["//visibility:public"],', ')', '']
        sub_hdr_blocks[d] = '\n'.join(block)

    # Generate include/generated/autoconf.h from a defconfig (Kbuild Kconfig output).
    cfg_dir = os.path.join(root_dir, 'configs')
    if os.path.isdir(cfg_dir):
        wanted = getattr(args, 'kbuild_defconfig', None)
        chosen = None
        if wanted and os.path.isfile(os.path.join(cfg_dir, wanted)):
            chosen = wanted
        else:
            cfgs = sorted(f for f in os.listdir(cfg_dir) if f.endswith('defconfig'))
            if cfgs:
                chosen = cfgs[0]
        if chosen:
            out_dir = os.path.join(root_dir, 'include', 'generated')
            os.makedirs(out_dir, exist_ok=True)
            ac_path = os.path.join(out_dir, 'autoconf.h')
            lines_ac = ['/* Auto-generated from configs/' + chosen + ' by make2bazel.py */',
                        '#ifndef __KBUILD_AUTOCONF_H__',
                        '#define __KBUILD_AUTOCONF_H__']
            with open(os.path.join(cfg_dir, chosen)) as fh:
                for ln in fh:
                    ln = ln.rstrip('\n')
                    if not ln or ln.lstrip().startswith('#'):
                        continue
                    if '=' not in ln:
                        continue
                    k, v = ln.split('=', 1)
                    k = k.strip()
                    v = v.strip()
                    if v == 'y':
                        lines_ac.append('#define ' + k + ' 1')
                    elif v == 'm':
                        lines_ac.append('#define ' + k + '_MODULE 1')
                    elif v == 'n' or v == '':
                        continue
                    else:
                        lines_ac.append('#define ' + k + ' ' + v)
            lines_ac.append('#endif')
            Path(ac_path).write_text('\n'.join(lines_ac) + '\n')
            print('  GENERATED: ' + ac_path + '  (from configs/' + chosen + ')')

    # Emit BUILDs
    created = 0
    for d, t in sorted(targets_by_dir.items()):
        is_root = (d == root_dir)
        rel_pkg = os.path.relpath(d, ws_root).replace(os.sep, '/')
        body = _kbuild_emit_target(t, d, header_dep_label=header_lib_label if not is_root else None, pkg_prefix=rel_pkg)
        if is_root:
            # Root file: load + header lib (if any) + root cc_library
            content = 'load("@rules_cc//cc:defs.bzl", "cc_library")\n\n'
            if header_dirs or sub_hdr_labels:
                content += _kbuild_emit_header_lib(d, header_dirs, header_lib_name, extra_deps=sub_hdr_labels)
            # Strip the duplicate load line from body for the root file
            body_no_load = re.sub(r'^load\([^\n]*\n\n', '', body)
            # Inject header_lib as a dep on the root target too
            if header_lib_label and ('"' + header_lib_label + '"') not in body_no_load:
                if 'deps = [' in body_no_load:
                    body_no_load = body_no_load.replace(
                        'deps = [\n',
                        'deps = [\n        "' + header_lib_label + '",\n', 1)
                else:
                    body_no_load = body_no_load.replace(
                        '    visibility',
                        '    deps = [\n        "' + header_lib_label + '",\n    ],\n    visibility',
                        1)
            content += body_no_load
        else:
            content = body
            if d in sub_hdr_blocks:
                content += sub_hdr_blocks[d]

        out_path = os.path.join(d, 'BUILD.bazel')
        if not args.overwrite and os.path.isfile(out_path):
            if args.verbose:
                print('  SKIP: ' + out_path + ' (exists, use --overwrite)')
            continue
        if args.dry_run:
            print('--- Would write: ' + out_path + ' ---')
            print(content)
            print('--- End ---\n')
        else:
            Path(out_path).write_text(content)
            print('  CREATED: ' + out_path)
        created += 1

    action = 'would be created' if args.dry_run else 'created'
    print('\nDone (Kbuild): {} BUILD files {} under {}'.format(created, action, root_dir))
    return True



def main():
    parser = argparse.ArgumentParser(
        description='Convert Makefile-based projects to Bazel BUILD files.',
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
Examples:
  # Convert a single component (static Makefile parsing):
  %(prog)s ./my_library

  # Convert all subdirectories recursively:
  %(prog)s ./project_root --recursive

  # Preview without writing files:
  %(prog)s ./my_library --dry-run --verbose

  # Parse build logs from ./build.sh (RECOMMENDED for accuracy):
  %(prog)s chipcode/j6b_sdk --log-dir chipcode/j6b_sdk/out/debug-qnx-64/log --dry-run

  # Parse a single component's build log:
  %(prog)s chipcode/j6b_sdk/hbre/libdisp --build-log path/to/libdisp.log --dry-run

  # Force all targets as shared libraries:
  %(prog)s ./my_library --target-type shared_library
""")

    parser.add_argument('directory',
                        help='Source directory to convert (or root for --recursive/--log-dir)')
    parser.add_argument('--recursive', '-r', action='store_true',
                        help='Recursively find and convert all Makefile directories')
    parser.add_argument('--dry-run', '-n', action='store_true',
                        help='Print generated BUILD files without writing them')
    parser.add_argument('--verbose', '-v', action='store_true',
                        help='Print detailed analysis of each component')
    parser.add_argument('--target-type', '-t',
                        choices=['library', 'binary', 'shared_library'],
                        help='Override target type detection')
    parser.add_argument('--kbuild-defconfig', default=None,
                        help='For Kbuild trees: defconfig basename under configs/. '
                             'If omitted, the first configs/*defconfig is used.')
    parser.add_argument('--workspace-root', '-w',
                        help='Workspace root for computing Bazel labels')
    parser.add_argument('--overwrite', action='store_true',
                        help='Overwrite existing BUILD.bazel files')
    parser.add_argument('--log-dir',
                        help='Build log directory (e.g. out/debug-qnx-64/log). '
                             'Scans all timestamp dirs for per-component logs.')
    parser.add_argument('--build-log',
                        help='Single build log file for one component')

    args = parser.parse_args()

    if not os.path.isdir(args.directory):
        print("ERROR: {} is not a directory".format(args.directory), file=sys.stderr)
        sys.exit(1)

    # Log directory mode
    if args.log_dir:
        log_dir = args.log_dir
        if not os.path.isabs(log_dir):
            log_dir = os.path.join(os.path.abspath(args.directory), log_dir)
        if not os.path.isdir(log_dir):
            log_dir = os.path.abspath(args.log_dir)
        if not os.path.isdir(log_dir):
            print("ERROR: Log directory not found: " + args.log_dir, file=sys.stderr)
            sys.exit(1)
        process_log_dir(log_dir, args.directory, args)
        return

    # Auto-detect Kbuild trees (obj-y / obj-m / obj-$(CONFIG_X) syntax)
    # and use Kbuild-aware per-directory generation.
    if not args.recursive and is_kbuild_tree(args.directory):
        if args.verbose:
            print('Detected Kbuild tree, using per-directory cc_library generation.')
        if not process_kbuild_tree(args.directory, args):
            sys.exit(1)
        return

    # Recursive static parsing
    if args.recursive:
        dirs = find_makefile_dirs(args.directory)
        print("Found {} directories with Makefiles\n".format(len(dirs)))
        created = 0
        skipped = 0
        for d in dirs:
            if not args.overwrite and (
                _is_bazel_package(d)
            ):
                skipped += 1
                continue
            if process_directory(d, args):
                created += 1
        print("\nDone: {} BUILD files created, {} skipped (already exist)".format(created, skipped))
    else:
        if not process_directory(args.directory, args):
            print("ERROR: Could not generate BUILD.bazel", file=sys.stderr)
            sys.exit(1)


if __name__ == '__main__':
    main()
