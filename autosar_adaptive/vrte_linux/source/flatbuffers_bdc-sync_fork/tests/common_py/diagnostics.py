# copyright 2023 Robert Bosch GmbH. All rights reserved.

from typing import List


class Diagnostic:
    """
    Possible error messages returned by flatc compiler with VRTE extensions enabled.

    Can be passed directly to TestScenario constructors (hence all the public methods returning List[str]).
    """

    @staticmethod
    def missing_field(name: str) -> List[str]:
        return [f"vrte-extension error: root type must contain field '{name}'"]

    @staticmethod
    def bad_field_type(name: str, type_: str, type_expected: str) -> List[str]:
        return [f"vrte-extension error: root type field '{name}' must have "
                f"type: '{type_expected}' (current base type: '{type_}')"]

    @staticmethod
    def bad_field_id(name: str, id_: int, id_expected: int) -> List[str]:
        return [f"vrte-extension error: root type field '{name}' must have "
                f"id: '{id_expected}' (current id: '{id_}')"]

    @staticmethod
    def version_overflow(kind: str, type_: str = "int32_t") -> List[str]:
        assert kind in ("major", "minor")
        return [f"vrte-extension error: {kind} version value out of non-negative "
                f"range representable by {type_} type"]

    @staticmethod
    def missing_comment(fbs_name: str) -> List[str]:
        return [
            "vrte-extension error: ",
            "vrte-extension comment invalid or missing from",
            f"{fbs_name} file. add a comment of the format",
            "or disable --vrte-extension option"
        ]

    @staticmethod
    def multiple_comments() -> List[str]:
        return ["vrte-extension error: multiple vrte-extension comments are not allowed"]
