# Build Log Parsing Method

The recommended mode when build logs are available. Parses actual compiler invocation commands
captured during a Make build, producing exact sources, flags, and includes.

## Overview

After a Make build (`./build.sh`), per-component log files are generated under
`out/debug-qnx-64/log/<TIMESTAMP>/`. The script reads these logs, tokenizes each
compiler/linker/archiver command, and extracts the information needed for `BUILD.bazel`.

```
build.sh ──► log files ──► parse_build_log() ──► post_process_target() ──► generate_build_file() ──► BUILD.bazel
```

### Two sub-modes

| Mode | Flag | Input | Use case |
|------|------|-------|----------|
| **Single log** | `--build-log <file>` | One `.log` file | Process a single component |
| **Batch (log-dir)** | `--log-dir <dir>` | Log root directory | Process all components at once |

## Log file structure

Build logs live under a timestamped directory (`YYYYMMDD-HH-MM` format):
```
chipcode/j6b_sdk/out/debug-qnx-64/log/
└── 20260428-11-20/                          ← <TIMESTAMP> folder
    └── chipcode/j6b_sdk/
        ├── hbre/
        │   ├── libdisp/libdisp.log          ← per-component log
        │   ├── libhbmem/libhbmem.log
        │   └── ...
        └── external/
            ├── liblog/liblog.log
            └── qnx_tools/devmem/devmem.log
```

Each `.log` file contains the raw compiler commands invoked by Make for that component:
```
qcc -Vgcc_ntoaarch64le -c -Wp,-MMD,... -DFOO -I/path/to/include src/main.c -o obj/main.o
qcc -Vgcc_ntoaarch64le -shared -o libfoo.so obj/main.o -lbar
```

## Functions (in call order)

### Single log mode (`--build-log`)

#### 1. `process_directory(comp_dir, args)`
Entry point. Reads the log file and calls `parse_build_log()`.

#### 2. `parse_build_log(output, comp_dir)`
The core log parser. Iterates over every line of the log and classifies each as one of:

- **Compile command** — matched by `_COMPILER_RE` regex + contains ` -c `.
  Delegated to `_parse_compile_line()`.
- **Shared link** — matched by `_COMPILER_RE` + contains `-shared` or `-Wl,-soname` or `-Wl,-h`.
  Extracts target name from soname. Delegated to `_parse_link_line()` for library extraction.
- **Static archive** — matched by `_AR_RE` regex (e.g. `ar rcs libfoo.a ...`).
  Extracts target name from the `.a` filename.
- **QNX static archive** — `qcc -a libX.a` pattern (QNX-specific archiver invocation).
- **Binary link** — compiler command with `-o` but no `-c` and no `-shared`.
  Sets target type to `binary`. Extracts target name from output filename.

After processing all lines, determines the final target type:
- `has_shared` → `shared_library`
- `has_static` (and not binary) → `library`
- Otherwise uses whatever was detected during line parsing.

Falls back to the directory name (with `lib` prefix stripped) if no target name was found.

Returns a `BuildTarget` with `srcs`, `includes`, `defines`, `copts`, `libs`, `name`, and `target_type`.

#### 3. `_parse_compile_line(line, comp_dir, srcs, includes, defines, copts)`
Tokenizes a compile command (via `shlex.split`) and extracts:

- **Source file**: the token after `-c` (e.g. `-c src/foo.c` → `src/foo.c`).
  Converted to component-relative path via `_make_relative()`.
- **Include paths** (`-I`): converted to relative paths. Filters out:
  - Absolute system paths (kept by Bazel toolchain)
  - `.conan2` / `/qos` paths (SDK/toolchain, not needed)
- **Defines** (`-D`): collected as-is. Filters out QNX noise defines:
  `VARIANT_so`, `VARIANT_le`, `BUILDENV_qss`.
- **Compiler options**: `-W*`, `-O*`, `-f*` flags. Filters `-fPIC`.
  - Translates QNX `qcc` pass-through flags: `-Wc,-<flag>` → `-<flag>`
  - Skips dependency-tracking flags: `-Wc,-MMD`, `-Wc,-MF,...`, `-Wc,-MT,...`
- **QNX qcc fallback**: if no source was found after `-c`, checks the last token
  (qcc sometimes puts the source file at the end).

#### 4. `_parse_link_line(line, libs, link_dirs, comp_dir)`
Tokenizes a link command and collects `-l<lib>` library names.

#### 5. `_make_relative(path, comp_dir)`
Converts an absolute path to a component-relative path. If the path is outside
`comp_dir`, returns the relative path traversal (e.g. `../../other/include`).

#### 6. `_normalize_targets(result)`
When a single log contains commands for multiple outputs (e.g. a `.so` and a binary),
splits the single `BuildTarget` into a list of separate targets.

