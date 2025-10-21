"""
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
"""

# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  @copyright (c) 2024 by Robert Bosch GmbH.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =============================================================================

from pathlib import Path

import pytest
from pydantic import ValidationError

from ippc_gen.config import IppcConfig


@pytest.fixture
def yaml_under_test(request) -> Path:
    datadir = request.path.with_suffix("")
    testname = request.node.name.replace("test_", "")
    return (datadir / testname).with_suffix(".yml")


@pytest.fixture
def raises_validation_error(yaml_under_test) -> pytest.ExceptionInfo[ValidationError]:
    with pytest.raises(ValidationError) as exc_info:
        IppcConfig.load(yaml_under_test)

    return str(exc_info.value)


@pytest.fixture
def raises_value_error(yaml_under_test) -> pytest.ExceptionInfo[ValueError]:
    with pytest.raises(ValueError) as exc_info:  # noqa: PT011
        IppcConfig.load(yaml_under_test)

    return str(exc_info.value)
