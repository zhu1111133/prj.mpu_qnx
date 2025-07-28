#!/usr/bin/env python3
# copyright 2023 Robert Bosch GmbH. All rights reserved.

import git
import sys

_TESTS_DIR = git.Repo(".", search_parent_directories=True).working_dir + "/tests"
sys.path.append(_TESTS_DIR)

from common_py.diagnostics import Diagnostic
from common_py.miscellaneous import Paths
from common_py.scenarios import FailureScenario
from common_py.testing import TestSuiteLogger, write_test_suites_xml
# Comment above lines and uncomment next lines when you want IDE help (remember to undo before running)
# from ...common_py.diagnostics import Diagnostic
# from ...common_py.miscellaneous import Paths
# from ...common_py.scenarios import FailureScenario
# from ...common_py.testing import TestSuiteLogger, write_test_suites_xml


if __name__ == "__main__":

    name = "BtExtCommentValidity"
    suite = TestSuiteLogger(name)

    schema_path = lambda p : str(Paths.bt_source_dir(name) / "schema" / p)

    scenarios = [
        FailureScenario(
            "S1_VersionMajorOverflow", schema_path("major_overflow.fbs"),
            Diagnostic.version_overflow(kind="major")
        ),
        FailureScenario(
            "S2_VersionMinorOverflow", schema_path("minor_overflow.fbs"),
            Diagnostic.version_overflow(kind="minor")
        ),
        FailureScenario(
            "S3_VersionMajorNegative", schema_path("major_negative.fbs"),
            Diagnostic.missing_comment(fbs_name="major_negative.fbs")
        ),
        FailureScenario(
            "S4_VersionMinorNegative", schema_path("minor_negative.fbs"),
            Diagnostic.missing_comment(fbs_name="minor_negative.fbs")
        ),
        FailureScenario(
            "S5_MultipleExtensionComments", schema_path("two_comments.fbs"),
            Diagnostic.multiple_comments()
        ),
        FailureScenario(
            "S6_ZeroExtensionComments", schema_path("zero_comments.fbs"),
            Diagnostic.missing_comment(fbs_name="zero_comments.fbs")
        )
    ]

    # run tests
    for s in scenarios:
        suite.run_and_log_test(s)

    # create test report directory if it doesn't already exist
    report_path = Paths.bt_report_dir()
    report_path.mkdir(parents=True, exist_ok=True)

    with open(report_path / f"{name}.xml", "wb") as f:
        write_test_suites_xml([suite], f)
