#!/usr/bin/python
# ************************************************************************
# *                                                                      *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.    *
# * The reproduction, distribution and utilization of this document as   *
# * well as the communication of its contents to others without explicit *
# * authorization is prohibited. Offenders will be held liable for the   *
# * payment of damages. All rights reserved in the event of the grant of *
# * a patent, utility model or design.                                   *
# *                                                                      *
# ************************************************************************

"""globals Module

This module contains all the global variables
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

coverage_artifact_name = "_codecoverageReports_prp_class1_qnx_qemu_x86_VRTEonQNX"
code_coverage_folder = "CoverageReport"
code_coverage_file = "index.html"    
coverage_file_path=f"{PROJECT_ROOT}/_quality/{code_coverage_folder}/{code_coverage_file}"

sca_status_artifact_name = "sca_extended_job_status_prp_class1_qnx_qemu_x86_VRTEonQNX"
sca_artifact_name = "sca_extended_reports_prp_class1_qnx_qemu_x86_VRTEonQNX"
sca_readiness_file = "sca_extended_job_status.txt"
sca_report_file = "vrte_extended_astree_report_alarms-by-category.csv"
