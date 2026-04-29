#!/bin/bash
# ==============================================================================
# bazel_build.sh — Invoke the Bazel build for a given platform + target
# ==============================================================================
#
# Usage:
#   ./bazel_build.sh -p <platform> [OPTIONS] [-- <bazel-extra-args>]
#   ./bazel_build.sh -m <module> [OPTIONS]
#
# Examples:
#   ./bazel_build.sh -p qnx_aarch64 //chipcode/j6b_sdk/external/cjson:cjson
#   ./bazel_build.sh -p linux_aarch64 //chipcode/j6b_sdk/external/cjson:cjson
#   ./bazel_build.sh -p qnx_aarch64 //chipcode/... -t release
#   ./bazel_build.sh -a aarch64 //chipcode/... -- --sandbox_debug
#   ./bazel_build.sh -m external
#
# Platforms:
#   qnx_aarch64     QNX 8.0 AArch64  (ntoaarch64-gcc 12.2, via Conan SDP)
#   linux_aarch64   Linux AArch64    (arm-gnu-toolchain-12.2.rel1, via SDK)

set -euo pipefail

WORKSPACE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# ── Defaults ──────────────────────────────────────────────────────────────────
PLATFORM=""           # combined OS+arch platform (e.g. qnx_aarch64)
TARGET_ARCH=""        # -a flag: aarch64 (used to derive PLATFORM)
BAZEL_TARGET="//..."  # Bazel target label
COMPILATION_MODE=""   # empty = use .bazelrc default; debug | opt | fastbuild
BUILD_JOBS=""         # empty = Bazel default (auto)
CONAN_PROFILE=""      # empty = auto-derived from PLATFORM + COMPILATION_MODE
MODULE_NAME=""        # build.sh-compatible module selector (-m)
CLEAN=false
DRY_RUN=false
SUBCOMMAND_DEBUG=false
QNX_SETUP_SCRIPT="${WORKSPACE_DIR}/_build/qnxsdp_setup.sh"
EXTRA_ARGS=()

# ── Supported platforms (mirrors build.sh TARGET_ARCHITECTURE variants) ───────
readonly VALID_PLATFORMS=("qnx_aarch64" "linux_aarch64")

# ── Helpers ───────────────────────────────────────────────────────────────────
die() {
    echo "ERROR: $*" >&2
    exit 1
}

