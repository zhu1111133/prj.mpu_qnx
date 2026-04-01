"""
=============================================================================
                           C O P Y R I G H T
-----------------------------------------------------------------------------
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
-----------------------------------------------------------------------------
               I N I T I A L   A U T H O R   I D E N T I T Y
-----------------------------------------------------------------------------
   Name: Bhushan Pathak
   Department: MS/EDX31-XC
=============================================================================
"""

import logging
import sys


def get_logger(name: str = "pr_fetcher", level: int = logging.INFO) -> logging.Logger:
    """Create or return a configured logger."""
    logger = logging.getLogger(name)
    if logger.handlers:
        logger.setLevel(level)
        return logger

    handler = logging.StreamHandler(sys.stdout)
    fmt = "%(asctime)s %(levelname)s %(name)s - %(message)s"
    handler.setFormatter(logging.Formatter(fmt))
    logger.addHandler(handler)
    logger.setLevel(level)
    return logger
