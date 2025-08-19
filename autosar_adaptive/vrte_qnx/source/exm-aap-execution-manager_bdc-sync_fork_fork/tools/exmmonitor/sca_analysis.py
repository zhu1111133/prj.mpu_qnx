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
SCA analyis
"""
import csv

from globals import SCA_REPORT_FILE


def analyze_sca_report(project_root: str, is_pipeline: bool):  # pylint: disable=too-many-branches  # noqa: C901
    """
    Analyze sca report.

    :param: project_root: project root folder
    :param: is_pipeline:   Is Azure pipeline the running environment?

    :return: unassessed warning report data, count of unassessed warnings
    """

    data: str = ""
    count_unassessed = -1
    sca_excluded_files = []
    align_str = ""
    markdown_str = ""

    try:
        if is_pipeline:
            align_str = "\n"
            markdown_str = "**"
            csvfilepath = f"{project_root}/_test/{SCA_REPORT_FILE}"
        else:
            csvfilepath = f"{project_root}/_quality_qnx_aarch64/staticcodeanalysis/vrte_astree_report_alarms-by-category.csv"

        data = "\n"
        data += align_str
        data += "------------------------------------------------------------------------------------------\n"
        data += align_str
        data += markdown_str + "Unassessed Warnings:" + markdown_str + "\n\n"
        count_unassessed = 0

        # Read SCA warning report
        with open(file=csvfilepath, mode="r", encoding="utf-8") as csvfile:
            csv_output = csv.reader(csvfile, delimiter=";")
            for i, line in enumerate(csv_output):
                if len(line) >= 6:
                    # Column A (0): Type
                    # Column B (1): Category
                    # Column D (3): Original location
                    # Column E (4): Message
                    # Column F (5): Classification
                    if (
                        (line[0] != "")
                        and (line[1] != "")
                        and (line[3] != "")
                        and (line[4] != "")
                    ):
                        flag_exclude = False
                        # Ignore report for excluded files
                        for exclude_file in sca_excluded_files:
                            if exclude_file in line[3]:
                                flag_exclude = True
                        if (flag_exclude is False) and (len(line) > 5):
                            # report only if classification is empty
                            if line[5] == "":
                                data += f"Row: {i}\nType: {line[0]}\nCategory: {line[1]}\nLocation: {line[3]}\nMessage: {line[4]}\n\n"
                                count_unassessed += 1

        if count_unassessed == 0:
            data += "None\n"
            data += align_str

        data += "------------------------------------------------------------------------------------------\n"
        data += align_str
        data += "Total number of unassessed warnings: " + str(count_unassessed) + " \n"
        data += align_str
        data += "------------------------------------------------------------------------------------------\n"
        data += align_str

        if len(sca_excluded_files) > 0:
            data += markdown_str + "Excluded files:" + markdown_str + "\n\n"
            for exclude_file in sca_excluded_files:
                data += exclude_file
                data += "\n"
            data += "\n"
            data += align_str
        data += "------------------------------------------------------------------------------------------\n"
        data += align_str

    except Exception:  # pylint: disable=broad-except
        data += "Unable to parse the sca report"
        count_unassessed = -1

    return data, count_unassessed
