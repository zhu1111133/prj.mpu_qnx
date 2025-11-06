"""
Copyright (C) 2025 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as well
as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant of
a patent, utility model or design.
"""

import asyncio
import json
import logging
import os
import re
from pathlib import Path
from typing import Any
from zipfile import ZipFile

import jenkins
import lxml
import lxml.etree
import taco
from junitparser import JUnitXml, TestCase

from ..fast_ado.handler import FAST_Payload

_logger = logging.getLogger(__name__)

class FAST_Jenkins_Handler(taco.JobHandlerABC):
    """FAST Jenkins Handler class."""

    def __init__(self, node: str) -> None:
        """Initialize the FAST Jenkins Handler class."""
        super().__init__()
        username = os.environ["JENKINS_USERNAME"]
        password = os.environ["JENKINS_PASSWORD"]
        _logger.info("Jenkins User Name::: %s", username)
        _logger.info("Jenkins Password Name::: %s", password)
        self._build_server = jenkins.Jenkins(
            "https://rb-jmaas.de.bosch.com/DASyTesting/job/FAST_Operations/",
            username=username,
            password=password,
        )
        self._job_server = jenkins.Jenkins(
            "https://rb-jmaas.de.bosch.com/DASyTesting/", username=username, password=password
        )
        self._node = node

        # Try to tell if we are running in WSL -> disable ssl verification
        if Path("/proc/sys/fs/binfmt_misc/WSLInterop").exists() or False:
            _logger.info("Running WSL, disable SSL verification...")
            self._job_server._session.verify = False
            self._build_server._session.verify = False

    def _handle_authentication(self, authentication: Any) -> dict[str, Any]:
        """Handle authentication, which is not needed.

        Returns:
            Empty dictionary.
        """
        _ = authentication
        return {}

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

        jenkins_dict = {
            "node": self._node,
            "TACO_Input": json.dumps(taco_input),
            "component": "demo",
            "status": "stable",
            "sw_version": "A",
            "hw_version": "B",
            "artifactory_path": "A",
            "commit_hash": "A",
            "ct_conf_paths": "https://portal-fastdx.cs.boschdevcloud.com/api/shares/configurations:685100806fcecfa72b352b6f:remote:latest",
        }

        queue_id = self._build_server.build_job("FAST_TACO_POC", jenkins_dict)
        _logger.info(f"Starting job with Queue Item: {queue_id}")
        _logger.info("")
        job.handle = queue_id
        return job

    async def _fetch_job(self, job: taco.JobHandle) -> taco.JobHandle:
        """Fetch a single job from a JobHandle.

        Args:
            job (JobHandler): JobHandler containing all the information needed.

        Returns:
            JobHandle with the updated handle and result information.
        """

        def set_not_executed(fast_tests: list) -> list[taco.TestOutcome]:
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

        queue_id = job.handle
        build_id = await self._wait_for_finish(queue_id)

        _logger.info("")
        _logger.info("Fetching results...")
        _logger.info("")
        artifact_url = f"https://artifactory-02.boschdevcloud.com/artifactory/api/archive/download/mpc4-generic-develop-local/poc-taco/{build_id}"
        _logger.info(f"Downloading file from {artifact_url}")
        _logger.info("")
        curl_proc = await asyncio.create_subprocess_shell(
            f"curl -n -X GET '{artifact_url}?archiveType=zip' -o report.zip",
        )
        await asyncio.sleep(5)
        _logger.info("")
        if curl_proc.returncode != 0:
            _logger.info(curl_proc.communicate())
            raise RuntimeError(f"Error downloading artifact: {curl_proc.returncode}")
        artifact_path = self._get_repo_root() / "report.zip"
        if not artifact_path.exists():
            _logger.info(f"Artifact file {artifact_path} does not exist.")
            job.results = set_not_executed(fast_tests=fast_tests)
            return job
        _logger.info("Download successful.")
        _logger.info("")

        report_folder = self._get_repo_root() / "taco_output"

        zip = ZipFile(artifact_path)
        for info in zip.infolist():
            if re.match(r".*_junit.xml$", info.filename):
                zip.extract(member=info, path=report_folder)
        await asyncio.sleep(5)

        needs_dict: dict[str, taco.das.DASTestCase | None] = {}
        for need in needs:
            needs_dict[need.id] = need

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
        report_folder.rmdir()
        artifact_path.unlink()

        # Check if any test results are missing
        if fast_tests:
            results.extend(set_not_executed(fast_tests))
        job.results = results
        return job

    async def _wait_for_finish(self, queue_id: int) -> int:
        """Wait for the job to finish."""
        # Waiting for the job to start
        while True:
            build_info = self._job_server.get_queue_item(queue_id)
            build_id = build_info["executable"]["number"] if "executable" in build_info else None
            if build_id:
                _logger.info(f"Queue Item {queue_id} started with build ID {build_id}")
                _logger.info("")
                break
            _logger.info(f"Queue Item {queue_id} not found or not started.")
            await asyncio.sleep(3)

        build_info = self._build_server.get_build_info("FAST_TACO_POC", build_id)
        url = build_info["url"]
        _logger.info(f"Build URL: {url}")

        while True:
            build_info: dict[str, Any] = self._build_server.get_build_info("FAST_TACO_POC", build_id)
            result = build_info.get("result")
            in_progress = build_info.get("inProgress")
            building = build_info.get("building")
            if in_progress:
                _logger.info(f"Build {build_id} is in progress...")
            elif building:
                _logger.info(f"Build {build_id} is building...")
            else:
                _logger.info(f"Build {build_id} is not in progress or building...")
            if result:
                break
            await asyncio.sleep(5)
        _logger.info("")
        _logger.info(f"Build {build_id} finished with result: {result}")
        return build_id

    def _get_repo_root(self) -> Path:
        """Get the root of the repository."""
        return Path(__file__).parents[5]
