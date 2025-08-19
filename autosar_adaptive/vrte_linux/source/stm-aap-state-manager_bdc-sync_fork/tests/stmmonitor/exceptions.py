#!/usr/bin/python
# ************************************************************************
# *                                                                      *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2023. All rights reserved.    *
# * The reproduction, distribution and utilization of this document as   *
# * well as the communication of its contents to others without explicit *
# * authorization is prohibited. Offenders will be held liable for the   *
# * payment of damages. All rights reserved in the event of the grant of *
# * a patent, utility model or design.                                   *
# *                                                                      *
# ************************************************************************

"""Exceptions Module

This module provides the Errors that could occur while parsing coverage info
and posting comment to PR
"""

class FunError(Exception):
    """ Base class for other exceptions """

class CoverageParseError(FunError):
    """ Raised when coverage parsing is failed """


class AzureRequestFailure(FunError):
    """ Raised when request to AzureDevOps is failed """
