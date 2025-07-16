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

    name = "BtExtLayoutValidity"
    suite = TestSuiteLogger(name)

    schema_path = lambda p : str(Paths.bt_source_dir(name) / "schema" / p)

    scenarios = [
        FailureScenario(
            "S1_MissingFieldFunctionCluster", schema_path("missing_functionCluster.fbs"),
            Diagnostic.missing_field(name="functionCluster")
        ),
        FailureScenario(
            "S2_MissingFieldVersionMajor", schema_path("missing_versionMajor.fbs"),
            Diagnostic.missing_field(name="versionMajor")
        ),
        FailureScenario(
            "S3_MissingFieldVersionMinor", schema_path("missing_versionMinor.fbs"),
            Diagnostic.missing_field(name="versionMinor")
        ),
        FailureScenario(
            "S4_BadTypeFunctionCluster", schema_path("bad_type_functionCluster.fbs"),
            Diagnostic.bad_field_type(name="functionCluster", type_="float", type_expected="string")
        ),
        FailureScenario(
            "S5_BadTypeVersionMajor", schema_path("bad_type_versionMajor.fbs"),
            Diagnostic.bad_field_type(name="versionMajor", type_="uint", type_expected="int")
        ),
        FailureScenario(
            "S6_BadTypeVersionMinor", schema_path("bad_type_versionMinor.fbs"),
            Diagnostic.bad_field_type(name="versionMinor", type_="string", type_expected="int")
        ),
        FailureScenario(
            "S7_BadIdFunctionCluster", schema_path("bad_id_functionCluster.fbs"),
            Diagnostic.bad_field_id(name="functionCluster", id_=3, id_expected=0)
        ),
        FailureScenario(
            "S8_BadIdVersionMajor", schema_path("bad_id_versionMajor.fbs"),
            Diagnostic.bad_field_id(name="versionMajor", id_=3, id_expected=1)
        ),
        FailureScenario(
            "S9_BadIdVersionMinor", schema_path("bad_id_versionMinor.fbs"),
            Diagnostic.bad_field_id(name="versionMinor", id_=3, id_expected=2)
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
