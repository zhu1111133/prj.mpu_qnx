# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from .roudi import RouDi
from .some_ip_gw import SomeIpGateway
from .test_runner_it import TestRunnerIt
from pete.lib.test_config import TestConfig
from pete.lib.i_machine_server import IMachineServer


class TestRunnerItIpc(TestRunnerIt):
    """TestRunner specialization for COM IPC integration tests."""

    def __init__(self, test_config: TestConfig, machine_server: IMachineServer):
        super().__init__(test_config, machine_server)
        for machine_client in self.machine_clients:
            machine_client.daemons.append(RouDi.get())
            machine_client.daemons.append(SomeIpGateway.get())
            pass
