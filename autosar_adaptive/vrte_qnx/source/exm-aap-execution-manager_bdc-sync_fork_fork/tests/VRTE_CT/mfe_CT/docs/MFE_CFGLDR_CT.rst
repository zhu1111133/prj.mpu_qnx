MFE_CFGLDR_CT
*************
.. test_spec:: MFE_CFGLDR_CT
    :id: TS_COMPONENT_MFE_CFGLDR_CT
    :status: accepted
    :tests: SC_EXM_MFE, SC_EXM_CFGLDR, SC_EXM_LOG, SC_EXM_UTILS
    :tags: test_interface, test_fault_inj
       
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
                In the following test suite, real objects from the following components are integrated: ManifestFrontEnd and ConfigLoader. 
                Further, there are included mock dependencies which ease the way to achieve the desired result.
                In Setup and Teardown methods of the test class could be found initializations or different pre-actions/post-actions of the test.

            1. IFuncGroupData Interface

                **Test cases**

                    1.1 FuncGroup_GetOrCreate method (FuncGroupData_Interface_Methods)
  
                        Input: real objects used here are ManifestFrontEnd and ConfigLoader. 
                        The method which trigger the call of all the methods under test is ConfigLoader::Configure.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Initialize shortName and shortNames variables with some values so that shortNames could be passed later to 
                               getModeGroupARPaths and getModeDeclarationsOfModeGroup expect calls;
                            3. Set expectations on the mockConfigLoaderDriver for the following methods:
                               isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames.
                               For getModeDeclarationsOfModeGroup is expected two calls. One call from ConfigLoader::ConfigureFuncGroup which has shortNames
                               passed as parameter; the second call is from ConfigLoader::RemoveSurplusStates and it does not have shortNames passed as parameter.
                            4. Set expectations on the mockProvider for the following methods: 
                               CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId.
                            5. Call ConfigLoader::Configure method;
                            6. Assert the method result to be successful;
                                | Expected result: FuncGroup_GetOrCreate method, implemented by ManifestFrontEnd, is successfully executed via ConfigLoader::ConfigureFuncGroup.
                                  (ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup).
                            7. Check via logs that the FuncGroup_GetOrCreate method was called.

                        Expected logs::

                            - [CT_DEBUG] - FuncGroupData::FuncGroup_GetOrCreate NAME1

                    1.2 FuncGroupState_GetOrCreate method (FuncGroupData_Interface_Methods)
  
                        Input: real objects used here are ManifestFrontEnd and ConfigLoader. 
                        The method which trigger the call of all the methods under test is ConfigLoader::Configure.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Initialize shortName and shortNames variables with some values so that they could be passed later to 
                               getModeGroupARPaths and getModeDeclarationsOfModeGroup expect calls;
                            3. Set expectations on the mockConfigLoaderDriver for the following methods:
                               isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames.
                               For getModeDeclarationsOfModeGroup is expected two calls. One call from ConfigLoader::ConfigureFuncGroup which has shortNames
                               passed as parameter; the second call is from ConfigLoader::RemoveSurplusStates and it does not have shortNames passed as parameter.
                            4. Set expectations on the mockProvider for the following methods: 
                               CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId.
                            5. Call ConfigLoader::Configure method;
                            6. Assert the method result to be successful;
                                | Expected result: FuncGroupState_GetOrCreate method, implemented by ManifestFrontEnd, is successfully executed via ConfigLoader::ConfigureFuncGroupState.
                                  (ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup -> ConfigLoader::ConfigureFuncGroupState)
                            7. Check via logs that the FuncGroupState_GetOrCreate method was called.

                            Expected logs::

                                - CT_[DEBUG] - FuncGroupData::FuncGroupState_GetOrCreate NAME1

                    1.3 FuncGroup_Remove method (FuncGroupData_Interface_Methods)
  
                        Input: real objects used here are ManifestFrontEnd and ConfigLoader. 
                        The method which trigger the call of all the methods under test is ConfigLoader::Configure.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Initialize shortName and shortNames variables with some values so that they could be passed later to 
                               getModeGroupARPaths and getModeDeclarationsOfModeGroup expect calls;
                            3. Set expectations on the mockConfigLoaderDriver for the following methods:
                               isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames.
                               For getModeDeclarationsOfModeGroup is expected two calls. One call from ConfigLoader::ConfigureFuncGroup which has shortNames
                               passed as parameter; the second call is from ConfigLoader::RemoveSurplusStates and it does not have shortNames passed as parameter.
                            4. Set expectations on the mockProvider for the following methods: 
                               CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId.
                            5. Call ConfigLoader::Configure method twice;
                            6. Assert both of the methods to be successful;
                                | Expected result: FuncGroup_Remove method, implemented by ManifestFrontEnd, is successfully executed via ConfigLoader::ConfigureFuncGroups.
                                  (ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups).
                            7. Check via logs that the FuncGroup_Remove method was called.

                        Expected logs::

                            - [CT_DEBUG] - FuncGroupData::FuncGroup_Remove NAME1 removed

                    1.4 FuncGroupState_Remove method (FuncGroupData_Interface_Methods)
 
                        Input: real objects used here are ManifestFrontEnd and ConfigLoader. 
                        The method which trigger the call of all the methods under test is ConfigLoader::Configure.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Initialize shortName and shortNames variables with some values so that they could be passed later to 
                               getModeGroupARPaths and getModeDeclarationsOfModeGroup expect calls;
                            3. Set expectations on the mockConfigLoaderDriver for the following methods:
                               isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames.
                               For getModeDeclarationsOfModeGroup is expected two calls. One call from ConfigLoader::ConfigureFuncGroup which has shortNames
                               passed as parameter; the second call is from ConfigLoader::RemoveSurplusStates and it does not have shortNames passed as parameter.
                            4. Set expectations on the mockProvider for the following methods: 
                               CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId.
                            5. Call ConfigLoader::Configure method;
                            6. Assert the method result to be successful;
                                | Expected result: FuncGroupState_Remove method, implemented by ManifestFrontEnd, is successfully executed via ConfigLoader::RemoveSurplusStates.
                                  (ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::RemoveSurplusStates).
                            7. Check via logs that the FuncGroupState_Remove method was called.
 
                        Expected logs::

                            - [CT_DEBUG] - FuncGroupData::FuncGroupState_Remove NAME1

            2. IFunctionDependencies Interface

                **Test cases**

                    2.1 GetFullListOfApps method (GetFullListOfApps_GetAppInstanceByName)

                        Input: real objects used here are ManifestFrontEnd and ConfigLoader. 
                        The method which trigger the call of the method under test is ConfigLoader::Configure.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Register a dummy app named "dummyAppInst" instance by calling getNewInstance, calling init on the instance and calling registerInstance on reg;
                            3. Initialize shortName and shortNames variables with some values so that they could be passed later to 
                               getModeGroupARPaths and getModeDeclarationsOfModeGroup expect calls;
                            4. Set expectations on the mockConfigLoaderDriver for the following methods:
                               isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames.
                            5. Set expectations on the mockProvider for the following methods: 
                               CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId.
                            6. Call ConfigLoader::Configure method;
                            7. Assert the method result to be successful;
                                | Expected result: ConfigLoader::Configure method is called and it would trigger within its flow the call for
                                  ManifestFrontEnd::GetFullListOfApps (ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ManifestFrontEnd::GetFullListOfApps).
                                  This method is expected to return a full list of cnfigured applications - "dummyAppInst" in this case.
                            8. Check via logs that the component behaved as expected.

                        Expected logs::

                            - [CT_DEBUG] - ManifestFrontEnd::GetFullListOfApps successfully executed

                    2.2 GetAppInstanceByName method (GetFullListOfApps_GetAppInstanceByName)
 
                        Input: real objects used here are ManifestFrontEnd and ConfigLoader. 
                        The method which trigger the call of the method under test is ConfigLoader::Configure.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Register a dummy app named "dummyAppInst" instance by calling getNewInstance, calling init on the instance and calling registerInstance on reg;
                            3. Initialize shortName and shortNames variables with some values so that they could be passed later to 
                               getModeGroupARPaths and getModeDeclarationsOfModeGroup expect calls;
                            4. Set expectations on the mockConfigLoaderDriver for the following methods:
                               isOperational, getModeGroupARPaths, getModeDeclarationsOfModeGroup, getModeDeclarationArPath, getProcessShortnames.
                            5. Set expectations on the mockProvider for the following methods: 
                               CleanProcessDataBase, WriteProcessDataBase, AppendFuncGroupStateWithId.
                            6. Call ConfigLoader::Configure method;
                            7. Assert the method result to be successful;
                                | Expected result: ConfigLoader::Configure method is called and it would trigger within its flow the call for
                                  ManifestFrontEnd::GetAppInstanceByName (ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess 
                                  -> ManifestFrontEnd::GetAppInstanceByName). This method is expected to return an already created instance by its name - "dummyAppInst" in this case.
                            8. Check via logs that the component behaved as expected.

                        Expected logs::

                            - [CT_DEBUG] - ManifestFrontEnd::GetAppInstanceByName successfully executed

                    2.3 GetFlatcfgUtils method (GetFlatcfgUtils_GetProcessDataBaseProvider)
                        
                        Input: real objects used here are ManifestFrontEnd, ConfigLoader and Loader.
                        The method which trigger the call of the method under test is the constructor of Loader.

                        **Test steps**

                            1. Create an unique pointer of exm::config::Loader type;
                            2. Set expectations on the g_mockFlatBufferParser dependencies (related to ManifestFrontEnd constructor);
                            3. At unique pointer creation, the constructor of exm::config::Loader would throw no error.
                                | Expected result: The constructor of exm::config::Loader successfully calls ManifestFrontEnd::GetFlatcfgUtils
                                  with no errors.

                    2.4 GetProcessDataBaseProvider method (GetFlatcfgUtils_GetProcessDataBaseProvider)

                        Input: real objects used here are ManifestFrontEnd, ConfigLoader and Loader.
                        The method which trigger the call of the method under test is the constructor of Loader.

                        **Test steps**

                            1. Create an unique pointer of exm::config::Loader type;
                            2. Set expectations on the g_mockFlatBufferParser dependency (related to ManifestFrontEnd constructor);
                            3. At unique pointer's creation, the constructor of exm::config::Loader throws no error.
                                | Expected result: The constructor of exm::config::Loader successfully calls ManifestFrontEnd::GetProcessDataBaseProvider
                                  with no errors.

                    2.5 GetFuncGroupId method (GetFuncGroupId_GetFuncGroupStateId_AddFuncGroupState_unregisterInstance)
 
                        Input: real objects used here are ManifestFrontEnd and ConfigLoader. 
                        The method which trigger the call of the method under test is ConfigLoader::AddFuncGroupStatesToLoader.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Register a dummy app named "dummyAppInst" instance by calling getNewInstance, calling init on the instance and calling registerInstance on reg;
                            3. Initialize some variables helpful for the test - the types for them are: ShortName, FGDependency, FGDependencies;
                            4. Call FuncGroup_GetOrCreate and FuncGroupState_GetOrCreate from ManifestFrontEnd in order to have a relevant instance;
                            5. Set expectations on the mockConfigLoaderDriver dependency - only for getStartupConfigModeDependencies which would referee at deps variable;
                            6. Call ConfigLoader::AddFuncGroupStatesToLoader(dummyInstance, shortName, shortNames) method;
                            7. Assert the method result throws no errors;
                                | Expected result: ConfigLoader::AddFuncGroupStatesToLoader method is called and it would trigger within its flow the call for
                                  ManifestFrontEnd::GetFuncGroupId (ConfigLoader::AddFuncGroupStatesToLoader ->  ManifestFrontEnd::GetFuncGroupId). 
                                  This method is expected to return the Function Group Id.
                            8. Check via logs that the component behaved as expected and GetFuncGroupId was executed.

                        Expected logs::

                            - [CT_DEBUG] - FuncGroupData::GetFuncGroupId - returns existent funcGroup
 
                    2.6 GetFuncGroupStateId method (GetFuncGroupId_GetFuncGroupStateId_AddFuncGroupState_unregisterInstance)
 
                        Input: real objects used here are ManifestFrontEnd and ConfigLoader. 
                        The method which trigger the call of the method under test is ConfigLoader::AddFuncGroupStatesToLoader.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Register a dummy app named "dummyAppInst" instance by calling getNewInstance, calling init on the instance and calling registerInstance on reg;
                            3. Initialize some variables helpful for the test - the types for them are: ShortName, FGDependency, FGDependencies;
                            4. Call FuncGroup_GetOrCreate and FuncGroupState_GetOrCreate from ManifestFrontEnd in order to have a relevant instance;
                            5. Set expectations on the mockConfigLoaderDriver dependency - only for getStartupConfigModeDependencies which would referee at deps variable;
                            6. Call ConfigLoader::AddFuncGroupStatesToLoader(dummyInstance, shortName, shortNames) method;
                            7. Assert the method result throws no errors;
                                | Expected result: ConfigLoader::AddFuncGroupStatesToLoader method is called and it would trigger within its flow the call for
                                  ManifestFrontEnd::GetFuncGroupStateId (ConfigLoader::AddFuncGroupStatesToLoader ->  ManifestFrontEnd::GetFuncGroupStateId). 
                                  This method is expected to return the Function Group State Id.
                            8. Check via logs that the component behaved as expected and GetFuncGroupStateId was executed.

                        Expected logs::

                            - [CT_DEBUG] - FuncGroupData::GetFuncGroupStateId - returns existent funcGroupState

                    2.7 AddFuncGroupState method (GetFuncGroupId_GetFuncGroupStateId_AddFuncGroupState_unregisterInstance)
 
                        Input: real objects used here are ManifestFrontEnd and ConfigLoader. 
                        The method which trigger the call of the method under test is ConfigLoader::AddFuncGroupStatesToLoader.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Register a dummy app named "dummyAppInst" instance by calling getNewInstance, calling init on the instance and calling registerInstance on reg;
                            3. Initialize some variables helpful for the test - the types for them are: ShortName, FGDependency, FGDependencies;
                            4. Call FuncGroup_GetOrCreate and FuncGroupState_GetOrCreate from ManifestFrontEnd in order to have a relevant instance;
                            5. Set expectations on the mockConfigLoaderDriver dependency - only for getStartupConfigModeDependencies which would referee at deps variable;
                            6. Call ConfigLoader::AddFuncGroupStatesToLoader(dummyInstance, shortName, shortNames) method;
                            7. Assert the method result throws no errors;
                                | Expected result: ConfigLoader::AddFuncGroupStatesToLoader method is called and it would trigger within its flow the call for
                                  ManifestFrontEnd::AddFuncGroupState (ConfigLoader::AddFuncGroupStatesToLoader ->  ManifestFrontEnd::AddFuncGroupState). 
                                  This method is expected to return the Function Group State Id.
                            8. Check via logs that the component behaved as expected and AddFuncGroupState was executed.

                        Expected logs::

                            - [CT_DEBUG] - AddFuncGroupState() - Func Group State successfully added
 

                    2.8 unregisterInstance method (GetFuncGroupId_GetFuncGroupStateId_AddFuncGroupState_unregisterInstance)
 
                        Input: real objects used here are ManifestFrontEnd and ConfigLoader. 
                        The method which trigger the call of the method under test is ConfigLoader::ConfigureProcesses.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Register a dummy app named "dummyAppInst" instance by calling getNewInstance, calling init on the instance and calling registerInstance on reg;
                            3. Initialize some variables helpful for the test - the types for them are: ShortName, FGDependency, FGDependencies;
                            4. Call FuncGroup_GetOrCreate and FuncGroupState_GetOrCreate from ManifestFrontEnd in order to have a relevant instance;
                            5. Call InstanceIf::AddToFunctionGroupState in order to have the relation between funcGroupId, funcGroupStateId and instance;
                            6. Set expectations on the mockConfigLoaderDriver for getStartupConfigModeDependencies (which would referee at deps variable) and
                               getProcessShortnames.
                            7. Call ConfigLoader::AddFuncGroupStatesToLoader(dummyInstance, shortName, shortNames) method;
                            8. Call ConfigLoader::ConfigureProcesses() method;
                            9. Set expectations on the mockConfigLoaderDriver dependency - for getProcessShortnames;
                            10. Assert the method result throws no errors;
                                | Expected result: ConfigLoader::ConfigureProcesses method is called and it would trigger within its flow the call for
                                  ManifestFrontEnd::unregisterInstance (ConfigLoader::ConfigureProcesses ->  ManifestFrontEnd::unregisterInstance). 
                                  This method is expected to successfully unregister the previous created instance.
                            11. Check via logs that the component behaved as expected and unregisterInstance was executed.

                        Expected logs::

                            - Uninstalled Process

                    2.9 reloadregisterInstance method failure case (reloadregisterInstance_failed)
 
                        Input: real objects used here are ManifestFrontEnd and ConfigLoader. 
                        The method which trigger the call of the method under test is ConfigLoader::Configure.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Register a dummy app named "dummyAppInst" instance by calling getNewInstance, calling init on the instance and calling registerInstance on reg;
                            3. Initialize shortName and shortNames variables with some values so that they could be passed later to 
                               getModeGroupARPaths, getModeDeclarationsOfModeGroup and getProcessShortnames expect calls;
                            4. Initialize some variables helpful for the test - the types for them are: FGDependency, FGDependencies, ProcessConfig;
                            5. Set expectations on the mockConfigLoaderDriver and mockProvider dependencies;
                            6. Call ConfigLoader::Configure method;
                            7. Assert the method result to be errorneous;
                                | Expected result: ConfigLoader::Configure method is called and it would trigger within its flow the call for
                                  ManifestFrontEnd::reloadregisterInstance (ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess 
                                  -> ManifestFrontEnd::reloadregisterInstance). This method is expected to return an error.
                            8. Check via logs that the component behaved as expected and reloadregisterInstance was executed with failure.

                        Expected logs::

                            - [ERROR] - reloadregisterInstance() - clear_instance returned StdReturnType::GENERAL_ERROR
                    
                    2.10 GetListOfFuncGroupIds method (GetFuncGroupState_GetListOfFuncGroupStateIds_UnlinkApplicationsFromState)

                        Input: real objects used here are ManifestFrontEnd and ConfigLoader.
                        The method which trigger the call of all the methods under test is ConfigLoader::ConfigureFuncGroups.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Register a dummy app named "dummyAppInst" instance by calling getNewInstance, calling init on the instance and calling registerInstance on reg;
                            3. Initialize shortName, modeGroupARPaths and modeDeclarationsOfModeGroup variables with some values so that they could be passed later to 
                               getModeGroupARPaths and getModeDeclarationsOfModeGroup expect calls;
                            4. Set expectation on mockConfigLoaderDriver for methods:
                                * getModeGroupARPaths,
                                * getModeDeclarationsOfModeGroup,
                                * getModeDeclarationArPath,
                                * getModeDeclarationsOfModeGroup;
                            5. Set expectation on mockProvider for method AppendFuncGroupStateWithId;
                            6. Call ConfigLoader::ConfigureFuncGroups method;
                            7. Assert the method result to be errorneous;
                                | Expected result: ConfigLoader::ConfigureFuncGroups method is called and it would trigger within its flow the call for
                                  ManifestFrontEnd::GetListOfFuncGroupIds (ConfigLoader::ConfigureFuncGroups -> ManifestFrontEnd::GetListOfFuncGroupIds).
                            8. Check via logs that the component behaved as expected and GetListOfFuncGroupIds was executed successfully.    
                             
                        Expected logs::

                            - [CT_DEBUG] - FuncGroupData::GetListOfIds - successfully executed  

                    2.11 GetFuncGroup method (GetFuncGroupState_GetListOfFuncGroupStateIds_UnlinkApplicationsFromState)

                        Input: real objects used here are ManifestFrontEnd and ConfigLoader.
                        The method which trigger the call of all the methods under test is ConfigLoader::ConfigureFuncGroups.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Register a dummy app named "dummyAppInst" instance by calling getNewInstance, calling init on the instance and calling registerInstance on reg;
                            3. Initialize shortName, modeGroupARPaths and modeDeclarationsOfModeGroup variables with some values so that they could be passed later to 
                               getModeGroupARPaths and getModeDeclarationsOfModeGroup expect calls;
                            4. Set expectation on mockConfigLoaderDriver for methods:
                                * getModeGroupARPaths,
                                * getModeDeclarationsOfModeGroup,
                                * getModeDeclarationArPath,
                                * getModeDeclarationsOfModeGroup;
                            5. Set expectation on mockProvider for method AppendFuncGroupStateWithId;
                            6. Call ConfigLoader::ConfigureFuncGroups method;
                            7. Assert the method result to be errorneous;
                                | Expected result: ConfigLoader::ConfigureFuncGroups method is called and it would trigger within its flow the call for
                                  ManifestFrontEnd::GetFuncGroup (ConfigLoader::ConfigureFuncGroups -> ManifestFrontEnd::GetFuncGroup).
                            8. Check via logs that the component behaved as expected and GetFuncGroup was executed successfully.    
                        
                        Expected logs::

                            - [CT_DEBUG] - FuncGroupData::GetFuncGroup '/DummyFunctionGroups/DummyDefaultFG'

                    2.12 GetListOfFuncGroupStateIds method (GetFuncGroupState_GetListOfFuncGroupStateIds_UnlinkApplicationsFromState)

                        Input: real objects used here are ManifestFrontEnd and ConfigLoader.
                        The method which trigger the call of all the methods under test is ConfigLoader::ConfigureFuncGroups.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Register a dummy app named "dummyAppInst" instance by calling getNewInstance, calling init on the instance and calling registerInstance on reg;
                            3. Initialize shortName, modeGroupARPaths and modeDeclarationsOfModeGroup variables with some values so that they could be passed later to 
                               getModeGroupARPaths and getModeDeclarationsOfModeGroup expect calls;
                            4. Set expectation on mockConfigLoaderDriver for methods:
                                * getModeGroupARPaths,
                                * getModeDeclarationsOfModeGroup,
                                * getModeDeclarationArPath,
                                * getModeDeclarationsOfModeGroup;
                            5. Set expectation on mockProvider for method AppendFuncGroupStateWithId;
                            6. Call ConfigLoader::ConfigureFuncGroups method;
                            7. Assert the method result to be errorneous;
                                | Expected result: ConfigLoader::ConfigureFuncGroups method is called and it would trigger within its flow the call for
                                  ManifestFrontEnd::GetListOfFuncGroupStateIds (ConfigLoader::ConfigureFuncGroups -> ConfigLoader::RemoveSurplusStates -> ManifestFrontEnd::GetListOfFuncGroupStateIds).
                            8. Check via logs that the component behaved as expected and GetListOfFuncGroupStateIds was executed successfully.    
                             
                        Expected logs::

                            - [CT_DEBUG] - FuncGroupDefinition::GetListOfStateIDs              

                    2.13 GetFuncGroupState method (GetFuncGroupState_GetListOfFuncGroupStateIds_UnlinkApplicationsFromState)

                        Input: real objects used here are ManifestFrontEnd and ConfigLoader.
                        The method which trigger the call of all the methods under test is ConfigLoader::ConfigureFuncGroups.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Register a dummy app named "dummyAppInst" instance by calling getNewInstance, calling init on the instance and calling registerInstance on reg;
                            3. Initialize shortName, modeGroupARPaths and modeDeclarationsOfModeGroup variables with some values so that they could be passed later to 
                               getModeGroupARPaths and getModeDeclarationsOfModeGroup expect calls;
                            4. Set expectation on mockConfigLoaderDriver for methods:
                                * getModeGroupARPaths,
                                * getModeDeclarationsOfModeGroup,
                                * getModeDeclarationArPath,
                                * getModeDeclarationsOfModeGroup;
                            5. Set expectation on mockProvider for method AppendFuncGroupStateWithId;
                            6. Call ConfigLoader::ConfigureFuncGroups method;
                            7. Assert the method result to be errorneous;
                                | Expected result: ConfigLoader::ConfigureFuncGroups method is called and it would trigger within its flow the call for
                                  ManifestFrontEnd::GetFuncGroupState (ConfigLoader::ConfigureFuncGroups -> ConfigLoader::RemoveSurplusStates -> ManifestFrontEnd::GetFuncGroupState).
                            8. Check via logs that the component behaved as expected and GetFuncGroupState was executed successfully.    
                             
                        Expected logs::

                            - [CT_DEBUG] - FuncGroupData::GetFuncGroupState FuncGroupStateId = 0


                    2.14 UnlinkApplicationsFromState method (GetFuncGroupState_GetListOfFuncGroupStateIds_UnlinkApplicationsFromState)

                        Input: real objects used here are ManifestFrontEnd and ConfigLoader.
                        The method which trigger the call of all the methods under test is ConfigLoader::ConfigureFuncGroups.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Register a dummy app named "dummyAppInst" instance by calling getNewInstance, calling init on the instance and calling registerInstance on reg;
                            3. Initialize shortName, modeGroupARPaths and modeDeclarationsOfModeGroup variables with some values so that they could be passed later to 
                               getModeGroupARPaths and getModeDeclarationsOfModeGroup expect calls;
                            4. Set expectation on mockConfigLoaderDriver for methods:
                                * getModeGroupARPaths,
                                * getModeDeclarationsOfModeGroup,
                                * getModeDeclarationArPath,
                                * getModeDeclarationsOfModeGroup;
                            5. Set expectation on mockProvider for method AppendFuncGroupStateWithId;
                            6. Call ConfigLoader::ConfigureFuncGroups method;
                            7. Assert the method result to be errorneous;
                                | Expected result: ConfigLoader::ConfigureFuncGroups method is called and it would trigger within its flow the call for
                                  ManifestFrontEnd::UnlinkApplicationsFromState (ConfigLoader::ConfigureFuncGroups -> ConfigLoader::RemoveSurplusStates -> ManifestFrontEnd::UnlinkApplicationsFromState).
                            8. Check via logs that the component behaved as expected and UnlinkApplicationsFromState was executed successfully.  
                             
                        Expected logs::

                            - [CT_DEBUG] - ManifestFrontEnd::UnlinkApplicationsFromState - FuncGroupStateId = 1 
        

                    2.15 GetAppInstanceById method(GetAppInstanceById_reloadregisterInstance)

                        Input: real objects used here are ManifestFrontEnd and ConfigLoader.
                        The method which trigger the call of all the methods under test is ConfigLoader::ConfigureProcesses.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Register two dummy apps named "dummyAppInst" and "dummyAppInst2" instance by calling getNewInstance, calling init on the instance and calling registerInstance on reg and reg2;
                            3. Register two dummy FuncGroup "DummyFunctionGroups/DummyDefaultFG" and "/DummyFunctionGroups/DummyMachineFG";
                            4. Register one dummy FuncGroupState for the first FuncGroup: "/DummyFunctionGroups/DummyDefaultFG/DummyOn";
                            5. Register one dummy FuncGroupState for the second FuncGroup: "/DummyFunctionGroups/DummyMachineFG/"
                            6. Initialize shortName, processNames, startupCfgNames and processConfig variables with some values so that they could be passed later to 
                               getProcessShortnames, getProcessConfig and getStartupConfigShortnamesOfProcess expect calls;
                            7. Set expectation on mockConfigLoaderDriver for methods:
                                * getStartupConfigTerminationBehavior,
                                * getProcessArPath,
                                * getStartupConfigModeDependencies,
                                * getNumberOfRestartAttempts,
                                * getStartupConfigExecutionDependencies;
                            8. Set expectation on mockProvider for method AppendFuncGroupStateWithId;
                            9. Call ConfigLoader::ConfigureProcesses method;
                            10. Assert the method result to be errorneous;
                                | Expected result: ConfigLoader::ConfigureProcesses method is called and it would trigger within its flow the call for
                                  ManifestFrontEnd::GetAppInstanceById (ConfigLoader::ConfigureProcesses -> ManifestFrontEnd::GetAppInstanceById).
                            11. Check via logs that the component behaved as expected and GetAppInstanceById was executed successfully.  

                        Expected logs::

                            - [CT_DEBUG] - ManifestFrontEnd::GetAppInstanceById id = 0
                            - [CT_DEBUG] - ManifestFrontEnd::GetAppInstanceById id = 1

                    2.16 reloadregisterInstance method (GetAppInstanceById_reloadregisterInstance)

                        Input: real objects used here are ManifestFrontEnd and ConfigLoader.
                        The method which trigger the call of all the methods under test is ConfigLoader::ConfigureProcesses.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Register two dummy apps named "dummyAppInst" and "dummyAppInst2" instance by calling getNewInstance, calling init on the instance and calling registerInstance on reg and reg2;
                            3. Register two dummy FuncGroup "DummyFunctionGroups/DummyDefaultFG" and "/DummyFunctionGroups/DummyMachineFG";
                            4. Register one dummy FuncGroupState for the first FuncGroup: "/DummyFunctionGroups/DummyDefaultFG/DummyOn";
                            5. Register one dummy FuncGroupState for the second FuncGroup: "/DummyFunctionGroups/DummyMachineFG/"
                            6. Initialize shortName, processNames, startupCfgNames and processConfig variables with some values so that they could be passed later to 
                               getProcessShortnames, getProcessConfig and getStartupConfigShortnamesOfProcess expect calls;
                            7. Set expectation on mockConfigLoaderDriver for methods:
                                * getStartupConfigTerminationBehavior,
                                * getProcessArPath,
                                * getStartupConfigModeDependencies,
                                * getNumberOfRestartAttempts,
                                * getStartupConfigExecutionDependencies;
                            8. Set expectation on mockProvider for method AppendFuncGroupStateWithId;
                            9. Call ConfigLoader::ConfigureProcesses method;
                            10. Assert the method result to be errorneous;
                                | Expected result: ConfigLoader::ConfigureProcesses method is called and it would trigger within its flow the call for
                                  ManifestFrontEnd::reloadregisterInstance (ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess -> ManifestFrontEnd::reloadregisterInstance).
                            11. Check via logs that the component behaved as expected and reloadregisterInstance was executed successfully.  
                             
                        Expected logs::

                            - [CT_DEBUG] - ManifestFrontEnd::reloadregisterInstance successfully executed 

                    2.17 getNewInstance method (getNewInstance)

                        Input: real objects used here are ManifestFrontEnd and ConfigLoader.
                        The method which trigger the call of all the methods under test is ConfigLoader::CreateProcess.

                        **Test steps**

                            1. In SetUp method create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and configLoader;
                            2. Register a dummy app named "dummyAppInst" instance by calling getNewInstance, calling init on the instance and calling registerInstance on reg;
                            3. Initialize shortName, startupCfgName and processConfig variables with some values so that they could be passed later to 
                               getStartupConfigShortnamesOfProcess and getProcessConfig expect calls;
                            4. Set expectation on mockConfigLoaderDriver for methods: getStartupConfigTerminationBehavior and getProcessArPath;
                            5. Set expectation on mockProvider for method AppendFuncGroupStateWithId;
                            6. Call ConfigLoader::CreateProcess method;
                            7. Assert the method result to be errorneous;
                                | Expected result: ConfigLoader::CreateProcess method is called and it would trigger within its flow the call for
                                  ManifestFrontEnd::getNewInstance (ConfigLoader::CreateProcess -> ManifestFrontEnd::getNewInstance).
                            8. Check via logs that the component behaved as expected and CreateProcess was executed successfully.
                            
                        Expected logs::

                            - [CT_DEBUG] - ManifestFrontEnd::getNewInstance - return the instance successfully

            3. ILoaderRegistrar Interface

                Description:

                Certain methods from the ILoaderRegistrar interface are present with exactly the same signature and parameters in the
                IFunctionDependencies interface. Furthermore, these methods are called in ConfigLoader.cpp using a
                reference object of type exm::cfgldr::IFunctionDependencies&. As a result, these methods are
                tested when testing the IFunctionDependencies interface. The methods in question are:

                    * FuncGroup_GetOrCreate;
                    * FuncGroup_Remove;
                    * FuncGroupState_GetOrCreate;
                    * GetFuncGroupId;
                    * GetFuncGroupStateId;
                    * getNewInstance;
                    * registerInstance;
                    * unregisterInstance;
                    * reloadregisterInstance;
                    * GetAppInstanceByName;
                    * GetAppInstanceById;
                    * AddFuncGroupState.

                The GetAppInstanceById method is called from DependencyVerifier.cpp using a reference object of type
                exm::ldr::ILoaderRegistrar&, therefore it will also be tested in this suite, by calling
                DependencyVerifier::Verify and checking that the test output contains the expected logs.

                Another two methods from the ILoaderRegistrar interface are present with exactly the same signature and parameters
                in the IResourceGroupData interface. Furthermore, the method implementation is either directly called
                (using scope resolution operator ::, skipping the ILoaderRegistrar interface) or the method is never called by any
                other EXM/external component. These methods are tested when testing the IResourceGroupData interface.
                The methods in question are:

                    * ResourceGroup_GetOrCreate;
                    * ResourceGroup_SetBudget.

                Finally, this leaves two methods from the ILoaderRegistrar interface which still need to be tested
                (and will be tested in this suite):

                    * ResourceGroup_SetWindowSize;
                    * getFdGuard.

                **Test cases**

                    3.1 ResourceGroup_SetWindowSize method

                        Input: real ManifestFrontEnd instance is created.
                        ManifestFrontEnd::ResourceGroup_SetWindowSize is not currently called by any other EXM/external component,
                        therefore it is directly called within the test (minimal test).

                         **Test steps**

                            1. Directly call ResourceGroup_SetWindowSize on the manifestFrontEnd object;
                                | Expected result: The call returns StdReturnType::OK. ResourceGroup_SetWindowSize method,
                                  implemented by ManifestFrontEnd through ResourceGroupData, is successfully executed when called directly and will
                                  set the corresponding member variable related to the window size (ManifestFrontEnd::ResourceGroup_SetWindowSize ->
                                  ResourceGroupData::ResourceGroup_SetWindowSize). Following this, a call to ManifestFrontEnd::GetWindowSize
                                  is expected to return the same window size which was previously set.

                        Expected logs::

                            - [CT_DEBUG] - ResourceGroupData::ResourceGroup_SetWindowSize successfully executed

                    3.2 getFdGuard method

                        Input: real ManifestFrontEnd instance is created.
                        ManifestFrontEnd::getFdGuard is not currently called by any other EXM/external component,
                        therefore it is directly called within the test (minimal test).

                         **Test steps**

                            1. Directly call getFdGuard on the manifestFrontEnd object;
                                | Expected result: The call returns a reference to the same Mock_IMutex object which
                                  was used to create the real manifestFrontEnd object during test fixture construction.

                    3.3 GetAppInstanceById method

                        Input: real ManifestFrontEnd instance is created. Two dummy app instances are created and installed,
                        a regular one and another one which will serve as a dependency to the first.
                        A real DependencyVerifier object is created using the previously created ManifestFrontEnd instance.
                        DependencyVerifier::Verify is called, which will first call ManifestFrontEnd::GetAppInstanceById and then
                        will call DependencyVerifier::DependencyTraversal, which again calls ManifestFrontEnd::GetAppInstanceById.

                         **Test steps**

                            1. Create an exm::ldr::ILoaderRegistrar& object;
                            2. Register the first, regular dummy app instance and initialize it;
                            3. Register another dummy app instance, which serves as a dependency to the first, and initialize it;
                            4. Add the dependency between the previously-created instances;
                            5. Install both previously created dummy app instances;
                                | Expected result: Both installs are successful and return StdReturnType::OK.
                            6. Create a real DependencyVerifier object;
                            7. Call Verify on the DependencyVerifier object;
                                | Expected result: The call returns StdReturnType::OK. GetAppInstanceById method,
                                  implemented by ManifestFrontEnd, is successfully executed and the test output contains the expected logs
                                  (DependencyVerifier::Verify -> ManifestFrontEnd::GetAppInstanceById and
                                  DependencyVerifier::Verify -> DependencyVerifier::DependencyTraversal -> ManifestFrontEnd::GetAppInstanceById).

                        Expected logs::

                            - [CT_DEBUG] - ManifestFrontEnd::GetAppInstanceById id = 0
                            - [CT_DEBUG] - ManifestFrontEnd::GetAppInstanceById id = 1

.. test-file:: MFE_CFGLDR_CT_report.xml
    :file: _ct/_test_reports/ct_reports/MFE_CFGLDR_CT_report.xml
    :id: MFE_CFGLDR_CT
    :auto_suites:
    :auto_cases: