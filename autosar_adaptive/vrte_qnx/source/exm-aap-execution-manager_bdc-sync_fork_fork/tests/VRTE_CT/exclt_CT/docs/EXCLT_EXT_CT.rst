EXCLT_EXT_CT
************
.. test_spec:: EXCLT_EXT_CT
    :id: TS_COMPONENT_EXCLT_EXT
    :status: accepted
    :tests:  SC_EXM_EXCLT, SC_EXM_UTILS
    :tags: test_interface, test_equi_class, test_boundary, test_fault_inj

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components.
            The internal components are represented by real objects within the CT. Where possible other helper or dependency classes are mocked in order to facilitate the desired flow of the program for testing the proper interaction with interfaces.
            The interface methods, regardless of their implementation class, are called via real objects with the purpose of validating that the functional aspects of each component are working as expected.

            In the current CT, because the Execution Client component belongs to a library used by EXM clients, the GTest simulates an external process that calls the Execution Client's interfaces. 
            The testing technique is based on:

                - GTest for running the tests and asserting the correct results;
                - GMock for setting expectations on mock interfaces/objects;
                - CMake to ensure a correct inclusion/linking when creating the test target.

        **Test Preparation**

            The Component Tests are run via the script `test_CTs.py`. The tests are built and copied over to the QEMU machine. The test collection is broken in batches, then each batch is run.
            Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
            The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

        **Test suite**

            1. ExecutionClientExtImpl Interface
                
                Description:
                    The test class contains boundary and equivalence tests for the ExecutionClientExtImpl Interface.
                    Since all the interface methods are retrieving environment variables, the system call is mocked.
                    For each method, there are test cases to cover the null case, the expected case and when an environment variable is too large.
                    The ExecutionClientExtImpl interface methods are called via the ExecutionClientExtImpl real object, and the result verified.
        
                    **Test cases**

                        1.1 GetExecutableVersion method, environment variable value within expected bounds

                            Input: No input.

                            **Test steps**

                               1. Set environment variable EXECUTABLE_VERSION to "Mocked Executable Version Env".
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetExecutableVersion method returns the value of environment variable EXECUTABLE_VERSION: "Mocked Executable Version Env".

                        1.2 GetExecutableVersion method, empty or unset environment variable value

                            Input: No input.

                            **Test steps**

                               1. Set environment variable EXECUTABLE_VERSION to an empty string.
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetExecutableVersion method returns an empty string.

                        1.3 GetExecutableVersion method, environment variable value larger than bounds

                            Input: No input.

                            **Test steps**

                               1. Set environment variable EXECUTABLE_VERSION to 4MB on Linux (or _SC_ARG_MAX on QNX) worth of 'A' characters.
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetExecutableVersion method returns an empty string.

                        1.4 GetlogTraceDefaultLogLevel method, environment variable value within expected bounds

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACEDEFAULTLOGLEVEL to "Mocked Log Trace Default Level".
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetlogTraceDefaultLogLevel method returns the value of environment variable LOGTRACEDEFAULTLOGLEVEL: "Mocked Log Trace Default Level".

                        1.5 GetlogTraceDefaultLogLevel method, empty or unset environment variable value

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACEDEFAULTLOGLEVEL to an empty string.
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetlogTraceDefaultLogLevel method returns an empty string.

                        1.6 GetlogTraceDefaultLogLevel method, environment variable value larger than bounds

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACEDEFAULTLOGLEVEL to 4MB on Linux (or _SC_ARG_MAX on QNX) worth of 'A' characters.
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetlogTraceDefaultLogLevel method returns an empty string.

                        1.7 GetLogTraceFilePath method, environment variable value within expected bounds

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACEFILEPATH to "Mocked Log Trace File Path".
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetLogTraceFilePath method returns the value of environment variable LOGTRACEFILEPATH: "Mocked Log Trace File Path".

                        1.8 GetLogTraceFilePath method, empty or unset environment variable value

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACEFILEPATH to an empty string.
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetVersion method returns an empty string.

                        1.9 GetLogTraceFilePath method, environment variable value larger than bounds

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACEFILEPATH to 4MB on Linux (or _SC_ARG_MAX on QNX) worth of 'A' characters.
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetLogTraceFilePath method returns an empty string.

                        1.10 GetLogTraceFileSize method, environment variable value within expected bounds

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACEFILESIZE to "Mocked Log Trace File Size".
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetLogTraceFileSize method returns the value of environment variable LOGTRACEFILESIZE: "Mocked Log Trace File Size".

                        1.11 GetLogTraceFileSize method, empty or unset environment variable value

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACEFILESIZE to an empty string.
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetLogTraceFileSize method returns an empty string.

                        1.12 GetLogTraceFileSize method, environment variable value larger than bounds

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACEFILESIZE to 4MB on Linux (or _SC_ARG_MAX on QNX) worth of 'A' characters.
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetLogTraceFileSize method returns an empty string.

                        1.13 GetLogTraceLogMode method, environment variable value within expected bounds

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACELOGMODE to "Mocked Log Trace File Size".
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetLogTraceLogMode method returns the value of environment variable LOGTRACELOGMODE: "Mocked Log Trace Log Mode".

                        1.14 GetLogTraceLogMode method, empty or unset environment variable value

                            Input: No input.

                            **Test steps**

                                1. Set environment variable LOGTRACELOGMODE to an empty string.
                                2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetLogTraceLogMode method returns an empty string.

                        1.15 GetLogTraceLogMode method, environment variable value larger than bounds

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACELOGMODE to 4MB on Linux (or _SC_ARG_MAX on QNX) worth of 'A' characters.
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetLogTraceLogMode method returns an empty string.

                        1.16 GetLogTraceProcessDesc method, environment variable value within expected bounds

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACEPROCESSDESC to "Mocked Log Trace File Size".
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetLogTraceProcessDesc method returns the value of environment variable LOGTRACEPROCESSDESC: "Mocked Log Trace Process Description".

                        1.17 GetLogTraceProcessDesc method, empty or unset environment variable value

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACEPROCESSDESC to an empty string.
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetLogTraceProcessDesc method returns an empty string.

                        1.18 GetLogTraceProcessDesc method, environment variable value larger than bounds

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACEPROCESSDESC to 4MB on Linux (or _SC_ARG_MAX on QNX) worth of 'A' characters.
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetLogTraceProcessDesc method returns an empty string.

                        1.19 GetlogTraceProcessId method, environment variable value within expected bounds

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACEPROCESSID to "Mocked Log Trace File Size".
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetlogTraceProcessId method returns the value of environment variable LOGTRACEPROCESSID: "Mocked Log Trace Process Id".

                        1.20 GetlogTraceProcessId method, empty or unset environment variable value

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACEPROCESSID to an empty string.
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetlogTraceProcessId method returns an empty string.

                        1.21 GetlogTraceProcessId method, environment variable value larger than bounds

                            Input: No input.

                            **Test steps**

                               1. Set environment variable LOGTRACEPROCESSID to 4MB on Linux (or _SC_ARG_MAX on QNX) worth of 'A' characters.
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetlogTraceProcessId method returns an empty string.

                        1.22 GetProcessIdentifier method, environment variable value within expected bounds

                            Input: No input.

                            **Test steps**

                                1. Set environment variable PROCESSIDENTIFIER to "Mocked Log Trace File Size".
                                2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetProcessIdentifier method returns the value of environment variable PROCESSIDENTIFIER: "Mocked Log Trace Process Identifier".

                        1.23 GetProcessIdentifier method, empty or unset environment variable value

                            Input: No input.

                            **Test steps**

                               1. Set environment variable PROCESSIDENTIFIER to an empty string.
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetProcessIdentifier method returns an empty string.

                        1.24 GetProcessIdentifier method, environment variable value larger than bounds

                            Input: No input.

                            **Test steps**

                               1. Set environment variable PROCESSIDENTIFIER to 4MB on Linux (or _SC_ARG_MAX on QNX) worth of 'A' characters.
                               2. Call GetExecutableVersion on object under test.
                                 | Expected result: GetProcessIdentifier method returns an empty string.


.. test-file:: ExecutionClientExt_CT_report.xml
    :file: _ct/_test_reports/ct_reports/ExecutionClientExt_CT_report.xml
    :id: EXECUTION_CLIENT_EXT_CT
    :auto_suites:
    :auto_cases:                      
