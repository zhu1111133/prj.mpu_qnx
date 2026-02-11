"""
Copyright (C) 2025-2026 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as well
as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant of
a patent, utility model or design.
"""

from taco_mpu.fast_jenkins.handler import FAST_Jenkins_Handler
from taco_mpu.fast_jenkins.runner import FAST_Jenkins_Runner
from taco_mpu.fast_ado.handler import FAST_ADO_Handler, FAST_Payload
from taco_mpu.fast_ado.runner import FAST_ADO_Runner
from taco_mpu.fast_distributed.handler import FAST_Distributed_Handler
from taco_mpu.fast_distributed.runner import FAST_Distributed_Runner
from taco_mpu.gtest.handler import GTestHandler, GTestPayload
from taco_mpu.gtest.runner import GTestRunner
from taco_mpu.manual.runner import ManualRunnerABC
from taco_mpu.manual.manual_test import ManualTestRunner
from taco_mpu.manual.manual_update import ManualUpdateRunner
from taco_mpu.needs_object.das_test_case import CustomDASTestCase
from taco_mpu.needs_publisher import NeedsPublisher
from taco_mpu.output_converter import OutputConverter

# Import taco_cli last due to circular dependency issues
from taco_mpu.cli.taco_cli import taco_cli  # isort: skip

__all__ = [
    "CustomDASTestCase",
    "FAST_Jenkins_Handler",
    "FAST_Jenkins_Runner",
    "FAST_ADO_Handler",
    "FAST_ADO_Runner",
    "FAST_ADO_Payload",
    "FAST_Distributed_Handler",
    "FAST_Distributed_Runner",
    "GTestHandler",
    "GTestPayload",
    "GTestRunner",
    "OutputConverter",
    "ManualRunnerABC"
    "ManualTestRunner",
    "ManualUpdateRunner",
    "NeedsPublisher",
    "taco_cli",
]

_dynamic_imports: "dict[str, tuple[str, str]]" = {
    # Top level module
    "taco_mpu": (__package__, "__module__"),
    # Output Converter
    "OutputConverter": (__package__, ".output_converter"),
    # FAST
    "FAST_Payload": (__package__, ".fast_ado.handler"),
    "FAST_ADO_HANDLER": (__package__, ".fast_ado.handler"),
    "FAST_ADO_Runner": (__package__, ".fast_ado.fast_ado_runner"),
    "FAST_Distributed_Handler": (__package__, ".fast_distributed.handler"),
    "FAST_Distributed_Runner": (__package__, ".fast_distributed.runner"),
    "FAST_Jenkins_Handler": (__package__, ".fast_jenkins.handler"),
    "FAST_Jenkins_Runner": (__package__, ".fast_jenkins.fast_runner"),
    # gTest
    "GTestHandler": (__package__, ".gtest.gtest_handler"),
    "GTestPayload": (__package__, ".gtest.gtest_handler"),
    "GTestRunner": (__package__, ".gtest.gtest_runner"),
    # NeedsObjects
    "CustomDASTestCase": (__package__, ".needs_object.das_test_case"),
    "NeedsPublisher": (__package__, ".needs_publisher"),
    # Manual Upload
    "ManualRunnerABC": (__package__, ".manual.runner"),
    "ManualTestRunner": (__package__, ".manual.manual_test"),
    "ManualUpdateRunner": (__package__, ".manual.manual_update"),
    # CLI
    "taco_cli": (__package__, ".cli.taco_cli"),
}


def __getattr__(attr_name: str) -> object:
    dynamic_attr = _dynamic_imports.get(attr_name)
    if dynamic_attr is None:
        raise ImportError(f"{attr_name} not found in Taco.")
    package, module_name = dynamic_attr

    from importlib import import_module  # pylint: disable=import-outside-toplevel

    if module_name == "__module__":
        return import_module(f".{attr_name}", package=package)
    module = import_module(module_name, package=package)
    return getattr(module, attr_name)
