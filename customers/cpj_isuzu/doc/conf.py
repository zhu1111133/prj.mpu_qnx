"""Project-specific Sphinx configuration for cpj_isuzu.

This file delegates most settings to the shared tools/docs/source/conf.py
but allows per-project overrides (e.g. project name).
"""

from pathlib import Path
import sys

# Ensure the shared QNX docs configuration is importable
repo_root = Path(__file__).resolve().parents[2]
shared_conf_dir = repo_root / "tools" / "docs" / "source"
if str(shared_conf_dir) not in sys.path:
    sys.path.insert(0, str(shared_conf_dir))

from conf import *  # noqa: F401,F403

# Project-specific overrides
project = "mpc4-mpu-qnx cpj_isuzu"

# Restrict/define which documents are included for this project.
# Based on the reference configuration you provided.
include_patterns = [
    "index.rst",
    "tools/taco_mpu/docs/**",
    "test/test_management/**",
    "system/ota_app/doc/**",
    "system/persistency_manager/doc/**",
    "system/security/doc/**",
    "system/diag_app/doc/**",
    "system/qnx_bsp/doc/**",
    "arch/doc/**",
    "tools/sw_int_test/**",
]
