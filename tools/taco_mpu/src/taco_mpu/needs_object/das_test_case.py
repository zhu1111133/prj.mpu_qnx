"""
Copyright (C) 2025 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as well
as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant of
a patent, utility model or design.
"""

from taco import das


class CustomDASTestCase(das.DASTestCase):
    """Pydantic class of an extended DASTestCase.

    This class extends the DASTestCase with additional attributes.
    """

    external_tool_test_case_id: str = ""
    external_tool_test_unit: str = ""