# ── Usage ─────────────────────────────────────────────────────────────────────
print_usage() {
    cat <<EOF
Usage: $(basename "$0") -p <platform> [<target>] [OPTIONS] [-- <bazel-extra-args>]
       $(basename "$0") -m <module>   [OPTIONS]

Required (one of):
  -p <platform>    Target platform. Supported:
                     qnx_aarch64    — QNX 8.0 AArch64  (ntoaarch64-gcc 12.2)
                     linux_aarch64  — Linux AArch64     (arm-gnu-toolchain-12.2)
  -a <arch>        Architecture shorthand (derives linux_aarch64 platform when
                   -p is not given): aarch64
  -m <module>      Chipcode component filegroup shorthand. If -p is omitted,
                   defaults to qnx_aarch64. Supported: all | external

Positional:
  <target>         Bazel target label (default: //...). Specify after all flags.
                   Example: //chipcode/j6b_sdk/external/cjson:cjson

Options:
  -t <type>        Build type: debug | release | opt | fastbuild
                   Mirrors build.sh -t. 'release' is an alias for 'opt'.
                   Maps to Bazel -c flag. (default: Bazel's default)
  -b <type>        Alias for -t <type>.
  -j <jobs>        Number of parallel jobs; mirrors build.sh parallel make jobs
  -r <profile>     Conan host profile name (under tools/conan/profiles/).
                   Auto-derived when omitted:
                     qnx_aarch64 + release/opt → neutrino_armv8_qcc122_release
                     qnx_aarch64 (else)        → neutrino_armv8_qcc122_debug
                     linux_*                   → (skipped — no QNX packages)
  -s <script>      Path to qnxsdp_setup.sh (default: _build/qnxsdp_setup.sh)
                   Only used for qnx_aarch64 platform.
  -c               Clean build outputs before building (bazel clean)
  -n               Dry run — print the conan and bazel commands, do not execute
  -d               Enable debug subcommands (adds --config=debug)
  -h               Print this help message

Any arguments after -- are passed directly to bazel build.

Examples:
  # Build all migrated external libraries (filegroup, defaults to qnx_aarch64)
  ./bazel_build.sh -m external

  # Build all chipcode targets for QNX AArch64
  ./bazel_build.sh -m all

  # Build a specific target for QNX AArch64
  ./bazel_build.sh -p qnx_aarch64 //chipcode/j6b_sdk/external/cjson:cjson

  # Release build for Linux AArch64 (mirrors: build.sh -t release -a aarch64)
  ./bazel_build.sh -p linux_aarch64 //chipcode/... -t release

  # Architecture shorthand — derives linux_aarch64 automatically
  ./bazel_build.sh -a aarch64 //chipcode/...

  # Clean then build with subcommand tracing
  ./bazel_build.sh -p qnx_aarch64 -c -d //chipcode/j6b_sdk/external/cjson:cjson

  # Pass extra flags directly to bazel
  ./bazel_build.sh -p qnx_aarch64 //chipcode/... -- --keep_going
EOF
}

# ── Argument parsing ──────────────────────────────────────────────────────────
while [[ $# -gt 0 ]]; do
    case "$1" in
        -p) PLATFORM="$2";           shift 2 ;;
        -a) TARGET_ARCH="$2";        shift 2 ;;
        -t) COMPILATION_MODE="$2";   shift 2 ;;
        -b) COMPILATION_MODE="$2";   shift 2 ;;
        -j) BUILD_JOBS="$2";         shift 2 ;;
        -r) CONAN_PROFILE="$2";      shift 2 ;;
        -m) MODULE_NAME="$2";        shift 2 ;;
        -s) QNX_SETUP_SCRIPT="$2";   shift 2 ;;
        -c) CLEAN=true;              shift ;;
        -n) DRY_RUN=true;            shift ;;
        -d) SUBCOMMAND_DEBUG=true;   shift ;;
        -h) print_usage; exit 0 ;;
        --) shift; EXTRA_ARGS+=("$@"); break ;;
        //*)  BAZEL_TARGET="$1";       shift ;;
        *)  echo "ERROR: Unknown option '$1'" >&2; print_usage; exit 1 ;;
    esac
done

# ── Module mapping ───────────────────────────────────────────────────────────
if [[ -n "$MODULE_NAME" ]]; then
    case "$MODULE_NAME" in
        all)
            BAZEL_TARGET="//chipcode/..."
            ;;
        external)
            BAZEL_TARGET="//chipcode/j6b_sdk/external:external_module"
            ;;
        *)
            die "Unknown module '${MODULE_NAME}'. Supported: all | external"
            ;;
    esac
fi

# Chipcode module mode defaults to QNX target platform.
if [[ -z "$PLATFORM" && -n "$MODULE_NAME" ]]; then
    PLATFORM="qnx_aarch64"
fi

# ── Validate required args ────────────────────────────────────────────────────
# -a <arch> derives a default linux platform
if [[ -z "$PLATFORM" && -n "$TARGET_ARCH" ]]; then
    case "$TARGET_ARCH" in
        aarch64) PLATFORM="linux_aarch64" ;;
        *) echo "ERROR: Unknown arch '${TARGET_ARCH}'. Supported: aarch64" >&2; exit 1 ;;
    esac
fi

if [[ -z "$PLATFORM" ]]; then
    echo "ERROR: one of -p <platform>, -a <arch>, or -m <module> is required." >&2
    print_usage
    exit 1
fi

_valid=false
for _p in "${VALID_PLATFORMS[@]}"; do
    [[ "$_p" == "$PLATFORM" ]] && _valid=true && break
done
if [[ "$_valid" == false ]]; then
    echo "ERROR: Unknown platform '${PLATFORM}'." >&2
    echo "       Supported: ${VALID_PLATFORMS[*]}" >&2
    exit 1
fi

