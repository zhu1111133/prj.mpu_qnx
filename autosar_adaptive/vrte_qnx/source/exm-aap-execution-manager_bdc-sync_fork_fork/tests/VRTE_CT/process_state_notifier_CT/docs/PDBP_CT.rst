PDBP_CT
*******
.. test_spec:: PDBP_CT
    :id: TS_COMPONENT_PDBP
    :status: accepted
    :tests:  SC_EXM_PSN
    :tags: test_interface, test_equi_class

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components.
            The internal components are represented by real objects within the CT. Where possible other helper or dependency classes are mocked in order to facilitate the desired flow of the program for testing the proper interaction with interfaces.
            The interface methods, regardless of their implementation class, are called via real objects with the purpose of validating that the functional aspects of each component are working as expected.

            Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
            In the following test suite, real objects from the following component is integrated: ProcessDataBaseProvider and ConfigLoader.

            The testing technique is based on:
                - GTest for running the tests and asserting the correct results;
                - GMock for setting expectations on mock interfaces/objects;
                - CMake to ensure a correct inclusion/linking when creating the test target.

        **Test Preparation**

            The Component Tests are run via the script `test_CTs.py`. The tests are built and copied over to the QEMU machine. The test collection is broken in batches, then each batch is run.
            Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
            The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

        **Test suites**

            1. IProcessDataBaseProvider Interface
                
                Description:
                    The test class contains equivalence class test for the IProcessDataBaseProvider Interface.
                    The IProcessDataBaseProvider interface methods are called via the ConfigLoader object.
                    By calling ConfigLoader::Configure, all the methods of IProcessDataBaseProvider are called.

                    **Test cases**


                        1.1 Init, WriteProcessDataBase and CleanProcessDataBase method success 

                            Input: a real object used here is ProcessDataBaseProvider and ConfigLoader.
                            The method which trigger the call of the method under test is ConfigLoader::ConfigLoader and ConfigLoader::Configure

                            **Test steps**

                               1. Set an expectation on Mock_IConfigLoaderDriver for methods:
                                   * UnLoadConfiguration,
                                   * LoadConfiguration,
                                   to be called;
                               2. Set an expectation on Mock_MappedPtr for method create to be called;
                               3. Call ConfigLoader constructor to call ProcessDataBaseProvider::Init;
                               4. Set an expectation on Mock_IConfigLoaderDriver for methods:
                                   * getModeGroupARPaths
                                   * getModeDeclarationArPath
                                   * getModeDeclarationsOfModeGroup
                                   * getProcessShortnames
                                   * getProcessConfig
                                   * getStartupConfigShortnamesOfProcess
                                   to be called;
                               5. Set an expectation on Mock_IFunctionDependencies for methods:
                                   * FuncGroup_GetOrCreate
                                   * FuncGroupState_GetOrCreate
                                   * GetListOfFuncGroupIds
                                   * GetListOfFuncGroupStateIds
                                   * FuncGroupState_Remove
                                   * GetFullListOfApps
                                   * GetAppInstanceById
                                   * GetAppInstanceByName
                                   to be called;                                                               
                               6. Set State for ProcessDatabase
                                   * state path: "xaap/func1"
                                   * state id: FIRST_VALID_ID
                               7. Set an expectation on Mock_MappedPtr operatorArrow_ returning ProcessDatabase prepared in 3 to be called;
                               8. Call Configure on ConfigLoader;
                                 | Expected result: StdReturnType::OK.

                        Expected logs::

                            - [CT-DEBUG] - ProcessDataBaseProvider::Init successfully executed
                            - [CT-DEBUG] - ProcessDataBaseProvider::CleanProcessDataBase successfully executed
                            - [CT-DEBUG] - ProcessDataBaseProvider::WriteProcessDataBase successfully executed


                        1.2 AppendProcessWithId method success 

                            Input: a real object used here is ProcessDataBaseProvider and ConfigLoader.
                            The method which trigger the call of the method under test is ConfigLoader::CreateProcess

                            **Test steps**

                               1. Set an expectation on Mock_IConfigLoaderDriver for methods:
                                   * UnLoadConfiguration,
                                   * LoadConfiguration,
                                   to be called;
                               2. Set an expectation on Mock_MappedPtr for method create to be called;
                               3. Call ConfigLoader constructor;
                               4. Set an expectation on Mock_IConfigLoaderDriver for methods:
                                   * getProcessConfig
                                   * getStartupConfigShortnamesOfProcess
                                   * getStartupConfigTerminationBehavior
                                   * getProcessArPath
                                   to be called;
                               5. Set an expectation on Mock_IFunctionDependencies for methods:
                                   * GetAppInstanceByName
                                   * reloadregisterInstance
                                   * GetAppIDByName
                                   to be called;                                                               
                               6. Call CreateProcess on ConfigLoader;
                                 | Expected result: StdReturnType::OK.

                        Expected logs::

                            - [DEBUG]    - AppendProcessWithId: NAME 0


                        1.3 AppendFuncGroupStateWithId method success 

                            Input: a real object used here is ProcessDataBaseProvider and ConfigLoader.
                            The method which trigger the call of the method under test is ConfigLoader::ConfigureFuncGroupState

                            **Test steps**

                               1. Set an expectation on Mock_IConfigLoaderDriver for methods:
                                   * UnLoadConfiguration,
                                   * LoadConfiguration,
                                   to be called;
                               2. Set an expectation on Mock_MappedPtr for method create to be called;
                               3. Call ConfigLoader constructor;
                               4. Set an expectation on Mock_IConfigLoaderDriver for method getModeDeclarationArPath to be called;
                               5. Set an expectation on Mock_IFunctionDependencies for methods:
                                   * FuncGroupState_GetOrCreate
                                   * GetFuncGroup
                                   to be called;                                                               
                               6. Call ConfigureFuncGroupState on ConfigLoader;
                                 | Expected result: StdReturnType::OK.

                        Expected logs::

                            - [DEBUG]    - AppendFuncGroupStateWithId: NAME 1


.. test-file:: PDBP_CT_report.xml
    :file: _ct/_test_reports/ct_reports/PDBP_CT_report.xml
    :id: CT_PDBP
    :auto_suites:
    :auto_cases:
