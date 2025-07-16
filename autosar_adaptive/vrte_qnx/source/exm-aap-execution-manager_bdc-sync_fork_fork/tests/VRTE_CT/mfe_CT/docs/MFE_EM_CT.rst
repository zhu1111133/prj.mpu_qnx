MFE_EM_CT
*********
.. test_spec:: MFE_EM_CT
    :id: TS_COMPONENT_MFE
    :status: accepted
    :tests: SC_EXM_MFE, SC_EXM_EM_FULL, SC_EXM_BASE, SC_EXM_LOG, SC_EXM_UTILS
    :tags: test_interface, test_equi_class

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components.
            The internal components are represented by real objects within the CT. Where possible other helper or dependency classes
            are mocked in order to facilitate the desired flow of the program for testing the proper interaction with interfaces.
            The interface methods, regardless of their implementation class, are called via real objects with the purpose of validating
            that the functional aspects of each component are working as expected.
            The testing technique is based on:

                - GTest for running the tests and asserting the correct results;
                - GMock for setting expectations on mock interfaces/objects;
                - CMake to ensure a correct inclusion/linking when creating the test target.

        **Test Preparation**

            The Component Tests are run via the script `test_CTs.py`. The tests are built and copied over to the QEMU machine. The test collection is broken in batches, then each batch is run.
            Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
            The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

        **Test suites**

            Description:
            
                Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
                In the following test suite, real objects from the following components are integrated: DependencyVerifier and ExecutionManagerFull. Further, there are included mock dependencies (TimeoutServer and Timeout) which ease the way to achieve the desired result.

            1. DependencyVerifier Interface

                **Test cases**
 
                    1.1 Verify method 
 
                        Input: the real ExecutionManagerFull is used here.
                        The method which trigger the call of the method under test is ExecutionManagerFull::StartEMUserMode.

                        **Test steps**
    
                           1. Create test fixtures for the methods under test: DependencyVerifier::Verify();
                           2. Set expectations on the mock dependencies;
                           3. Initiate a call which will trigger the DependencyVerifier::Verify() method;
                           4. Assert the method result to be successful.
                           5. Check via logs that the component behaved as expected. 
                             | Expected result: DependencyVerifier::Verify() method is successfully executed and returns StdReturnType::OK 

                        Expected logs:

                            - [CT_DEBUG] - DependencyVerifier::Verify() - Succeeded: there are no circular dependencies

            2. IEarlyAppAccessor Interface

                **Test cases**
 
                    2.1 GetListOfAppByRole method

                        Input: the real ExecutionManagerFull is used here, along with its own real ManifestFrontEnd member object.

                        **Test steps**

                            1. Register a dummyAppInst with SM AppRole;
                            2. Create dummy Rx/Tx pipes and dummyAppRole (used for searching through all Instances);
                            3. Call ExecutionManagerFull::PipesForRole, which will call ManifestFrontEnd::GetListOfAppByRole.
                            4. When GetListOfAppByRole searches through all the Instances, it should find the previously registered dummyAppInst.
                            5. Check via logs that the component behaved as expected.
                             | Expected result: ManifestFrontEnd::GetListOfAppByRole method is successfully executed and returns StdReturnType::OK.

                        Expected logs::

                            - [CT_DEBUG] - ManifestFrontEnd::GetListOfAppByRole successfully executed
 
.. test-file:: MFE_EM_CT_report.xml
    :file: _ct/_test_reports/ct_reports/MFE_EM_CT_report.xml
    :id: MFE_EM_CT
    :auto_suites:
    :auto_cases:

