# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

from lib.networkConfig import NetworkConfig

netConfig = NetworkConfig(ipAddress = '127.0.0.1',
                          sshPort = 2212,
                          doipPort = 13402,
                          doip_port_tls = 3498,
                          rbDiagUdsservicesTestAppPort = 14200,
                          rbDiagUdsservicesTestAppUcmPort = 14201,
                          rbdiagEventmanagementTestAppPort = 13240,
                          rbDiagEventmanagementTestAppEventInfoPort = 13241,
                          rbDiagEventmanagementTestAppConditionsPort = 13242)
