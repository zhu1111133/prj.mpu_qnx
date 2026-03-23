#!/usr/bin/env python3

import os
import importlib

sec = os.getenv("REMOTE_SECURE_SCRIPT_PATH", "hb_sec")
_module = importlib.import_module(f".{sec}", package=__package__)

for name in dir(_module):
    if not name.startswith("_"):
        globals()[name] = getattr(_module, name)
