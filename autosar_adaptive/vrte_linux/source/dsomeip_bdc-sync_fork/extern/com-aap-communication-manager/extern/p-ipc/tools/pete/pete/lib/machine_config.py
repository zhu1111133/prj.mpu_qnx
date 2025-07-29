# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Machine configuration / deployment module.
"""


from typing import List
from .app_config import AppConfig
from .file_config import FileConfig


class MachinesConfig:
    """Configuration of multiple machines and a server to manage them."""

    def __init__(self, machines_json: dict):
        self.machines = [MachineConfig(machine_json) for machine_json in machines_json['machines']]
        self.machine_server = None
        if "machineServer" in machines_json:
            self.machine_server = MachineServerConfig(machines_json["machineServer"])


class MachineConfig:
    """Class for representing the configuration of a machine."""

    def __init__(self, machine_json: dict):
        # Name of the machine
        self.name: str = machine_json["name"]
        # IP address
        self.ip: str = machine_json["ip"]
        # Port for SSH login
        self.port: int = machine_json.get("port", 22)
        # Username for SSH login
        self.user: str = machine_json.get("username", "root")
        # Password for SSH login
        self.password: str = machine_json.get("password", "")
        # File list, will be populated indirectly via TestConfig
        self.files: List[FileConfig] = []
        # App list, will be populated indirectly via TestConfig
        self.apps: List[AppConfig] = []
        # Daemon list, will be populated indirectly via TestConfig
        self.daemons: List[AppConfig] = []


class MachineServerConfig:
    """Class for representing a machine server configuration."""

    def __init__(self, machine_server_json: dict):
        # Type of the server
        self.type: str = machine_server_json["type"]
        # Optional file interface (if none is specified, it's the machine server's choice)
        self.file_interface: str = machine_server_json.get("fileInterface", None)
