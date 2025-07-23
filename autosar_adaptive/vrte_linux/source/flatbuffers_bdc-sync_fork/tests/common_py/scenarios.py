# copyright 2023 Robert Bosch GmbH. All rights reserved.

from .miscellaneous import Paths
from .testing import TestScenarioABC, TestResult, TestStatus

from typing import List

import subprocess
import tempfile


class FailureScenario(TestScenarioABC):
    """Class representing scenario where test passes if execution fails

    Test is considered successful if execution fails and output (stdout/stderr) contains all diagnostics strings.

    Execution:
        Pass fbs_path to flatc, and checks that stdout or stderr contain expected diagnostics.

    Inherited Attributes:
        name (str): Name of test case

    Attributes
        fbs_path (str): Full path to .fbs file
        diagnostics (List[str]): Strings expected to be in diagnostic output
    """

    def __init__(self, name: str, fbs_path: str, diagnostics: List[str] = None):
        super().__init__(name)
        self.fbs_path: str = fbs_path
        self.diagnostics: List[str] = [] if diagnostics is None else diagnostics

    def run(self) -> TestResult:
        with tempfile.TemporaryDirectory() as td:

            flatc_path = str(Paths.build_dir() / "flatbuffers" / "flatc")
            args = [
                flatc_path,
                "--cpp",
                "--vrte-extension",
                "-o", td,
                self.fbs_path
            ]
            res = subprocess.run(" ".join(args), shell=True, timeout=10, capture_output=True)

            out = res.stdout.decode("utf-8")
            err = res.stderr.decode("utf-8")

            if res.returncode == 0:
                return TestResult(TestStatus.FAILURE, f"Exit code was 0 (expected non-zero). All output: {out + err}")

            # check stdout
            diag_count = 0
            for diag in self.diagnostics:
                if diag in out:
                    diag_count += 1
            if diag_count == len(self.diagnostics):
                return TestResult(TestStatus.COMPLETED, None)

            # check stderr
            diag_count = 0
            for diag in self.diagnostics:
                if diag in err:
                    diag_count += 1
            if diag_count == len(self.diagnostics):
                return TestResult(TestStatus.COMPLETED, None)

            # check if another error occurred
            if "error" in out:
                return TestResult(TestStatus.FAILURE, out)
            elif "error" in err:
                return TestResult(TestStatus.FAILURE, err)

            # fallback if return code is non-zero, but seemingly no error occurred
            return TestResult(TestStatus.FAILURE, f"Outputs '{out}' and '{err}' did not contain all expected strings: {self.diagnostics}")


class SuccessScenario(TestScenarioABC):
    """Class representing scenario where test passes if execution succeeds

    Test is considered successful if execution succeeds and output (only stdout) contains all diagnostics strings.

    Execution:
        Pass fbs_path to flatc, and check that stdout contains expected information.

    Inherited Attributes:
        name (str): Name of test case

    Attributes
        fbs_path (str): Full path to .fbs file
        diagnostics (List[str]): Strings expected to be in diagnostic output
    """

    def __init__(self, name: str, fbs_path: str, diagnostics: List[str] = None):
        super().__init__(name)
        self.fbs_path: str = fbs_path
        self.diagnostics: List[str] = [] if diagnostics is None else diagnostics

    def run(self) -> TestResult:
        with tempfile.TemporaryDirectory() as td:

            flatc_path = str(Paths.build_dir() / "flatbuffers" / "flatc")
            args = [
                flatc_path,
                "--cpp",
                "--vrte-extension",
                "-o", td,
                self.fbs_path
            ]
            res = subprocess.run(" ".join(args), shell=True, timeout=10, capture_output=True)

            out = res.stdout.decode("utf-8")
            err = res.stderr.decode("utf-8")

            # check stderr
            if err:
                return TestResult(TestStatus.FAILURE, f"Error output: {err}")

            # check exit code
            if res.returncode != 0:
                return TestResult(TestStatus.FAILURE, f"Exit code was non-zero (expected 0). All output: {out + err}")

            # check stdout
            diag_count = 0
            for diag in self.diagnostics:
                if diag in out:
                    diag_count += 1
            if diag_count == len(self.diagnostics):
                return TestResult(TestStatus.COMPLETED, None)
            else:
                return TestResult(TestStatus.FAILURE, f"Output '{out}' did not contain all expected strings: {self.diagnostics}")
