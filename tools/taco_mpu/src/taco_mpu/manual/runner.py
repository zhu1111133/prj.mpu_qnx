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
import taco
import yaml


class ManualRunnerABC(taco.das.DASRunnerABC):
    """Concrete class for DASRunnerABC."""

    _logger = logging.getLogger(__name__)

    def _init_project_attributes(self) -> None:
        """Set the attributes specific to the project."""
        # Input parameters
        repo_root = Path(__file__).parents[5]
        self.needs_file_pipeline = Path(repo_root) / "needs.json"
        self.needs_file_repo = Path(repo_root) / ".build/needs.json"
        self.rst_directory = Path(repo_root) / "tools/taco_mpu/examples/rst"
        self.test_suite = Path(repo_root) / "test/test_management/test_suites"

        # Kafka parameters
        self.namespace = "urn:mpc4-mpu-qnx:"
        self.kafka_topic = "service.elefanto.prod-write-triples.mpc4-hw-bsw"
        self.splunk = ""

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
        _ = job_handles
        context_info = {
            "project": "mpc4-mpu-qnx",
            "executedOnVariant": self.variant,
            "testObjectVersion": self.test_object_version,
        }
        prov_info: dict[str, Any] = {}
        test_outcome_info: dict[str, Any] = {}
        return context_info, prov_info, test_outcome_info
