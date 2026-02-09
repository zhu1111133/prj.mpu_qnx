#!/usr/bin/env bash
set -euo pipefail

INPUT_JSON="compile_commands_combined.json"
OUTPUT_FILE="flist.txt"

if [ $# -ge 1 ]; then
  INPUT_JSON="$1"
fi

if [ $# -ge 2 ]; then
  OUTPUT_FILE="$2"
fi

if [ ! -f "$INPUT_JSON" ]; then
  echo "❌ Input JSON file not found: $INPUT_JSON" >&2
  exit 1
fi

jq -r '
  .[]
  | .file
  | select(. != null)
  | sub("^AGENT_LOCALPATH/"; "")
' "$INPUT_JSON" > "$OUTPUT_FILE"

echo "✅ File list written to: $OUTPUT_FILE"
