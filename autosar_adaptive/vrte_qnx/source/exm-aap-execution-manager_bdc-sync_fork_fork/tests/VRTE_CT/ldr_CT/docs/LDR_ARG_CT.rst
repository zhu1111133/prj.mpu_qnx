LDR_ARG_CT
**********
.. test_spec:: LDR_ARG_CT
    :id: TS_COMPONENT_LDR_ARG
    :status: accepted
    :tests: SC_EXM_LDR, SC_EXM_LOG, SC_EXM_UTILS
    :tags: test_interface, test_equi_class, test_fault_inj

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
        
            Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
            In the following test suite, real objects from the following components are integrated: Loader and ManifestFrontEnd

            The testing technique is based on:

                - GTest for running the tests and asserting the correct results;
                - GMock for setting expectations on mock interfaces/objects;
                - CMake to ensure a correct inclusion/linking when creating the test target.

        **Test suites**

            1. Arguments Interface

            Description:
                The test class contains equivalence class test for the Arguments Interface.
                For each method, there are test cases to cover the fail case, and success case.
                The Arguments interface methods are called via the Instance or ManifestFrontEnd object.
                
                **Test Steps**

                    1. Create test fixtures for the methods under test;
                    2. Set expectations on the mock dependencies;
                    3. Initiate a call which will trigger the method under test;
                    4. Assert the method result to be successful.

                **Test cases**

                    1.1 add_argSuccessAndget_arg

                    **Test Steps**

                        1. Call `Instance::init` with valid instance name ('dummyAppInst') and instance installation path (/dummy/path) to call add_arg successfully
                            Expected result: The call returns 0;
                        2. Call `Instance::get_path`
                            Expected result: The call returns path set at step1 (/dummy/path);

                        Input: valid instance name and instance installation path.

                        Expected result: Instance::init method returns 0, Instance::get_path (calls get_arg) returns set path.

                    1.2 add_argFailwithInvalidPath

                    **Test Steps**

                        1. Call `Instance::init` with valid instance name ('dummyAppInst') and empty instance installation path to make add_arg fail
                            Expected result: The call returns -1;

                        Input: invalid instance name and instance installation path.

                        Expected result: Instance::init method returns -1.

                    1.3 clear_argSuccessAndget_arg

                    **Test Steps**

                        1. Add one argument (/dummy/path) to the instance and check if the argument is set;
                        2. Call `Instance::ClearStartupConfiguration` to call clear_arg;
                        3. Call `Instance::get_path`
                            Expected result: The call returns path set at step1 (/dummy/path);
                        
                        Input: Add one argument before calling clear_arg.

                        Expected result: Instance::get_path returns empty path.

.. test-file:: LDR_ARG_CT_report.xml
    :file: _ct/_test_reports/ct_reports/LDR_ARG_CT_report.xml
    :id: CT_LDR_ARG
    :auto_suites:
    :auto_cases:
