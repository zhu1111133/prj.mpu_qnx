"""
   Copyright (C) 2025-2026 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
"""
import logging
from pathlib import Path
from typing import Any
import yaml
import taco

from .output_converter import OutputConverter
from .needs_object.das_test_case import CustomDASTestCase


class RunnerABC(taco.das.DASRunnerABC):
    """Concrete class for DASRunnerABC."""

    _logger = logging.getLogger(__name__)

    def _init_project_attributes(self) -> None:
        """Set the attributes specific to the project."""
        # Input parameters
        self.needs_file_pipeline = Path(__file__).parents[4] / "needs.json"
        self.needs_file_repo = Path(__file__).parents[4] / ".build" / "needs.json"
        self.rst_directory = Path(__file__).parents[4] / "tools" / "taco_mpu" / "examples" / "rst"
        self.test_suite = Path(__file__).parents[4] / "test" / "test_management" / "test_suites"

        # Output and Handler
        self.output_converter = OutputConverter()
        self.report_generator = taco.ReportGenerator()
        self.needs_object = CustomDASTestCase

        # Kafka parameters
        self.namespace = "urn:mpc4-mpu-qnx:"
        self.kafka_topic = "service.elefanto.prod-write-triples.mpc4-hw-bsw"
        self.splunk = ""
        self.project = ""

    def _common_setup(self) -> None:
        """Empty common_setup."""

    def _output(self, job_handles: list[taco.JobHandle]) -> None:
        """Project specific _output function."""
        _ = job_handles

    def _kafka_info(self, job_handles: list[taco.JobHandle]) -> tuple[dict[str, Any], dict[str, Any], dict[str, Any]]:
        """Return Kafka information for the report.

        Args:
            job_handles (list[JobHandle]): List of JobHandles containing the results.

        Returns:
            tuple: Context, prov, and test outcome information.
        """
        need: CustomDASTestCase = job_handles[0].needs[0]
        taco_parameters: dict[str, str] = need.get("taco_parameters", {})

        context_info = {
            "project": "mpc4-mpu-qnx",
            "executedOnVariant": self.variant,
            "testObjectVersion": self.test_object_version,
        }

        if taco_parameters.get("rbs_commit_id", ""):
            context_info["iteration"] = taco_parameters.get("rbs_commit_id", "")
        if taco_parameters.get("sw_iteration", ""):
            context_info["releaseContext"] = taco_parameters.get("sw_iteration", ""),
        if taco_parameters.get("hw_sample", ""):
            context_info["hasHardwareSample"] = taco_parameters.get("hw_sample", ""),

        prov_info = {
            "hasSoftwareIteration": taco_parameters.get("sw_iteration", ""),
            "hasHardwareSample": taco_parameters.get("hw_sample", ""),
        }
        test_outcome_info = {}
        return context_info, prov_info, test_outcome_info

    def run(self) -> None:
        """Overloaded run function from taco.RunnerABC."""
        self._common_setup()
        dataframe = self._input()
        dataframe = self._filter(dataframe=dataframe)
        self._generate_test_selection(dataframe=dataframe)
        job_handles = self._convert_and_run(dataframe=dataframe)
        self._output(job_handles=job_handles)
        self._upload(job_handles=job_handles)

        for job_handle in job_handles:
            if not job_handle.handle:
                raise RuntimeError("At least one job failed.")
