# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

from lib.networkConfig import NetworkConfig

netConfig = NetworkConfig(ipAddress = '127.0.0.1',
                          sshPort = 2213,
                          doipPort = 13403,
                          doip_port_tls = 3499,
                          rbDiagUdsservicesTestAppPort = 14300,
                          rbDiagUdsservicesTestAppUcmPort = 14301,
                          rbdiagEventmanagementTestAppPort = 13340,
                          rbDiagEventmanagementTestAppEventInfoPort = 13341,
                          rbDiagEventmanagementTestAppConditionsPort = 13342)
