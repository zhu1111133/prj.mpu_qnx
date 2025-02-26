# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

from lib.networkConfig import NetworkConfig

netConfig = NetworkConfig(ipAddress = '127.0.0.1',
                          sshPort = 2211,
                          doipPort = 13401,
                          doip_port_tls = 3497,
                          rbDiagUdsservicesTestAppPort = 14100,
                          rbDiagUdsservicesTestAppUcmPort = 14101,
                          rbdiagEventmanagementTestAppPort = 13140,
                          rbDiagEventmanagementTestAppEventInfoPort = 13141,
                          rbDiagEventmanagementTestAppConditionsPort = 13142)
