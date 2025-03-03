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
import os
import pathlib
import framework.framework as GTestFramework
import framework.utils.gtest_test_utils as GTestUtils
import framework.utils.test_runner as GTestLegacyRunner  # Because initially runner === analyzer

GTestFramework.init("GoogleTestBaremetalQualification")


class GTestMainUnitTest(GTestUtils.TestCase):
    def testAgainstDefaultMasterList(self):
        (_, stdout) = GTestFramework.create_executor().execute()
        print(
            "\n"
        )  # To have a readable print from checker since unittest lib misses new-line at this point
        GTestLegacyRunner.check(
            stdout,
            pathlib.Path(
                os.path.normpath(
                    (os.path.abspath(__file__))
                    + "../../../config/master-config_testlist.txt"
                )
            ),
        )
        GTestLegacyRunner.report_macro_info(GTestLegacyRunner.extract_test_name(stdout))


if __name__ == "__main__":
    GTestUtils.Main()
