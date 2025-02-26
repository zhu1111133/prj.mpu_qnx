# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from lib.app import *

class VrteApp(App):
    """App with VRTE-specific environment."""
    def __init__(self, name, path, args="", gtest=""):
        super().__init__(name, path, args, gtest)
        self.append_env_var("LD_LIBRARY_PATH", "/opt/vrte/lib")
