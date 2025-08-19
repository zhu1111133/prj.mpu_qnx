#!/usr/bin/env python3
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, ETAS GmbH, 2023. All rights reserved.                                                        *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************
"""
QualityReportParser Module

This module provides the general functionalities for parsing html content
"""

import logging
import pathlib

from bs4 import BeautifulSoup


class QualityReportParser:  # pylint: disable=too-few-public-methods
    """
    QualityReportParser Class
    Provide utilies to parse html content
    """

    _logger: logging.Logger
    _filepath: pathlib.Path
    soup: BeautifulSoup

    def __init__(self, filepath: pathlib.Path):
        """
        set default values for QualityReportParser class

        Attributes:
            filepath                   full path to coverage index.html
        """

        self._logger = logging.getLogger("QualityReportParser")
        self._filepath = filepath
        self.soup = None

    def parse(self):
        """
        parse content
        """

        try:
            with open(self._filepath, "r", encoding="utf-8") as html_file:
                index = html_file.read()
                self.soup = BeautifulSoup(index, "lxml")
        except Exception as exception:
            self._logger.error(
                "File doesn't exist with name",
            )
            raise FileNotFoundError from exception
