# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import logging
import paramiko
import scp as SCP
import time
import os


def test_runner_for_components(basic_config, get_ct, start_pipcd):
    """
    Test runner for component tests
    """
    logger = logging.getLogger()
    ssh_timeout = 30.0
    sleep = 0.5

    component_test_dir = "/opt/vrte/tests/phm/component/"
    component_test_config_dir = component_test_dir + "etc/ecu-cfg/"

    # Component test binaries are expected to end with *_SCT
    # Tuple of <Software Component Test>, <additional start commands>
    component_tests = [
        ("Daemon", f"ECUCFG_ENV_VAR_ROOTFOLDER={component_test_config_dir}daemon"),
        ("Factory_FlatCfg", f"ECUCFG_ENV_VAR_ROOTFOLDER={component_test_config_dir}factory"),
        ("InterfaceApplication", ""),
        ("InterfaceEXM", ""),
        ("Logging", f"ECUCFG_ENV_VAR_ROOTFOLDER={component_test_config_dir}logging"),
        ("PhmLib", f"ECUCFG_ENV_VAR_ROOTFOLDER={component_test_config_dir}phmlib"),
        ("Recovery", ""),
        ("RecoveryNotification", "PROCESSIDENTIFIER=rb_phmd"),
        ("Supervision", ""),
        ("Watchdog", ""),
        ("Timer", "")
    ]

    # Setup SSH Client
    ssh = paramiko.SSHClient()
    ssh.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    ssh.connect("127.0.0.1", "2210", "root", "root", timeout=ssh_timeout, auth_timeout=ssh_timeout, banner_timeout=ssh_timeout)
    scp = SCP.SCPClient(ssh.get_transport())

    if get_ct is not None:
        for component_test in component_tests:
            ct_name, _ = component_test
            if get_ct == ct_name:
                component_tests = [component_test]

                # Upload single test
                logger.info("Uploading single component test: %s_SCT", ct_name)
                scp.put(f"_bin/tests/phm/component/{ct_name}_SCT", f"{component_test_dir}/")
                ssh.exec_command(f"rm -rf {component_test_dir}{ct_name}_SCT.xml")

    for component_test in component_tests:
        ct_name, ct_additional_cmds = component_test
        logger.info("Starting SCT: %s_SCT", ct_name)
        ssh.exec_command(f"chmod +x {component_test_dir}{ct_name}_SCT")
        time.sleep(sleep)
        _, pipe_out, pipe_err = ssh.exec_command(f". /opt/vrte/phm_setup.sh; \
            {ct_additional_cmds} \
            {component_test_dir}{ct_name}_SCT \
            --gtest_output=\"xml:{component_test_dir}{ct_name}_SCT.xml\"")
        for out in pipe_out:
            logger.info(out[:-1])
        for err in pipe_err:
            logger.error(err[:-1])

        logger.info("Fetching SCT xml result: %s_SCT.xml", ct_name)
        scp.get(component_test_dir + ct_name + "_SCT" + ".xml", str(basic_config.ct_reports_dir) + "/" + ct_name + "_SCT" + ".xml")
