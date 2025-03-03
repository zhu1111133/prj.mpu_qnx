# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

from typing import NamedTuple

class NetworkConfig(NamedTuple):
    """
    Network configuration for the test setup.
    """
    ipAddress: str
    sshPort:int
    doipPort: int
    doip_port_tls: int
    rbDiagUdsservicesTestAppPort: int
    rbDiagUdsservicesTestAppUcmPort: int
    rbdiagEventmanagementTestAppPort: int
    rbDiagEventmanagementTestAppEventInfoPort: int
    rbDiagEventmanagementTestAppConditionsPort: int
