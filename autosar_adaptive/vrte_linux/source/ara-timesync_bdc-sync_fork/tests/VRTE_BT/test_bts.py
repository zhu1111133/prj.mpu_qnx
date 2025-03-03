#!/usr/bin/env python3
# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

import pytest
from funtatoo import utils
from funtatoo import globals as cfg


@pytest.mark.parametrize("test", utils.find_in(cfg.bt_bin_dir))
def test_bt(connect_to_target, test):
    name = test
    client, env, path, report_dir = connect_to_target

    args = [f"--gtest_output=xml:{report_dir}{name}_report.xml", ""]

    if name == "TsyncDaemonConfig_BT":
        cfg_path = f"/tmp/etc/{name}"
        cfg_path_on_host = cfg.flatcfg_dir.joinpath(name, "tsyncd")
        utils.transfer_to_target(client=client, src=cfg_path_on_host, dest=cfg_path)

        # set env variables
        env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path

    exit_status, _, _ = utils.run_test(client, env=env, path=path, name=name, args=args)

    assert exit_status == 0
