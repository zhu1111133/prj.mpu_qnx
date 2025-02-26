PDBC_CT
*******
.. test_spec:: PDBC_CT
    :id: TS_COMPONENT_PDBC
    :status: accepted
    :tests:  SC_EXM_PSC
    :tags: test_interface, test_equi_class

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components.
            The internal components are represented by real objects within the CT. Where possible other helper or dependency classes are mocked in order to facilitate the desired flow of the program for testing the proper interaction with interfaces.
            The interface methods, regardless of their implementation class, are called via real objects with the purpose of validating that the functional aspects of each component are working as expected.

            Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
            In the following test suite, real objects from the following component is integrated: ProcessDataBaseClient.
            The GTest simulates a PHM that calls the Process DataBase Client's interfaces because ProcessDataBaseClient component is used by PHM.

            The testing technique is based on:
                - GTest for running the tests and asserting the correct results;
                - GMock for setting expectations on mock interfaces/objects;
                - CMake to ensure a correct inclusion/linking when creating the test target.

        **Test Preparation**

            The Component Tests are run via the script `test_CTs.py`. The tests are built and copied over to the QEMU machine. The test collection is broken in batches, then each batch is run.
            Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
            The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

        **Test suites**

            1. IProcessDataBaseClient Interface
                
                Description:
                    The test class contains equivalence class test for the IProcessStateClient Interface.
                    The IProcessDataBaseClient interface methods are called via the ProcessDataBaseClient object  

                    **Test cases**


                        1.1 Init method success 

                            Input: a real object used here is ProcessDataBaseClient.

                            **Test steps**

                               1. Create a real ProcessDataBaseClient object;
                               2. Set expectations on mocks:
                                   * pipc_sa::shmem::MappedPtr<const exm::psc::UnrecoverableState> open,
                                   * pipc_sa::shmem::MappedPtr<const ProcessDatabase> open,
                                   * pipc_sa::shmem::MappedPtr<const ProcessDatabase> operatorArrow_,
                                    to be called;
                               3. Call Init on ProcessDataBaseClient;
                                 | Expected result: Init method has value.


                        1.2 GetFunctionGroupStateIdsByNames method success

                            Input: a real object used here is ProcessDataBaseClient.

                            **Test steps**

                                1. Create a real ProcessDataBaseClient object;
                                2. Set State for ProcessDatabase
                                   * state path: "xaap/func1"
                                   * state id: FIRST_VALID_ID
                                3. Set expectations on mocks:
                                   * pipc_sa::shmem::MappedPtr<const exm::psc::UnrecoverableState> open,
                                   * pipc_sa::shmem::MappedPtr<const ProcessDatabase> open,
                                   * pipc_sa::shmem::MappedPtr<const ProcessDatabase> operatorArrow_ returning ProcessDatabase prepared in 2,
                                    to be called;
                                4. Call Init on ProcessDataBaseClient;
                                  | Expected result: key="xaap/func1", value=FIRST_VALID_ID are set to m_FunctionGroupStateToIdMappings  
                                5. Call GetFunctionGroupStateIdsByNames on ProcessDataBaseClient;
                                  | Expected result: GetFunctionGroupStateIdsByNames method returns exm::FuncGroupStateId::FIRST_VALID_ID.


                        1.3 GetProcessIdsByNames method success

                            Input: a real object used here is ProcessDataBaseClient.

                            **Test steps**

                                1. Create a real ProcessDataBaseClient object;
                                2. Set Process for ProcessDatabase
                                   * state path: "xaap/proc1"
                                   * state id: FIRST_VALID_ID
                                3. Set expectations on mocks:
                                   * pipc_sa::shmem::MappedPtr<const exm::psc::UnrecoverableState> open,
                                   * pipc_sa::shmem::MappedPtr<const ProcessDatabase> open,
                                   * pipc_sa::shmem::MappedPtr<const ProcessDatabase> operatorArrow_ returning ProcessDatabase prepared in 2,
                                    to be called;
                                4. Call Init on ProcessDataBaseClient;
                                  | Expected result: key="xaap/proc1", value=FIRST_VALID_ID are set to m_ProcessToIdMappings  
                                5. Call GetProcessIdsByNames on ProcessDataBaseClient;
                                  | Expected result: GetProcessIdsByNames method returns exm::AppInstId::FIRST_VALID_ID.


                        1.4 GetIdByProcess method success

                            Input: a real object used here is ProcessDataBaseClient.

                            **Test steps**

                                1. Create a real ProcessDataBaseClient object;
                                2. Set Process for ProcessDatabase
                                   * state path: "xaap/proc1"
                                   * state id: FIRST_VALID_ID
                                3. Set expectations on mocks:
                                   * pipc_sa::shmem::MappedPtr<const exm::psc::UnrecoverableState> open,
                                   * pipc_sa::shmem::MappedPtr<const ProcessDatabase> open,
                                   * pipc_sa::shmem::MappedPtr<const ProcessDatabase> operatorArrow_ returning ProcessDatabase prepared in 2,
                                    to be called;
                                4. Call Init on ProcessDataBaseClient;
                                  | Expected result: key="xaap/proc1", value=FIRST_VALID_ID are set to m_ProcessToIdMappings  
                                5. Call GetIdByProcess on ProcessDataBaseClient;
                                  | Expected result: GetIdByProcess method returns exm::AppInstId::FIRST_VALID_ID.


.. test-file:: PDBC_CT_report.xml
    :file: _ct/_test_reports/ct_reports/PDBC_CT_report.xml
    :id: CT_PDBC
    :auto_suites:
    :auto_cases:
