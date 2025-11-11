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
from typing import Any

import taco
import pandas as pd

from .handler import FAST_Jenkins_Handler
from ..runner import RunnerABC


class FAST_Jenkins_Runner(RunnerABC):
    """This class provides a function to run Taco and FAST."""

    _logger = logging.getLogger(__name__)

    def _init_runner_attributes(self) -> None:
        """Set the attributes specific to the runner."""
        self.job_handler = None
        self.node = "KOR-C-0195J_MPC4_FAST"

    def _set_parameters_runner(self, parameters: dict[str, Any]) -> None:
        """Set the parameters for the runner."""
        self.node = parameters.get("node", "KOR-C-0195J_MPC4_FAST")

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

        if self.node == "None" or self.node is None:
            self.node = "KOR-C-0195J_MPC4_FAST"

        self.job_handler = FAST_Jenkins_Handler(node=self.node)

        try:
            job_handles = asyncio.run(self.job_handler.trigger_jobs_and_await(job_handles))
        except Exception as e:
            raise RuntimeError from e
        self._logger.info("")
        self._logger.info("Done")
        return job_handles
