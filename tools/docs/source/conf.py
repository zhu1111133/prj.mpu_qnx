"""
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
"""

"""Sphinx configuration file for the mpcu qnx platform.

This thin wrapper delegates to common_conf.py, mirroring the MCU
"common_conf" pattern. All shared configuration lives in
tools/docs/source/common_conf.py.
"""

import sys
from pathlib import Path

# Ensure this directory is on sys.path so common_conf can be imported.
if str(Path(__file__).parent) not in sys.path:
    sys.path.append(str(Path(__file__).parent))

from common_conf import *  # noqa: F401,F403

# Platform-level default project name; customer conf.py may override this.
project = "mpcu qnx"


