# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from lib.utils import Overwrite

######################################################
# Global Variables
######################################################

Abort = False # Global signal for blocking functions to stop execution


######################################################
# Global Configuration Settings
######################################################

OverwriteLibs = Overwrite.IF_DIFFERENT
OverwriteTestFiles = Overwrite.IF_DIFFERENT
OverwriteOtherFiles = Overwrite.IF_DIFFERENT
