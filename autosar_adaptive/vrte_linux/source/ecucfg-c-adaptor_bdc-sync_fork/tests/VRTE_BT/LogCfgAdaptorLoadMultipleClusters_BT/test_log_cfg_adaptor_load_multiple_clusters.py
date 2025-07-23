#!/usr/bin/env python3
# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

import typing

import paramiko
from funtatoo import globals as cfg
from funtatoo import utils


def copy_dltd_cfg_to_target(
    client: paramiko.SSHClient, test_name: str, machine: str, swcl_list: typing.List
):
    """
    Transfer flatcfg dlt daemon config file to target

    :param: client: ssh connection to the client
    :param: test_name: name of the test application
    :param: machine: name of the machine configured in ARXML
    :param: swcl_list: list the software clusters defined in ARXML

    :return: flatcfg config path for dlt daemon
    """

    dlt_cfg_path = f"/tmp/etc/dltd/{test_name}"
    utils.exec_cmd_on_target(client, f"mkdir -p {dlt_cfg_path}")

    # machine config
    dlt_machine_cfg_file = cfg.flatcfg_dir.joinpath(
        test_name, "dltd", f"log__{machine}_flatcfg.bin"
    )
    utils.transfer_to_target(client=client, src=dlt_machine_cfg_file, dest=dlt_cfg_path)

    # swcl config
    for swcl in swcl_list:
        dlt_swcl_cfg_file = cfg.flatcfg_dir.joinpath(
            test_name, "dltd", f"log__{swcl}_flatcfg.bin"
        )
        utils.transfer_to_target(
            client=client, src=dlt_swcl_cfg_file, dest=dlt_cfg_path
        )

    return dlt_cfg_path


def test_log_cfg_adaptor_load_multiple_clusters(connect_to_target):
    debug = False
    name = "LogCfgAdaptorLoadMultipleClusters_BT"
    client, env, path, report_dir = connect_to_target

    # copy dlt cfg files to target
    dlt_cfg_path = f"/tmp/etc/{name}"
    cfg_path_on_host = cfg.flatcfg_dir.joinpath(name, "dltd")
    utils.transfer_to_target(client=client, src=cfg_path_on_host, dest=dlt_cfg_path)

    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = dlt_cfg_path
    args = [f"--gtest_output=xml:{report_dir}{name}_report.xml", ""]
    exit_status, stdout, stderr = utils.run_test(
        client, env=env, path=path, name=name, args=args
    )

    if debug:
        print("STDOUT:\n", stdout)
        print("STDERR:\n", stderr)

    assert exit_status == 0
    assert len(stdout) != 0
