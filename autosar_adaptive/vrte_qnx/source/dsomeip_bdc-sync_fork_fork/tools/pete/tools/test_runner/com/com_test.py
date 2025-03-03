# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from lib.test import *
from com.test_runner_it import TestRunner_IT
from com.test_runner_it_ipc import TestRunner_IT_IPC
from com.test_runner_it_someip import TestRunner_IT_SomeIp


######################################################
# Classes
######################################################

class ComTest(Test):
    """Com-specific Test class to support different test types."""

    def _get_test_runner(self, timeout=None):
        # TODO: Factory pattern?
        if self.test_config.template == "UnitTest":
            test_runner = TestRunner_IT(self.test_config, self.output_file)
        elif self.test_config.template == "IntegrationTest_IPC":
            test_runner = TestRunner_IT_IPC(self.test_config, self.output_file)
        elif self.test_config.template == "IntegrationTest_SomeIp":
            test_runner = TestRunner_IT_SomeIp(self.test_config, self.output_file)
        else:
            raise ValueError("Unknown test template: " +
                             self.test_config.template)

        return test_runner
