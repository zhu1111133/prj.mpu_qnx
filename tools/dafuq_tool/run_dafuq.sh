#!/bin/bash

# Copyright (C) 2025 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

set -e
set -o xtrace
# set -o pipefail # to get return code from | tee

SCRIPT_HOME="$( cd "$( dirname "$0" )" && pwd )"
PROJECT_ROOT="$( cd "$SCRIPT_HOME/../.." && pwd )"

echo "[INFO] SCRIPT_HOME=$SCRIPT_HOME"
echo "[INFO] PROJECT_ROOT=$PROJECT_ROOT"

DRY_RUN="${DRY_RUN:-0}"

# Validate that python is available
if ! command -v python >/dev/null 2>&1; then
  echo "[ERROR] python not found in PATH."
  exit 127
fi

# no everything
# python -m dafuq.metrics.src.metrics -i tools/dafuq_tool_new/RA7_PF_BSW.yaml -lf RA7_PF_BSW.log --no_builds --no_compiler_warnings --no_helix --no_coverity --no_tests --no_metrics

# build
# python -m dafuq.metrics.src.metrics -i tools/dafuq_tool_new/RA7_PF_BSW.yaml -lf RA7_PF_BSW.log --no_compiler_warnings --no_helix --no_coverity --no_metrics --no_tests --no_metrics -ll DEBUG

# compiler warnings
# python -m dafuq.metrics.src.metrics -i tools/dafuq_tool_new/RA7_PF_BSW.yaml -lf RA7_PF_BSW.log --no_builds --no_helix --no_coverity --no_tests --no_metrics

#helix
# python -m dafuq.metrics.src.metrics -i tools/dafuq_tool_new/RA7_PF_BSW.yaml -lf RA7_PF_BSW.log --no_builds --no_compiler_warnings --no_coverity --no_tests --no_metrics

#tests
# python -m dafuq.metrics.src.metrics -i tools/dafuq_tool_new/RA7_PF_BSW.yaml -lf RA7_PF_BSW.log --no_builds --no_compiler_warnings --no_helix --no_coverity --no_metrics

#metrics
# ...existing code...

#metrics
if [ -f "build/ppj_fvg4/compile_commands_combined.json" ]; then
  YAML_CFG="tools/dafuq_tool/mpc4_base_b1_rel_app.yaml"
  echo "[INFO] Found compile_commands_combined.json, using: $YAML_CFG"
else
  YAML_CFG="tools/dafuq_tool/mpc4_base_b1_rel_app_with_build.yaml"
  echo "[INFO] compile_commands_combined.json not found, using: $YAML_CFG"
fi

LOG_FILE="MPC4_ghsarm_PF.log"
CMD=(python -m dafuq.profile_runner.src.profile_runner -i "$YAML_CFG" -lf "$LOG_FILE" --no_compiler_warnings --no_helix)

echo "[INFO] Command: ${CMD[*]}"
if [ "$DRY_RUN" = "1" ]; then
  echo "[INFO] DRY_RUN=1, command not executed."
  exit 0
fi

"${CMD[@]}"
echo "[INFO] Done. Log: $LOG_FILE"