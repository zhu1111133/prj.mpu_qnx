""" Component test run """
# precondition: primary packages are build with conan
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import logging
import sys
from pytatoo import RunComponentTest
from pytatoo.test import PytestRunner

sys.path.append("tests/common/pytatoo")

LOGGER: logging.Logger = logging.getLogger(__name__)


class NmRunComponentTests(RunComponentTest):

    def execute(self):
        # Just redirect to our custom run for now
        try:
            args = ["-x", "-c", "pytest_ct.ini"]

            requested_test = self.arguments.get_argument("test")
            if requested_test is not None:
                args.append("-k")
                args.append(requested_test)
            if self.arguments.get_argument("clean"):
                args.append("--clean")

            PytestRunner.execute(args)
        except Exception as ex:
            LOGGER.warning('Test execution has failed: %s', ex)

    def custom_arguments(self):
        """Define custom arguments for this script."""
        self.arguments.add_argument("t", "test", help="Run single Component Test", action="store", default=None)
        self.arguments.add_argument("c", "clean", help="Delete all existing test reports at the test report location prior to the test execution", action="store_true")


if __name__ == '__main__':
    NmRunComponentTests().ara_dev_execute()
