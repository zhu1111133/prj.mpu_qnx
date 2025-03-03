# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =============================================================================
"""
**Test Scope**
    The test is using the following artifacts:
        - Executable: rb-phmd
        - Library: librb-phm
        - Dependent libraries without mocking
        - Runtime dependent daemons required for:
            - rb-phmd
            - DLT logging

**Test Design**
    The test used the default 'TestFramework' configuration. For details refer to:
        - tests/framework/phmtest-plugin/model_ar-21-11/`*`.arxml

    The test verifies the rb-phmd internal state via DLT messages
"""
import logging
import time
import pytest
from tools.check_dlt.check_dlt import check_dlt_messages, wait_for_matches, phm_filter # pylint: disable=import-error
from tools.process_handler.process_handler import Process # pylint: disable=import-error
from tools.process_handler.process_handler import restart_process # pylint: disable=import-error
from conftest import PhmParams

def test_swcl_configuration_loader(start_phmd_required_processes, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_swcl_configuration_loader
        :id: TS_BINARY_SWCL_CONFIGURATION-LOADER
        :status: accepted
        :tests:
            TPS_MANI_03544,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that the configuration files are read and the corresponding constructions of process states, 
        supervised entity interfaces, supervision checkpoints and all supervisions and recovery notifications 
        are successfully done.**

        **Test Steps**
            1. Start PHM daemon
                - Configuration from files "tests/framework/phmtest-plugin/model_ar-21-11/`*`.arxml" are loaded.
                - For the target, above configuration files are converted into a software cluster specific file
                  "phm__PhmTestFrameworkA_flatcfg.bin".

            **Expected Result:**
                - Number of constructed Process States : 4
                - Number of constructed supervised entity interface IPCs : 6
                - Number of constructed supervised entity interfaces : 6
                - Number of constructed supervision checkpoints: 36
                - Number of constructed alive supervisions: 10
                - Number of constructed deadline supervisions: 14
                - Number of constructed logical supervisions: 6
                - Number of constructed local supervisions: 6
                - Number of constructed global supervisions: 10
                - Number of constructed recovery notifications: 3

    """
    assert start_phmd_required_processes is True

    all_restarted = True
    ssh: paramiko.SSHClient = get_ssh
    logger = logging.getLogger()

    phmd = Process()
    phmd.identifier = "rb_phmd"
    phmd.bin_folder = "/opt/vrte/saf-aap-platform-health-management/bin/"
    phmd.bin_name = "rb-phmd"
    phmd.start_arguments = ""
    phmd.env_variables.append(("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg"))

    # 1. Start PHM daemon
    dlt: pytatoo.dlt.DltReader = get_dlt

    restart_process(ssh, phmd, get_os_info)

    # Wait until startup is finished
    assert wait_for_matches(
        dlt, ["report execution state"]) is True

    messages_phm_run = dlt.get_list_filtered(filters=[phm_filter])

    for message in messages_phm_run:
        logger.info(message.payload.get_payload_as_string())

    # Expected Result:
    #   - Successful DLT construction messages

    flag_found = check_dlt_messages(messages_phm_run, ["Number of constructed Process States", " 4"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run, ["Number of constructed supervised entity interface IPCs", " 6"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run, ["Number of constructed supervised entity interfaces", " 6"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run, ["Number of constructed supervision checkpoints", " 36"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run, ["Number of constructed alive supervisions", " 10"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run, ["Number of constructed deadline supervisions", " 14"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run, ["Number of constructed logical supervisions", " 6"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run, ["Number of constructed local supervisions", " 6"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run, ["Number of constructed global supervisions", " 10"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run, ["Number of constructed recovery notifications", " 3"])
    assert flag_found is True

@pytest.mark.parametrize('restart_phm', [PhmParams(config="/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_config_loader_test").to_param()], indirect=True)
def test_machine_configuration_loader(start_phmd_required_processes, restart_phm, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_machine_configuration_loader
        :id: TS_BINARY_MACHINE_CONFIGURATION-LOADER
        :status: accepted
        :tests:
            SWS_SAF_DAEMON_POST_BUILD_CONFIG_CYCLE_TIME_00002,
            SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027,
            SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028,
            SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029,
            SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030,
            SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031,
            SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_BUFFER_00032,
            SB_EXE_RB-PHMD

        **Verify that the machine configuration file is correctly loaded**

        **Test Steps**
            1. Start PHM daemon
                - Machine Configuration "config_loader_test" from "tests/framework/phmtest-plugin/machine_configs/machine_configs.arxml" is loaded.

            **Expected Result:**
                - Machine Configuration file is correctly loaded
                - Values from machine configuration are applied.
                - Default value of 500 is taken for SupervisedEntity buffer size

    """
    restart_success, restart_messages = restart_phm
    assert restart_success

    assert check_dlt_messages(restart_messages, ["Loading of PHM Machine Configuration succeeded"])
    assert check_dlt_messages(restart_messages, ["Alive Supervision buffer size", "102"])
    assert check_dlt_messages(restart_messages, ["Deadline Supervision buffer size", "103"])
    assert check_dlt_messages(restart_messages, ["Logical Supervision buffer size", "104"])
    assert check_dlt_messages(restart_messages, ["Local Supervision buffer size", "105"])
    assert check_dlt_messages(restart_messages, ["Global Supervision buffer size", "106"])
    assert check_dlt_messages(restart_messages, ["SupervisedEntity buffer size", "500"])
    assert check_dlt_messages(restart_messages, ["Shutdown enabled", "true"])
    assert check_dlt_messages(restart_messages, ["Periodicity", "11000000 ns"])
    assert check_dlt_messages(restart_messages, ["Configured watchdogs", "0"])
    assert check_dlt_messages(restart_messages, ["The (configured) periodicity in [ns] is set to:", "11000000"])
