# Static Makefile Parsing Method

The default mode of `make2bazel.py`. It reads Makefile text directly — no prior Make build is required.

## Overview

The script locates Makefiles in the given directory, reads their text, extracts build variables
(sources, includes, defines, flags, libraries), and generates an equivalent `BUILD.bazel`.

```
Makefile(s) ──► read_makefile() ──► preprocess_ifdef() ──► analyze_directory() ──► post_process_target() ──► generate_build_file() ──► BUILD.bazel
```

## Functions (in call order)

### 1. `find_makefiles(comp_dir)`
Searches the component directory for recognized Makefile names:
`Makefile`, `makefile`, `GNUmakefile`, `Makefile.qnx`, `Makefile.linux`, `common.mk`, `extra.mk`, `Makefile.in`.

Returns the list of found paths. All found files are concatenated for variable extraction.

### 2. `read_makefile(path)`
Reads one Makefile, joins backslash-continued lines (`\↵`) into single logical lines, and returns the full text.

### 3. `preprocess_ifdef(text)`
Resolves `ifdef`/`ifndef`/`else`/`endif` blocks heuristically before any variable parsing.

- **`ifdef VAR`** → keeps the ifdef-branch, discards the else-branch (assumes `VAR` is defined).
- **`ifndef VAR`** → keeps the else-branch, discards the ifdef-branch.
- Processes innermost blocks first via a regex loop, so nested conditionals are handled bottom-up.

This is needed because static parsing cannot evaluate Make conditionals at runtime. The heuristic
works well for board-specific flags (e.g. `ifdef J6B`) where the variable is always defined in the
target build environment.

### 4. `analyze_directory(comp_dir, target_type_override=None)`
The core static analysis function. Concatenates all Makefiles, then calls a sequence of extraction helpers:

#### 4a. Target name — `detect_target_name(text, dir_name)`
Scans common name variables (`NAME`, `TARGET`, `PROGRAM`, `BINARY`, `LIB_NAME`, `LIBNAME`,
`MODULE_NAME`, `PROJECT`, `SONAME`) using `parse_var()`. Strips `lib` prefix and `.so`/`.a` suffixes.
Falls back to the directory name.

#### 4b. Target type — `detect_target_type(text)`
Pattern-matches the Makefile text for:
- `-shared`, `.so` → `shared_library`
- `ar rcs`, `.a` → `library`
- `PROGRAM`, `BINARY`, `-o <name>` → `binary`
- Default: `library`

Can be overridden with `--target-type`.

#### 4c. Source extraction — `parse_any_vars(text, SRC_VARS)`
Tries all known source variable names: `SRCS`, `SRC`, `SOURCES`, `OBJS`, `OBJ`, `OBJECTS`, `C_FILES`, etc.

For each variable, `parse_var(text, varname)` regex-matches all assignment forms:
```
VAR = val
VAR += val
VAR := val
VAR ?= val
```

Collected values go through:
- **`resolve_wildcard()`** — expands `$(wildcard src/*.c)` patterns against the filesystem.
- **`.o` → source conversion** — tries `.c`, `.cpp`, `.cc`, `.cxx` extensions for each `.o` object name.
- **Direct source references** — kept as-is if they match `\.(c|cpp|cc|cxx)$`.

#### 4d. Filesystem fallback — `discover_sources_from_filesystem(comp_dir, src_dirs)`
If no sources were found from Makefile variables, scans `EXTRA_SRCVPATH` paths (or default dirs
`.`, `src`, `source`, `sources`) for `.c`, `.cc`, `.cpp`, `.cxx` files.

#### 4e. Exclude filtering — `parse_any_vars(text, EXCLUDE_VARS)`
Reads `EXCLUDE_OBJS`, `EXCLUDE_SRCS`, `EXCLUDE_FILES` variables and removes matching source stems
from the collected source list.

#### 4f. Include paths — `parse_any_vars(text, INC_VARS) + extract_includes_from_flags()`
Reads `INCLUDES`, `EXTRA_INCVPATH`, `CPATH`, etc., plus extracts `-I` flags from `CFLAGS`/`CXXFLAGS`.
Cleans up Make variable references like `$(CURDIR)`. Always adds `.` and discovered header directories
(`include/`, `inc/`, etc.) via `discover_headers()`.