# ── Normalise compilation mode ────────────────────────────────────────────────
# 'release' is an alias for 'opt'.
if [[ "$COMPILATION_MODE" == "release" ]]; then
    COMPILATION_MODE="opt"
fi

if [[ -n "$COMPILATION_MODE" ]] && \
   [[ "$COMPILATION_MODE" != "debug" && "$COMPILATION_MODE" != "opt" && "$COMPILATION_MODE" != "fastbuild" ]]; then
    echo "ERROR: -t/-b must be one of: debug | release | opt | fastbuild" >&2
    exit 1
fi

# ── Conan profile auto-derivation ────────────────────────────────────────────
# Here we derive from PLATFORM + COMPILATION_MODE (QNX only).
if [[ -z "$CONAN_PROFILE" ]]; then
    if [[ "$PLATFORM" == "qnx_aarch64" ]]; then
        if [[ "$COMPILATION_MODE" == "opt" ]]; then
            CONAN_PROFILE="neutrino_armv8_qcc122_release"
        else
            CONAN_PROFILE="neutrino_armv8_qcc122_debug"
        fi
    fi
    # linux_*: no QNX packages needed — conan install is skipped
fi

# ── Conan install ─────────────────────────────────────────────────────────────
if [[ -n "$CONAN_PROFILE" ]]; then
    CONAN_PROFILE_PATH="${WORKSPACE_DIR}/tools/conan/profiles/${CONAN_PROFILE}"
    if [[ ! -f "$CONAN_PROFILE_PATH" ]]; then
        echo "ERROR: Conan profile not found: ${CONAN_PROFILE_PATH}" >&2
        exit 1
    fi
    echo "INFO: Running conan install (profile: ${CONAN_PROFILE}) ..."
    CONAN_INSTALL_CMD=(
        conan install .
        -pr:h "${CONAN_PROFILE_PATH}"
        -of _build
        -c user.mpc4_mpu:target_build_enabled=True
    )
    if [[ "$DRY_RUN" == true ]]; then
        echo "  [dry-run] ${CONAN_INSTALL_CMD[*]}"
    else
        cd "${WORKSPACE_DIR}"
        "${CONAN_INSTALL_CMD[@]}"
    fi
else
    echo "INFO: No conan profile for platform '${PLATFORM}', skipping conan install."
fi

# ── QNX environment setup ─────────────────────────────────────────────────────
if [[ "$PLATFORM" == "qnx_aarch64" ]]; then
    if [[ ! -f "$QNX_SETUP_SCRIPT" ]]; then
        echo "ERROR: QNX setup script not found: ${QNX_SETUP_SCRIPT}" >&2
        echo "       Re-run without -k so conan install generates it, or check" >&2
        echo "       that 'conan install . -pr:h <profile> -of _build -c user.mpc4_mpu:target_build_enabled=True' succeeded." >&2
        exit 1
    fi
    echo "INFO: Sourcing QNX SDP environment: ${QNX_SETUP_SCRIPT}"
    # shellcheck source=/dev/null
    # NOTE: qnxsdp-env.sh (sourced transitively) redefines SCRIPT_DIR — save and
    # restore our workspace directory variable around the source call.
    _saved_workspace_dir="${WORKSPACE_DIR}"
    source "${QNX_SETUP_SCRIPT}"
    WORKSPACE_DIR="${_saved_workspace_dir}"
    unset _saved_workspace_dir
    echo "INFO: QNX_HOST=${QNX_HOST:-<unset>}"
    echo "INFO: QNX_TARGET=${QNX_TARGET:-<unset>}"
fi

# ── constants_data.bzl setup ───────────────────────────────────────────────────
# Single generated file for all platform path constants.
# QNX builds: conan install (above) writes constants_data.bzl with QNX_SDP_ROOT.
# Linux builds: this block writes it with AARCH64_LINUX_TC_ROOT (or empty).
# The empty-value anchor is committed to git. After first clone, untrack it:
#   git rm --cached tools/bazel/constants_data.bzl
_constants_bzl="${WORKSPACE_DIR}/tools/bazel/constants_data.bzl"

