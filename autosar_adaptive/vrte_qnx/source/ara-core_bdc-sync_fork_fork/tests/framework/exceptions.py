#!/usr/bin/env python3
# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# Copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy,
# use or distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ================================================================================

# define user-defined exceptions
class FunError(Exception):
    """Base class for other exceptions"""


class GtestTransferError(FunError):
    """Raised when the google test library transfer is failed"""


class UnknownOSError(FunError):
    """Raised when OS is unknown"""
