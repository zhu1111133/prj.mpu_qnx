# make2bazel.py

A tool that converts Makefile-based projects to Bazel BUILD files by parsing Makefiles (or build logs) and generating equivalent `BUILD.bazel` targets.

## Features

- **Static Makefile Parsing** — Extracts sources, includes, defines, and link options from standard GNU Makefile variables (`SRCS`, `INCLUDES`, `DEFINES`, etc.)
- **Build Log Parsing** — Parses actual compiler invocation logs (`qcc`/`gcc`/`g++` commands) for exact compilation flags, more accurate than static parsing
- **Batch Mode** — Scans a log directory with timestamped sub-folders and auto-generates BUILD files for all components found (`--log-dir`)
- **Recursive Mode** — Walks a directory tree converting every sub-folder that contains a Makefile (`--recursive`)
- **Target Type Detection** — Auto-detects whether output is a static library, shared library, or binary; can be overridden with `--target-type`
- **Delegated Makefiles** — Follows `make -C <subdir>` delegation patterns (common in QNX-style builds)
- **ifdef/ifndef Resolution** — Preprocesses conditional blocks (`ifdef`, `ifndef`, `else`, `endif`) heuristically to select the correct branch
- **Dependency Header Generation** — Auto-creates header-only `cc_library` targets for install/include directories referenced by multiple components
- **Dry-run & Verbose** — Preview generated BUILD content without writing (`--dry-run`) and show detailed analysis (`--verbose`)

## Usage

```bash
# Convert a single component (static Makefile parsing):
python3 tools/make2bazel.py chipcode/j6b_sdk/external/cjson \
    -w /home/<ntid>/mnt/ws --overwrite --verbose

# Convert using a per-component build log (most accurate):
python3 tools/make2bazel.py chipcode/j6b_sdk/external/liblog \
    --build-log path/to/liblog.log -w /home/<ntid>/mnt/ws --overwrite

# Batch mode — scan log directory for all component logs:
python3 tools/make2bazel.py chipcode/j6b_sdk/hbre \
    --log-dir chipcode/j6b_sdk/out/debug-qnx-64/log \
    -w /home/<ntid>/mnt/ws --overwrite

# Recursive directory walk:
python3 tools/make2bazel.py chipcode/j6b_sdk/external --recursive \
    -w /home/<ntid>/mnt/ws --dry-run

# Override target type:
python3 tools/make2bazel.py path/to/component --target-type binary -w .
```

## Options

| Flag | Description |
|------|-------------|
| `--workspace-root`, `-w` | Workspace root for computing Bazel package paths |
| `--build-log` | Single build log file for one component |
| `--log-dir` | Directory of timestamped build logs (batch mode) |
| `--recursive`, `-r` | Recursively convert all Makefile directories |
| `--target-type`, `-t` | Force target type: `library`, `binary`, `shared_library` |
| `--overwrite` | Overwrite existing BUILD.bazel files |
| `--dry-run`, `-n` | Print BUILD content without writing |
| `--verbose`, `-v` | Show detailed parsing analysis |

## How It Works

1. **Source Discovery** — Reads Makefile variables (`SRCS`, `OBJS`, `EXTRA_SRCVPATH`) or parses compiler commands from build logs to identify source files.
2. **Flag Extraction** — Collects `-I` (includes), `-D` (defines), `-l` (libraries), and other compiler/linker flags.
3. **Path Resolution** — Converts absolute/relative paths to workspace-relative Bazel labels.
4. **BUILD Generation** — Emits `cc_library`, `cc_binary`, or `cc_shared_library` rules with correct `srcs`, `hdrs`, `includes`, `defines`, `copts`, `linkopts`, and `deps`.

## Notes

- For QNX cross-compilation, pair with a Bazel toolchain (e.g. `//toolchain/qnx_aarch64:qnx_aarch64_platform`).
- Build-log mode is preferred over static parsing when logs are available — it captures the exact flags used in a real build.
- The script handles QNX-specific patterns like `EXTRA_SRCVPATH`, `EXTRA_INCVPATH`, and `recurse.mk` delegation.
