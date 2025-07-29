SesReporter_CT
*********************
.. test_spec:: SesReporter_CT
    :id: TS_COMPONENT_SES_REPORTER
    :status: accepted
    :tests:  SC_EXM_SES_REPORTER
    :tags: test_interface

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components and between SupervisedEntity.
            The internal components are represented by real objects within the CT. Where possible other helper or dependency classes are mocked in order to facilitate the desired flow of the program for testing the proper interaction with interfaces.
            The interface methods, regardless of their implementation class, are called via real objects with the purpose of validating that the functional aspects of each component are working as expected.

            Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
            In the following test suite, real objects from the following components are integrated: SesReporter and TimeoutServer
            The GTest simulates a ApplicationLauncher that calls the SesReporter's interfaces because SesReporter component is used by ApplicationLauncher, 
            and calls reportCheckpoint via TimeoutServer

            The testing technique is based on:
                - GTest for running the tests and asserting the correct results.
                - Dummy library for phm-lib to set expectations on interfaces/objects.
                - CMake to ensure a correct inclusion/linking when creating the test target.

        **Test Preparation**

            The Component Tests are run via the script `test_CTs.py`. The tests are built and copied over to the QEMU machine. The test collection is broken in batches, then each batch is run.
            Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
            The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

        **Test suites**

            1. ISesReporter Interface
                
                Description:
                    For each method, there are test cases to cover the success case.
                    The ISesReporter interface methods are called via the TimeoutServer object.

                    **Test cases**


                        1.1 After calling SesReporter::enableNotification, SupervisedEntity::ReportCheckpoint is called every 400ms 

                            **Test steps**

                               1. Start the TimeoutServer, passing it the SesReporter object.
                               2. Verify that there is no call to SupervisedEntity::ReportCheckpoint.
                               3. Call SesReporter::enableNotification.
                               4. After a certain period of time has elapsed, verify that SupervisedEntity::ReportCheckpoint is called at least the expected number of times.
                               5. Call SesReporter::disableNotification.
                               6. Verify that calling SupervisedEntity::ReportCheckpoint stops.

                        1.2 After calling SesReporter::enableNotification, SupervisedEntity::ReportCheckpoint will continue to be called every 400ms, even if you call it again 

                            **Test steps**

                               1. Start the TimeoutServer, passing it the SesReporter object.
                               2. Verify that there is no call to SupervisedEntity::ReportCheckpoint.
                               3. Call SesReporter::enableNotification.
                               4. After a certain period of time has elapsed, verify that SupervisedEntity::ReportCheckpoint is called at least the expected number of times.
                               5. Call SesReporter::enableNotification again.
                               6. Verify that SupervisedEntity::ReportCheckpoint is still called.
                               7. Call SesReporter::disableNotification.
                               8. Verify that calling SupervisedEntity::ReportCheckpoint stops.

                        1.3 After calling SesReporter::disableNotification, SupervisedEntity::ReportCheckpoint will not be called even if you call it again

                            **Test steps**

                               1. Start the TimeoutServer, passing it the SesReporter object.
                               2. Verify that there is no call to SupervisedEntity::ReportCheckpoint.
                               3. Call SesReporter::enableNotification.
                               4. After a certain period of time has elapsed, verify that SupervisedEntity::ReportCheckpoint is called at least the expected number of times.
                               5. Call SesReporter::disableNotification.
                               6. Verify that calling SupervisedEntity::ReportCheckpoint stops.
                               7. Call SesReporter::disableNotification again.
                               8. Verify that the call to SupervisedEntity::ReportCheckpoint remains stopped.


.. test-file:: SesReporter_CT_report.xml
    :file: _ct/_test_reports/ct_reports/SesReporter_CT_report.xml
    :id: CT_SES_REPORTER
    :auto_suites:
    :auto_cases:
