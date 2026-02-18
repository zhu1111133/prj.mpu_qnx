"""
Copyright (C) 2025-2026 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as well
as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant of
a patent, utility model or design.
"""

import asyncio
import json
import logging
from typing import Any
from pathlib import Path

import taco
import pandas as pd

from .handler import FAST_Distributed_Handler
from ..runner import RunnerABC


class FAST_Distributed_Runner(RunnerABC):
    """This class provides a function to run Taco and FAST."""

    _logger = logging.getLogger(__name__)

    def _init_runner_attributes(self) -> None:
        """Set the attributes specific to the runner."""
        self.job_handler = FAST_Distributed_Handler
        self.is_trigger = False
        self.is_fetch = False
        self.run_id = ""
        self.config = ""

    def _set_parameters_runner(self, parameters: dict[str, Any]) -> None:
        """Set the parameters for the runner."""
        self.is_trigger = parameters.get("is_trigger", False)
        self.is_fetch = parameters.get("is_fetch", False)
        self.run_id = parameters.get("run_id", "")
        self.config = parameters.get("config", "")
        self.test_objective_version = parameters.get("test_objective_version", "")

    def _filter_runner(self, dataframe: pd.DataFrame) -> pd.DataFrame:
        """Filter the dataframe based on the filter string and values."""
        filter_values = {
            "test_env": "CANoe",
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
        self.job_handler = FAST_Distributed_Handler()

        try:
            if self.is_trigger:
                job_handles = asyncio.run(self.job_handler.trigger_jobs(job_handles))
                with (Path(__file__).parents[5] / "taco_input").open("w") as taco_input_file:
                    for job_handle in job_handles:
                        taco_input_file.write(json.dumps(job_handle.handle) + "\n\n")
            if self.is_fetch:
                for job_handle in job_handles:
                    job_handle.handle = f"{self.run_id}/{self.config}"
                job_handles = asyncio.run(self.job_handler.fetch_jobs(job_handles))
        except Exception as e:
            raise RuntimeError from e
        self._logger.info("")
        self._logger.info("Done")

        if self.is_trigger:
            exit(0)

        return job_handles
