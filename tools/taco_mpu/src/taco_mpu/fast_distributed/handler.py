"""
Copyright (C) 2025-2026 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as well
as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant of
a patent, utility model or design.
"""
import asyncio
import logging
import re
from pathlib import Path
import zipfile

import lxml
import lxml.etree
import taco
from junitparser import JUnitXml, TestCase


_logger = logging.getLogger(__name__)


class FAST_Payload:
    """FAST Payload class."""

    def __init__(self) -> None:
        """Initialize the FASTPayload class."""
        self.tests: dict[str, str] = {}

class FAST_Distributed_Handler(taco.JobHandlerABC):
    """FASTHandler class."""

    async def _trigger_job(self, job: taco.JobHandle) -> taco.JobHandle:
        """Trigger a single job from a JobHandle.

        Args:
            job (JobHandler): JobHanlder containing all the information needed.

        Returns:
            JobHandle with the updated handle information.
        """
        fast_payload: FAST_Payload = job.config

        test_list = []
        for test_case in fast_payload.tests.values():
            test_unit, test_file_path = test_case["external_tool_test_unit"].split("(")
            test_list.append(
                {
                    "type": "vTestStudio",
                    "enabled": True,
                    "tc_id": test_case["external_tool_test_case_id"],
                    "test_unit": test_unit.strip(),
                    "test_file_path": test_file_path.strip(")"),
                }
            )

        taco_input = {
            "metadata": {
                "username": "das9abt",
                "canoecfg_file": "",
                "build_exe_path": "",
                "vtest_proj_path": "",
                "vtuexe_file": "",
                "testmod_file": "",
                "variant_comb": "",
                "backlog_test_list": [],
            },
            "test_list": test_list,
        }

        job.handle = taco_input
        return job


    async def _fetch_job(self, job: taco.JobHandle) -> taco.JobHandle:
        """Fetch a single job from a JobHandle.

        Args:
            job (JobHandler): JobHandler containing all the information needed.

        Returns:
            JobHandle with the updated handle and result information.
        """

        def set_not_executed(fast_tests: list, needs_dict: dict[str, taco.das.DASTestCase | None]) -> list[taco.TestOutcome]:
            """Set all tests in fast_tests as not executed."""
            results: list[taco.TestOutcome] = []
            for test_name in fast_tests:
                results.append(
                    taco.TestOutcome(
                        test_case=test_name,
                        verdict=taco.TestCaseResult.NOT_EXECUTED,
                        needs=needs_dict.get(test_name),
                    )
                )
            return results

        fast_payload: FAST_Payload = job.config
        fast_tests = fast_payload.tests.copy()
        needs: list[taco.das.DASTestCase] = job.needs
        results: list[taco.TestOutcome] = []

        needs_dict: dict[str, taco.das.DASTestCase | None] = {}
        for need in needs:
            needs_dict[need.id] = need

        _logger.info("")
        _logger.info("Fetching results...")
        _logger.info("")
        report_folder = self._get_repo_root() / "taco_output"
        for af_url in job.handle:
            _logger.info(f"Downloading file from {af_url}")
            config = af_url.split("/")[-1]
            (self._get_repo_root() / f"{config})").mkdir(exist_ok=True)
            _logger.info("")
            curl_proc = await asyncio.create_subprocess_shell(
                f"curl -n -X GET '{af_url}?archiveType=zip' -o report.zip",
            )
            await asyncio.sleep(5)
            _logger.info("")
            if curl_proc.returncode != 0:
                _logger.info(await curl_proc.communicate())
                raise RuntimeError(f"Error downloading artifact: {curl_proc.returncode}")

            artifact_path = self._get_repo_root() / f"report.zip"
            if not artifact_path.exists():
                _logger.info(f"Artifact file {artifact_path} does not exist.")
                job.results = set_not_executed(fast_tests=fast_tests, needs_dict=needs_dict)
                return job
            _logger.info("Download successful.")
            _logger.info("")

            try:
                zip = zipfile.ZipFile(artifact_path)
            except zipfile.BadZipFile:
                _logger.info(f"Artifact file {artifact_path} is not a zip file or it is corrupted.")
                job.results = set_not_executed(fast_tests=fast_tests, needs_dict=needs_dict)
                return job

            for info in zip.infolist():
                if re.match(r".*_junit.xml$", info.filename):
                    zip.extract(member=info, path=report_folder / config)
            await asyncio.sleep(5)
            artifact_path.unlink()

        for file in report_folder.glob("**/*_junit.xml"):
            try:
                xml: list[list[TestCase]] = JUnitXml.fromfile(str(file))
            except lxml.etree.XMLSyntaxError as err:
                _logger.error(f"XML syntax error in file {file}. Skipping this file.")
                _logger.error(err)
                continue
            for suite in xml:
                for case in suite:
                    # Test case name is not given directly, but add a fallback
                    test_name = case.name
                    for x in case.name.split(","):
                        if x.startswith("Test_Case_ID"):
                            test_name = x.split("=")[-1].strip()
                            break
                    if test_name in fast_tests:
                        results.append(
                            taco.TestOutcome(
                                test_case=test_name,
                                verdict=taco.TestCaseResult.PASSED
                                if case.is_passed
                                else taco.TestCaseResult.FAILED,
                                needs=needs_dict[test_name],
                                timestamp=case.time,
                            )
                        )
                        fast_tests.pop(test_name)
            file.unlink()

        for file in report_folder.glob("**/*.*"):
            file.unlink()
        for p in reversed(list(report_folder.rglob("*"))):
            if p.is_dir():
                p.rmdir()
        report_folder.rmdir()

        # Check if any test results are missing
        if fast_tests:
            results.extend(set_not_executed(fast_tests, needs_dict=needs_dict))
        job.results = results

        return job

    def _get_repo_root(self) -> Path:
        """Get the root of the repository."""
        return Path(__file__).parents[5]
