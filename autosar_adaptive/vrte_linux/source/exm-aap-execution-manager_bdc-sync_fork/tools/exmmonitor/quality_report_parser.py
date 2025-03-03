#!/usr/bin/python

"""QualityReportParser Module

This module provides the general functionalities for parsing html content
"""

import logging
import pathlib

from bs4 import BeautifulSoup


class QualityReportParser:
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
                "File doesn't exist with name %s. Exception: %s",
                self._filepath,
                exception,
            )
            raise FileNotFoundError from exception
