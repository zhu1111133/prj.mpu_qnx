import os
import logging
from typing import Union
from pathlib import Path

from .utils.assertions import assert_path_exist
from .utils.gtest_json_test_utils import create_json, validate_json


def format_path(path: str) -> str:
    return str(Path(path).absolute())


CONFIG_DIR_PATH = format_path(
    os.path.normpath(os.path.dirname(os.path.abspath(__file__)) + "../../../config")
)


class Host:
    def __init__(self):
        pass

    def __str__(self) -> str:
        return f"""
        ======Host======
        """


class Trace32:
    class Simulator:
        executable_path: str
        config_file_path: str
        cmm_file_path: str

        def __init__(self, binary: str, config_file: str, cmm_file: str):
            executable_path = format_path(
                os.path.join(
                    "C:\\TCC\\Tools\\trace32\\bosch_2021_r2_1fp_WIN64\\bin\\windows64",
                    binary,
                )
            )
            assert_path_exist(
                executable_path, f"Trace32 simulator does not exists: {executable_path}"
            )
            self.executable_path = executable_path

            config_file_path = format_path(
                os.path.join(CONFIG_DIR_PATH, "T32Simulator", config_file)
            )
            assert_path_exist(
                config_file_path,
                f"Trace32 config file does not exists: {config_file_path}",
            )
            self.config_file_path = config_file_path

            cmm_file_path = format_path(
                os.path.join(CONFIG_DIR_PATH, "T32Simulator", cmm_file)
            )
            assert_path_exist(
                cmm_file_path, f"Trace32 cmn file does not exists: {cmm_file_path}"
            )
            self.cmm_file_path = cmm_file_path

    cpu: str
    simulator: Simulator

    def __init__(self, cpu: str, simulator: Simulator):
        self.cpu = cpu
        self.simulator = simulator

    def __str__(self) -> str:
        return f"""
        ======Trace32======
        CPU: {self.cpu}
        Executable: {self.simulator.executable_path}
        Config file: {self.simulator.config_file_path}
        CMN file: {self.simulator.cmm_file_path}
        """


class Qnx:
    host: str
    port: int
    username: str
    password: str

    def __init__(self, host: str, port: int, username: str, password: str):
        self.host = host
        self.port = port
        self.username = username
        self.password = password

    def __str__(self) -> str:
        return f"""
        ======QNX======
        Host: {self.host}
        Port: {self.port}
        Username: {self.username}
        Password: {self.password}
        """


Trace32JsonSchema = {
    "type": "object",
    "properties": {
        "cpu": {"type": "string"},
        "simulator": {
            "type": "object",
            "properties": {
                "binary": {"type": "string"},
                "config_file": {"type": "string"},
                "cmm_file": {"type": "string"},
            },
            "required": ["binary", "config_file", "cmm_file"],
        },
    },
    "required": ["cpu", "simulator"],
    "additionalProperties": False,
}

QnxJsonSchema = {
    "type": "object",
    "properties": {
        "host": {"type": "string"},
        "port": {"type": "number"},
        "username": {"type": "string"},
        "password": {"type": "string"},
    },
    "required": ["host", "port", "username", "password"],
    "additionalProperties": False,
}

BuildJsonSchema = {
    "type": "object",
    "properties": {
        "build_dir_name": {"type": "string"},
        "linker_flags": {"type": "string"},
        "executable_extension": {"type": "string"},
    },
    "required": ["build_dir_name", "executable_extension"],
    "additionalProperties": False,
}

RunJsonSchema = {
    "type": "object",
    "properties": {
        "machine_type": {"type": "string", "enum": ["host", "trace32", "qnx"]},
        "machine_config": {
            "anyOf": [
                {"$ref": "#/definitions/trace32"},
                {"$ref": "#/definitions/qnx"},
                {"type": "object"},
            ]
        },
    },
    "required": ["machine_type"],
    "additionalProperties": False,
}

TestTargetJsonSchema = {
    "type": "object",
    "properties": {
        "supports_options_tests": {"type": "boolean"},
        "build": {"$ref": "#/definitions/build"},
        "run": {"$ref": "#/definitions/run"},
    },
    "required": ["supports_options_tests", "build", "run"],
    "additionalProperties": False,
    "definitions": {
        "build": BuildJsonSchema,
        "run": RunJsonSchema,
        "trace32": Trace32JsonSchema,
        "qnx": QnxJsonSchema,
    },
}


class Config:
    test_executable_path: str
    supports_options_tests: bool
    machine: Union[Host, Trace32, Qnx]

    def __init__(self, test_executable_name: str, test_target_name: str):
        test_target_configs_dir_path = format_path(
            os.path.join(CONFIG_DIR_PATH, "profile")
        )
        test_target_config_json_path = format_path(
            os.path.join(test_target_configs_dir_path, f"{test_target_name}.json")
        )
        test_target_config_json = create_json(format_path(test_target_config_json_path))
        validate_json(test_target_config_json, TestTargetJsonSchema)

        self.supports_options_tests = test_target_config_json["supports_options_tests"]

        builds_dir_path = format_path(
            os.path.normpath(
                os.path.dirname(os.path.abspath(__file__)) + "../../../build"
            )
        )
        bin_dir_path_full = format_path(
            os.path.join(
                builds_dir_path,
                test_target_config_json["build"]["build_dir_name"],
                "bin",
            )
        )
        test_executable_path = format_path(
            os.path.join(
                bin_dir_path_full,
                f"{test_executable_name}{test_target_config_json['build']['executable_extension']}",
            )
        )
        self.test_executable_path = format_path(test_executable_path)

        machine_type = test_target_config_json["run"]["machine_type"]
        machine_config = test_target_config_json["run"]["machine_config"]
        if machine_type == "host":
            self.machine = Host()
        elif machine_type == "trace32":
            simulator = Trace32.Simulator(
                machine_config["simulator"]["binary"],
                machine_config["simulator"]["config_file"],
                machine_config["simulator"]["cmm_file"],
            )
            self.machine = Trace32(machine_config["cpu"], simulator)
        elif machine_type == "qnx":
            self.machine = Qnx(
                machine_config["host"],
                machine_config["port"],
                machine_config["username"],
                machine_config["password"],
            )
        else:
            raise RuntimeError(f"Unsupported machine type: {machine_type}")

    def __str__(self) -> str:
        return f"""
        ======Config======
        Test executable: {self.test_executable_path}
        {self.machine}
        """

    def is_options_tests_supported(self) -> bool:
        return self.supports_options_tests