#### 7. `post_process_target(target, comp_dir, workspace_root)`
Same as in static parsing — resolves external includes to Bazel deps, filters system
libraries, generates `-I` copts for include ordering. See STATIC_PARSING.md §5.

#### 8. `generate_build_file()` / `_generate_single_target()`
Same as static parsing — emits the `BUILD.bazel` text. See STATIC_PARSING.md §6.

#### 9. `_write_build(targets, comp_dir, args)`
Writes the BUILD file and recursively processes dependencies.

For `--build-log` mode, also calls `_infer_log_ts_dir()` to find the timestamp directory,
then `_process_dep_recursive()` to check if dependency packages have their own build logs
(and generates full BUILD files for them) or creates header-only stubs.

### Batch mode (`--log-dir`)

#### 1. `process_log_dir(log_dir, src_root, args)`
Entry point for batch processing. Steps:

1. **Finds latest timestamp directory** — sorts sub-folders of `log_dir` in reverse order,
   picks the first (most recent).
2. **Scans all `.log` files** — walks the timestamp directory recursively. Skips `_err.log` files.
3. **For each log file**:
   - Reads the log text.
   - Quick-checks for compiler/archiver commands via `_COMPILER_RE` / `_AR_RE`. Skips if none found.
   - Maps the log path back to the source directory via `_find_source_dir()`.
   - Skips if `BUILD.bazel` already exists (unless `--overwrite`).
   - Calls `parse_build_log()` to extract build info.
   - Calls `_write_build()` to generate and write the BUILD file.
4. **Collects dependency packages** across all components, then generates dep BUILD files
   in a single pass (avoids duplicate dep generation).
5. **Runs `_fix_stale_exports_files()`** to clean up any `exports_files()` entries that
   reference files now inside sub-packages (which Bazel doesn't allow).

Reports summary: created, skipped (already exist), skipped (no compile commands).

#### 2. `_find_source_dir(log_path, log_ts_dir, src_root)`
Maps a log file path back to the source component directory. The log directory structure
mirrors the source tree:
```
<log_ts_dir>/chipcode/j6b_sdk/hbre/libfoo/libfoo.log
  →  <src_root>/chipcode/j6b_sdk/hbre/libfoo/
```
Tries progressively shorter path prefixes if the direct mapping doesn't match.

#### 3. `_find_dep_log(dep_ws_path, log_ts_dir)`
Given a dependency package path (e.g. `chipcode/j6b_sdk/hbre/libhbmem`), searches the
timestamp log directory for a matching `.log` file so the dependency can be processed
with its own build log rather than as a header-only stub.

#### 4. `_process_dep_recursive(dep_ws_path, dep_info, log_ts_dir, ws_root, args, processed)`
Recursively generates BUILD files for dependency packages:
- If a build log exists for the dep → full BUILD generation (parse log, write BUILD).
- If no log → header-only stub via `_write_dep_stub()`.
- Tracks already-processed packages in `processed` dict to avoid cycles and duplicates.

#### 5. `_fix_stale_exports_files(ws_root, primary_comp_dirs)`
After batch generation, scans all generated BUILD files for `exports_files()` entries.
If any referenced file now lives inside a sub-package (a directory that got its own BUILD),
removes that entry from the parent's `exports_files()` since Bazel only allows a package
to reference files within its own boundaries.

## Compiler pattern matching

### `_COMPILER_RE`
Regex matching compiler invocations:
```
(gcc|g++|cc|c++|clang|clang++|qcc|nto*-gcc|aarch64*-gcc|...)
```
Handles optional `ccache` prefix and path prefixes.

### `_AR_RE`
Regex matching archive commands:
```
(ar|aarch64*-ar|arm*-ar) -?[rcs]{2,}
```

## Advantages over static parsing

- **Exact sources** — only files actually compiled appear (no guessing from variable names).
- **Exact flags** — captures the real `-D`, `-I`, `-l`, `-W`, `-O` flags after all Make
  variable expansion, conditionals, and shell logic have been evaluated.
- **Handles complex Makefiles** — works regardless of Make functions, shell expansion,
  `include` directives, or conditional chains.
- **Auto-discovers dependencies** — include paths in the compile commands reveal the
  actual header search paths, which map to Bazel dep labels.

## Limitations

- Requires a prior successful Make build to generate logs.
- Master/aggregate logs (e.g. `external.log` that mixes multiple components' commands)
  cannot be used with `--build-log` for individual components — use per-component logs
  or the `--log-dir` batch mode.
- QNX `qcc` pass-through flags (`-Wc,...`) need translation — handled, but unusual
  pass-throughs may be missed.
