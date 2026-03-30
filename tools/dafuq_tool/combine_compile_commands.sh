#!/usr/bin/env bash
set -exo pipefail

# -----------------------------
# Detect repo root (CI or local)
# -----------------------------
if [[ -n "${BUILD_REPOSITORY_LOCALPATH:-}" ]]; then
  REPO_ROOT="$BUILD_REPOSITORY_LOCALPATH"
else
  REPO_ROOT="$(git rev-parse --show-toplevel 2>/dev/null || pwd)"
fi

PACKAGES_DIR="${REPO_ROOT}/chipcode/j6b_sdk/out/debug-qnx-64/build/boschadpter/packages"
OUTPUT_JSON="${REPO_ROOT}/build/ppj_fvg4/compile_commands_combined.json"
COMPILE_COMMANDS_COMBINE_SCRIPT="${REPO_ROOT}/.pipelines/lib/custom/jobs/build/combine_compile_commands.sh"

mkdir -p "$(dirname "$OUTPUT_JSON")"

container_user="$(whoami)"

echo "📂 Repo root: $REPO_ROOT"
echo "📦 Packages dir: $PACKAGES_DIR"
echo "📄 Output JSON: $OUTPUT_JSON"

# -----------------------------
# Replace paths
# -----------------------------
find "$PACKAGES_DIR" -name "compile_commands.json" -type f | while read -r file; do
  echo "🛠 Processing: $file"

  sed -i \
    -e "s|.dir/*${REPO_ROOT}|###TEMP###|g" \
    -e "s|${REPO_ROOT}|AGENT_LOCALPATH|g" \
    -e "s|###TEMP###|.dir${REPO_ROOT}|g" \
    "$file"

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

echo "🎉 Done"