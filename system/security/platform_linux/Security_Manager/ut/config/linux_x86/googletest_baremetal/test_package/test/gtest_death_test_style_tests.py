# ============================================================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------------------------------------
# copyright (C) 2022 Robert Bosch GmbH.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
# Maintainer(s): EXTERNAL Vladislav Tsendrovskii (XC-DX/ESW4)
# ============================================================================================================
import unittest

import framework.framework as GTestFramework
import framework.utils.gtest_test_utils as GTestUtils

GTestFramework.init("gtest_death_test_style")


@unittest.skipUnless(
    GTestFramework.get_config().is_options_tests_supported(),
    "Platform doesn't support options",
)
class GtestDeathTest(GTestUtils.TestCase):
    def testCheckResultOfGtestDeathTestStyleP(self):
        (_, stdout) = GTestFramework.create_executor().execute([], {})
        occurrences_pass = stdout.count("[       OK ]")
        self.assertEqual(occurrences_pass, 16)


if __name__ == "__main__":
    GTestUtils.Main()
