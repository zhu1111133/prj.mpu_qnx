THCLT_CT
********
.. test_spec:: THCLT_CT
    :id: TS_COMPONENT_THCLT
    :status: accepted
    :tests:  SC_EXM_THCLT
    :tags: test_interface, test_equi_class

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components.
            The internal components are represented by real objects within the CT. Where possible other helper or dependency classes are mocked in order to facilitate the desired flow of the program for testing the proper interaction with interfaces.
            The interface methods, regardless of their implementation class, are called via real objects with the purpose of validating that the functional aspects of each component are working as expected.

            Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
            In the following test suite, a real object from the following component is integrated: ThreadClient
            The GTest calls ThreadClient interfaces directly because they are called by user app.

            The testing technique is based on:
                - GTest for running the tests and asserting the correct results;
                - GMock for setting expectations on mock interfaces/objects;
                - CMake to ensure a correct inclusion/linking when creating the test target.

        **Test Preparation**

            The Component Tests are run via the script `test_CTs.py`. The tests are built and copied over to the QEMU machine. The test collection is broken in batches, then each batch is run.
            Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
            The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

        **Test suites**

            1. Thread Interface
                
                Description:
                    The test class contains equivalence class test for the Thread Interface.
                    For each method, there are test cases to cover the success case.
                    The Thread interface methods are called directly by test script.

                    **Test cases**

                        1.1 assertion method success (ThreadSuccess) 

                            Input: real object used here is Thread.

                            **Test steps**

                               1. Set environment variable named EXM_PROC_THREAD_ATTRIBUTE_TestAttr0 with following value;
                                * namePrefix: threadName0,
                                * runmask: 3,
                                * priority: 1,
                                * stacksize: 512 and
                                * policy: SCHED_FIFO
                               2. Create a Thread object;
                               3. Call assertion
                                 | Expected result: assertion method returns StdReturnType::OK.

                        1.2 getThreadAttr method success (ThreadSuccess) 

                            Input: real object used here is Thread.

                            **Test steps**

                               1. Set environment variable named EXM_PROC_THREAD_ATTRIBUTE_TestAttr0 with following value;
                                * namePrefix: threadName0,
                                * runmask: 3,
                                * priority: 1,
                                * stacksize: 512 and
                                * policy: SCHED_FIFO
                               2. Create a Thread object;
                               3. Call getThreadAttr and check thread attributes
                                 | Expected result: getThreadAttr method returns valid ThreadAttr pointer and attributes includes set value.

                        1.3 getThreadName method success (ThreadSuccess) 

                            Input: real object used here is Thread.

                            **Test steps**

                               1. Set environment variable named EXM_PROC_THREAD_ATTRIBUTE_TestAttr0 with following value;
                                * namePrefix: threadName0,
                                * runmask: 3,
                                * priority: 1,
                                * stacksize: 512 and
                                * policy: SCHED_FIFO
                               2. Create a Thread object;
                               3. Call getThreadName
                                 | Expected result: getThreadName gets threadName0/MyThread.

                        1.4 join method success (ThreadSuccess) 

                            Input: real object used here is Thread.

                            **Test steps**

                               1. Set environment variable named EXM_PROC_THREAD_ATTRIBUTE_TestAttr0 with following value;
                                * namePrefix: threadName0,
                                * runmask: 3,
                                * priority: 1,
                                * stacksize: 512 and
                                * policy: SCHED_FIFO
                               2. Create a Thread object;
                               3. Call join
                                 | Expected result: join method returns StdReturnType::OK.


.. test-file:: THCLT_CT_report.xml
    :file: _ct/_test_reports/ct_reports/THCLT_CT_report.xml
    :id: CT_THCLT
    :auto_suites:
    :auto_cases:
