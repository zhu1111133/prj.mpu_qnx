"""
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
"""

from pathlib import Path

import tomli

_pyproject_path = Path(__file__).parent.parent / "pyproject.toml"
_pyproject_data = tomli.load(_pyproject_path.open("rb"))

__version__ = _pyproject_data["project"]["version"]
