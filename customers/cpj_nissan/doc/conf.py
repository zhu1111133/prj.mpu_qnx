"""Project-specific Sphinx configuration for cpj_nissan.

Delegates to the shared tools/docs/source/conf.py and overrides metadata
as needed.
"""

from pathlib import Path
import sys

repo_root = Path(__file__).resolve().parents[2]
shared_conf_dir = repo_root / "tools" / "docs" / "source"
if str(shared_conf_dir) not in sys.path:
    sys.path.insert(0, str(shared_conf_dir))

from conf import *  # noqa: F401,F403

project = "mpc4-mpu-qnx cpj_nissan"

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
