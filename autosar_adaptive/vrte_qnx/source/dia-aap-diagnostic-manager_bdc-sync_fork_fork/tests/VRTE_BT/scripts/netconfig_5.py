# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

from lib.networkConfig import NetworkConfig

netConfig = NetworkConfig(ipAddress = '127.0.0.1',
                          sshPort = 2215,
                          doipPort = 13405,
                          doip_port_tls = 3501,
                          rbDiagUdsservicesTestAppPort = 14500,
                          rbDiagUdsservicesTestAppUcmPort = 14501,
                          rbdiagEventmanagementTestAppPort = 13540,
                          rbDiagEventmanagementTestAppEventInfoPort = 13541,
                          rbDiagEventmanagementTestAppConditionsPort = 13542)
