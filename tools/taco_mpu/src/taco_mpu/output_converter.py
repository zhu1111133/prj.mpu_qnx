"""
Copyright (C) 2025-2026 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as well
as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant of
a patent, utility model or design.
"""

import logging
from typing import Any

import taco
from pandas import DataFrame

from .fast_distributed.handler import FAST_Payload
from .gtest.handler import GTestPayload
from .needs_object.das_test_case import CustomDASTestCase

_logger = logging.getLogger()


class OutputConverter(taco.OutputConverterABC):  # pylint: disable=too-few-public-methods
    """Class of the Gtest OutputConverter."""

    def _get_groupby_params(self) -> list[str]:
        """Overwrite function group_by params."""
        return [
            "test_env",
        ]

    def _convert_gtest(self, group: DataFrame) -> tuple[Any, Exception | None]:
        """Convert function for the GoogleTestFramework."""
        gtest_payload = GTestPayload()
        test_cases: list[CustomDASTestCase] = []

        for _, row in group.iterrows():
            _logger.info(f"Converting for {row['id']}")
            gtest_payload.tests.append(row["id"])
            test_cases.append(CustomDASTestCase(**row))

        return (taco.JobHandle(needs=test_cases, config=gtest_payload), None)

    def _convert_fast(self, group: DataFrame) -> tuple[Any, Exception | None]:
        """Convert function for FAST."""
        fast_payload = FAST_Payload()
        test_cases: list[CustomDASTestCase] = []

        for _, row in group.iterrows():
            _logger.info(f"Converting for {row['id']}")
            fast_payload.tests[row["id"]] = {
                "name": row["title"],
                "id": row["id"],
                "external_tool_test_case_id": row["external_tool_test_case_id"],
                "external_tool_test_unit": row["external_tool_test_unit"],
            }
            test_cases.append(CustomDASTestCase(**row))
        return (taco.JobHandle(needs=test_cases, config=fast_payload), None)

    def _convert_function(self, datainfo: tuple, group: DataFrame) -> tuple[Any, Exception | None]:
        """Convert function."""
        if datainfo == "gTest" or "gTest" in datainfo:
            return self._convert_gtest(group)
        if datainfo == "CANoe" or "CANoe" in datainfo:
            return self._convert_fast(group)
        return ("", None)
