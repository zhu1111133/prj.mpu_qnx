# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	csv_exporter.py
# Author(s): 	Andre Silva (CC-AD/ESW4)
# ----------------------------------------------------------------------------
"""Defines a csv exporter implementation"""

from os import path
from common.export.csv_sheet import CsvSheet
from common.export.spreadsheet_exporter import SpreadsheetExporter


class CsvExporter(SpreadsheetExporter):
    """Defines a csv format exporter"""
    __sheets = []

    def __init__(self, filepath):
        super().__init__(path.dirname(filepath), path.basename(filepath))
        self.__filepath = filepath

    def create_sheet(self, title: str):
        """Create a csv sheet"""
        result = CsvSheet(self.__filepath, title)
        self.__sheets.append(result)

        return result

    def save(self):
        """Saves the csv state"""
        for sheet in self.__sheets:
            sheet.save()
        return self.__filepath