#### 4g. Defines — `parse_any_vars(text, DEF_VARS) + extract_defines_from_flags()`
Reads `DEFINES`, `DEFS`, `CDEFINES`, plus `-D` from `CFLAGS`. Filters out Make variable references.

#### 4h. Compiler options — `extract_copts_from_flags()`
Extracts non-include, non-define, non-link flags (e.g. `-Wall`, `-O2`, `-fno-exceptions`) from `CFLAGS`.
Skips `-shared`, `-fPIC`, `-c`, `-o`, and Make variable references.

#### 4i. Libraries — `parse_any_vars(text, LIB_VARS) + extract_libs_from_flags()`
Reads `LIBS`, `LDFLAGS`, `LDLIBS`, etc. and extracts `-l<lib>` names.

#### 4j. Kconfig dependencies — `parse_kconfig(path)`
If a `Kconfig` file exists, parses `select HB_PKG_*` directives to discover inter-component
dependencies (e.g. `select HB_PKG_LIBLOG` → dep on `liblog`).

### 5. `post_process_target(target, comp_dir, workspace_root)`
Refines the raw `BuildTarget` for Bazel consumption:

- **Splits includes** into local (within package) vs external (paths containing `../`).
- **Resolves external includes to Bazel deps** — finds the Bazel package containing each external
  header directory and creates a `//pkg:name_headers` dep label.
- **Merges child packages** — if both `osal/` and `osal/common/` are deps, they merge into a single
  `osal` dep to avoid sub-package conflicts with glob patterns.
- **Preserves include order** — external includes become `-I` copts to maintain the original search
  order ahead of transitive dep includes.
- **Filters libraries** — only keeps system libs (QNX SDK) as `-l` linkopts; internal libraries
  are left for Bazel dep resolution.

### 6. `generate_build_file(targets, comp_dir)` / `_generate_single_target(target, comp_dir)`
Emits the final `BUILD.bazel` text:

- Chooses `cc_library`, `cc_binary`, or `cc_shared_library` rule.
- **Sources**: uses `glob()` when >5 files or all files in a directory match; otherwise explicit list.
  Computes glob patterns via `_compute_glob_patterns()` and exclusions.
- **Headers**: globs `include/**/*.h`, `src/**/*.h`, etc.
- **Includes, defines, copts, deps, linkopts**: emitted as Bazel list attributes.
- **Defines with quotes**: backslash-escaped quoted defines (e.g. `BINARY_PREFIX=\"LT\"`) are routed
  to `copts` instead of `defines` to avoid Bazel quoting issues.
- **Visibility**: `//visibility:public` for libraries.
- **Aliases**: adds `<name>_headers` and `<dirname>_headers` aliases for dep resolution.

### 7. `_write_build(targets, comp_dir, args)`
Orchestrates the final write:
- Calls `_should_split_targets()` → `_write_split_builds()` when multiple targets have sources in
  distinct subdirectories (e.g. libcam's many sensor/deserializer sub-libraries).
- Calls `post_process_target()` for each target.
- Writes `BUILD.bazel` to disk (or prints with `--dry-run`).
- Recursively processes dependency packages via `_process_dep_recursive()`.

### 8. Delegation detection
When a Makefile contains `make -C <subdir>`, the script follows the delegation:
- Reads the sub-directory's Makefile instead.
- Resolves `EXTRA_SRCVPATH` paths relative to the delegated directory.
- Source paths in the generated BUILD are relative to the original component directory.

## Recursive mode (`--recursive`)

`find_makefile_dirs(root_dir)` walks the directory tree, skipping `out/`, `build/`, `.git/`, and
directories that already have `BUILD.bazel`. Each found directory is processed independently via
`process_directory()`.

## Limitations

- Cannot evaluate complex Make expressions, functions (`$(shell ...)`, `$(foreach ...)`), or
  conditional logic beyond simple `ifdef`/`ifndef`.
- `EXTRA_SRCVPATH` with unresolvable Make variable references are cleaned (stripped) heuristically.
- Delegating Makefiles using `recurse.mk` (like optee_client parent) fail — process sub-libraries individually.