if [[ "$PLATFORM" == "linux_aarch64" ]]; then
    _tc_root="${WORKSPACE_DIR}/chipcode/j6b_sdk/out/host/toolchain/arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu"
    _tc_deb="${WORKSPACE_DIR}/chipcode/j6b_sdk/install/toolchain/aarch64-linux-hb-gcc_12.2.0_amd64.deb"

    if [[ ! -d "$_tc_root" ]]; then
        # The toolchain directory is generated by extracting the .deb that is
        # committed in the chipcode SDK tree — no native build required.
        if [[ ! -f "$_tc_deb" ]]; then
            echo "ERROR: AArch64 Linux toolchain .deb not found at: ${_tc_deb}" >&2
            exit 1
        fi
        echo "INFO: Extracting AArch64 Linux toolchain from .deb (one-time setup)..."
        if [[ "$DRY_RUN" == false ]]; then
            mkdir -p "$(dirname "$_tc_root")"
            dpkg-deb -x "${_tc_deb}" "$(dirname "$_tc_root")"
        else
            echo "  [dry-run] dpkg-deb -x ${_tc_deb} $(dirname "$_tc_root")"
        fi
    fi
    echo "INFO: Writing constants_data.bzl (AARCH64_LINUX_TC_ROOT)"
    if [[ "$DRY_RUN" == false ]]; then
        cat > "${_constants_bzl}" <<CONSTANTS_EOF
# OVERWRITTEN by bazel_build.sh.

QNX_SDP_ROOT = ""
AARCH64_LINUX_TC_ROOT = "${_tc_root}"
CONSTANTS_EOF
    else
        echo "  [dry-run] write ${_constants_bzl}  (AARCH64_LINUX_TC_ROOT=${_tc_root})"
    fi
fi
# qnx_aarch64: conan install (already run above) writes constants_data.bzl.

# ── Assemble bazel command ─────────────────────────────────────────────────────
cd "$WORKSPACE_DIR"

BAZEL_CMD=(bazel)

# Clean step — mirrors build.sh -c CLEAN
if [[ "$CLEAN" == true ]]; then
    echo "INFO: Running bazel clean ..."
    if [[ "$DRY_RUN" == false ]]; then
        bazel clean
    else
        echo "  [dry-run] bazel clean"
    fi
fi

# Build flags
BUILD_FLAGS=(
    "--config=${PLATFORM}"
)

# Compilation mode: debug | opt (release) | fastbuild
# Mirrors build.sh BUILD_TYPE=debug|release → Bazel -c debug|opt
if [[ -n "$COMPILATION_MODE" ]]; then
    BUILD_FLAGS+=("-c" "${COMPILATION_MODE}")
fi

if [[ -n "$BUILD_JOBS" ]]; then
    BUILD_FLAGS+=("--jobs=${BUILD_JOBS}")
fi

if [[ "$SUBCOMMAND_DEBUG" == true ]]; then
    BUILD_FLAGS+=("--config=debug")
fi

# Append any user-supplied extra flags
BUILD_FLAGS+=("${EXTRA_ARGS[@]+"${EXTRA_ARGS[@]}"}")

# Final build target
BUILD_FLAGS+=("${BAZEL_TARGET}")

# ── Print and execute ─────────────────────────────────────────────────────────
echo ""
echo "INFO: Bazel build"
echo "      platform : ${PLATFORM}"
[[ -n "$MODULE_NAME" ]] && echo "      module   : ${MODULE_NAME}"
echo "      target   : ${BAZEL_TARGET}"
echo "      mode     : ${COMPILATION_MODE:-<bazelrc default>}"
[[ -n "$BUILD_JOBS" ]] && echo "      jobs     : ${BUILD_JOBS}"
echo "      command  : ${BAZEL_CMD[*]} build ${BUILD_FLAGS[*]}"
echo ""

if [[ "$DRY_RUN" == true ]]; then
    echo "[dry-run] ${BAZEL_CMD[*]} build ${BUILD_FLAGS[*]}"
    exit 0
fi

"${BAZEL_CMD[@]}" build "${BUILD_FLAGS[@]}"

echo ""
echo "INFO: Build completed successfully."
echo "      Outputs: ${WORKSPACE_DIR}/build_bazel/bin/"
