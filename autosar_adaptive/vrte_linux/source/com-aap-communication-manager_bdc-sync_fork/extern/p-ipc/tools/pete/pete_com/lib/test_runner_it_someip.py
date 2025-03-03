# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

import os

from .roudi import RouDi
from .some_ip_sd import SomeIpServiceDiscovery
from .some_ip_gw import SomeIpGateway
from .test_runner_it import TestRunnerIt
from pete.lib.test_config import TestConfig
from pete.lib.i_machine_server import IMachineServer


class TestRunnerItSomeIp(TestRunnerIt):
    """TestRunner specialization for COM SOMEIP integration tests."""

    def __init__(self, test_config: TestConfig, machine_server: IMachineServer):
        super().__init__(test_config, machine_server)
        for machine_client, machine_config in zip(self.machine_clients, self.test_config.machines_config.machines):
            machine_client.daemons.append(RouDi.get())

            gw_cfg_path = None
            sd_cfg_path = None
            for file in machine_config.files:
                remote_file_path = os.path.join(file.tgt_path, os.path.basename(file.src_path))
                if file.src_path.endswith("_gw.json"):
                    gw_cfg_path = remote_file_path
                elif file.src_path.endswith("_sd.json"):
                    sd_cfg_path = remote_file_path
            if gw_cfg_path is None:
                raise ValueError(f"*_gw.json missing on machine {machine_client.name}.")
            if sd_cfg_path is None:
                raise ValueError(f"*_sd.json missing on machine {machine_client.name}.")

            someIpGateWay = SomeIpGateway.get()
            someIpGateWay.set_env_var("LOGTRACEDEFAULTLOGLEVEL", "info")
            someIpGateWay.set_env_var("DSOMEIP_CONFIGURATION_GW", gw_cfg_path)
            # TODO: What is this folder about, do we have to tokenize it?
            someIpGateWay.set_env_var("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/rb-com/etc/ecu-cfg")
            machine_client.daemons.append(someIpGateWay)

            someIpServiceDiscovery = SomeIpServiceDiscovery.get()
            someIpServiceDiscovery.set_env_var("LOGTRACEDEFAULTLOGLEVEL", "info")
            someIpServiceDiscovery.set_env_var("DSOMEIP_CONFIGURATION_SD", sd_cfg_path)
            machine_client.daemons.append(someIpServiceDiscovery)
