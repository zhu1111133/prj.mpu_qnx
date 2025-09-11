"""
Copyright (C) 2025 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as well
as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant of
a patent, utility model or design.
"""

import asyncio
import logging
from pathlib import Path
from typing import Any

import taco
from junitparser import JUnitXml, TestCase

_logger = logging.getLogger(__name__)

class GTestPayload:
    """Gtest Payload class."""

    def __init__(self) -> None:
        """Initialize the GTestPayload class."""
        self.tests: list[str] = []

    def as_dict(self) -> dict[str, Any]:
        """Return the GTestPayload as a dictionary."""
        return {"tests": self.tests}


class GTestHandler(taco.JobHandlerABC):
    """GTestHandler class."""

    def __init__(self, variant, preset) -> None:
        """Initialize the GTestHandler class."""
        super().__init__()
        self._variant = variant
        self._preset = preset

    async def _trigger_job(self, job: taco.JobHandle) -> taco.JobHandle:
        """Trigger a single job from a JobHandle.

        Args:
            job (JobHandler): JobHanlder containing all the information needed.

        Returns:
            JobHandle with the updated handle information.
        """
        gtest_payload: GTestPayload = job.config
        gtest_regex = [f"*.{test}" for test in gtest_payload.tests]

        try:
            ctest_command = (
                f"cd {self._get_repo_root()} && "
                f'export GTEST_FILTER="{":".join(gtest_regex)}" && '
                f"ctest --preset {self._preset} -VV"
            )

            process = await asyncio.create_subprocess_shell(ctest_command)
            await process.wait()
        except asyncio.CancelledError as ex:
            _logger.info(ex)
            raise RuntimeError(f"Error executing bazel: {ex}") from ex

        job.handle = True
        return job

    async def _fetch_job(self, job: taco.JobHandle) -> taco.JobHandle:  # Too complex
        """Fetch a single job from a JobHandle.

        Args:
            job (JobHandler): JobHandler containing all the information needed.

        Returns:
            JobHandle with the updated handle and result information.
        """
        gtest_payload: GTestPayload = job.config
        needs: list[taco.das.DASTestCase] = job.needs
        results: list[taco.TestOutcome] = []

        _logger.info("")
        _logger.info("Fetching results...")
        _logger.info("")
        artifact_path = self._get_repo_root() / "build"
        _logger.info(artifact_path)
        _logger.info("")

        needs_dict: dict[str, taco.das.DASTestCase | None] = {}
        for need in needs:
            needs_dict[need.id] = need

        # Iterate over all found test results
        for result_file in artifact_path.glob("**/test_output/**/*.xml"):
            xml: list[list[TestCase]] = JUnitXml.fromfile(str(result_file))
            # Inside each xml file is a suite with test cases
            for suite in xml:
                for case in suite:
                    # Test case name is in the .xml directly
                    # Append result and remove from the list of tests
                    if case.name in gtest_payload.tests:
                        results.append(
                            taco.TestOutcome(
                                test_case=case.name,
                                verdict=taco.TestCaseResult.PASSED
                                if case.is_passed
                                else taco.TestCaseResult.FAILED,
                                needs=needs_dict[case.name],
                                timestamp=case.time,
                            )
                        )
                        gtest_payload.tests.remove(case.name)
                    # Test case name is in the .xml but with a /0, /1, ... at the end
                    # Aggregate all test results, append the result and remove from the list of tests
                    elif case.name.endswith("/0") and case.name.split("/")[0] in gtest_payload.tests:
                        results.append(
                            taco.TestOutcome(
                                test_case=case.name.split("/")[0],
                                verdict=taco.TestCaseResult.PASSED
                                if suite.failures == 0 and suite.errors == 0
                                else taco.TestCaseResult.FAILED,  # type: ignore[attr-defined]
                                needs=needs_dict[case.name.split("/")[0]],
                            )
                        )
                        gtest_payload.tests.remove(case.name.split("/")[0])
        # Check if any test results are missing
        if gtest_payload.tests:
            for test_name in gtest_payload.tests:
                results.append(
                    taco.TestOutcome(
                        test_case=test_name,
                        verdict=taco.TestCaseResult.NOT_EXECUTED,
                        needs=needs_dict.get(test_name),
                    )
                )
                continue
        job.results = results
        return job

    def _get_repo_root(self) -> Path:
        """Get the root of the repository."""
        return Path(__file__).parents[5]
