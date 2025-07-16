# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

import os
from typing import List


class AppConfig:
    """Configuration of an app on the target."""

    def __init__(self, app_json: dict = None):
        """
        Constructor for AppConfig.

        HINT:
        Allow default-constructed AppConfigs, as for tests which always include
        the same daemons we have hard-coded daemon App classes.
        """

        # The path of the app on the host
        self.src_path: str = None
        # The dir of the app on the target (used for file interface)
        self.tgt_path: str = None
        # The exe path of the app on the target (used for you-know-what)
        self.exe_path: str = None
        # The name, which is used to refer to the app
        self.name: str = None
        # The arguments passed with the app execution
        self.args: List[str] = []
        # The environment variables of the app
        self.env: dict[str, str] = {}
        # List of attributes, which describe the app further
        # They can be used for loose coupling with components accessing the app's interceptors
        # We should have at least the following attributes:
        # - gtest: App is a gtest application, can be used to create xmls and download them
        # - ctc: App is instrumented with CTC, can be used to download the artifacts & trigger postprocessing
        # - dontCopy: App is already available on the target, don't copy it
        #   (for batch processing, either this or a test_runner specialization/parameter)
        self.attributes: List[str] = []
        if app_json:
            self.src_path: str = app_json.get("srcPath")
            self.tgt_path: str = app_json["tgtPath"]
            self.exe_path: str = app_json["exePath"]
            self.name: str = app_json.get("name", os.path.basename(self.src_path))
            self.args: List[str] = app_json.get("args", [])
            self.env: dict[str, str] = app_json.get("env", {})
            self.attributes: List[str] = app_json.get("attributes", [])
