#!/usr/bin/env bash
set -exo pipefail

# -----------------------------
# Usage information
# -----------------------------
if [[ "$1" == "-h" || "$1" == "--help" ]]; then
  echo "Usage: $0 [PROJECT_CONFIG]"
  echo "  PROJECT_CONFIG: Project configuration (e.g., ppj_fvg4, cpj_nissan, cpj_msil, etc.)"
  echo "                  If not provided, defaults to ppj_fvg4"
  exit 0
fi

# -----------------------------
# Detect repo root (CI or local)
# -----------------------------
if [[ -n "${BUILD_REPOSITORY_LOCALPATH:-}" ]]; then
  REPO_ROOT="$BUILD_REPOSITORY_LOCALPATH"
else
  REPO_ROOT="$(git rev-parse --show-toplevel 2>/dev/null || pwd)"
fi

# Set project config (default to ppj_fvg4 if not provided)
PROJECT_CONFIG="${1:-ppj_fvg4}"

PACKAGES_DIR="${REPO_ROOT}/boschadpter/packages"
OUTPUT_JSON="${REPO_ROOT}/build/${PROJECT_CONFIG}/compile_commands_combined.json"
OUTPUT_LOG="${REPO_ROOT}/build/${PROJECT_CONFIG}/compiler_warning_boschadpter.log"
COMPILE_COMMANDS_COMBINE_SCRIPT="${REPO_ROOT}/.pipelines/lib/custom/jobs/build/combine_compile_commands.sh"
LOG_COMBINE_SCRIPT="${REPO_ROOT}/.pipelines/lib/custom/jobs/build/combine_build_logs.sh"

mkdir -p "$(dirname "$OUTPUT_JSON")"

container_user="$(whoami)"

echo "📂 Repo root: $REPO_ROOT"
echo "🎯 Project config: $PROJECT_CONFIG"
echo "📦 Packages dir: $PACKAGES_DIR"
echo "📄 Output JSON: $OUTPUT_JSON"
echo "📄 Output log: $OUTPUT_LOG"

# -----------------------------
# Replace paths
# -----------------------------
if [ ! -d "$PACKAGES_DIR" ]; then
  echo "⚠️  Warning: Packages directory $PACKAGES_DIR does not exist, skipping compile_commands.json combination"
else
  find "$PACKAGES_DIR" -name "compile_commands.json" -type f | while read -r file; do
    echo "🛠 Processing: $file"

    # Replace current agent directory paths with placeholders
    # First, temporarily mark .dir/ paths to preserve them, then replace repo root with placeholder, then restore .dir/ paths
    sed -i \
      -e "s|\\.dir/${REPO_ROOT}|###TEMP###|g" \
      -e "s|${REPO_ROOT}|AGENT_LOCALPATH|g" \
      -e "s|###TEMP###|.dir/AGENT_LOCALPATH|g" \
      "$file"

    # Replace container home directory with placeholder
    sed -i \
      -e "s|/home/${container_user}|AGENT_CONTAINER_HOME|g" \
      "$file"
  done

  # -----------------------------
  # Combine compile_commands.json
  # -----------------------------
  "${COMPILE_COMMANDS_COMBINE_SCRIPT:?COMPILE_COMMANDS_COMBINE_SCRIPT not set}" \
    "$PACKAGES_DIR" \
    "$OUTPUT_JSON"
fi

# -----------------------------
# Combine build log files
# -----------------------------
# Find the oldest datetime folder in log directory
LOG_BASE_DIR="${REPO_ROOT}/chipcode/j6b_sdk/out/debug-qnx-64/log"
BUILD_LOG_DIR=$(find "$LOG_BASE_DIR" -maxdepth 1 -type d -name "[0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9]-[0-9][0-9]-[0-9][0-9]" 2>/dev/null | sort | head -1)

if [ -n "$BUILD_LOG_DIR" ]; then
  echo "📁 Found build log directory: $BUILD_LOG_DIR"
  LOG_INPUT_DIR="$BUILD_LOG_DIR/boschadpter/packages"
  
  if [ -d "$LOG_INPUT_DIR" ]; then
    echo "📄 Combining build logs from: $LOG_INPUT_DIR"
    "${LOG_COMBINE_SCRIPT:?LOG_COMBINE_SCRIPT not set}" \
      "$LOG_INPUT_DIR" \
      "$OUTPUT_LOG"
  else
    echo "⚠️  Warning: Log directory $LOG_INPUT_DIR does not exist, skipping log combination"
  fi
else
  echo "⚠️  Warning: No datetime folders found in $LOG_BASE_DIR, skipping log combination"
fi

echo "🎉 Done"