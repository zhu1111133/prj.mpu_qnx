# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

import os

from com.roudi import RouDi
from com.someip_sd import SomeIpServiceDiscovery
from com.someip_gw import SomeIpGateway
from com.test_runner_it import *


class TestRunner_IT_SomeIp(TestRunner_IT):
    """TestRunner specialization for COM SOMEIP integration tests."""

    def _start_daemons(self, machine: MachineClient, machine_config: MachineConfig):
        # Get the paths to the required config files
        gw_cfg_path = None
        sd_cfg_path = None
        for item in machine_config.files:
            if item.src_path.endswith("_gw.json"):
                gw_cfg_path = os.path.join(item.target_path, os.path.split(item.src_path)[1])
            elif item.src_path.endswith("_sd.json"):
                sd_cfg_path = os.path.join(item.target_path, os.path.split(item.src_path)[1])
        if gw_cfg_path is None:
            raise ValueError("*_gw.json not copied to target.")
        if sd_cfg_path is None:
            raise ValueError("*_sd.json not copied to target.")
        someip_sd = SomeIpServiceDiscovery()
        someip_sd.set_env_var("LOGTRACEDEFAULTLOGLEVEL", "info")
        someip_sd.set_env_var("DSOMEIP_CONFIGURATION_SD", sd_cfg_path)
        someip_gw = SomeIpGateway()
        someip_gw.set_env_var("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/rb-com/etc/ecu-cfg")
        someip_gw.set_env_var("LOGTRACEDEFAULTLOGLEVEL", "info")
        someip_gw.set_env_var("DSOMEIP_CONFIGURATION_GW", gw_cfg_path)

        self._start_daemon(machine, RouDi())
        self._start_daemon(machine, someip_sd)
        self._start_daemon(machine, someip_gw)
