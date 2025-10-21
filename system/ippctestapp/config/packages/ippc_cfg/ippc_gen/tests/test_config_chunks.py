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


def test_chunk_type_no_include(raises_value_error) -> None:
    assert "must be set" in raises_value_error


def test_chunk_type_no_cmake(raises_value_error) -> None:
    assert "must be set" in raises_value_error


def test_both(raises_value_error) -> None:
    assert "cannot both be set" in raises_value_error


def test_no_chunk_count(raises_validation_error) -> None:
    assert "chunks.count\n  Field required" in raises_validation_error


def test_registry_strict_mode(raises_value_error) -> None:
    assert "Registry in Strict mode. Hard-coded chunk size is not allowed" in raises_value_error
