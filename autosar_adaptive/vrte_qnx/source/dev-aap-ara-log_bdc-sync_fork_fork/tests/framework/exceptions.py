#!/usr/bin/env python3
# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================


# define user-defined exceptions for framework
class FunError(Exception):
    """Base class for other exceptions"""


class GtestTransferError(FunError):
    """Raised when the google test library transfer has failed"""


class UnknownOSError(FunError):
    """Raised when OS is unknown"""