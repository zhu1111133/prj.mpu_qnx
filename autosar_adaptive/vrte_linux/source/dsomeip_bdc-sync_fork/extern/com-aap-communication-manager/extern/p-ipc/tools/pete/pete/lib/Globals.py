# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Global variables currently required in pete.
The values in here are used for some configuration items.
"""

import logging
from .utils import Overwrite
from .environment import Environment

######################################################
# Global Configuration Settings
######################################################

overwrite_test_files = Overwrite.ALWAYS

# Global logger for the test's run log
# TODO: Leave as global variable or keep forwarding to everyone who needs it?
test_logger: logging.Logger = logging.getLogger("test_logger")

# The environment of the test currently running
# TODO: Leave as global variable or keep forwarding to everyone who needs it?
environment: Environment
