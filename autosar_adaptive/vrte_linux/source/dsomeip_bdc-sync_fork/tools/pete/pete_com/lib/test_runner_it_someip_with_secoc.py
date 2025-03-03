# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from .test_runner_it_someip import TestRunnerItSomeIp
from .crypto_daemon import CryptoDaemon

from pete.lib.test_config import TestConfig
from pete.lib.i_machine_server import IMachineServer

class TestRunnerItSomeIpWithSecOC(TestRunnerItSomeIp):
    """TestRunner specialization for COM SOMEIP SECOC integration tests."""

    def __init__(self, test_config: TestConfig, machine_server: IMachineServer):
        super().__init__(test_config, machine_server)
        for machine_client, machine_config in zip(self.machine_clients, self.test_config.machines_config.machines):
            machine_client.daemons.append(CryptoDaemon.get())