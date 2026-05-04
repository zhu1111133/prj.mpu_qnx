#!/bin/bash
# Auto-detect aarch64-none-linux-gnu toolchain from workspace.
# Use readlink -f to resolve Bazel execroot symlinks back to the real source tree.
REAL_SCRIPT="$(readlink -f "$0")"
SCRIPT_DIR="$(dirname "$REAL_SCRIPT")"
WS_ROOT="${SCRIPT_DIR%/tools/bazel/toolchains/aarch64_linux_new/wrappers}"
TC_ROOT="$WS_ROOT/chipcode/j6b_sdk/out/host/toolchain/arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu"
exec "$TC_ROOT/bin/aarch64-none-linux-gnu-objcopy" "$@"
