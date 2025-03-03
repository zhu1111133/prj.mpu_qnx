#!/usr/bin/env python3

# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

IPC_PATH="/tmp"

def get_rm_ipc_cmd( dlt_user_ipc_path: str = IPC_PATH):
    """
    remove existing ipc folder

    :param dlt_user_ipc_path: directory to ipc path

    :return: remove ipc folder command
    """

    cmd_arg = "rm -f "+ dlt_user_ipc_path +"/dlt*" # e.g., rm -f /tmp/dlt*
    return cmd_arg
