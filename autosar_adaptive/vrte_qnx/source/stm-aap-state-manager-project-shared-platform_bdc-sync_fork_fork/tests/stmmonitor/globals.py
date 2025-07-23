#!/usr/bin/python
# ************************************************************************
# *                                                                      *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2024. All rights reserved.    *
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
    format="%(asctime)s,%(msecs)03d [%(levelname)-8s] %(message)s",
    datefmt="%Y-%m-%d %H:%M:%S",
    level=logging.DEBUG,
)

LOGGER: logging.Logger = logging.getLogger()
PROJECT_ROOT: str = os.getcwd()

coverage_artifact_name = "_codecoverageReports_prp_class1_qnx_qemu_x86_VRTEonQNX"
code_coverage_folder = "CoverageReport"
code_coverage_file = "index.html"
coverage_file_path=f"{PROJECT_ROOT}/_quality/{code_coverage_folder}/{code_coverage_file}"

sca_coverity_status_artifact_name = "sca_asil_coverity_job_status_prp_class1_qnx_qemu_x86_VRTEonQNX"
sca_coverity_readiness_file = "sca_asil_coverity_job_status.txt"
sca_coverity_artifact_name = "coverity_asil_sca_report_prp_class1_qnx_qemu_x86_VRTEonQNX"
sca_coverity_report_file = "coverity/coverity_asil_report.json"
saved_coverity_report_file = "coverity_report.json"
saved_coverity_report_file_ref = "coverity_report_ref.json"

sca_coverity_normal = "sca_reports_prp_class1_qnx_qemu_x86_VRTEonQNX"
sca_coverity_extended = "sca_extended_reports_prp_class1_qnx_qemu_x86_VRTEonQNX"

sca_astree_status_artifact_name = "sca_asil_astree_job_status_prp_class1_qnx_qemu_x86_VRTEonQNX"
sca_astree_readiness_file = "sca_asil_astree_job_status.txt"
sca_astree_artifact_name = "astree_asil_sca_report_prp_class1_qnx_qemu_x86_VRTEonQNX"
sca_astree_report_file = "astree/vrte_extended_astree_report_alarms-by-category.csv"
saved_astree_report_file = "vrte_extended_astree_report_alarms-by-category.csv"
saved_astree_report_file_ref = "vrte_extended_astree_report_alarms-by-category_ref.csv"

heap_allocation_report_file = "_converted_heap_logs/heap_summary_pull_request.log"
