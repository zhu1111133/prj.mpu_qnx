"""
Copyright (C) 2025 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as well
as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant of
a patent, utility model or design.
"""

import logging

import taco_mpu

logging.basicConfig(level=logging.INFO)

test_selection = "test/test_management/test_selections/example/example_fast.tp.yaml"
filter_values = {}
filter_str = ""

taco_mpu.FAST_Jenkins_Runner.run(
    variant="example", test_selection=test_selection, filter_str=filter_str, filter_values=filter_values
)
