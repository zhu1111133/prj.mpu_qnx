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
CoverageParser Module
This module provides the functionalities to parse and retrieve the coverage report
"""

import logging
import pathlib
import typing
from collections import defaultdict
import re

from quality_report_parser import QualityReportParser

PERCENTAGE_DECIMAL_POINTS = 2


class CoverageParser(QualityReportParser):  # pylint: disable=too-many-instance-attributes
    """
    CoverageParser Class
    Provide utilies to parse coverage report
    """

    _logger: logging.Logger
    _filepath: pathlib.Path
    _decision_coverage: int
    _statement_coverage: int
    _is_summary_available: bool
    _is_parsing_done: bool
    _coverage_data: str
    _threshold_decision_coverage: int
    _threshold_statement_coverage: int
    _ref_branch_decision_coverage: typing.Dict
    _ref_branch_statement_coverage: typing.Dict
    _decision_coverage_data: typing.Dict
    _statement_coverage_data: typing.Dict

    def __init__(
        self,
        filepath: pathlib.Path,
        threshold_decision_coverage: int = 90,
        threshold_statement_coverage: int = 90,
        ref_branch_decision_coverage: typing.Dict = None,
        ref_branch_statement_coverage: typing.Dict = None,
    ):  # pylint: disable=too-many-arguments
        """
        set default values for CoverageParser class

        Attributes:
            _filepath                          full path to coverage index.html
            _threshold_decision_coverage       threshold for decision coverage
            _threshold_statement_coverage      threshold for statement coverage
            _ref_branch_decision_coverage      decision coverage data for reference branch
            _ref_branch_statement_coverage     statement coverage data for reference branch
        """

        logging.basicConfig(
            format="%(asctime)s [%(levelname)-8s] %(message)s",
            datefmt="%d-%m-%Y %H:%M:%S",
            level=logging.INFO,
        )
        self._logger = logging.getLogger("QualityReportParser")
        self._decision_coverage = 0
        self._statement_coverage = 0
        self._is_summary_available = False
        self._is_parsing_done = False
        self._coverage_data = ""
        self._threshold_decision_coverage = threshold_decision_coverage
        self._threshold_statement_coverage = threshold_statement_coverage
        if ref_branch_decision_coverage is None:
            ref_branch_decision_coverage = {}
        self._ref_branch_decision_coverage = ref_branch_decision_coverage
        if ref_branch_statement_coverage is None:
            ref_branch_statement_coverage = {}
        self._ref_branch_statement_coverage = ref_branch_statement_coverage
        self._decision_coverage_data = defaultdict(dict)
        self._statement_coverage_data = defaultdict(dict)

        super().__init__(filepath)

    @staticmethod
    def _parse_percentage_from_text(text: str):
        """
        parse percentage from text
        """

        return int(text.split()[0].strip().replace("%", ""))
    
    def _calculate_percentage_from_text(self, text: str):
        """
        parse percentage from text
        """
        old_way_result = round(float(self._parse_percentage_from_text(text)), PERCENTAGE_DECIMAL_POINTS)
        line_with_division = list(filter(lambda w: ('(' in w and ')' in w and '/' in w), text.split()))
        if line_with_division:
            line_with_division = line_with_division[0]
        else:
            return old_way_result
        find_numbers = re.compile(r".*\((.*)\/(.*)\).*") # group what is between ( and ), and divided by /
        found = find_numbers.match(line_with_division)
        if found:
            covered_lines, total_lines = float(found.group(1)), float(found.group(2))
            return round((covered_lines/total_lines) * 100, PERCENTAGE_DECIMAL_POINTS) # only 2 decimals
        else:
            return old_way_result

    def parse_summary_info(self):
        """
        parse coverage summary information

        :param: None

        :return: parsed summary info string
        """

        super().parse()
        tables = self.soup.find_all("table")
        summary_info_table = tables[2]

        summary_info = """
