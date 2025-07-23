# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

from lib.networkConfig import NetworkConfig

netConfig = NetworkConfig(ipAddress = '127.0.0.1',
                          sshPort = 2210,
                          doipPort = 13400,
                          doip_port_tls = 3555, # 3555 -> mock TLS server script / 3496 -> DiagnosticManager. ToDo: Change to 3496 when DM supports TLS
                          rbDiagUdsservicesTestAppPort = 14000,
                          rbDiagUdsservicesTestAppUcmPort = 14001,
                          rbdiagEventmanagementTestAppPort = 13040,
                          rbDiagEventmanagementTestAppEventInfoPort = 13041,
                          rbDiagEventmanagementTestAppConditionsPort = 13042)
