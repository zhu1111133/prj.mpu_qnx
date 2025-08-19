LDR_CFGLDR_CT
*************
.. test_spec:: LDR_CFGLDR_CT
    :id: TS_COMPONENT_LDR_CFGLDR_CT
    :status: accepted
    :tests: SC_EXM_LDR, SC_EXM_CFGLDR, SC_EXM_LOG, SC_EXM_UTILS
    :tags: test_interface
       
        **Test Environment**
    
            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.
        
        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components.
            The internal components are represented by real objects within the CT. Where possible other helper or dependency classes
            are mocked in order to facilitate the desired flow of the program for testing the proper interaction with interfaces.
            The interface methods, regardless of their implementation class, are called via real objects with the purpose of validating that the
            functional aspects of each component are working as expected.
            The testing technique is based on:

                - GTest for running the tests and asserting the correct results;
                - GMock for setting expectations on mock interfaces/objects;
                - CMake to ensure a correct inclusion/linking when creating the test target.

        **Test Preparation**

            The Component Tests are run via the script `test_CTs.py`. The tests are built and copied over to the QEMU machine. The test collection is broken in batches, then each batch is run.
            Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
            The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

        **Test suite**

            Description:

                Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
                In the following test suite, real objects from the following components are integrated: Instance, ConfigLoader and ManifestFrontEnd. 
                Further, there are included mock dependencies which ease the way to achieve the desired result.
                In Setup and Teardown methods of the test class could be found initializations or different pre-actions/post-actions of the test.

            1. InstanceIf Interface

                **Test cases**

                    1.1 setCredentials method (InstanceIf_methods_called_from_ConfigLoader)

                        Input: real object used here is ConfigLoader. 
                        The method which trigger the call of the method under test is ConfigLoader::ConfigureProcess.
                      
                        **Test steps**

                           1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader.
                           2. Initialize some helpful variables such as processConfig, ldrInstance, startupCfgName, startupConfigLimits, shortName 
                              and shortNames with appropriate values so that shortNames could be passed later to getModeGroupARPaths, getModeDeclarationsOfModeGroup, 
                              getProcessShortnames, getProcessConfig, getStartupConfigShortnamesOfProcess, getStartupConfigModeDependencies, getStartupConfigExecutionDependencies
                              and getStartupConfigLimits expect calls.
                           3. Set expectations on the mockConfigLoaderDriver for the following methods:
                              isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames, getProcessConfig
                              getStartupConfigShortnamesOfProcess, getStartupConfigTerminationBehavior, getProcessArPath, getStartupConfigModeDependencies, getNumberOfRestartAttempts,
                              getStartupConfigTimeouts, getStartupConfigEnvVars, getStartupConfigOptions, getStartupConfigExecutionDependencies, getStartupConfigScheduling,
                              getStartupConfigLimits, getStartupConfigExecutionError.
                           4. Set expectations on the mockProvider for the following methods: 
                              CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId and AppendProcessWithId.
                           5. Call ConfigLoader::Configure method.
                           6. Assert the method result to be successful.
                               | Expected result: setCredentials method, implemented by Instance, is successfully executed via ConfigLoader::ConfigureProcess
                                 (ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess -> ConfigLoader::ConfigureProcess).
                           7. Check via logs that setCredentials method was called.

                        Expected logs::

                           - [CT_DEBUG] - Successfully Instance::setCredentials

                    1.2 pushSupplementaryGroup method (InstanceIf_methods_called_from_ConfigLoader)
 
                        Input: real object used here is ConfigLoader. 
                        The method which trigger the call of the method under test is ConfigLoader::ConfigureProcess.

                        **Test steps**

                           1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader.
                           2. Initialize some helpful variables such as processConfig, ldrInstance, startupCfgName, startupConfigLimits, shortName 
                              and shortNames with appropriate values so that shortNames could be passed later to getModeGroupARPaths, getModeDeclarationsOfModeGroup, 
                              getProcessShortnames, getProcessConfig, getStartupConfigShortnamesOfProcess, getStartupConfigModeDependencies, getStartupConfigExecutionDependencies
                              and getStartupConfigLimits expect calls.
                           3. Set expectations on the mockConfigLoaderDriver for the following methods:
                              isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames, getProcessConfig
                              getStartupConfigShortnamesOfProcess, getStartupConfigTerminationBehavior, getProcessArPath, getStartupConfigModeDependencies, getNumberOfRestartAttempts,
                              getStartupConfigTimeouts, getStartupConfigEnvVars, getStartupConfigOptions, getStartupConfigExecutionDependencies, getStartupConfigScheduling,
                              getStartupConfigLimits, getStartupConfigExecutionError.
                           4. Set expectations on the mockProvider for the following methods: 
                              CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId and AppendProcessWithId.
                           5. Call ConfigLoader::Configure method.
                           6. Assert the method result to be successful.
                               | Expected result: pushSupplementaryGroup method, implemented by Instance, is successfully executed via ConfigLoader::ConfigureProcess
                                 (ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess -> ConfigLoader::ConfigureProcess).
                           7. Check via logs that pushSupplementaryGroup method was called.

                        Expected logs::

                           - [CT_DEBUG] - Successfully Instance::pushSupplementaryGroup

                    1.3 set_qnx_secpol_type method (InstanceIf_methods_called_from_ConfigLoader)
                        
                        Input: real object used here is ConfigLoader. 
                        The method which trigger the call of the method under test is ConfigLoader::ConfigureProcess.

                        **Test steps**

                           1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader.
                           2. Initialize some helpful variables such as processConfig, ldrInstance, startupCfgName, startupConfigLimits, shortName 
                              and shortNames with appropriate values so that shortNames could be passed later to getModeGroupARPaths, getModeDeclarationsOfModeGroup, 
                              getProcessShortnames, getProcessConfig, getStartupConfigShortnamesOfProcess, getStartupConfigModeDependencies, getStartupConfigExecutionDependencies
                              and getStartupConfigLimits expect calls.
                           3. Set expectations on the mockConfigLoaderDriver for the following methods:
                              isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames, getProcessConfig
                              getStartupConfigShortnamesOfProcess, getStartupConfigTerminationBehavior, getProcessArPath, getStartupConfigModeDependencies, getNumberOfRestartAttempts,
                              getStartupConfigTimeouts, getStartupConfigEnvVars, getStartupConfigOptions, getStartupConfigExecutionDependencies, getStartupConfigScheduling,
                              getStartupConfigLimits, getStartupConfigExecutionError.
                           4. Set expectations on the mockProvider for the following methods: 
                              CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId and AppendProcessWithId.
                           5. Call ConfigLoader::Configure method.
                           6. Assert the method result to be successful.
                               | Expected result: set_qnx_secpol_type method, implemented by Instance, is successfully executed via ConfigLoader::ConfigureProcess
                                 (ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess -> ConfigLoader::ConfigureProcess).
                           7. Check via logs that set_qnx_secpol_type method was called.

                        Expected logs::

                           - [CT_DEBUG] - Successfully Instance::set_qnx_secpol_type

                    1.4 setOneShot method (InstanceIf_methods_called_from_ConfigLoader)
                                              
                        Input: real object used here is ConfigLoader. 
                        The method which trigger the call of the method under test is ConfigLoader::ConfigureProcess.
 
                        **Test steps**

                           1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader.
                           2. Initialize some helpful variables such as processConfig, ldrInstance, startupCfgName, startupConfigLimits, shortName 
                              and shortNames with appropriate values so that shortNames could be passed later to getModeGroupARPaths, getModeDeclarationsOfModeGroup, 
                              getProcessShortnames, getProcessConfig, getStartupConfigShortnamesOfProcess, getStartupConfigModeDependencies, getStartupConfigExecutionDependencies
                              and getStartupConfigLimits expect calls.
                           3. Set expectations on the mockConfigLoaderDriver for the following methods:
                              isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames, getProcessConfig
                              getStartupConfigShortnamesOfProcess, getStartupConfigTerminationBehavior, getProcessArPath, getStartupConfigModeDependencies, getNumberOfRestartAttempts,
                              getStartupConfigTimeouts, getStartupConfigEnvVars, getStartupConfigOptions, getStartupConfigExecutionDependencies, getStartupConfigScheduling,
                              getStartupConfigLimits, getStartupConfigExecutionError.
                           4. Set expectations on the mockProvider for the following methods: 
                              CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId and AppendProcessWithId.
                           5. Call ConfigLoader::Configure method.
                           6. Assert the method result to be successful.
                               | Expected result: setOneShot method, implemented by Instance, is successfully executed via ConfigLoader::ConfigureProcess
                                 (ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess -> ConfigLoader::ConfigureProcess).
                           7. Check via logs that setOneShot method was called.

                        Expected logs::

                           - [CT_DEBUG] - Successfully Instance::setOneShot
                    
                    1.5 reportsProcessState method (InstanceIf_methods_called_from_ConfigLoader)
                                                    
                        Input: real object used here is ConfigLoader. 
                        The method which trigger the call of the method under test is ConfigLoader::ConfigureProcess.

                        **Test steps**

                           1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader.
                           2. Initialize some helpful variables such as processConfig, ldrInstance, startupCfgName, startupConfigLimits, shortName 
                              and shortNames with appropriate values so that shortNames could be passed later to getModeGroupARPaths, getModeDeclarationsOfModeGroup, 
                              getProcessShortnames, getProcessConfig, getStartupConfigShortnamesOfProcess, getStartupConfigModeDependencies, getStartupConfigExecutionDependencies
                              and getStartupConfigLimits expect calls.
                           3. Set expectations on the mockConfigLoaderDriver for the following methods:
                              isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames, getProcessConfig
                              getStartupConfigShortnamesOfProcess, getStartupConfigTerminationBehavior, getProcessArPath, getStartupConfigModeDependencies, getNumberOfRestartAttempts,
                              getStartupConfigTimeouts, getStartupConfigEnvVars, getStartupConfigOptions, getStartupConfigExecutionDependencies, getStartupConfigScheduling,
                              getStartupConfigLimits, getStartupConfigExecutionError.
                           4. Set expectations on the mockProvider for the following methods: 
                              CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId and AppendProcessWithId.
                           5. Call ConfigLoader::Configure method.
                           6. Assert the method result to be successful.
                               | Expected result: reportsProcessState method, implemented by Instance, is successfully executed via ConfigLoader::ConfigureProcess
                                 (ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess -> ConfigLoader::ConfigureProcess).
                           7. Check via logs that reportsProcessState method was called.

                        Expected logs::

                           - [CT_DEBUG] - Instance::reportsProcessState successfully executed
 
                    1.6 setRoleAsPHM method (InstanceIf_methods_called_from_ConfigLoader)
                                               
                        Input: real object used here is ConfigLoader. Set PLATFORM_HEALTH_MANAGEMENT value for processFCAffiliation.
                        The method which trigger the call of the method under test is ConfigLoader::ConfigureProcessFCAffiliation.
 
                        **Test steps**

                           1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader.
                           2. Initialize some helpful variables such as processConfig, ldrInstance, startupCfgName, startupConfigLimits, shortName 
                              and shortNames with appropriate values so that shortNames could be passed later to getModeGroupARPaths, getModeDeclarationsOfModeGroup, 
                              getProcessShortnames, getProcessConfig, getStartupConfigShortnamesOfProcess, getStartupConfigModeDependencies, getStartupConfigExecutionDependencies
                              and getStartupConfigLimits expect calls.
                           3. Set expectations on the mockConfigLoaderDriver for the following methods:
                              isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames, getProcessConfig
                              getStartupConfigShortnamesOfProcess, getStartupConfigTerminationBehavior, getProcessArPath, getStartupConfigModeDependencies, getNumberOfRestartAttempts,
                              getStartupConfigTimeouts, getStartupConfigEnvVars, getStartupConfigOptions, getStartupConfigExecutionDependencies, getStartupConfigScheduling,
                              getStartupConfigLimits, getStartupConfigExecutionError.
                           4. Set expectations on the mockProvider for the following methods: 
                              CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId and AppendProcessWithId.
                           5. Call ConfigLoader::Configure method.
                           6. Assert the method result to be successful.
                               | Expected result:setRoleAsPHM method, implemented by Instance, is successfully executed via ConfigLoader::ConfigureProcessFCAffiliation
                                 (ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess -> ConfigLoader::ConfigureProcessFCAffiliation).
                           7. Check via logs that setRoleAsPHM method was called.

                        Expected logs::

                           - [CT_DEBUG] - Successfully Instance::setRoleAsPHM
 
                    1.7 does_dependency_exist method (InstanceIf_methods_called_from_ConfigLoader)
                                                
                        Input: real object used here is ConfigLoader. 
                        The method which trigger the call of the method under test is ConfigLoader::ConfigureProcessDependencies.

                        **Test steps**

                           1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader.
                           2. Initialize some helpful variables such as processConfig, ldrInstance, startupCfgName, startupConfigLimits, shortName 
                              and shortNames with appropriate values so that shortNames could be passed later to getModeGroupARPaths, getModeDeclarationsOfModeGroup, 
                              getProcessShortnames, getProcessConfig, getStartupConfigShortnamesOfProcess, getStartupConfigModeDependencies, getStartupConfigExecutionDependencies
                              and getStartupConfigLimits expect calls.
                           3. Set expectations on the mockConfigLoaderDriver for the following methods:
                              isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames, getProcessConfig
                              getStartupConfigShortnamesOfProcess, getStartupConfigTerminationBehavior, getProcessArPath, getStartupConfigModeDependencies, getNumberOfRestartAttempts,
                              getStartupConfigTimeouts, getStartupConfigEnvVars, getStartupConfigOptions, getStartupConfigExecutionDependencies, getStartupConfigScheduling,
                              getStartupConfigLimits, getStartupConfigExecutionError.
                           4. Set expectations on the mockProvider for the following methods: 
                              CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId and AppendProcessWithId.
                           5. Call ConfigLoader::Configure method.
                           6. Assert the method result to be successful.
                               | Expected result: does_dependency_exist method, implemented by Instance, is successfully executed via ConfigLoader::ConfigureProcessDependencies
                                 (ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::ConfigureProcessStartup -> ConfigLoader::ConfigureProcessDependencies).
                           7. Check via logs that does_dependency_exist method was called.

                        Expected logs::

                           - [CT_DEBUG] - Instance::does_dependency_exist returns false

                    1.8 add_dependency method failure case (InstanceIf_methods_called_from_ConfigLoader)
                                         
                        Input: real object used here is ConfigLoader. 
                        The method which trigger the call of the method under test is ConfigLoader::ConfigureProcessDependencies.

                        **Test steps**

                           1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader.
                           2. Initialize some helpful variables such as processConfig, ldrInstance, startupCfgName, startupConfigLimits, shortName 
                              and shortNames with appropriate values so that shortNames could be passed later to getModeGroupARPaths, getModeDeclarationsOfModeGroup, 
                              getProcessShortnames, getProcessConfig, getStartupConfigShortnamesOfProcess, getStartupConfigModeDependencies, getStartupConfigExecutionDependencies
                              and getStartupConfigLimits expect calls.
                           3. Set expectations on the mockConfigLoaderDriver for the following methods:
                              isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames, getProcessConfig
                              getStartupConfigShortnamesOfProcess, getStartupConfigTerminationBehavior, getProcessArPath, getStartupConfigModeDependencies, getNumberOfRestartAttempts,
                              getStartupConfigTimeouts, getStartupConfigEnvVars, getStartupConfigOptions, getStartupConfigExecutionDependencies, getStartupConfigScheduling,
                              getStartupConfigLimits, getStartupConfigExecutionError.
                           4. Set expectations on the mockProvider for the following methods: 
                              CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId and AppendProcessWithId.
                           5. Call ConfigLoader::Configure method.
                           6. Assert the method result to be successful.
                               | Expected result: add_dependency method, implemented by Instance, is successfully executed via ConfigLoader::ConfigureProcessDependencies
                                 (ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::ConfigureProcessStartup -> ConfigLoader::ConfigureProcessDependencies).
                           7. Check via logs that add_dependency method was called.

                        Expected logs::

                           - [CT_DEBUG] - Instance::add_dependency - dependency successfully added

                    1.9 AddToFunctionGroupState method (InstanceIf_methods_called_from_ConfigLoader)
                       
                        Input: real object used here is ConfigLoader.
                        The method which trigger the call of all the methods under test is ConfigLoader::ConfigureProcessStates.
                              
                        **Test steps**

                           1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader.
                           2. Initialize some helpful variables such as processConfig, ldrInstance, startupCfgName, startupConfigLimits, shortName 
                              and shortNames with appropriate values so that shortNames could be passed later to getModeGroupARPaths, getModeDeclarationsOfModeGroup, 
                              getProcessShortnames, getProcessConfig, getStartupConfigShortnamesOfProcess, getStartupConfigModeDependencies, getStartupConfigExecutionDependencies
                              and getStartupConfigLimits expect calls.
                           3. Set expectations on the mockConfigLoaderDriver for the following methods:
                              isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames, getProcessConfig
                              getStartupConfigShortnamesOfProcess, getStartupConfigTerminationBehavior, getProcessArPath, getStartupConfigModeDependencies, getNumberOfRestartAttempts,
                              getStartupConfigTimeouts, getStartupConfigEnvVars, getStartupConfigOptions, getStartupConfigExecutionDependencies, getStartupConfigScheduling,
                              getStartupConfigLimits, getStartupConfigExecutionError.
                           4. Set expectations on the mockProvider for the following methods: 
                              CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId and AppendProcessWithId.
                           5. Call ConfigLoader::Configure method.
                           6. Assert the method result to be successful.
                               | Expected result: AddToFunctionGroupState method, implemented by Instance, is successfully executed via ConfigLoader::ConfigureProcessStates
                                 (ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::ConfigureProcessStartup -> ConfigLoader::ConfigureProcessStates).
                           7. Check via logs that AddToFunctionGroupState method was called.

                        Expected logs::

                           - [CT_DEBUG] - Instance::AddToFunctionGroupState - successfully added             

                    1.10 IsAssignedMoreThanOneFg method (InstanceIf_methods_called_from_ConfigLoader)
                        
                        Input: real object used here is ConfigLoader.
                        The method which trigger the call of all the methods under test is ConfigLoader::ConfigureProcessStartup. 
                             
                        **Test steps**

                           1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader.
                           2. Initialize some helpful variables such as processConfig, ldrInstance, startupCfgName, startupConfigLimits, shortName 
                              and shortNames with appropriate values so that shortNames could be passed later to getModeGroupARPaths, getModeDeclarationsOfModeGroup, 
                              getProcessShortnames, getProcessConfig, getStartupConfigShortnamesOfProcess, getStartupConfigModeDependencies, getStartupConfigExecutionDependencies
                              and getStartupConfigLimits expect calls.
                           3. Set expectations on the mockConfigLoaderDriver for the following methods:
                              isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames, getProcessConfig
                              getStartupConfigShortnamesOfProcess, getStartupConfigTerminationBehavior, getProcessArPath, getStartupConfigModeDependencies, getNumberOfRestartAttempts,
                              getStartupConfigTimeouts, getStartupConfigEnvVars, getStartupConfigOptions, getStartupConfigExecutionDependencies, getStartupConfigScheduling,
                              getStartupConfigLimits, getStartupConfigExecutionError.
                           4. Set expectations on the mockProvider for the following methods: 
                              CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId and AppendProcessWithId.
                           5. Call ConfigLoader::Configure method.
                           6. Assert the method result to be successful.
                               | Expected result: IsAssignedMoreThanOneFg method, implemented by Instance, is successfully executed via ConfigLoader::ConfigureProcessStartup
                                 (ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::ConfigureProcessStartup).
                           7. Check via logs that IsAssignedMoreThanOneFg method was called.

                        Expected logs::

                           - [CT_DEBUG] - Instance::IsAssignedMoreThanOneFg successfully executed

                    1.11 setRoleAsSM method (setRoleAsSM)
                                       
                        Input: real object used here is ConfigLoader. Set STATE_MANAGEMENT value for processFCAffiliation.
                        The method which trigger the call of all the methods under test is ConfigLoader::ConfigureProcessFCAffiliation.
                                
                        **Test steps**

                           1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader.
                           2. Initialize some helpful variables such as processConfig, ldrInstance, startupCfgName, startupConfigLimits, shortName 
                              and shortNames with appropriate values so that shortNames could be passed later to getModeGroupARPaths, getModeDeclarationsOfModeGroup, 
                              getProcessShortnames, getProcessConfig, getStartupConfigShortnamesOfProcess, getStartupConfigModeDependencies, getStartupConfigExecutionDependencies
                              and getStartupConfigLimits expect calls.
                           3. Set expectations on the mockConfigLoaderDriver for the following methods:
                              isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames, getProcessConfig,
                              getStartupConfigShortnamesOfProcess, getStartupConfigTerminationBehavior, getProcessArPath, getStartupConfigModeDependencies.
                           4. Set expectations on the mockProvider for the following methods: 
                              CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId and AppendProcessWithId.
                           5. Call ConfigLoader::Configure method.
                           6. Assert the method result to be successful.
                               | Expected result: setRoleAsSM method, implemented by Instance, is successfully executed via ConfigLoader::ConfigureProcessFCAffiliation
                                 (ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess -> ConfigLoader::ConfigureProcessFCAffiliation).
                           7. Check via logs that method was called.

                        Expected logs::

                           - [CT_DEBUG] - Successfully Instance::setRoleAsSM

.. test-file:: LDR_CFGLDR_CT_report.xml
    :file: _ct/_test_reports/ct_reports/LDR_CFGLDR_CT_report.xml
    :id: LDR_CFGLDR_CT
    :auto_suites:
    :auto_cases: