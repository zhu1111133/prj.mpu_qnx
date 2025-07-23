CFGLDR_MFE_CT
*************
.. test_spec:: CFGLDR_MFE_CT
    :id: TS_COMPONENT_CFGLDR_MFE
    :status: accepted
    :tests: SC_EXM_CFGLDR, SC_EXM_LOG, SC_EXM_UTILS
    :tags: test_interface, test_equi_class

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components.
            The internal components are represented by real objects within the CT. Where possible other helper or dependency classes
            are mocked in order to facilitate the desired flow of the program for testing the proper interaction with interfaces.
            The interface methods, regardless of their implementation class, are called via real objects with the purpose of validating that the
            functional aspects of each component are working as expected.

            Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
            In the following test suite, real objects from the following components are integrated: ConfigLoader and ManifestFrontEnd

            The testing technique is based on:

                - GTest for running the tests and asserting the correct results;
                - GMock for setting expectations on mock interfaces/objects;
                - CMake to ensure a correct inclusion/linking when creating the test target.

        **Test Preparation**

            The Component Tests are run via the script `test_CTs.py`. The tests are built and copied over to the QEMU machine. The test collection is broken in batches, then each batch is run.
            Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
            The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

        **Test suites**

            1. ConfigGetter Interface

            Description:
                The test class contains equivalence class test for the ConfigGetter Interface.
                For each method, there are test cases to cover the success case.
                In the following test suite, real objects from the following components are integrated: ConfigLoader and ManifestFrontEnd. 
                Further, there are included mock dependencies which ease the way to achieve the desired result.

                **Test steps**

                    1. Create test fixtures for the methods under test;
                    2. Set expectations on the mock dependencies;
                    3. Initiate a call which will trigger the method under test;
                    4. Assert the method result to be successful.

                **Test cases**

                    1.1 GetAppDependencies method (GetAppDependenciesSuccess)

                        Input: real object used here is ConfigLoader and ManifestFrontEnd.
                        The method which trigger the call of the method under test is ManifestFrontEnd::GetAppDependencies. 

                        **Test steps**
                           1. Create ManifestFrontEnd object;
                             | Expected result: ManifestFrontEnd successfully created;
                           2. Create Instance and register it to ManifestFrontEnd by calling registerInstance;
                             | Expected result: ManifestFrontEnd::registerInstance call returns OK;
                           3. Set an expectation on mockProcess for methods `startupConfig`, `shortname` to be called;
                           4. Set an expectation on mockProcessStartupConfig for methods `shortName`, `executionDependency` to be called;
                           5. Set an expectation on mockProcessExecutionDependency for methods `targetProcess`, `stateName` to be called;
                           6. Initiate a call which will trigger the method under test: GetAppDependencies;
                              | Expected result: GetAppDependencies method returns StdReturnType::OK;

                        Expected logs::

                            - [CT-DEBUG] - ConfigGetter::GetAppDependencies successfully retrieved app dependencies for testProcess

                    1.2 GetAppResolvers method (GetAppResolversSuccess)

                        Input: real object used here is ConfigLoader and ManifestFrontEnd.
                        The method which trigger the call of the method under test is ManifestFrontEnd::GetAppResolvers. 

                        **Test steps**
                           1. Create ManifestFrontEnd object;
                             | Expected result: ManifestFrontEnd successfully created;
                           2. Create Instance and register it to ManifestFrontEnd by calling registerInstance;
                             | Expected result: ManifestFrontEnd::registerInstance call returns OK;
                           3. Set an expectation on mockFlatCfg for methods `load` to be called;
                           4. Set an expectation on mockExmEcuCfg for methods `ModeGroup`, `Process` to be called;
                           5. Set an expectation on mockModeGroup for methods `ruleContextKey` to be called;
                           6. Set an expectation on mockProcess for methods `shortName`, `startupConfig` to be called;
                           7. Set an expectation on mockProcessStartupConfig for methods `shortName`, `functionGroupStateDependency` to be called;
                           8. Set an expectation on mockProcessFunctionGroupStateDependency for methods `stateMachine`, `stateDeclaration` to be called;
                           9. Set an expectation on mockModeDeclaration for methods `autosarArPath`` to be called;
                           10. Initiate a call which will trigger the method under test: GetAppResolvers;
                              | Expected result: GetAppResolvers method returns StdReturnType::OK;

                        Expected logs::

                            - [CT-DEBUG] - ConfigGetter::GetAppResolvers successfully retrieved app resolvers for testProcess 

                    1.3 GetAppInfo method (GetAppInfoSuccess)

                        Input: real object used here is ConfigLoader and ManifestFrontEnd.
                        The method which trigger the call of the method under test is ManifestFrontEnd::GetAppInfo. 

                        **Test steps**
                           1. Create ManifestFrontEnd object;
                             | Expected result: ManifestFrontEnd successfully created;
                           2. Create Instance and register it to ManifestFrontEnd by calling registerInstance;
                             | Expected result: ManifestFrontEnd::registerInstance call returns OK;
                           3. Set an expectation on mockProcess for methods:
                               * `startupConfig`,
                               * `vrte_path`,
                               * `executable_name`,
                               * `executable_version`,
                               * `vrte_coremask`,
                               * `executable_reportingBehavior`,
                               * `functionClusterAffiliation`,
                               * `vrte_uid`,
                               * `vrte_gid`,
                               * `vrte_securityPolicyDetails`,
                               * `vrte_sgids`,
                               * `vrte_isSetUid`,
                               * `vrte_isSetGid`, and
                               * `numberOfRestartAttempts`
                               to be called;
                           4. Set an expectation on mockProcessSgid for methods `ruleContextKey`, `vrte_sgid` to be called;
                           5. Set an expectation on mockProcessStartupConfig for methods `terminationBehavior`, `executionError` to be called;
                           6. Initiate a call which will trigger the method under test: GetAppInfo;
                              | Expected result: GetAppInfo method returns StdReturnType::OK;

                        Expected logs::

                            - [CT-DEBUG] - ConfigGetter::GetAppInfo successfully retrieved app info for testProcess

                    1.4 GetStaticAttr method (GetStaticAttrSuccess)

                        Input: real object used here is ConfigLoader and ManifestFrontEnd.
                        The method which trigger the call of the method under test is ManifestFrontEnd::GetStaticAttr. 

                        **Test steps**
                           1. Create ManifestFrontEnd object;
                             | Expected result: ManifestFrontEnd successfully created;
                           2. Create Instance and register it to ManifestFrontEnd by calling registerInstance;
                             | Expected result: ManifestFrontEnd::registerInstance call returns OK;
                           3. Set an expectation on mockProcess for methods:
                               * `vrte_path`,
                               * `executable_name`,
                               * `executable_version`,
                               * `vrte_coremask`,
                               * `executable_reportingBehavior`,
                               * `functionClusterAffiliation`,
                               * `vrte_uid`,
                               * `vrte_gid`,
                               * `vrte_securityPolicyDetails`,
                               * `vrte_sgids`,
                               * `vrte_isSetUid`,
                               * `vrte_isSetGid` and
                               * `startupConfig`
                               to be called;
                           4. Set an expectation on mockProcessSgid for methods `ruleContextKey`, `vrte_sgid` to be called;
                           5. Set an expectation on mockProcessStartupConfig for methods:
                               * `shortName`, 
                               * `environmentVariable`,
                               * `processArgument`,
                               * `schedulingPriority`,
                               * `schedulingPolicy`,
                               * `heapUsage`,
                               * `systemMemoryUsage` and
                               * `resourceGroup`
                              to be called;
                           6. Set an expectation on mockEnvVar for methods `key`, `value` to be called;
                           7. Set an expectation on mockPorcArg for methods `argument` to be called;
                           8. Set an expectation on mockHeapUsage for methods `memoryConsumption` to be called;
                           9. Set an expectation on mockSysMemUsage for methods `memoryConsumption` to be called;
                           10. Set an expectation on mockResourceGroup for methods `memUsage`, `cpuUsage` to be called;
                           11. Initiate a call which will trigger the method under test: GetStaticAttr;
                              | Expected result: GetStaticAttr method returns StdReturnType::OK;

                        Expected logs::

                            - [CT-DEBUG] - ConfigGetter::GetStaticAttr successfully retrieved attributes for testProcess

                     1.5 GetEmProcessConfig method (GetEmProcessConfigSuccess)

                        Input: real object used here is ConfigLoader and ManifestFrontEnd.
                        The method which trigger the call of the method under test is ManifestFrontEnd::GetAppInfo. 

                        **Test steps**
                           1. Create ManifestFrontEnd object;
                             | Expected result: ManifestFrontEnd successfully created;
                           2. Create Instance and register it to ManifestFrontEnd by calling registerInstance;
                             | Expected result: ManifestFrontEnd::registerInstance call returns OK;
                           3. Set an expectation on mockFlatCfg for methods `load` to be called;
                           4. Set an expectation on mockExmEcuCfg for methods `Process`, `ModeGroup` to be called;
                           5. Set an expectation on mockProcess for methods `functionClusterAffiliation`, `shortName`, `gracefulTermination` to be called;
                           6. Set an expectation on mockModeGroup for methods `ruleContextKey` to be called;
                           7. Initiate a call which will trigger the method under test: GetGetEmProcessConfigAppInfo;
                              | Expected result: GetEmProcessConfig method returns StdReturnType::OK;

                        Expected logs::

                            - [CT-DEBUG] - ConfigGetter::GetEmProcessConfig successfully retrieved EM process config

.. test-file:: CFGLDR_MFE_CT_report.xml
    :file: _ct/_test_reports/ct_reports/CFGLDR_MFE_CT_report.xml
    :id: CT_CFGLDR_MFE
    :auto_suites:
    :auto_cases:
