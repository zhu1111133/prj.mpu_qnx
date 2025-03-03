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
globals Module
This module contains all the global vairables
"""

import logging
import os

logging.basicConfig(
    format="%(asctime)s [%(levelname)-8s] %(message)s",
    datefmt="%d-%m-%Y %H:%M:%S",
    level=logging.DEBUG,
)

LOGGER: logging.Logger = logging.getLogger()
PROJECT_ROOT: str = os.getcwd()
COMMENT_CHARACTER_LIMIT = 150000

# globals for coverage monitor
COVERAGE_ARTIFACT_NAME = "_codecoverageReports_prp_class1_qnx_qemu_x86_VRTEonQNX"
CODE_COVERAGE_FOLDER = "CoverageReport"
CODE_COVERAGE_FILE = "index.html"
coverage_file_path = (
    f"{PROJECT_ROOT}/_quality/{CODE_COVERAGE_FOLDER}/{CODE_COVERAGE_FILE}"
)

SCA_STATUS_ARTIFACT_NAME = "sca_extended_job_status_prp_class1_qnx_qemu_x86_VRTEonQNX"
SCA_ARTIFACT_NAME = "sca_extended_reports_prp_class1_qnx_qemu_x86_VRTEonQNX"
SCA_READINESS_FILE = "sca_extended_job_status.txt"
SCA_REPORT_FILE = "vrte_extended_astree_report_alarms-by-category.csv"
SCA_SUMMARY_FILE = "vrte_extended_astree_report_alarms-by-file.html"
