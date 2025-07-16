# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

'''
Machine configuration / deployment module.
'''


class MachinesConfig:
    '''Configurations for multiple machines that tests are deployed on.'''
    def __init__(self, machines_json):
        self.machines = [MachineConfig(machineJson) for machineJson in machines_json['machines']]
        if "machineManager" in machines_json:
            mgr_cfg_dict = machines_json["machineManager"]
            # default "baseDir" element to empty string
            mgr_cfg_dict.setdefault("baseDir", "")
            base_dir = mgr_cfg_dict["baseDir"]
            mgr_cfg_dict.setdefault("qnxSDKPath", "")
            qnx_sdk_path = mgr_cfg_dict["qnxSDKPath"]
            self.machine_manager = MachineManagerConfig(mgr_cfg_dict["type"], base_dir, qnx_sdk_path)
        else:  # default machine Manager is generic
            self.machine_manager = MachineManagerConfig(manager_type="gen")


class MachineConfig:
    """Class for representing a machine-specific config part of a test."""
    def __init__(self, machine_json):
        # Name of the machine
        self.name = machine_json["name"]
        # Connection mode
        self.mode = machine_json["mode"]
        # IP address
        self.ip_address = machine_json["ip"]
        # port
        machine_json.setdefault('port', 22)
        self.port = machine_json["port"]
        # user
        machine_json.setdefault("username", "root")
        self.user = machine_json["username"]
        # pw
        machine_json.setdefault("password", "")
        self.password = machine_json["password"]


class MachineManagerConfig:
    """Class for representing a machine manager configuration."""
    def __init__(self, manager_type, base_dir="", qnx_sdk_path=""):
        self.type = manager_type
        # a pointer to commands used for comvm (TODO refactor: This seems wrong implementation specific detail config item in general config)
        self.base_dir = base_dir
        self.qnx_sdk_path = qnx_sdk_path