| Key                    | Value                           |
|------------------------|---------------------------------|
"""

        num_columns_summary = 3
        for row in summary_info_table.find_all("tr"):
            cols = row.find_all("td")
            cols = [ele.text.strip() for ele in cols]
            if len(cols) == num_columns_summary:
                summary_info += f"| {cols[0]}            | \
                    {cols[2]}                             |\n"
                if cols[0] == "TER structural":
                    self._decision_coverage = self._calculate_percentage_from_text(cols[2])

                if cols[0] == "TER statement":
                    self._statement_coverage = self._calculate_percentage_from_text(cols[2])

        return summary_info

    def get_decision_coverage(self):
        """
        parse summary information if not done and get decision coverage

        :param: None

        :return: decision coverage
        """

        if self._is_summary_available is False:
            self.parse_summary_info()
            self._is_summary_available = True

        return self._decision_coverage

    def get_statement_coverage(self):
        """
        parse summary information if not done and get statement coverage

        :param: None

        :return: statement coverage
        """

        if self._is_summary_available is False:
            self.parse_summary_info()
            self._is_summary_available = True

        return self._statement_coverage

    def get_decision_coverage_data(self):
        """
        parse coverage information if not done and get decision coverage data

        :param: None

        :return: decision coverage data as a dictionary
        """

        if self._is_parsing_done is False:
            self.parse()
            self._is_parsing_done = True

        return self._decision_coverage_data

    def get_statement_coverage_data(self):
        """
        parse coverage information if not done and get statement coverage data

        :param: None

        :return: statement coverage data as a dictionary
        """

        if self._is_parsing_done is False:
            self.parse()
            self._is_parsing_done = True

        return self._statement_coverage_data

    def get_coverage_data(self):
        """
        parse coverage information if not done and get full coverage data

        :param: None

        :return: coverage data in markdown
        """

        if self._is_parsing_done is False:
            self.parse()
            self._is_parsing_done = True

        return self._coverage_data

    def parse(self):  # pylint: disable=too-many-locals, too-many-branches, too-many-statements  # noqa: C901
        """
        parse code coverage report
        """

        self._logger.info(120 * "-")
        self._logger.info("-------->@parse")
        self._logger.info("Parsing coverage report...")

        if self._is_parsing_done:
            self._logger.info("Coverage report is already parsed")
            return

        super().parse()

        # number of columns in html tables
        num_columns_general = 3
        num_columns_directory = 9

        tables = self.soup.find_all("table")
        general_info_table = tables[0]
        directory_info_table = tables[1]
        general_info = """
| Key                    | Value                           |
|------------------------|---------------------------------|
"""

        directory_title = """
| TER%                    | decision                        \
    | TER%                   | statement                       \
        | File                            |
|-------------------------|---------------------------------\
    |------------------------|---------------------------------\
        |---------------------------------|
"""

        for row in general_info_table.find_all("tr"):
            cols = row.find_all("td")
            if len(cols) == num_columns_general:
                cols = [ele.text.strip() for ele in cols]
                general_info += f"| {cols[0]}            \
                    | {cols[2]}                             |\n"

        directory_info = ""
        curr_dir_name = ""
        dir_name = "dir_"
        dir_index = 0
        for row in directory_info_table.find_all("tr"):
            cols = row.find_all("td")
            cols = [ele.text.strip() for ele in cols]
            if len(cols) == 1 and len(cols[0]) > 0:
                directory_info += f"### {cols[0]}\n{directory_title}"
                curr_dir_name = f"{dir_name}{dir_index}"
                dir_index += 1
                if curr_dir_name not in self._decision_coverage_data:
                    self._decision_coverage_data[curr_dir_name] = {}
                if curr_dir_name not in self._statement_coverage_data:
                    self._statement_coverage_data[curr_dir_name] = {}

            if len(cols) == num_columns_directory:
                filename = cols[8].strip()
                curr_file_decision_cov = self._calculate_percentage_from_text(cols[0])
                curr_file_statement_cov = self._calculate_percentage_from_text(cols[4])
                self._decision_coverage_data[curr_dir_name][
                    filename
                ] = curr_file_decision_cov
                self._statement_coverage_data[curr_dir_name][
                    filename
                ] = curr_file_statement_cov

                color = ""
                if (
                    curr_file_decision_cov < self._threshold_decision_coverage
                    or curr_file_statement_cov < self._threshold_statement_coverage
                ):
                    color = "#db970f"  # yellowish

                ref_branch_decision_cov, ref_branch_statement_cov = -1, -1
                if (
                    any(self._ref_branch_decision_coverage)
                    or any(self._ref_branch_statement_coverage)
                ):
                    ref_branch_decision_cov = self._ref_branch_decision_coverage[
                        curr_dir_name
                    ].get(filename, 0)
                    ref_branch_statement_cov = self._ref_branch_statement_coverage[
                        curr_dir_name
                    ].get(filename, 0)

                if ref_branch_decision_cov == 0 or ref_branch_statement_cov == 0:
                    self._logger.warning(
                        "The reference branch coverage data does not have data for file: %s",
                        filename,
                    )
                if (
                    any(self._ref_branch_decision_coverage)
                    and any(self._ref_branch_statement_coverage)
                    and (
                        curr_file_decision_cov < ref_branch_decision_cov
                        or curr_file_statement_cov < ref_branch_statement_cov
                    )
                ):
                    color = "red"

                if color == "" and "OVERALL" in filename:
                    color = "green"
                if color == "yellow" and "OVERALL" == filename:
                    color = "red"
                directory_info += f"""| {cols[0]}               \
                    | {cols[2]}                       | {cols[4]}              \
                        | {cols[6]}                       \
                            | <span style="color: {color};">**{cols[8]}**</span>            |\n"""

        summary_info = self.parse_summary_info()
        self._coverage_data = f"{general_info}\n\n{directory_info}\n\n{summary_info}"

        self._is_parsing_done = True
        self._logger.info("Parsing coverage report completed successfully")

        self._logger.setLevel(logging.DEBUG)
        self._logger.debug("Decision Coverage Data:\n %s", self._decision_coverage_data)
        self._logger.debug(
            "Statement Coverage Data:\n %s", self._statement_coverage_data
        )
