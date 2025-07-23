# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

import json
import sys


class CopyFile:
    """A single entry for copying a file from host to target."""
    def __init__(self, src_path, target_path):
        # The source path on the host
        self.src_path = src_path
        # The target path on the target
        self.target_path = target_path
        # TODO fix that not all are executable on target make configurable
        self.exec_mod = True


class AppConfig:
    """Configuration of an app on the target."""
    def __init__(self, name, src_path, args="", gtest=""):
        # The name, which is used to refer to the app
        self.name = name
        # The path of the app on the host
        self.src_path = src_path
        # The arguments passed with the app execution
        self.args = args
        # Is the app a gtest
        self.gtest = gtest


class TestConfig:
    """Class for representing a test configuration."""

    def __init__(self, test_json, machines, common_files_json=None):
        """Constructor for parsing a TestConfig from a json dict."""
        # Name of the test
        self.name = test_json["name"]
        # Template name, which is used to determine the related TestRunner class
        self.template = test_json["template"]
        # Directory of the test files on the host
        self.test_dir = test_json["testDir"]
        # Directory of the test files on the target
        self.target_test_dir = test_json["tgtTestDir"]
        # Directory for test output files
        self.output_dir = test_json["outputDir"]
        # List of machines needed for the test
        self.machines = machines.machines
        self.machine_manager = machines.machine_manager
        self.common_files_json = common_files_json
        # Provisioning info for each machine
        provisioning_json = test_json['provisioning']
        for machine_provisioning_json in provisioning_json:
            machine_name = machine_provisioning_json["machine"]
            machines_with_name = list(filter(lambda m, m_name=machine_name: m.name == m_name, self.machines))
            if len(machines_with_name) != 1:
                print('Exactly one machine with name {} must exist!'.format(machine_name))
                sys.exit(1)
            machine = machines_with_name[0]
            # Apps run on the machine
            machine.apps = list()
            # App can be listed either as a list of paths, or an object with an explicit app name and path
            for item in machine_provisioning_json["apps"]:
                item.setdefault("args", "")
                item.setdefault("gtest", "")
                if isinstance(item, dict):
                    machine.apps.append(AppConfig(item["name"], item["srcPath"], item["args"], item["gtest"]))
                else:
                    machine.apps.append(AppConfig(item, item))
            # Files that need to be copied to the machine
            machine.files = list()
            if "files" in machine_provisioning_json:
                for item in machine_provisioning_json["files"]:
                    if "srcPath" in item:
                        machine.files.append(CopyFile(item["srcPath"], item["tgtPath"]))
                    else:
                        print("CFG: Ignoring item (properly comment): %s in json cfg for machine %s" % (item, self.name))
            if self.common_files_json is not None:
                self.process_json_include(machine, self.common_files_json)

    def process_json_include(self, machine, json_file_path):
        '''Include an extra JSON file as a subtree in the current one.'''
        config_file = open(json_file_path)
        include_json: dict = json.load(config_file)
        if "files" in include_json:
            for item in include_json["files"]:
                if "srcPath" in item:
                    machine.files.append(CopyFile(item["srcPath"], item["tgtPath"]))
                else:
                    print("CFG: Ignoring item (properly comment): %s in json cfg file %s" % (item, json_file_path))
