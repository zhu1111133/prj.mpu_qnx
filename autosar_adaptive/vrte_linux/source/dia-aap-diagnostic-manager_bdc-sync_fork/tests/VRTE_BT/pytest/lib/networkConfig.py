########################################################################################################################
# \file
#
# \brief  Utilities to implement functional tests using UDS
#
# \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from typing import NamedTuple

class NetworkConfig(NamedTuple):
    ipAddress: str
    sshPort:int
    doipPort: int
    rbDiagUdsservicesTestAppPort: int
    rbDiagUdsservicesTestAppUcmPort: int
    rbdiagEventmanagementTestAppPort: int
    rbDiagEventmanagementTestAppEventInfoPort: int
    rbDiagEventmanagementTestAppConditionsPort: int
    rbExternalSessionTriggerTestAppPort: int
