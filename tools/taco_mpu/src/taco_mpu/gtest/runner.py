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
from typing import Any
from pathlib import Path
import taco
import pandas as pd
import yaml
from .handler import GTestHandler
from ..runner import RunnerABC


class GTestRunner(RunnerABC):
    """This class provides a function to run Taco and FAST."""

    _logger = logging.getLogger(__name__)

    def _init_runner_attributes(self) -> None:
        """Set the attributes specific to the runner."""
        self.job_handler = GTestHandler
        self.preset = ""

    def _set_parameters_runner(self, parameters: dict[str, Any]) -> None:
        """Set the parameters for the runner."""
        self.preset = parameters.get("preset", "")
        self.project = parameters.get("project", "")
        self.test_object_version = parameters.get("test_object_version", "")
        with (Path(__file__).parents[1] / "namespace_mapping.yaml").open("r") as file:
            namespace_dict: dict[str, dict[str, str]] = yaml.safe_load(file)
        if not self.project:
            self._logger.warning("Project not set, using default namespace.")
            self.project = "mpc4-mpu-qnx"
        namespace = namespace_dict.get(self.project, {}).get("namespace", "")
        self.namespace = f"urn:{namespace}:"
        needs_path = namespace_dict.get(self.project, {}).get("needs_path", "")
        if needs_path:
            self.needs_file_pipeline = Path(__file__).parents[5] / needs_path

    def _filter_runner(self, dataframe: pd.DataFrame) -> pd.DataFrame:
        """Filter the dataframe based on the filter string and values."""
        filter_values = {
            "test_env": "gTest",
        }
        if self.enable_variant:
            filter_values["da_variation_point"] = self.variant
        dataframe = self.filter.add_filter(**filter_values).filter(dataframe=dataframe)
        self.filter.reset_filter()
        return dataframe

    def _runner_convert_and_run(self, dataframe: pd.DataFrame) -> list[taco.JobHandle]:
        """Convert the dataframe and run the test execution framework."""
        job_handles = self.output_converter.convert(dataframe)
        self._logger.info("")
        self._logger.info("====================================")
        self._logger.info("")
        self._logger.info("Running Jobs")
        self._logger.info("")
        self.job_handler = GTestHandler(variant=self.variant, preset=self.preset)
        try:
            job_handles = asyncio.run(self.job_handler.trigger_jobs_and_await(job_handles))
        except Exception as e:
            raise RuntimeError from e
        self._logger.info("")
        self._logger.info("Done")
        return job_handles
