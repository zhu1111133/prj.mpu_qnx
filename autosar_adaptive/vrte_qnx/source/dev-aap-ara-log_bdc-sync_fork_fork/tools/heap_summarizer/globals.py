#===============================================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------------------------
# (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#===============================================================================================

import os

CONFIG_LOGS_FOLDER            = "BTReports"
if not os.path.isdir(CONFIG_LOGS_FOLDER):
    CONFIG_LOGS_FOLDER = "_test_reports/_bt_reports"

CONFIG_PLAIN_REPORT_FILE_NAME = "heap_summary.log"
CONFIG_PR_REPORT_FILE_NAME    = "heap_summary_pull_request.log"

VARIANT_DOMAIN_NAMES = dict()
