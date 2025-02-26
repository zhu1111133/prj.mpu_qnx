#!/usr/bin/python

"""globals Module

This module contains all the global variables
"""

import logging
import os

logging.basicConfig(
    format="%(asctime)s [%(levelname)-8s] %(message)s",
    datefmt="%d-%m-%Y %H:%M:%S",
    level=logging.DEBUG,
)

LOGGER: logging.Logger = logging.getLogger()
PROJECT_ROOT: str = os.getcwd()
