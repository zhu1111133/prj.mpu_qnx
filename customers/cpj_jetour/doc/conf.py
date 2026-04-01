"""
    Copyright (C) 2025 Robert Bosch GmbH.
    The reproduction, distribution and utilization of this file as well
    as the communication of its contents to others without express
    authorization is prohibited. Offenders will be held liable for the
    payment of damages. All rights reserved in the event of the grant of
    a patent, utility model or design.
"""

"""Project-specific Sphinx configuration for cpj_jetour."""

from pathlib import Path
import sys

repo_root = Path(__file__).resolve().parents[3]
shared_conf_dir = repo_root / "tools" / "docs" / "source"
if str(shared_conf_dir) not in sys.path:
    sys.path.insert(0, str(shared_conf_dir))

from conf import *  # noqa: F401,F403

# Reuse shared templates (boschbanner.html, etc.) from tools/docs/source
templates_path = [str(shared_conf_dir / "docs" / "templates")]

project = "mpcu qnx cpj_jetour"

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
