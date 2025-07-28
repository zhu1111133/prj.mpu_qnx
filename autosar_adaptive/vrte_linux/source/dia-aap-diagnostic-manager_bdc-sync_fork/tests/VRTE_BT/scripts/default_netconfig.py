from lib.networkConfig import NetworkConfig

netConfig = NetworkConfig(ipAddress = '127.0.0.1',
                          sshPort = 2210,
                          doipPort = 13400,
                          rbDiagUdsservicesTestAppPort = 14000,
                          rbDiagUdsservicesTestAppUcmPort = 14001,
                          rbdiagEventmanagementTestAppPort = 13040,
                          rbDiagEventmanagementTestAppEventInfoPort = 13041,
                          rbDiagEventmanagementTestAppConditionsPort = 13042,
                          rbExternalSessionTriggerTestAppPort = 13050)
