# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from com.roudi import RouDi
from com.someip_gw import SomeIpGateway
from com.test_runner_it import *


class TestRunner_IT_IPC(TestRunner_IT):
    """TestRunner specialization for COM IPC integration tests."""
    def _start_daemons(self, machine: MachineClient, machineConfig: MachineConfig):
        self._start_daemon(machine, RouDi())
        self._start_daemon(machine, SomeIpGateway())
