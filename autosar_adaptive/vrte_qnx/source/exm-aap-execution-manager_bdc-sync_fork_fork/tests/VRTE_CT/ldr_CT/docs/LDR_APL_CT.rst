LDR_APL_CT
**********
.. test_spec:: LDR_APL_CT
    :id: TS_COMPONENT_LDR_APL
    :status: accepted
    :tests: SC_EXM_LDR, SC_EXM_APL, SC_EXM_LOG, SC_EXM_UTILS
    :tags: test_interface

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Preparation**

            The Component Tests are run via the script `test_CTs.py`. The tests are built and copied over to the QEMU machine. The test collection is broken in batches, then each batch is run.
            Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
            The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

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

        **Test suites**

            1. InstanceIf Interface

            Description:

            Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
            In the following test suite, a real ApplicationLauncher object is integrated, which will be used to trigger all the methods under test.
            A real ManifestFrontEnd object is also used to register and initialize dummy app instances.
            Further, mocked dependencies are included which ease the way to achieve the desired result.
            The Setup and Teardown methods of the test class contain initializations or different pre-/post-actions of each test.
                
                **Test steps**

                    1. Create a test fixture for the methods under test;
                    2. Set expectations on the mocked dependencies;
                    3. Initiate a method call (ApplicationLauncher.StartAppInst) which will (indirectly) trigger the methods under test;
                    4. Assert that the previous method call is successful and the expected logs are present in the test output.

                **Test cases**

                    1.1 init and IsAssignedMoreThanOneFg methods

                        Input: Register a dummy app instance and then another dummy app instance as a dependency
                        to the previous one, then add the dependency between the previously-created instances.
                        Finally, create the FuncGroup and the FuncGroupState (Startup).

                        **Test steps**

                            1. In the test fixture SetUp method, in order:
                                * Create an instance of the FlatBufferParser mock (unique_ptr);
                                * Create an instance of the ConfigGetter mock (unique_ptr);
                                * Expect that the following methods will be called when the MFE object is created:
                                  reloadConfiguration, isOperational, getMachineNode;
                                * Create an instance of the real ManifestFrontEnd (unique_ptr);
                                * Create an instance of the real ApplicationLauncher (unique_ptr);
                            2. Inside the test, create the ILoaderRegistrar reference object;
                            3. Register a dummy app instance and initialize it;
                                    | Expected result: instance->init and registerInstance both return 0 (success);
                            4. Register another dummy app instance as a dependency to the previous one and initialize it;
                                    | Expected result: dependency->init returns 0 (success);
                            5. Add the dependency between the previously-created instances;
                                    | Expected result: instance->add_dependency returns 0 (success);
                            6. Create a Dependency object which matches the dependency dummy app instance
                               (the Dependency object will be returned by an EXPECT_CALL of the mocked ConfigGetter later);
                            7. Call SetAppCurrentState on the MFE instance;
                                    | Expected result: Method returns StdReturnType::OK;
                            8. Create the FuncGroup and the FuncGroupState;
                                    | Expected result: FuncGroup_GetOrCreate returns a valid FuncGroupId;
                                      FuncGroupState_GetOrCreate returns a valid FuncGroupStateId;
                            9. Add the previously created dummy app instances to the created FuncGroupState;
                                    | Expected result: AddFuncGroupState and AddToFunctionGroupState method calls return 0 (success);
                            10. Set expectations on g_mockConfigGetter for the following methods to be called:
                                * GetAppInfo (expected to be called during ManifestFrontEnd::GetAppInfo);
                                * GetAppDependencies (expected to be called during ManifestFrontEnd::GetAppDependencies);
                                * GetAppResolvers (expected to be called during ManifestFrontEnd::GetAppResolvers);
                            11. Set expectations on mockTimeoutServer for certain methods to be called:
                                * GetNew (expected to be called during ApplicationLauncher::StartAppInst);
                            12. Call appLauncher->StartAppInst;
                                    | Expected result: Method returns StdReturnType::OK and the init and IsAssignedMoreThanOneFg methods, 
                                      implemented by Instance, are successfully executed.
                                      The log messages from below are expected to be present in the test output logs.
                            13. Assign nullptr to the g_mockFlatBufferParser, g_mockConfigGetter, manifestFrontEnd and appLauncher
                                unique_ptr instances in the test fixture TearDown method.

                        Expected logs::

                            - Instance::init successfully executed
                            - Instance::IsAssignedMoreThanOneFg successfully executed

.. test-file:: LDR_APL_CT_report.xml
    :file: _ct/_test_reports/ct_reports/LDR_APL_CT_report.xml
    :id: CT_LDR_APL
    :auto_suites:
    :auto_cases:
