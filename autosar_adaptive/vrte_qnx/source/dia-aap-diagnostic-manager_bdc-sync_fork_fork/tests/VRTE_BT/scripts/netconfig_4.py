# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

from lib.networkConfig import NetworkConfig

netConfig = NetworkConfig(ipAddress = '127.0.0.1',
                          sshPort = 2214,
                          doipPort = 13404,
                          doip_port_tls = 3500,
                          rbDiagUdsservicesTestAppPort = 14400,
                          rbDiagUdsservicesTestAppUcmPort = 14401,
                          rbdiagEventmanagementTestAppPort = 13440,
                          rbDiagEventmanagementTestAppEventInfoPort = 13441,
                          rbDiagEventmanagementTestAppConditionsPort = 13442)
