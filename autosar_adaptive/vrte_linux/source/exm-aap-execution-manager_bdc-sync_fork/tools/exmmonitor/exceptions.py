#!/usr/bin/python

"""Exceptions Module

This module provides the Errors that could occur while parsing coverage info
and posting comment to PR
"""

class CoverageParseError(Exception):
    """ Raised when coverage parsing is failed """


class AzureRequestFailure(Exception):
    """ Raised when request to AzureDevOps is failed """
