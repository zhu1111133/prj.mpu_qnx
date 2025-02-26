#!/usr/bin/env python3
# copyright 2023 Robert Bosch GmbH. All rights reserved.

import git
import pathlib
import sys
import tempfile

from typing import Optional

_TESTS_DIR = git.Repo(".", search_parent_directories=True).working_dir + "/tests"
sys.path.append(_TESTS_DIR)

from common_py.conan import conan_obtain_latest_vrte_package_dir
from common_py.miscellaneous import Paths, VrteFsCli
from common_py.scenarios import SuccessScenario
from common_py.testing import TestSuiteLogger, write_test_suites_xml, write_test_error_xml
# Comment above lines and uncomment next lines when you want IDE help (remember to undo before running)
# from ...common_py.conan import conan_obtain_latest_vrte_package_dir
# from ...common_py.miscellaneous import Paths, VrteFsCli
# from ...common_py.scenarios import SuccessScenario
# from ...common_py.testing import TestSuiteLogger, write_test_suites_xml, write_test_error_xml


if __name__ == "__main__":

    name = "BtDSLs"
    suite = TestSuiteLogger(name)
    exc: Optional[BaseException] = None

    # try and run tests
    try:
        studio = VrteFsCli(conan_obtain_latest_vrte_package_dir("vrte_fs_processor_cli", channel="tools"))

        with tempfile.TemporaryDirectory() as td:

            # go through DSL files of all FCs
            count = 0
            for dsl in studio.dsls:

                # convert DSL file to FBS file
                fbs = studio.dsl_to_fbs(dsl, pathlib.Path(td).absolute())

                # run test
                count += 1
                scenario = SuccessScenario(f"S{count}_{dsl.stem}", str(fbs))
                suite.run_and_log_test(scenario)

    except (Exception, SystemExit) as e:
        # save exception so that we can log it
        # note: exceptions thrown in scenario are caught as part of scenario, not here
        exc = e

    # create test report directory if it doesn't already exist
    report_path = Paths.bt_report_dir()
    report_path.mkdir(parents=True, exist_ok=True)

    with open(report_path / f"{name}.xml", "wb") as f:
        if exc is not None:
            write_test_error_xml(str(exc), f)
        else:
            write_test_suites_xml([suite], f)
