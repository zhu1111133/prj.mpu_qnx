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
SCAParser Module

This module provides the functionalities to parse and retrieve the sca sumamry report
"""

import logging
import pathlib
import sys

from quality_report_parser import QualityReportParser


class SCAParser(QualityReportParser):  # pylint: disable=too-many-instance-attributes
    """
    SCAParser Class
    Provide utilies to parse sca report
    """

    _logger: logging.Logger
    _filepath: pathlib.Path
    _is_summary_available: bool
    _is_parsing_done: bool
    _exit_code: str
    _num_errors: int
    _num_rule_violations: int
    _findings_info: str

    def __init__(
        self,
        filepath: pathlib.Path,
        ref_exit_code: str = "Unknown",
        ref_num_errors: int = -sys.maxsize - 1,
        ref_num_rule_violations: int = -sys.maxsize - 1,
    ):
        """
        Initialize SCAParser class

        Attributes:
            _filepath                          full path to sca report vrte_astree_report_metrics.html
        """

        logging.basicConfig(
            format="%(asctime)s [%(levelname)-8s] %(message)s",
            datefmt="%d-%m-%Y %H:%M:%S",
            level=logging.INFO,
        )
        self._logger = logging.getLogger("QualityReportParser")
        self._is_summary_available = False
        self._is_parsing_done = False
        self._exit_code = "Unknown"
        self._ref_exit_code = ref_exit_code
        self._ref_num_errors = ref_num_errors
        self._ref_num_rule_violations = ref_num_rule_violations
        self._num_errors = -sys.maxsize - 1
        self._num_rule_violations = -sys.maxsize - 1

        self._findings_info = ""

        super().__init__(filepath)

    def parse_summary_info(self):  # pylint: disable=too-many-branches, too-many-statements # noqa: C901
        """
        parse coverage summary information

        :param: None

        :return: parsed summary info string
        """

        self._logger.info(120 * "-")
        self._logger.info("-------->@parse_summary_info")
        self._logger.info("Parsing sca summary results...")

        super().parse()
        tables = self.soup.find_all("table")
        summary_info_table = tables[2]

        summary_info = """
## Analysis summary
| Key                    | Value                           |
|------------------------|---------------------------------|
"""

        num_columns_summary = 2
        for row in summary_info_table.find_all("tr"):
            cols = row.find_all("td")
            cols = [ele.text.strip() for ele in cols]
            if len(cols) == num_columns_summary:
                color = ""
                if str(cols[0]).lower() == "exit code":
                    self._exit_code = cols[1]
                    if self._ref_exit_code not in {"Unknown", self._exit_code != self._ref_exit_code}:
                        color = "#db970f"  # yellowish
                    if self._exit_code.lower() == "error":
                        color = "red"

                if str(cols[0]).lower() == "errors":
                    color = ""
                    self._num_errors = int(cols[1])
                    if self._num_errors > 0:
                        color = "#db970f"  # yellowish
                        if (
                            self._num_errors > self._ref_num_errors
                            and self._ref_num_rule_violations != -sys.maxsize - 1
                        ):
                            color = "red"

                if str(cols[0]).lower() == "rule violations":
                    color = ""
                    self._num_rule_violations = int(cols[1])
                    if self._num_rule_violations > 0:
                        color = "#db970f"  # yellowish
                        if (
                            self._num_rule_violations > self._ref_num_rule_violations
                            and self._ref_num_rule_violations != -sys.maxsize - 1
                        ):
                            color = "red"

                summary_info += f"|<span style=\"color: {color};\"> **{cols[0]}**         </span>|"\
                                f"<span style=\"color: {color};\"> **{cols[1]}**         </span>|\n"

        if self._num_rule_violations > 0:
            findings_table = tables[5]

            self._findings_info = """
## SCA Findings
| Location               | Errors                          | Alarms                          |
|------------------------|---------------------------------|---------------------------------|
"""

            num_columns_summary = 3
            for row in findings_table.find_all("tr"):
                delimeter = "`"
                if row.has_attr("class") and row["class"][-1] == "sub":
                    delimeter = "**"
                cols = row.find_all("td")
                cols = [ele.text.strip() for ele in cols]
                if len(cols) == num_columns_summary:
                    self._findings_info += f"| {delimeter}{cols[0]}{delimeter}            | {cols[1]}                 | {cols[2]}               |\n"

        self._logger.info("Parsing sca summary results completed successfully")

        self._logger.setLevel(logging.DEBUG)
        self._logger.debug("Exit code: %s", self._exit_code)
        self._logger.debug("Number of errors: %s", self._num_errors)
        self._logger.debug("Number of rule violations: %s", self._num_rule_violations)

        self._is_summary_available = True

        return summary_info

    def get_exit_code(self):
        """
        Parse summary information if not done and get exit code.

        :return: exit code
        """

        if self._is_summary_available is False:
            self.parse_summary_info()

        return self._exit_code

    def get_num_errors(self):
        """
        Parse summary information if not done and get number of errors.

        :return: number of errors
        """

        if self._is_summary_available is False:
            self.parse_summary_info()

        return self._num_errors

    def get_num_rule_violations(self):
        """
        Parse summary information if not done and get number of rule violations.

        :return: number of rule violations
        """

        if self._is_summary_available is False:
            self.parse_summary_info()

        return self._num_rule_violations

    def get_findings_info(self):
        """
        Parse summary information if not done and get sca metrics information.

        :return: sca findings information
        """

        if self._is_summary_available is False:
            self.parse_summary_info()

        return self._findings_info

    def parse_results(self):
        """
        parse sca report results
        """

        raise NotImplementedError()
