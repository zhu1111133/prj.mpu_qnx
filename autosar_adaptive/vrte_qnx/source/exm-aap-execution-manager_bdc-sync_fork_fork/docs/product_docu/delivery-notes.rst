##################
Delivery Notes EXM
##################

******
R24-08
******
- 8.2.2
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No

   - Documentation Status:
      - No

   - Minor
      - #75518: add safety option to conan recipe
      - #75518: update version requirements for googletest-vrte

- 8.2.1
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - #74728: Update the permissions of the UnrecoverableStateHolder

   - Documentation Status:
      - Partially Documented

   - Minor
      - #74701: Correct CTC annotations
      - #74956: Remove -Wl, -Map flags

- 8.2.0
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - #74279: Increase code coverage to 100%
      - #70131: [EXM] Improved Visiblity on UT Code Coverage Report
      - #72208: Run DHAT on StateClient and PSC Libraries
      - #72001: Setup to run valgrind and dhat in pipeline for heap allocation reporting;
      - #73509 [EXM] Update features documentation
      - #69904 [EXM] Fix and Enable prd_linux_UT
      - #73455: Resolves some QT TestSpec not getting Doc build
      - #72625: Binary test validating SWS_EM_02278 is incomplete doc
      - #72897: [EXM]  API Syntax tests need to be added
      - #73213: [EXM] CT Implementation for IProcessDataBaseProvider
      - #73214: [EXM] CT Implementation for IProcessStateNotifier
      - #72935: Remove the duplicate code in “ProcessDriver.cpp”
      - #72528: Reflect state machine verification results to DocAsCode (FuncGroupRequest::State)
      - #68017: [EXM] Split SWS Requirements to fulfill atomicity
      - #72924: Update known limitaions (TPS_MANI multiplicity update part)
      - #69350: [EXM] Update FMEA sheet for ASIL assesment findings
      - #70362: Remove make_unique(heap allocation) from SesReporter class
      - #68018: [EXM] SWS EXT Requirements title and description reworked

   - End User Impact
      - No Impact

   - Defect Fix
      - #72087: Fix to set the counter value of the jobContainer without issuing a transaction ID.
      - #73690 [EXM] Replacing ShortName with ArPath will significantly increase the instance size of ManifestFrontEnd
      - #73461: Fixing errors in Architecture Reports - Incomplete  Software Binary

   - Documentation Status:
      - detailed-design.rst
         https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-ExecutionManagement/exm-daemon/latest/deliverables/src/config_loader/docs/detailed-design.html
      - detailed-design.rst
         https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-ExecutionManagement/exm-daemon/latest/deliverables/src/function_group_accessor/docs/detailed-design.html
      - functional-group-manager.rst
         https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-ExecutionManagement/exm-daemon/latest/deliverables/src/function_group_manager/docs/functional-group-manager.html
      - detailed-design.rst
         https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-ExecutionManagement/exm-daemon/latest/deliverables/src/ldr/docs/detailed-design.html
      - detailed-design.rst
         https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-ExecutionManagement/exm-daemon/latest/deliverables/src/manifest_front_end/docs/detailed-design.html
      - sequence-diagrams.rst
         https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-ExecutionManagement/exm-daemon/latest/docs/architecture/diagrams/sequence-diagrams/sequence-diagrams.html

   - Minor
      - #67706: Add scripts analysis to tools_evaluation folder
      - #73785: Reduce risk of accessing the mfeObject after execManager is destroyed
      - #65762: Check/update configuration and integration documentation
      - #73262: [EXM] Fix BT regarding ExM failing to shutdown
      - #70043: Migrate to swe-aap-ext template v11.0.0
      - #65717: Introduce Overseer and try to fix some BTs
      - #73508: [EXM] Issues in Requirement Reports - Incomplete satisfied_by
      - #72981: [EXM] BT fails after QNX SDP/Update update

- 8.1.3
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - #73836: Commented out NoisyResource as it was crashing the process using EXM libraries.

   - Documentation Status:
      - Partially Documented

   - Minor
      - No new minor changes.

- 8.1.2
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - #73616: Introduce dummy ucms-ipc bin config file

   - Documentation Status:
      - Partially Documented

   - Minor
      - No new minor changes.

- 8.1.1
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #72896: Rework on validation rules
      - #68402: Add justification for remaining heap allocation
      - #68059: Rework EXM Execution Client library compilation
      - #68060: Rework EXM State Client library compilation

- 8.1.0
  - New features/QTs/UTs/CTs/SCA/SwArch/ASIL_B
      - #69510: External requirements log warnings (EXT_EM_RULE_00006, EXT_EM_RULE_00009, EXT_EM_RULE_00010)
      - #65715: Secure warning log reporting during startup
      - #71002: implement ConfigLoader CT
      - #70917: CTs for methods called in ConfigLoader
      - #70918: CTs for methods called in MFE/DependencyVerifier
      - #70937: CTs for EnvVars.hpp
      - #70938: CT for LoaderDependency.hpp
      - #70939: CT for StateMachine.hpp
      - #67998: Replace ara::core:String with exm::utils::PmrString which uses safe allocator
      - #70483: Fix SCA 0 Warnings - CHECKER_FOR_USE_NON_STEADY_CLOCK
      - #70321: Increase UT coverage to 100% for SchedulingParameters class
      - #71247: CTs for interaction with FG Client
      - #71246: CTs for interaction with FGM/EM
      - #69005: Reflect state machine verification results to DocAsCode
      - #70525: Fix VRTE-FS warnings, add UCM configuration for BTs
      - #60468: Update Documents for Alive supervision
      - #70923: Fix SCA 0 Warnings - AUTOSAR.10.1.1A
      - #49302: Fix SCA 0 warning - AUTOSAR C++14 A2-10-4
      - #66517: Fix SCA 0 Warnings - AUTOSAR C++14 A18-5-8 part 2/2
      - #69926: Increase coverage to 96% for ExecutionManagerBase class
      - #70482: Fix SCA 0 Warnings - CHECKER_FOR_THROW_OPERATOR
      - #68824: Fix SCA 0 Warnings - AUTOSAR C++14 A15-5-2
      - #70406: Implement catch processing when an exception is thrown from phm lib in checkpoint notification
      - #64887: Implement CT for Alive supervision
      - #71542: Fix SCA 0 Warnings - Rules increased in PI-II
      - #65507: If the state transition is requested immediately after the transition to undefined FGS, an error (kFailed) is returned
      - #68226: Replaced std types with PmrTypes with GlobalSafeMemoryPool in cfgldr
      - #71560: CTs for ExecutionManagerBase
      - #71561: Stabilize APL_APW_PRD_CT
      - #71622: CT implementation for ThreadClient
      - #72124: Fix SCA AUTOSAR12.1.1A for FlatBufferParser class
      - #72151: Changed to PmrTypes for swClusters member of FlatBufferParser class
      - #72095: CTs for IFuncGroup.hpp
      - #72906: CTs for IFuncGroupNotificator.hpp and log verification for AppInstanceController.hpp
      - #70408: Reflect state machine verification results to DocAsCode (FuncGroupJob::JobState)
      - #71999: Transition to UnrecoverableState when there is no binary of a process.
      - #71618: Reflect state machine verification results to DocAsCode (FuncGroupStateId)
      - #71541: Reflect state machine verification results to DocAsCode (apl::IOperation::Type)
      - #70410: Reflect state machine  verification results to DocAsCode (ldr::InstanceState)
      - #71630: Replace remaining ara::core::String
      - #72355: Correction of errors in BT test specifications
      - #71921: Update Design Decision (dependency check, process retry)
      - #71922: Update sequence diagram to distinguish asynchronous messages
      - #72285: Create a Test specification and Implement the QT with exceed MODE-DECLARATION ARPATH maximum length
      - #72286: Create a Test specification and Implement the QT with exceed PROCESS ARPATH maximum length
      - #63120: CT Implementation for ProcessStateClient
      - #72593: Modify the binary test for validating SWS_EM_02245

   - End User Impact
      - AliveSupervision requires ExM configuration. See "autosar_config_and_deployment.rst" for more information.
        You may also need to configure PHM. See the PHM documentation for details.

   - Defect Fix
      - #69860: Change sleep(1) to future::wait_for() in GetExecutionError
      - #70636: Change the timer from 100ms to 10ms so that the EXM responds immediately to events from the STM
      - #30232: Failure after posix_spawn() may lead to frozen children
      - #71272: ManifestFrontEnd::GetAppInfo and other Get APIs get wrong information when failed to get it from ConfigGetter
      - #71490: Modifying Signal Handling
      - #71242: Add processing to stop EXM logging at forked process
      - #71717: Fix fgclt_UT
      - #72042: Resources may not be released properly when a FuncGroupJob processes requests received by a StateClient
      - #71504: If the number of arguments exceeds the maximum value (20), an error is returned when starting the process
      - #71505: If the number of environment variables exceeds the maximum value (20), an error is returned when the process starts
      - #72075: Rejected initial FG state transition request due to "Already in state" for the first time
      - #71358: Data race in StateReporter - routine() & Cancel()
      - #72139: If multiple StartupConfigs are configured, only the front StartupConfig is retained in the instance
      - #71390: Data race in ApplicationWorkerRequest - Notify() & Start()
      - #71167: Data race in ApplicationWorker - Cancel() & routine()
      - #71717: Fix state client UTs
      - #72296: Fix em_full UTs
      - #71996: Data race in StateNotification - ReceiveAndNotify() & Start()
      - #71855: Data race in StateNotification - routine() & Cancel()
      - #71856: Data race in TimeoutServer - routine() & cancel()
      - #71857: Data race in UcmTriggerReceiver - routine() & TerminateUcmMsgQueue()
      - #70955: Enforce memory pool usage
      - #71854: Data race in FuncGroupController - routine() & Cancel()
      - #71271: Data race in ProcessDriverBase- routine() & cancel()
      - #71736: FATAL reported at process termination
      - #71858: Data race in ApplicationWorkerRequest - Notify() & ReserveIfPossible()
      - #72790: Eliminate duplicate IN_TRANSITION responses
      - #72880: Add UT for NoisyResource class

   - Documentation Status:
      - application-launcher.rst
      https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-ExecutionManagement/exm-daemon/latest/deliverables/src/app_launcher/docs/application-launcher.html
      - function-group-client.rst
      https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-ExecutionManagement/exm-daemon/latest/deliverables/src/function_group_client/docs/function-group-client.html
      - execution-manager-full-arch.rst
      https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-ExecutionManagement/exm-daemon/latest/deliverables/src/execution_manager_full/docs/execution-manager-full-arch.html
      - autosar_config_and_deployment.rst:
      https://dev.azure.com/bosch-denso-common/VRTE-ExecutionManagement/_git/exm-aap-execution-manager/pullrequest/41998?path=/docs/product_docu/configuration/autosar_config_and_deployment.rst
      - AUTOSAR_SWS_ExecutionManagement_Ext.rst
      https://dev.azure.com/bosch-denso-common/VRTE-ExecutionManagement/_git/exm-aap-execution-manager/pullrequest/41998?path=/docs/requirements/AUTOSAR_SWS_ExecutionManagement_Ext/AUTOSAR_SWS_ExecutionManagement_Ext.rst&_a=files
      - ses_reporter/docs
      https://dev.azure.com/bosch-denso-common/VRTE-ExecutionManagement/_git/exm-aap-execution-manager/pullrequest/41998?path=/deliverables/src/ses_reporter/docs&_a=files
      - Other documents(api_list.rst,features.rst,interaction.rst,dev_hints.rst) link are omitted due to character limit.
      - https://dev.azure.com/bosch-denso-common/VRTE-ExecutionManagement/_git/exm-aap-execution-manager/pullrequest/46531?path=/deliverables/src/execution_manager_base/docs/execution-manager-base.rst&version=GBdevelop-vrte&line=36&lineEnd=36&lineStartColumn=4&lineEndColumn=16&type=2&lineStyle=plain&_a=files&iteration=1&base=0
      - https://dev.azure.com/bosch-denso-common/VRTE-ExecutionManagement/_git/exm-aap-execution-manager/pullrequest/46531?path=/docs/requirements/AUTOSAR_SWS_ExecutionManagement_Ext/AUTOSAR_SWS_ExecutionManagement_Ext.rst&version=GBdevelop-vrte&line=622&lineEnd=622&lineStartColumn=3&lineEndColumn=5&type=2&lineStyle=plain&_a=files&iteration=1&base=0
      - https://dev.azure.com/bosch-denso-common/VRTE-ExecutionManagement/_git/exm-aap-execution-manager/pullrequest/46942?path=/deliverables/src/config_loader/docs/diagrams/ClassDiagram-config_loader.puml&version=GBfeature/azb-99999-trial_startup&line=50&lineEnd=51&lineStartColumn=1&lineEndColumn=1&type=1&lineStyle=plain&_a=files&iteration=1&base=0
      - https://dev.azure.com/bosch-denso-common/VRTE-ExecutionManagement/_git/exm-aap-execution-manager/pullrequest/46942?path=/tests/VRTE_CT/ldr_CT/docs/LDR_CFGLDR_CT.rst&version=GBfeature/azb-99999-trial_startup&line=220&lineEnd=221&lineStartColumn=1&lineEndColumn=1&type=1&lineStyle=plain&_a=files&iteration=1&base=0


   - Minor
      - #71203: Fix documentation generation and incomplete software binary archtecture report
      - #71520: Replaced ara::core types with PmrTypes which use a GlobalSafeMemoryPool for FuncGroupChecker class
      - #71397: Fix the Known Limitations formatting
      - #71203: Fix other architecture reports issues
      - #65760: Update API documentation with correct links to components
      - #69818: Increase MemoryPool sizes to 2MB based on the profiling results
      - #69818: Added tool to parse dhat output for heap allocation reporting
      - #71366: Update CT file header
      - #70977: Improve coverage of the utils folder
      - #72357: Correction of errors in Pipeline Doc
      - #72154: Move SWS_EM_EXT_100112 and SWS_EM_EXT_100170 to verified
      - #70977: Increase PipcChannel coverage to 100 percent
      - #72101: Remove useless cast
      - #72447: UT branch exclusion
      - #72658: Enhance Coverage comment to contain 2 digits after floating point
      - #71397: Add the SWS to the Detailed Description to the Incomplete Functionalities
      - #68014: Remove word shall in requirements
      - #72882: Workaround for 3 failing BTs with new QNX
      - #65429: Improve log messages for end user
      - #69799: Remove rules EXM_EM_RULE_00005 and EXM_EM_RULE_00006

- 8.0.8
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
       No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #47907: Update swe-aap to 10.2.0

- 8.0.7
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
       No new features.
   - End User Impact
      - No Impact
   - Defect Fix
      - No new defect fixes.
   - Documentation Status:
      - Partially Documented
   - Minor
      - #730077: Pin ucms-ipc to 4.4.1, version before 4.5.0

- 8.0.6
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
       No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #730077: Explicitly specified pipc_sa::utils::StringView for MappedPtr instances

- 8.0.5
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
       No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #72882: Moved failing BTs to xfail, will be fixed with defect 72981

- 8.0.4
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
       No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #72695: Update VariantDataPackageVersion to version 2.19.0

******
R24-06
******
- 8.0.3
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
       No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #71644: Increase code coverage and move back to verified one requirement

- 8.0.2
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
       No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #71644: Bump phm-lib version to 12

- 8.0.1
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
       No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #71311: Fix binary tests compilation and include missing header for exm-stateclient-lib package

- 8.0.0
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - #35199: Introducing Alive Supervision for exm-daemon
      - #61934: Public interfaces for FunctionGroup and FunctionGroupState classes have been changed to remove ctors and members with ara::core::String. All defined ctors for ExecutionErrorEvent have been removed.
      - #69672: Increase unit test coverage to 100% for the NumCores class
      - #69869: Increase code coverage for CallbackStateClient
      - #69881: Increase code coverage for StateClientImpl
      - #65756: Increase coverage for FuncGroupManager

   - End User Impact
      - No Impact

   - Defect Fix
      - #68233 - Fixed GlobalSafeMemoryPool initialization/deinitialization by splitting into different memory pools for exm-daemon, exm-stateclient-lib and exm-processstate-client-lib.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #70908: Cleanup of files

- 7.6.2
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #70579: Fix Execution Client library warnings

- 7.6.1
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #70297: Fix BT compilation issue

- 7.6.2
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #70579: Fix Execution Client library warnings

- 7.6.1
  - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #70297: Fix BT compilation issue

- 7.6.0
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - #68944: CT for ILoaderRegistrar.hpp
      - #64279: CT Implementation for ManifestFrontEnd
      - #63261: QT test implementation for verifying SWS_EM_EXT_239968 requirements
      - #69100: QT test for testing when the maximum number of Function Groups is exceeded
      - #69019, #69015: QT test for testing when exceeding longest length of arguments and environment variables
      - #69080: QT test to validate that the process can be started by setting the maximum number of strings in the process arguments and environment variables
      - #69008: QT test for exceeding limit of supplemental group id
      - #68309: QT test for the largest number of supplementary groups per process
      - #69234: QT test for exceeding the max number of security policy type name
      - #69101: QT test when the maximum number of process is exceeded
      - #68311, #68310: QT test for the largest number of secpol type name
      - #68914: QT test specification for exceed sgid max
      - #69079: QT test with longest argument and environment variables
      - #67915: UTs for increasing ProcessStateClient unit test coverage
      - #65676: Pytatoo 4 migration
      - #60469: FMEA resolution for verification/confirmation review
      - #68857: CT Implementation for ILoaderControl
      - #67423: "Permanent Limitations” now only shows restrictions according to the Process Work Instructions. Pure software implementation limits are now listed under "EXM limit values".
      - #68787: Fix SCA 0 Warnings - AUTOSAR C++14 M5-0-15
      - #69061: Fix SCA 0 Warnings - AUTOSAR.5.2.4A
      - #69006: CT implementation for Arguments interface
      - #49311: Fix SCA 0 Warnings - AUTOSAR C++14 A4-7-1
      - #68194: Adding extended requirements
      - #49318: Fix SCA 0 Warnings - CERT EXP34-C
      - #67452: To avoid dynamic memory allocation, ara::core::String logs were replaced with internal EXM MessageString which is a fixed size char array
      - #68064: CT implementation for IFuncGroupData
      - #68071: Improve the following SCA Warnings that increased in PI-I AUTOSAR C++14 A0-1-1, AUTOSAR C++14 A2-10-1, AUTOSAR C++14 A8-4-10,
                AUTOSAR C++14 M0-3-2, AUTOSAR C++14 M3-4-1, CERT STR50-CPP, AUTOSAR.12.1.1A-required, AUTOSAR.5.2.3A-required, AUTOSAR.5.0.4M-required
      - #68243: Improve UcmTriggerReceiver code coverage to 100%
      - #68842: CTs for IEarlyAppAccessor.hpp and IResourceGroupData.hpp
      - #68484: CT for IAppInstanceFuncGroupRegistration

   - End User Impact
      - No Impact

   - Defect Fix
      - #65031: Fix provided for using cfgldr::IConfigLoaderDriver::SHORTNAME_MAX_SIZE(128) for AR path does not match
      - #64661: Fix defect related to changes to local variables creates instability in QTs
      - #67252: Fix defect related State transition to "Unknown FG State" does not cause all running processes to stop

   - Documentation Status:
      - Partially Documented

   - Minor
      - #68450: Test Method Documentation - Test Environment & Test Preparation
      - #69855: Modify Document [exm_limit_values] Table
      - #69230: migration from flatc to vrte-fs, changed CMakeFile using flatc to vrte-fs -cpp
      - #65678: Fix Kirkstone compilation errors
      - #69358: Change status of SWS_EM_EXT_181013 to rejected
      - #69358: Change status of SWS_EM_01015 and SWS_EM_02279 to verified
      - #69358: Change status of 070081_ExM_scheduling_priority_QT and 080013_ExM_GetInitialMachineState_kFailed_QT to accepted
      - #68256: Bring back 090013 QT
      - #66040: Remove old CTs and clean documentation for new CTs
      - #65715: Implement configuration constraints warning logs after arxml processing

- 7.5.1
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - Update ``Promise`` header file used in StateClient_MockPromise_UT to the latest implementation
      - Pull in ``log-ecucfg-adaptor`` conan pkg as build dependency for test config generation with LOG DSL files

- 7.5.0
   - New features/QTs/UTs/CTs/SCA/SwArch/ASIL_B
      - #60349: Boundaries tests, documentation update for AppContainer_UT, ExecInstanceAttr_UT
      - #63109: CT Implementation for FunctionGroupClient
      - #68080: CT for IAppInstPropertiesAccessor.hpp
      - #68077: CT for IFuncGroupUniqueIdTranslator.hpp
      - #67407: MFE part1: Add CT for IFuncGroupStaticDataAccessor.hpp
      - #63116: CT Implementation for ManifestFrontEnd - part 1
      - #66618: Test specifications for verifying SWS_EM_EXT_239968 requirements (ARG, ENV) and maximum of FGS
      - #66621: Test specifications for verifying SWS_EM_EXT_239968 requirements (DEPENDENCY, RESOLVER)
      - #66619: Implement BT for verifying SWS_EM_EXT_239968 requirements (ARG, ENV) and maximum of FGS
      - #66622: Test specifications for verifying SWS_EM_EXT_239968 requirements (DEPENDENCY, RESOLVER)
      - #59732: Fix SCA 0 Warnings - AUTOSAR.5.0.4A

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #68201: Fix code to avoid LOCK_EVASION warning
      - #65584: Fix vrte-fs warnings for new version release
      - #60353: DetailedDesign Documentation Status Check and Update PR3

- 7.4.0
   - New features/QTs/UTs/CTs/SCA/SwArch/ASIL_B
      - #60353: DetailedDesign Documentation Status Check and Update
      - #42851: SCA 0 warning - Static object dynamic initialization
      - #65751: psn UT coverage increase
      - #67765: CT for State Client
      - #67433: Replace ara::core::String logs with MessageString
      - #65396: Configuration Validation Rule EXT_EM_RULE_00007 has been changed: EnterTimeOut must now be defined at Process level.
      - #60152: Added boundaries tests and updated the documentation for most of the UTs.
      - #66071: Provide implementation and test changes for UCMS package 4.x.y(replace std::string usage with ucm-provided strings using PMR allocators)
      - #63117: CT Implementation for ProcessDriver

   - End User Impact
      - A new software specification has been added (SWS_EM_EXT_239968).

   - Defect Fix
      - #66867: Modify a process with 19 ARGUMENTS to spawn

   - Documentation Status:
      - Partially Documented

   - Minor
      - #64914: All ara::core::Maps were replaced with PmrMap which uses GlobalMemoryPool with as size defined in EXM
      - #67958: UcmTriggerReceiver_UT sometimes gets stuck
      - #67605: Fix pipeline warnings
      - #66732: Adding extended requirements

- 7.3.0
   - New features/QTs/UTs/CTs/SCA/SwArch/ASIL_B
      - #46001: Implemented functional requirements for SWS_EM_EXT_239951
      - #60353: DetailedDesign Documentation Status Check and Update
      - #66822: Fix SCA 0 Warnings - AUTOSAR.13.5.2A
      - #66389: Implemeted the global memory pool from which polymorphic allocator can request memory
      - #66745: increase coverage for common.hpp and ProcessStateClientErrorCodes.hpp to 100%
      - #56137: CT Implementation for ExecutionClient
      - #63081: CT Implementation for ApplicationLauncher and ApplicationWorker

   - End User Impact
      - The impact on the end user is related to an issue where the unexpected termination error of a process during a state transition
      makes the state transition end with an error and the Function Group will be set to the Function Group State of 'Undefined FG state'.

   - Defect Fix
      - #64476: Ring buffer, pipc queue size are insufficient
      - #53564: When trying to launch many apps, failed to spawn process
      - #64363: Size of config::noOfSupportedApplicationInstances is insufficient
      - #62949: 070020_ExM_execution_states_QT sometimes fails on the pipeline
      - #64562: Incorrect processing when UNEXPECTED_TERMINATE occurs after kRunning was reported during state transition
      - #64894: Fix compilation warning in state_client_UT
      - #65069: Rename folders based on OS
      - #65816: stateClient API may fail with kCommunicationError immediately after STM startup
      - #65787: Number of max startupConfigurations per process do not match
      - #66623: Fix data race in TimeoutServer with next_free_timeout_object - CheckAllTimeouts() & GetNew()
      - #65789: Number of utils::MAX_FUNC_GROUP_STATE_PER_PROCESS(10) do not match
      - #66802: Fix data race in ApplicationInstance - GetState() & ChangeStateToRunning()

   - Documentation Status:
      - Partially Documented

   - Minor
      - #64624: Build system modification to generate a header file
      - #62256: Change the copyright text accordingly to Process Work Instructions
      - #57538: Unblock some BT of 090012_EXM_reload_fg_config_QT that were blocked by the fix by Defect fix 57355
      - #64624: Fix script header problem
      - #57263: improve 090030 QT
      - #60783: Update declaration of mock methods to reflect declaration of mocked functions
      - #66677: remove 090050_ExM_default_scheduling_config_QT from xfail list
      - #66866: remove xfail reason of 090050_ExM_default_scheduling_config_QT from xfailreason list since it is no more in xfail list
      - #66823: Fix traceability issues for binary tests
      - #67148: Documentation Updates for BTs / UTs part 1
      - #67221: Adding a new checkbox to the PR template for no new SCAs warning introduced

***************************
R24-04
***************************

- Summary of changes from user perspective
   - EXM version R24-04 introduces the new SCA SARIF output format, removes old and unused code (including old AR1911, AR20-11 versions),
   provides fixes for SCA warnings T.6.1, T.2.2, T.5.2, T.12.1, AUTOSAR.12.1.1A, AUTOSAR.8.5.0A and CERT EXP53-CPP and improves the code
   coverage for the folders process_state_notifier, prd_base, utils, app_launcher, function_group_manager, manifest_front_end, prd_qnx.
   The StateReporter class has received some improvements, the ProcessStateClient API unrecoverable state scenarios have been implemented
   and tested and the documentation has been updated as well.
   The defects being fixed with version 7.1.0 are regarding the StateClient callback being callable even when a process belonging
   to MachineFG::Startup terminates unexpectedly, reverting documentation regarding 2 software requirements that have previously been
   wrongly modified, aswell as increasing the sizes of exm::psc::ProcessDataBase::stateArray and the utils::MAX_FUNC_GROUP_PARALLEL_REQUEST
   and resolving the issue of StateClient's destructor occasionally getting stuck. Another defect being fixed in this release is a one
   where the handling of the socket from the FuncGroup class would not be properly handled.
   The minor improvements foresee the vrte-conan-base package being updated to version 1.8.1 and an internal script being created for
   analyzing the header files.

- 7.2.1
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - Modify run flow of UTs

- 7.2.0
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - #61677: Analyze files under deliverables/src/prd_base/src

   - End User Impact
      - No Impact

   - Defect Fix
      - #61080: Improve the handling of socket in FuncGroup component

   - Documentation Status:
      - Partially Documented

   - Minor
      - No new minors

- 7.1.0
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - #60426: Fix SCA 0 Warnings - AUTOSAR.12.1.1A (Incomplete data member construction)
      - #60430: Fix SCA 0 Warnings - AUTOSAR.8.5.0A
      - #60431: Fix SCA 0 Warnings - CERT EXP53-CPP
      - #36192: SCA Warnings T.6.1 - part 1(Maximum number of parameters)
      - #50038: SCA Warnings T.6.1 - part 2
      - #36241: SCA Warnings T.2.2
      - #36258: SCA Warnings T.5.2
      - #63544: SCA Warnings T.8.1
      - #48179: SCA Warnings T.12.1
      - #61681: Analyze files under deliverables/src/process_state_notifier/src for improving code coverage
      - #61676: Analyze files under deliverables/src/prd_base/inc/prd_base for improving code coverage
      - #61683: Analyze files under deliverables/src/utils/inc/utils for improving code coverage
      - #61663: Analyze files under deliverables/src/app_launcher/src for improving code coverage
      - #61672: Analyze files under deliverables/src/function_group_manager/src for improving code coverage
      - #61677: Analyze files under deliverables/src/manifest_front_end/src for improving code coverage
      - #61678: Analyze files under deliverables/src/prd_qnx/src for improving code coverage
      - #58873: Remove old and unused code form the repo
      - #60832: Activate new SCA SARIF output format
      - #59764: Test Implement for verifying SWS_EM_EXT_100171 requirements
      - #64161: Implement chanege for StateReporter Class
      - #53624: Impl. for SWS_EM_EXT_100113
      - #53623: ExM change to the unrecoverable state when there is no communication with State Management
      - #62181: Complete Doxygen documentation in header files
      - #60353: DetailedDesign Documentation Status Check and Update

   - End User Impact
      - No Impact

   - Defect Fix
      - #62319: The documents for SWS_EM_EXT_175215 and SWS_EM_EXT_175217 have reverted to the old specifications
      - #63257: Improved stateClient callback to be invoked upon unexpected termination of process belonging to MachineFG:Startup
      - #63483: size of exm::psc::ProcessDatabase::stateArray is insufficient
      - #62984: Hard Coded size of utils::MAX_FUNC_GROUP_PARALLEL_REQUEST(20) is insufficient
      - #65138: Resolving the issue of StateClient destructor gets stuck

   - Documentation Status:
      - Partially Documented

   - Minor
      - #63019: Internal development task to create a script used for analyzing header files
      - #59936: Update vrte-conan-base package version to 1.8.1
      - #59281: Scoped enums

- 7.0.0
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - #36192: SCA Warnings T.6.1 - part 1(Maximum number of parameters)
      - #36241: SCA Warnings T.2.2
      - #36258: SCA Warnings T.5.2
      - #50038: SCA Warnings T.6.1 - part 2
      - #63544: SCA Warnings T.8.1
      - #48179: SCA Warnings T.12.1
      - #60426: Fix SCA 0 Warnings - AUTOSAR.12.1.1A (Incomplete data member construction)
      - #60430: Fix SCA 0 Warnings - AUTOSAR.8.5.0A
      - #60431: Fix SCA 0 Warnings - CERT EXP53-CPP
      - #61681: Analyze files under deliverables/src/process_state_notifier/src
      - #59488: UT for ara_exec_execution_client code coverage
      - #50512: New implementation for the following: SWS_EM_EXT_100110, SWS_EM_EXT_100150, SWS_EM_EXT_100157, SWS_EM_EXT_100158, SWS_EM_EXT_100159, SWS_EM_EXT_100166, SWS_EM_EXT_100167, SWS_EM_EXT_100168, SWS_EM_EXT_100169
      - #61672: Analyze files under deliverables/src/function_group_controller/src
      - #61670: Analyze files under deliverables/src/function_group_client/src
      - #61667: Analyze files under execution_manager_base/src
      - #61673: Analyze files under deliverables/src/ldr/src
      - #60251: Test specifications for verifying SWS_EM_EXT_100171 requirements
      - #61664: Analyze files under deliverables/src/app_worker/src
      - #61666: Analyze files under deliverables/src/exclt/src
      - #61688: Analyze files under deliverables/src/fds/src
      - #59752: Fix SCA 0 Warnings - AUTOSAR C++14 M0-3-2

   - End User Impact
      - No Impact

   - Defect Fix
      - #62319: The documents for SWS_EM_EXT_175215 and SWS_EM_EXT_175217 have reverted to the old specifications
      - #62095: Insufficient resources allocated for funcGroupName and funcGroupStateName from PipcMessageSTM
      - #63428: If kRunning is reported twice, no further FGS transition requests can be made
      - #62903: requirements SWS_EM_02323 & SWS_EM_02326 are set to verified
      - #44073: Solving defect: Default value of EnterTimeout does not take effect
      - #63290: Semaphore segfault in unit test
      - #63155: TimeoutServer segfault in unit test

   - Documentation Status:
      - Partially Documented

   - Minor
      - #59936: Update vrte-conan-base package version to 1.8.1
      - #46325: Documentation update: AppLauncher, AppWorker
      - #61765: changes to the PR template
      - #64049: Segmentation fault occurs in fgclt_UT
      - #61687: Fix Release Docu findings
      - #60132: Migrate to vrte-fs 11.x.y version
      - #46345: Update documentation for state client
      - #48395: Added limits code docs
      - #59027: Updates in the documentation for process state notifier
      - #55020: Migrate to CodeCoverage 1.5.0 (precompiled hota lib)
      - #61915: Migrate the existing analysis document into DocsAsCode
      - #46343: Updates in the ProcessStateClient documentation

- 6.4.2
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #63424: Update the log severity in FuncGoupData

- 6.4.1
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #63268: Revert "Changed internal member from String to ara::core::Array for FunctionGroup and FunctionGroupState to avoid dynamic memory allocation"

- 6.4.0
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - #60429: Fix SCA 0 Warnings - CERT STR31-C
      - #60434: Fix SCA 0 Warnings - CERT STR50-CPP
      - #60243: Fix SCA 0 Warnings - CWE STRING_OVERFLOW
      - #60433: Fix SCA 0 Warnings - AUTOSAR C++14 A5-2-5
      - #59741: Fix SCA 0 Warnings - AUTOSAR C++14 A12-1-6
      - #59739: Fix SCA 0 Warnings - AUTOSAR C++14 A0-1-1
      - #59736: Fix SCA 0 Warnings - AUTOSAR C++14 M0-1-4
      - #61682: Analyze files under deliverables/src/thclt/src
      - #61680: Analyze files under deliverables/src/process_state_client/src
      - #61684: Analyze files under deliverables/src/utils/src
      - #59316: Enhanced code coverage for config_loader/src/FlatBufferParser.cpp
      - #62575: Enhanced code coverage for config_loader/src
      - #59740: Fix SCA 0 Warnings - AUTOSAR C++14 A0-1-3

   - End User Impact
      - No Impact

   - Defect Fix
      - #62672: Pointer should be checked before use
      - #55667: Fix warning 'missing braces around initializer'
      - #58674: Solving defect: exm-daemon doesn't know to make state transitions based on the AUTOSAR paths of function group state

   - Documentation Status:
      - Partially Documented

   - Minor
      - #60465: Test specifications for verifying SWS_EM_EXT_239961, SWS_EM_EXT_239962, SWS_EM_EXT_239964, SWS_EM_EXT_239965, SWS_EM_EXT_239966, SWS_EM_EXT_239967, requirements
      - #56643: Changed internal member from String to ara::core::Array for FunctionGroup and FunctionGroupState to avoid dynamic memory allocation
      - #62086: Update test specifications for verifying SWS_EM_EXT_239961, SWS_EM_EXT_239962, SWS_EM_EXT_239964, SWS_EM_EXT_239965, SWS_EM_EXT_239966, SWS_EM_EXT_239967, requirements

- 6.3.5
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #62443: Rename PUB_ARA_PHM_REPORT_CHECKPOINT to PUB_ARA_PHM_REPORT_CHECKPOINT_EXM

- 6.3.4
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - #59749: Fix SCA 0 Warnings - AUTOSAR C++14 A8-4-10
      - #61684: Increase code coverage of Time.cpp
      - #61679: Analyze files under deliverables/src/process_state_client/inc/exm/
      - #61512: Increase code coverage of IpcChannel.cpp
      - #61513: Increase code coverage of IpcClient.cpp
      - #61514: Increase code coverage of IpcServer.cpp
      - #61515: Increase code coverage of ResourceGroup.cpp
      - #61593: increase coded coverage of Credentials.hpp
      - #61674: Analyze files under deliverables/src/log_aralog/src
      - #59748: Fix SCA 0 Warnings - AUTOSAR C++14 A7-1-5
      - #59727: Fix SCA 0 Warnings - AUTOSAR C++14 A18-5-10, CERT MEM54-CPP
      - #59738: Fix SCA 0 Warnings - AUTOSAR.5.0.4M (Underlying signedness conversion)
      - #60428: Fix SCA 0 Warnings - AUTOSAR.1.1.1A
      - #59753: Fix SCA 0 Warnings - AUTOSAR C++14 M3-4-1
      - #59733: Fix SCA 0 Warnings - AUTOSAR.16.7.1A (Pragma usage)
      - #59742: Fix SCA 0 Warnings - AUTOSAR C++14 A15-3-4
      - #60427: Fix SCA 0 Warnings - AUTOSAR.5.0.6M
      - #59577: Enhanced code coverage for em_full

   - End User Impact
      - No Impact

   - Defect Fix
      - #61887: Use ASSERT_THROW to check exception

   - Documentation Status:
      - Partially Documented

   - Minor
      - #55020: Activate Coverity for EXM
      - #61842: Fix if statement inside PipcChannel class
      - #38838: Apply clang-format to the EXM code
      - #56378: Remove -Wno-XXX compiler options
      - #59819: Added new sequence diagram for an uninterrupted process stopping
      - #60776: No longer compile old QTs
      - #53764: Enable vrte_fs_cache on the pipeline
      - #53764: Improve QTs run time
      - #45988: Treat the case in the scripts when we don't have a available code coverage report in the artifacts
      - #45988: Compile all the QTs
      - #45988: Improve test reports for the XFAIL QTs
      - #55757: Adjust log levels and enhance logs descriptions, as well as adjust the corresponding QTs logs checks.
      - #55770: Added the vrte_fs tool as a dependency to the Conan recipe for execution client
      - #57220: Adding general supervision concept for EXM
      - #57220: Adding alive supervision concept, and preparing deadline and logical supervision chapters
      - #57219: Adding extended requirements and updating history
      - #57219: Tag requirements related to unrecoverable state, ProcessStateClient and Supervision
      - #57220: Adding new public interface for the PHM CheckpointReporter and new SwComponent Supervised Entities Reporter
      - #52724: Adjustments to ExecutionClientExt API (needed by several xAAP FCs) SWS_EM_EXT_100172, SWS_EM_EXT_100173, SWS_EM_EXT_100174

***************************
R24-01
***************************
- 6.3.3
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #60036: Check status of the Callback socket before using it

- 6.3.2
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - #54548: Implemented functional requirements for SWS_EM_EXT_184465
      - #58373: QT for SWS_EM_EXT_100170
      - #58743: Added Test of ExM_state_management_parallel_GetExecutionError_QT
      - #44257: CT update for Parallel SetState and GetExecutionError

   - End User Impact
      - No Impact

   - Defect Fix
      - #57355: Fix the UCM Trigger fails to reload modified configuration of FunctionGroup and fails with error
      - #59491: Fix the StM process failure during shutdown
      - #56919: Bad file descriptor error on QNX posix_spawn()

   - Documentation Status:
      - Partially Documented

   - Minor
      - #60036: Solving status of SWS_EM_EXT_100005
      - #57601: Preparing text for adding blacklist signals for SWS_EM_EXT_175215
      - #54749: Improvement of ProcessState diagram with timestamps for SWS_EM_EXT_100108
      - #58900: Additional sequence diagrams for system/process start created
      - #58217: Resolve coverage for SWS_EM_EXT_184469
      - #58445: Remove support for usernames and group name (SWS_EM_EXT_184463)
      - #59984: Comment some prd_base_UT tests and don't create PR comments

- 6.3.1
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - No new features.

   - End User Impact
      - No Impact

   - Defect Fix
      - No new defect fixes.

   - Documentation Status:
      - Partially Documented

   - Minor
      - #56166: Errors thrown by UCMS IPC server are now caught and logged in EXM.
      - #48279: Support gathering dsl files for flatcfg.
      - #44435: Obsolete requirements were mark as rejected.
      - #54760: Remove unnecessary test libs from the QTs.
      - #58864: Increased the code coverage of deliverables/src/exclt/src directory.
      - #57901: Test infrastructure updated for EXM to use Pytatoo 3.3 and ara-dev.

- 6.3.0
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - #55788: Fix SCA 0 warning - Single use pod variable (AUTOSAR.0.1.4M)
      - #57235: QT for SWS_EM_EXT_175205, SWS_EM_EXT_175206
      - #44436: Introduced the PiPC communication mechanism between ExM and StateClient, alongside with updating the UTs and the QTs for the new feature.

   - End User Impact
      - NO Impact

   - Defect Fix
      - #58170: A fix was made to NOT treat the self-terminating processes that ended as unexpected termination.
      - #57453: Fix for Misleading error messages for ProcessStateClientErrc
      - #58215: A workaround has be implemented for Defect 58215 to increase the time in which a process can change and report its state.
      - #49230: Resolve coverage for SWS_EM_EXT_090000

   - Documentation Status:
      - Partially Documented

   - Minor
      - #45468: Show the new number of SCA violations in the PRs
      - #57896: Removing GetExecutionError() from SWS_EM_EXT_100170
      - #57896: Adding design decision DD_EXM_STATE_CLIENT_PARALLEL_CALLS
      - #57896: Updating EXT_SWS updated requirements in history file
      - #49424: Adding link to security manual in EXM integration section
      - #55020: Adapt SWE Template 8.0.0 version
      - #54447: Update the blacklist and include in coverage the uncovered source files
      - #38838: Enforce code formatting with clang-format
      - #52391: Test specifications for verifying SWS_EM_EXT_100170, SWS_EM_EXT_100171 requirements

- 6.2.8
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - #51013: QT for SWS_EM_EXT_181279, SWS_EM_EXT_216683, SWS_EM_EXT_216685, SWS_EM_EXT_216686, SWS_EM_EXT_216687, SWS_EM_EXT_216688, SWS_EM_EXT_216889, SWS_EM_EXT_216690, SWS_EM_EXT_216691, SWS_EM_EXT_216692, SWS_EM_EXT_216693, SWS_EM_EXT_216694, SWS_EM_EXT_216695

   - End User Impact
      - NO Impact

   - Defect Fix
      - #49230: solving verification of SWS_EM_EXT_090000
      - #51889: fix the moment when exm-daemon sets the process in TERMINATING state

   - Documentation Status:
      - Partially Documented

   - Minor
      - #49424: make the ProcessDatabase to be open only in read mode from the client side
      - #49424: change the modes of ProcessState socket(240 -> 260) and Callback socket(default -> 660)
      - #53050: Added Test of ExM_sgid_configuration_QT
      - #55453: Update documentation for related functions in signal handling
      - #57607: Correcting VC_SWS_EM_EXT_184465 title
      - #57607: Improving readability of overview SwArch diagram and adding missing elements and links

- 6.2.7
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - #36180: fix sca warning M5-0-4 (underlying sign conversion)
      - #36233: fix sca warning M5-0-6
      - #49298: fix sca warning M3-4-1
      - #49310: fix sca warning A18-5-8
      - #49320: fix sca warning A6-5-1 part2
      - #53282: Implement shutdown signal management
      - #54297: Test specifications of signal_handling_QT
      - #55718: fix sca warning A7-1-6
      - #55789: SCA A1-1-1
      - #55790: SCA A12-7-1
      - #55796: fix sca warning A7-2-3
      - #55797: fix sca warning A12-1-1
      - #55799: AUTOSAR.9.5.1A Union object
      - #56795: SCA A8-5-0
      - #57285: SCA warning for char*/const char* 4.1.551
      - #49299: Fix SCA 0 warning - AUTOSAR C++14 A5-2-5, M5-0-16, CERT STR31-C,STR50-CPP
      - #53282: Implemented functional requirements for SWS_EM_EXT_175215, SWS_EM_EXT_175217, SWS_EM_EXT_175218
      - #55671: QT for SWS_EM_EXT_175215, SWS_EM_EXT_175217
      - #57229: Test specifications for verifying SWS_EM_EXT_175205, SWS_EM_EXT_175206 requirements

   - End User Impact
      - NO Impact

   - Defect Fix
      - #56888: fix the random kQueueStateCorrupt pipc error
      - #57603: don't try to catch the SIGSEGV and let the default behavior happen

   - Documentation Status:
      - Partially Documented

   - Minor
      - #55158: Added Impact Analysis for the epics listed in UserStory
      - #55165: Changed all the relevant requirements from QM to ASIL
      - #46104: Enhanced code coverage for config_loader
      - #53339: Update FMEA report during PI-4-2023
      - #55428: Employ mutex around ConfigGetter methods to ensure configuration data integrity
      - #55631: Remove problems highlighted when -pedantic compiler flag is used
      - #56250: Enhanced code coverage for execution_manager_base
      - #56831: Adding history of Constraints and Specification Items for r24-01
      - #56831: Adding new SWS_EM_EXT_239951
      - #56831: Update ProcessStateClient documentation with updated non functional requirements
      - #56850: Increase the retries for posix_spawn for QNX in the case of EBADF
      - #56888: Guard with mutex the insertion of a socket in the processes map
      - #56888: Rename the PHM socket to "ProcessState"
      - #56888: Update mode to 0240 of the files(shared memory) used by ProcessStateClient lib
      - #56888: Use only one socket fot communication with ExecClient lib
      - #56931: Enhanced code coverage for app_launcher
      - #57285: Eliminating sca error reports

- 6.2.6
   - Minor
      - #57093: Resolve build error brought on by core-types 3.0.0

- 6.2.5
   - Minor
      - #57093: Update core-types to version 3.0.0 and update swe-aap to 7.3.0

- Variants:
   - Supported variants so far: QNX and Linux, RCAR and x86


***************************
R23-10
***************************

- 6.2.4
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - Integrate updated UCMS-IPC package and update UcmTriggerReceiver interface to use new API/naming
      - Fix SCA 0 warning - AUTOSAR C++14 A0-1-3
      - Fix SCA 0 warning - AUTOSAR C++14 A12-7-1
      - Fix SCA 0 warning - AUTOSAR C++14 A6-5-1
      - Fix SCA 0 warning - AUTOSAR C++14 A8-4-10
      - Fix SCA 0 warning - AUTOSAR C++14 M5-0-15
      - Fix SCA 0 warning - AUTOSAR C++14 A1-1-1
      - Fix SCA 0 warning - AUTOSAR C++14 A0-1-1

   - End User Impact
      - NO Impact

   - Defect Fix
      - Defect from PWI #52247: ProcessStateClient - state INITIALIZING is not reliably send to PHM
      - Defect from PWI #53973: Incorrect timestamp for kRunning ProcessState
      - Employ a mutex lock around the regenerating of the internal maps to stop multiple threads crashing exmd

   - Documentation Status:
      - Partially Documented

   - Minor
      - Enhanced verification scope of QT for SWS_EM_01001
      - Added ThreadClient UT cases for semi-normal
      - Updating documentation for ThreadClient
      - Test specifications to verify SWS_EM_EXT_175215 and SWS_EM_EXT_175217 requirements

- 6.2.0
   - New features/QTs/UTs/SCA/SwArch/ASIL_B
      - Migrate ExecutionClient library to pipc
      - Fix SCA 0 warning - AUTOSAR C++14 A5-2-3
      - Documentation for EXM daemon scheduling configuration
      - Fix SCA 0 warning - AUTOSAR C++14 M0-1-9
      - Fix SCA 0 warning - CERT EXP53-CPP
      - Kept the GetExecutionError() call sequential
      - Fix SCA 0 warning - AUTOSAR C++14 M0-1-3
      - Fix SCA 0 warning - AUTOSAR C++14 A8-5-0
      - Implement of reload_fg_config_QT (SWS_EM_EXT_090001 still not verified - PWI 50439)
      - Fix SCA 0 warning - AUTOSAR C++14 A2-10-1
      - Added parallel GetExecutionError() call support
      - Added parallel SetState() call support, new QT to test the parallel calling of SetState()
      - QT for SWS_EM_EXT_184466, SWS_EM_EXT_184467, SWS_EM_EXT_184468

   - End User Impact
      - NO Impact

   - Defect Fix
      - Defect from PWI #50463: Compiler warnings: EXM-config

   - Documentation Status:
      - Partially Documented

   - Minor
      - remove old QT ExM_abilities_QT, since it is replaced by new QT 090030_EXM_QNX_security_policy_QT
      - Test specifications for verifying SWS_EM_EXT_184469 requirement
      - remove compiler flag -fPIC from sca_custom_config.yml
      - cleanup sca_custom_config.yml from deprecated entries
      - removing compiler flag fno-rtti
      - Rejecting :need:`SWS_EM_EXT_216684` and creating atomic ext_sws for handling default values (:need:`SWS_EM_EXT_216891`, :need:`SWS_EM_EXT_216892`, :need:`SWS_EM_EXT_216893`, :need:`SWS_EM_EXT_216894`, :need:`SWS_EM_EXT_216895`).
      - Adding :need:`SWS_EM_EXT_216690` and updating other ThreadClient extended requirements :need:`SWS_EM_EXT_216888` and :need:`SWS_EM_EXT_216889`
      - Adding history of extended constraints (also from previous releases)
      - Updating documentation for UID, GID and SGID
      - Rejecting :need:`SWS_EM_EXT_184461` and adding :need:`SWS_EM_EXT_184469`
      - Rejecting :need:`SWS_EM_EXT_184462`
      - Removing old BT ExM_uid_gid_QT since QT 090031_ExM_uid_gid_configuration_QT covers it completely
      - Rejecting :need:`SWS_EM_EXT_184460`, adding :need:`SWS_EM_EXT_184465` and :ref:`EXT_EM_RULE_00015<EXT_EM_RULE_00015>`
      - Documentation for uid and gid usage

- 6.2.3
   - Minor
      - Protect some places with mutexes and treat specially case of no new messages on ExecClient sockets

- 6.2.2
   - Minor
      - add documentation about the ProcessState lifecycle concept
      - adopt conan-lock on pipelines
      - Enhanced code coverage for ProcessDriverQNX
      - removing fexceptions compiler option (already set per default)
      - Enhanced code coverage for Utils
      - migrated to PyTatoo 3.1.2

- 6.2.1
   - Minor
      - fix prd_qnx_UT

- 6.1.3
   - Minor
      - hotfix: changed pipc dependency to 2.0.0


- Variants:
   - Supported variants so far: QNX and Linux, RCAR and x86

***************************
R23-08
***************************

- New features/QTs/UTs/SCA/SwArch/ASIL_B
   - EXM 6.1.2
      - QT for SWS_EM_EXT_175212 (verified). QNX security policy usage working and tested.
      - new PWI 51277 created for SWS_EM_02323 and SWS_EM_02326
   - EXM 6.1.1
      - QT for SWS_EM_EXT_184464 (SWS_EM_EXT_175212 still under research - see known limitations)
      - Enhanced code coverage for psn
      - Fix SCA 0 warning - AUTOSAR C++14 M3-4-1
      - Fix SCA 0 warning - AUTOSAR C++14 A12-1-2
      - Fix SCA 0 warning - AUTOSAR C++14 A15-5-3
      - Fix SCA 0 warning - AUTOSAR C++14 A15-5-2
      - Fix SCA 0 warning - AUTOSAR C++14 A15-3-3
   - EXM 6.1.0
      - Fix SCA 0 warning - AUTOSAR C++14 M0-1-8
      - Fix SCA 0 warning AUTOSAR A0.1.1
      - Fix SCA 0 warning - AUTOSAR C++14 A0-1-3
      - Fix SCA 0 warning - AUTOSAR C++14 A8-4-10
      - Fix SCA 0 warning - AUTOSAR C++14 M0-1-1
      - Fix SCA 0 warning - AUTOSAR C++14 A7-1-5
      - Fix SCA 0 warning - AUTOSAR C++14 A0-1-3
      - Fix SCA 0 warning A1-1-1
      - Fix SCA 0 warning AUTOSAR 15.0.15M part2
      - Fix AUTOSAR C++14 ARR38-C, CTR52-CPP
      - Fix SCA 0 warning A12-7-1
      - Enhanced code coverage for fgctrl
      - Enhanced code coverage for utils
      - Enhanced code coverage for manifestFrontEnd
      - Enhanced code coverage for em_base
      - fix sca warning M5-0-15
      - Enhanced code coverage for fgclt
      - Implement of reload_process_config QT (no verified SWSs so far)
      - Fix AUTOSAR 12.1.1(Incomplete data member construction)
   - EXM 6.0.7
      - Enhanced code coverage for Thread Client
   - EXM 6.0.6
      - QT for SWS_EM_EXT_175211, SWS_EM_EXT_184460, SWS_EM_02254
   - EXM 6.0.5
      - Fix AUTOSAR 3.3.2A (Static object dynamic initialization)
      - Enhanced code coverage for fgm (global status 83%/85%)
      - Fix AUTOSAR 15.2.1A (Potentially throwing static initialization)
   - EXM 6.0.4
      - bugfix for AUTOSAR.8.4.1A-required, CERT-CPP.DCL.50(SCA Ellipsis Warnings for Log)
   - EXM 6.0.3
      - bugfix for AUTOSAR.8.4.1A-required, CERT-CPP.DCL.50(SCA Ellipsis Warnings for Log)
   - EXM 6.0.2
      - Fix AUTOSAR.8.4.1A-required, CERT-CPP.DCL.50(SCA Ellipsis Warnings for Log)
      - Enhanced code coverage for ProcessDriverQNX
      - Update PHM-EXM requirements
      - Enhanced code coverage for ldr
   - EXM 6.0.1
      - Migration to p-ipc for the process_state_client and process_state_notifier
   - EXM 6.0.0
      - Enhanced code coverage for ExecutionManagerFull
      - Fix AUTOSAR 0.1.4M(Single use pod variable)
      - Enhanced code coverage for ProcessDriverBase
      - Enhanced code coverage for ProcessStateClient
   - EXM 5.0.12
      - Fix AUTOSAR 5.0.4A(Pointer arithmetic with non final)
      - Fix AUTOSAR 7.1.6A(Typedef)
      - Fix AUTOSAR 7.2.3A( Unscoped enum)
      - Fix AUTOSAR 9.5.1A(Union object)
      - Fix AUTOSAR 8.4.2M(Parameter name match)
      - New PWI #47137 affecting ProcessStateClient and ASIL_B target
      - New/update Sequence diagrams for FGCTRL, FGM and update of Overview SetState

- Fixed defects
   - EXM 6.1.1
      - Defect from PWI #36372: FunctionGroupState::Create constructor returns error values kMetaModelError and kGeneralError
   - EXM 6.0.7
     - Defect from PWI #49155: ExecutionClientExt APIs broken
   - EXM 6.0.6
      - Defect from PWI #37409: SWS_EM_02254 ExM does not start correctly when process has more than one function groups assigned
   - EXM 6.0.5
      - Defect from PWI #47822: SWS_EM_02104 On Linux, if core is specified in shallRunOn setting of ARXML configuration, cpu mask is not enabled correctly.
   - EXM 6.0.0
      - Defect from PWI #46482: Phm does not receive TERMINATED process state after killing a process unexpectedly
   - EXM 5.0.12
      - Defect from PWI #38835: The terminated dependency for self-terminated processes not working
      - Defect from PWI #41390: StateClient is blocked instead of returning kCommunicationError

- Minor
   - 6.1.3
      - hotfix: changed pipc dependency to 2.0.0
   - 6.1.2
      - Minor fixed to improve errors in "standard reports" chapter.
      - Adding new requirement :need:`SWS_EM_EXT_184468`, and updating :need:`TS_BT_default_scheduling_config_QT`.
      - Adding new rule :ref:`EXT_EM_RULE_00014<EXT_EM_RULE_00014>`
   - 6.1.1
      - Adding EXT_SWS (SWS_EM_EXT_175217, SWS_EM_EXT_175218, SWS_EM_EXT_175219) for handling shutdown of EXM daemon
   - 6.1.0
      - Test specifications of default_scheduling_config_QT (no vefiried SWSs so far)
      - Test specifications of thread_client_QT (no vefiried SWSs so far)
      - test specifications of reload_fg_config QT (no vefiried SWSs so far)
      - Reduce callback resource usage
      - StateClient callback refactored implementation (functionality added - triggers minor version)
      - New approach for referencing the ExMConfig library (new internal functionality - triggers minor version)
      - Rework FunctionGroupChecker
      - Update documentation for unexpected process termination during a state
      - Documentation for QNX security policy usage
      - Implementing and documenting new customized ExMConfig handling in QTs
      - Renaming the dummy/empty ExMConfig into default ExMConfig in all QTs and documentation
      - Updated list of filtered files for Code Coverage: removing p-ipc files
   - EXM 6.0.8
      - Adding new extended requirements SWS_EM_EXT_100111, SWS_EM_EXT_100112, SWS_EM_EXT_100113
      - Adding EXM unrecoverable state concept documentation
      - Prepare ProcessStateClient extended requirements adjustments (usage of ara::core::Result, avoiding extra APIs, reporting unrecoverable state, removing and addin error codes)
      - Correcting ProcessStateClient extended requirements documentation
   - EXM 6.0.5
      - Preparing p-ipc channel to be used in code instead of ipc channel
      - STARTING process state should not be reported to PHM and should be filtered out
      - Update SWE to 2.14.0
      - User documentation for CoreAffinity configuration and behaviour
   - EXM 6.0.2
      - Test specifications for Reload_process_config QT
      - Test specifications for QNX_security_policy_QT
      - Test implementation for core_affinity_shall_run_on_QT
      - Test specifications of uid_gid_configuration_QT
      - Enabling test ExM_abilities_QT, which tests the usage of the QNX Security Policy
   - EXM 6.0.1
      - Adding tables for tracing extended requirements history during PI-3-2023
      - Adding documentation about SW re-used information for EXM relevant for ASIL B target.
   - EXM 6.0.0
      - prioritize local headers when compiling EXM code
      - update to core-types 2.x.x
      - adding test specifications for CoreAffinity ShallRunOn QT
   - EXM 5.0.12
      - update to "accepted" ProcessStateClient related design decisions and library build package
      - removing unnecessary BTs which are 100% covered by QTs
      - Update of Test Strategy documentation
      - Adding the xfail status to the UT and CTs
      - Update to swe 7.0.0
      - Increase timeout for the DltReceiver in QTs and reduce significantly the execution time of the QTs
      - Bring back some lost fixes for the test_EXM_QTs_fixtures.py
      - Adding new known restriction based on PWI #39856 (empty FunctionGroupStates not working)

- Variants:
   - Supported variants so far: QNX and Linux, RCAR and x86

***************************
R23-06
***************************
(status 24.05.2023 - 4a9aded0546003e3d569e66335e875c8b560f34a)

- New features/QTs/UTs/SCA/SwArch:
   - EXM 5.0.11
      - creating PWI #46322 since of untested functionalities: "ThreadClient", "QNX Security Policy", "UID and GUID", "Scheduling from EXM daemon", "reloading of configuration".
      - removing all compiler warnings
      - reopening PWI #36372, back to "in clarification" SWS_EM_02323 and SWS_EM_02326. See known limitations.
      - QT for SWS_EM_EXT_181290
      - solved PWI #40796, verifying SWS_EM_02259
   - EXM 5.0.10
      - Solving PWI #36372, verifying SWS_EM_02323 and SWS_EM_02326
      - Fix AUTOSAR 5.0.11M(Plain char usage)
      - Fix AUTOSAR 6.4.1A(Switch case count)
      - Fix AUTOSAR 12.1.3A(Scattered data member initialization)
      - QT for SWS_EM_EXT_181284, SWS_EM_EXT_181285, SWS_EM_EXT_180768, SWS_EM_EXT_182552
      - Fix AUTOSAR 3.3.2A(Static object zero initialization)
      - Fix AUTOSAR 9.3.3M(Member function missing static)
      - Fix AUTOSAR 5.2.2A(C style cast)
      - Fix AUTOSAR 8.0.1M(Member function missing const)
      - Fix AUTOSAR 7.3.1M(Clean global namespace)
      - rejecting SWS_EM_EXT_180773 since not verifiable with current xAAP solution
      - solved PWI #45148, verifying SWS_EM_EXT_181286, SWS_EM_EXT_100001, SWS_EM_EXT_100003, SWS_EM_EXT_100004, SWS_EM_EXT_100104
      - setting SWS_EM_EXT_184466 and SWS_EM_EXT_184467 in status "in clarification" until QT can verify proper behaviour. See known limitations.
      - rejecting SWS_EM_EXT_181158 since not atomic requirement. Solution will be provided by #1463.
   - EXM 5.0.9
      - solving PWI #44140, verification of SWS_EM_01015, but QT 070081 still blocked by PWI #42678
   - EXM 5.0.8
      - QT for SWS_EM_EXT_100159
      - PWI 41322 solved, SWS_EM_02279 is verified
      - Fix AUTOSAR 12.8.6A(Copyable base class)
      - Fix AUTOSAR 12.1.1A(Incomplete base construction)
      - Fix AUTOSAR 12.1.4A(Non explicit fundamental constructor)
   - EXM 5.0.7
      - Fix AUTOSAR 6.4.1M (Compound ifelse)
      - QT for SWS_EM_EXT_100167 done, but blocked by PWI 45148
      - Fix AUTOSAR 4.5.1A(Enum usage)
      - Verifying SWS_EM_02323 and SWS_EM_02326, but with limitations. See PWI 36372.
   - EXM 5.0.6
      - QT for SWS_EM_02323, SWS_EM_02326 but blocked by PWI 42678
   - EXM 5.0.5
      - QT for SWS_EM_01015, but blocked by PWI 44140
      - rejecting SWS_EM_EXT_100002
      - QT for SWS_EM_02108, SWS_EM_02107
   - EXM 5.0.4
      - QT for SWS_EM_EXT_100150, SWS_EM_EXT_100169
      - Updating class diagrams from all EXM directories
      - Fix SCA 0 warning - Rule of five (AUTOSAR.12.0.1A) part1/2
   - EXM 5.0.3
      - Fix SCA 0 warning - Rule of five (AUTOSAR.12.0.1A) part2/2
      - Fix SCA 0 warning - Unparenthesized binary logop operand (AUTOSAR.5.2.6A)
   - EXM 5.0.2
      - QT for SWS_EM_EXT_100151, SWS_EM_EXT_100152, SWS_EM_EXT_100153, SWS_EM_EXT_100154, SWS_EM_EXT_100155, SWS_EM_EXT_100161
      - Fix SCA - Bitop type (AUTOSAR.5.0.21M)
      - Fix SCA - Null statement (AUTOSAR.6.2.3M)
      - Fix SCA - Implicit override (AUTOSAR.10.3.2A)
      - rejecting SWS_EM_EXT_192920, SWS_EM_EXT_209970, SWS_EM_EXT_192776, SWS_EM_EXT_181291
   - EXM 5.0.1
      - Fix AUTOSAR 10.3.1A (Multiple virtual specifiers)
      - PWI #40800 solved, verifying SWS_EM_02253, SWS_EM_02260, SWS_EM_02280, SWS_EM_02310, SWS_EM_02312
      - QT for SWS_EM_01014, SWS_EM_01041, SWS_EM_01042, SWS_EM_01043, SWS_EM_01401
   - EXM 5.0.0
      - Migration to FlatBuffers 4.X and usage of ucms-ipc (no more ucm-ipc)- caused EXM major release to 5.X
      - verified QTs SWS_EM_EXT_100160, SWS_EM_EXT_100162, SWS_EM_EXT_100163, SWS_EM_EXT_100164
      - new code coverage after activating the unit tests for config_loader, mfe: 80%/82%
      - SWS_EM_02279 not verified - PWIs created 39404, 40800 and 42678 (see known limitations as well)
      - SWS_EM_02312, SWS_EM_02253, SWS_EM_02260, SWS_EM_02280, SWS_EM_02310 not verified - PWI created 40800 (see known limitations as well)
      - back to "in clarification" SWS_EM_EXT_185296, SWS_EM_EXT_185297,
      - rejecting SWS_EM_EXT_194500, SWS_EM_EXT_194501, SWS_EM_EXT_196822, SWS_EM_EXT_192441, SWS_EM_EXT_192911, SWS_EM_EXT_180772

- Fixed defects
   - EXM 5.0.11
      - Defect from PWI #40796: SWS_EM_02259 If the target process is enter timeout during state transition, StateClient::SetState does not return kFailed.
   - EXM 5.0.8
      - Defect from PWI #41322: SWS_EM_02279 The kCancelled error is not properly implemented
   - EXM 5.0.2
      - Defect from PWI #39404: fixing return of kFailed in GetInitialMachineStateTransitionResult (SWS_EM_02279)
   - EXM 5.0.0
      - Defect from PWI #40800: SWS_EM_02259 SWS_EM_02310 SWS_EM_02260 The enter timeout process is not killed by ExM daemon

- Minor
   - EXM 5.0.11
      - User manual and development documentation added for usage of the QNX security policy
   - EXM 5.0.10
      - Report "expected to failed implemented" for QTs
      - Fixing new compiler warnings
      - Renamed "Unknown FG State" to "Undefined Function Group State"
      - Running legacy BTs in pipeline (still on QNX test-framework)
   - EXM 5.0.9
      - Minor changes to support integration of Astree/SCA wrapper within VSCode for EXM repository
   - EXM 5.0.8
      - reverting PR !25780 since blocking reloading feature. Closed PWI #40148 is no more solving the occasionally SEGV.
   - EXM 5.0.7
      - Remove the undefinedStateCallback calls from SetState in case of unexpected process termination during a state transition.
      - Remove remaining funtatoo artifacts form the pytatoo scripts
      - Pyatoo 2.0 migration
   - EXM 5.0.6
      - Adding parameter validation for FunctionGroup::Create and FunctionGroupState::Create
      - Adding extended rules :ref:`EXT_EM_RULE_00012<EXT_EM_RULE_00012>` and :ref:`EXT_EM_RULE_00013<EXT_EM_RULE_00013>` validating STM and PHM processes.
   - EXM 5.0.5
      - Adding tested binaries in all test-specs
      - Countermeasure in Prd_Base, QNX and Linux for the executable file name destruction problem which could occur on QNX.
      - Update SWE in pipeline to 2.13.0
      - Provide documentation for existing EXM threads under development hints :ref:`here<exm_threads_overview>`.
   - EXM 5.0.4
      - Using CONAN_USER in conanfiles as per Program Objective #39991
      - Fix RAII bug in LOCK and LOCK_REPORT macros
      - Get fgclt_fgctrl_fgm_UT building again
      - Don't test mocks_UT because it is only for R1911
      - Don't build ara_exec_r2111_UT because it seems to "automatically" run
      - Deleting default hard-coded kDebug log level from EXM Logger EXM_CTX_ID context. ARXML log configuration is now working.
   - EXM 5.0.3
      - fixing MutextGuard handling (AUTOSAR.6.2.3M)
      - CT migration to pytatoo test framework
   - EXM 5.0.2
      - Deletion of obsolete and rejected extended requirements from r23-04
      - Adding history of extended requirements since r23-04
      - Improving traceability for Unit tests: flatbuffer_parser_UT, utils_UT, psn_UT, rep_UT, thclt_UT, log_UT, ThreadClient_UT, mocks_UT, mfe_UT, fds_UT, cfgldr_UT, apw_UT, ara_exec_r2111_UT
   - EXM 5.0.1
      - Fixing ProcessStateClient based on PWI #41717 issued by PHM
      - Improving traceability for Unit tests: FGCLT_FGCTRL_FGM_UT, APL_UT, APL_APW_FGM, ara_exec_r2111_UT, mfe_UT, MSM_UT, MFE_FGM_UT, config_loader_UT, fgclt_UT, em_base_UT, em_full_UT, FDS_UT, FGCHNL_UT, FGCTRL_UT, FGM_UT, LDR_UT, prd_base_UT, prd_linux_UT, prd_qnx_UT, psc_UT
      - Adding detection to Unexpected Termination of a process outside FunctionGroupState transition (towards solving :need:`SWS_EM_01309`)
      - Adding known restriction for SCHED_OTHER with 0 priority in QNX target (:ref:`EXT_EM_RULE_00009<EXT_EM_RULE_00009>`)
      - Adding validation rules related to TPS ExecutionManifest and OsInstantiation
      - Adding validation rules related to extended requirements and EXM expected safety behaviour
   - EXM 5.0.0
      - Adding validation rules related to TPS MachineManifest
      - Adding EXM related requirements from TPS Manifest 21-11 (MachineManifest and ExecutionManifest)
      - new script to analyse a directory and provide guidance of what to change to make the naming conventions conform for Unit Tests
      - SWE increased from 6.1.1 to 6.2.0
      - improve Unit test traceability in DocsAsCode for APW_Core_UT
      - removing ucms-ipc dependency from StateClient package in conanfiles
      - removing of execclient and stateclient conan dependencies in conanfiles
      - removing _FORTIFY_SOURCE warnings (-O0 to -Og)
      - harmonizing 070021, 070030, 070033, 070040 QT test-specifications with their test code.
      - removal of ecucfg-lib and ecucfg-configuration dependency in EXM.
      - Usage of AraLog in all QTs
      - Removal of Checker for QTs
      - Usage of ExMConfig as parameter in QTs
      - Added listing of uncovered and covered files in yml file

- Variants:
   - Supported variants so far: QNX and Linux, RCAR and x86


***************************
R23-04
***************************
(status 31.03.2023 - f3a8528d46b78559a89f51497de3426c481d7703)


- New features/QTs/UTs/SCA:
   - EXM 4.1.4
      - none
   - EXM 4.1.3
      - improving CodeCoverate for FDS_Unit_UT.cpp
      - solving PWI #38485 - SWS_EM_02278 verified.
   - EXM 4.1.2
      - QT SWS_EM_01107, SWS_EM_01013, SWS_EM_01033
      - rejecting all DeterministicClient SWSs, since they will be no longer supported by EXM AUTOSAR.
   - EXM 4.1.1
      - RT_4 UT reached (>80%/80%)
      - improving CodeCoverate for Database.cpp, ManifestFrontEndPlatform.cpp, DependencyVerifier.cpp, prd_base_UT, cfgldr_UT, common mocks
      - SCA warnings fixed for ProcessStateClient library
      - SWS_EM_02297 not verified - PWI 41390 created (see known limitations as well)
      - SWS_EM_02279 not verified - PWI 41322 created (see known limitations as well)
      - SWS_EM_02259 and SWS_EM_02310 not verified - PWI 40800 and PWI 40796 created (see known limitations as well)
      - QT SWS_EM_02545, SWS_EM_01001, SWS_EM_01023, SWS_EM_02241, SWS_EM_02250
   - EXM 4.1.0
      - PWI #38731 solved, but SWS_EM_02297 still not completly verified
      - QT SWS_EM_02547, SWS_EM_02548
      - ProcessStateClient API implementation (using p-pipc with local headers)
      - PWI #38407 solved, but SWS_EM_02278 still not completly verified
      - RT_4 UT (>80%/80%) for ManifestFrontEnd, LDR_Unit_Test, StateClient_UT, VersionInfo_UT, FGCTRL_Tests_UT
   - EXM 4.0.3
      - mark as obsolete SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_192442, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_192443,
      - QTs for SWS_EM_01012, SWS_EM_01072, SWS_EM_01078
   - EXM 4.0.2
      - rejecting SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_208486: EXM is no more a standalone solution, it needs the interaction from other FCs.
      - PWI #36626 resolved all current compiler warnings in QNX and Linux jobs
      - QTs for SWS_EM_02314, SWS_EM_02243 (PWI #34433 solved), SWS_EM_01065, SWS_EM_02255, SWS_EM_02258, SWS_EM_01050, SWS_EM_01051, SWS_EM_01000
      - RT_4 UT (>80%/80%) for FuncGroupManager, FuncGRoupClient
   - EXM 4.0.0
      - QTs for SWS_EM_02251, SWS_EM_02282, SWS_EM_02288, SWS_EM_02289
      - SWS_EM_02314 not verified - PWI 38835 created (see known limitations as well)
      - SWS_EM_02297 not verified - PWI 38731 created (see known limitations as well)
      - rejecting SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_208487 and removing it from test-specifications links.
   - EXM 3.0.7
      - adding xml results for several unit tests in docs-as-code and harmonizing based on naming conventions
      - SWS_EM_02254 back to implemented - PWI 37409 created (see known limitations as well)
      - QTs for SWS_EM_02543, SWS_EM_02541, SWS_EM_02313, SWS_EM_02544, SWS_EM_02545, SWS_EM_02546, SWS_EM_02549, SWS_EM_02275, SWS_EM_02276, SWS_EM_02277, SWS_EM_02298, SWS_EM_01055, SWS_EM_01314
      - reparing ExM_library_check binary test PWI 34832 solved

- Fixed defects
   - EXM 3.0.7
      - Defect #35113 - Solved - "STM daemon stuck if EXM daemon unexpected terminated on Qemu QNX"

- Minor
   - EXM 4.1.4
      - package method of the conanfile-daemon.py was fixed in order to keep the same structure of include directory in the conan package
   - EXM 4.1.3
      - Rename extended requirements to match naming conventions, setting old names in tags. E.g. SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_XXX -> SWS_EM_EXT_XXX
      - Solve #40148 - improving SEGV robustness in Flatbuffers parser
      - Improving traceability of test reports from QTs in DocsAsCode
      - Update of PR checklists
      - update rest of QTs ARXML configuration with DLT elements
   - EXM 4.1.2
      - Adding Data Model Dependencies
      - removing StateClient 1911 directory
      - software architecture main page refactored after ProcessWorkInstructions
      - Crete Public Interfaces elments and linking to EXM requirements
      - updating SW Arch overview with PHM interface ProcessStateClient
      - preparing SW Arch Build Package and SW Binaries as per ProcessWorkInstructions
   - EXM 4.1.1
      - Correct general platform common diagram - removal from Process_B
      - Set hard-coded Log level to debug as temporary solution for r23-04 release
      - Filtering out flatbuffers generated header file exm_flatcfg_generated.h from CTC tool - out of code coverage report (see Custom Test Reports)
      - Filtering out SecurityPolicy.hpp since this is a helper class for testing - out of code coverage report (see Custom Test Reports)
      - Adding DLT configuration to all QTs - towards usage of AraLog in QTs
      - Filtering out copied p-ipc headers from CTC tool - out of code coverage report (see Custom Test Reports)
      - Add missing super().package_info() for dls handling in execclient conanfile
      - clean-up from conan package content for exm-daemon, removing unecesary files
      - Added new known devition from the AUTOSAR standard "Configuration of Execution dependencies between Processes" (see known limitations)
   - EXM 4.1.0
      - Add detailed design for SC_EXM_LOG and SC_EXM_UTILS
      - Link the libcore-types.so to the QTs and other executables used in testing
      - Improving code towards SEGV handling in FlatCfgUtils.cpp and FlatBufferParser.cpp
   - EXM 4.0.3
      - mapping all SW Components, which were lacking of traceability, to at least one requirement and one test
      - fixing all invalid tested and rejected requirements in standard reports
      - clean-up satisfied_by links only to Software Components
      - removing tag dasy_idc5 from extended requirements
      - update SWE to 2.12.0
      - Adding SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100170 for support of parallel FunctionGroupState transition requests (ASIL B relevant)
      - update rule set for exm-executionclient-lib to Include dsl in sdk
      - Adding CodeCoverage results in PRs as comment -> current target RT_4 (80%/80%)
      - Usage of dsl file parameters for generating flatcfg files, new dependency to log-ecucfg-adaptor
   - EXM 4.0.2
      - manifests_generation_2_0 macro supports multi swcl flatbuffers generation
      - update to googletests 1.12.2
      - SWS_EM_01110: improve verification criteria
      - correcting safety level from ASIL_B (wrong) to QM: SWS_EM_01033
      - centralizing conan dependencies in one file, which is used in all conanfile files.
      - Fixed compiler warnings: StateClientImpl.cpp and main.cpp
      - Maintenance QTs - fixing test-specifications mismatch. Improvement readability from code.
   - EXM 4.0.0
      - update SWE to 2.11.0
      - Mandatory 4.X release since of major release from framework-core, framework-if and dlt-daemon
      - general cleanup
         - QTs are now separated in old QTs and QTs 2.0
         - when building the exm daemon, only CTs and the old QTs are built
         - UTs and the QTs 2.0 are now compiled only once and run in the custom images
         - no more rb-exmd-cout (temporary solution for logging in QTs)
         - the conanfile which is building the QTs 2.0 is building the rb-exmd with the LOG_STD_OUT_STREAM option in order to make the checker work
   - EXM 3.0.7
      - improving software architecture documentation (more static and dynamic diagrams, adding more design decisions) - 37993.
      - Solving compiler warnings from PWI 14253
      - Linking UTs and CTs to core-types - PWI 36416 solved

- Variants:
   - Supported variants so far: QNX and Linux, RCAR and x86

***************************
R23-01
***************************

- New features/QTs/UTs:
   - EXM 3.0.5
      - FMEA report for pilot requirement for RS_EM_00002
      - rollout from UTs using Pytatoo test framework
   - EXM 3.0.4
      - Adding class diagrams to all Execution Management Software Components
      - QTs for SWS_EM_02263, SWS_EM_02323 (only syntaxis), SWS_EM_02321, SWS_EM_02322, SWS_EM_02328, SWS_EM_02327, SWS_EM_02329, SWS_EM_02266, SWS_EM_02267, SWS_EM_02268, SWS_EM_02269, SWS_EM_02326 (only syntax), SWS_EM_02324, SWS_EM_02325, SWS_EM_02331, SWS_EM_02330, SWS_EM_02332, SWS_EM_02272, SWS_EM_02273, SWS_EM_02274
   - EXM until 2.0.16
      - EXM DSL file being provided by EXM execclient artifact
      - QTs for SWS_EM_01002, SWS_EM_01003, SWS_EM_01404, SWS_EM_01006, SWS_EM_02003, SWS_EM_02542, SWS_EM_01403
      - Verification of headers (AUTOSAR chapter 8) done via metaprogramming
      - [under development] collection of process state database for future EXM-PHM API based on EXM ARXML configuration

- Fixed defects
   - EXM 3.0.4
      - Defect #3135 "Unregistered Processes may be used by the ExM" solved.
      - ReportExecutionState fixed in order to be compliant to SWS_EM_02003::kGeneralError.

- Minor
   - EXM 3.0.6 (hotfix)
      - SWE updated to 6.1.1
   - EXM 3.0.4
      - changing the order of elements in PipAuthenticate (yml file)
      - removing warnings during test compilation (#endif() to #endif)
   - EXM 3.0.3
      - update conan packages in EXM test-framework scripts due to AraLog major release: Log-If 2.X and DLT 2.X.
   - EXM 3.0.2
      - reporting compiler warnings for execution client and state client pipelines.
      - removal from ecucfg-configuration conanpackage from all EXM conanfiles.
      - mandatory semantic version release to 3.X since aralog dependency rolled out a major release: 2.X.X
   - EXM until 2.0.16
      - Defining new strategy for dealing with multiple ExMConfig libraries in the scope of QTs and BTs
      - Removing the deployment of the ExMconfig.so empty configuration as part of the exm-daemon
      - Updating cmake blocks by spliting if-else statements with only if-statements
      - usage of binarytests.py conanfile in the local pytatoo scripts (pipeline already uses it)
      - building BTs no more during the compilation of the source code, but during the Tests step in pipeline.
      - removing compiler warnings related to core-types
      - Handling situation at IPC level in case of lost connection between STM an the EXM daemon
      - Improvement for testing via logs using the PyTatoo Test Framework for QTs
      - Flag LOG_STD_OUT_STREAM introduced to LOGGER_TYPE
      - Compiling exm daemon using LOG_STD_OUT_STREAM for QT logs verification
      - Fixing prd_qnx_UT (unit tests running on QNX again)
      - Correction of MAX_PROCESS_LIMITS set to 4 instead of 3 on PrimaryConfig header
      - creation of diagrams for AUTOSAR requirements and extended requirements
      - removal from log-framework-core from compilation in conanfile
      - rollout of PyTatoo test framework for QTs
      - running legacy binary tests on separated pipeline step with legacy EXM test framework
      - updating DLT 21-11 configuration in all existing QTs and common ARXML models
      - Conan recipes cleanup for execclient, stateclient and exm daemon based on feature 33284.
      - yml file updating template to setup-qnx-license-template
      - adding trigger logic on all yml files
      - rejecting SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_208487, since SWS_EM_01403 is implemented and verified; and contradicts SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_208487.

- Variants:
   - Supported variants so far: QNX and Linux, RCAR and x86


***************************
R22-11
***************************

- New features:
   - none

- Improvements/Fixes:
   - User documentation first update phase done:
      - removed deprecated documentation.
      - restructure menu: user documentation, software architecture concepts, development hints.
      - code documentation migrated to Doxygen.
   - Flatbuffers:
      - Improving unit testing from Flatbuffers implementation.
      - Make flat buffer parser not singleton and increase code safety.
   - Fixing address sanitize error, related to "Underflow / Overflow" defect from previous EXM release.
   - Adding standard reports on documentation: Software Tests, Requirements and Architecture reports.
   - Fix for the introduced SCA warnings.
   - Fixing compiler warnings due to Wundef.
   - Fixing compiler warnings due to CTC code coverage.
   - Improving QNX handling logic when "Memory Usage" is defined in Resource Groups.
      - QNX cannot set this value.
      - Adding verification phase and log message.
   - Fixing limitation of 100 chars on executable paths and shortnames:
      - Printing specific log-message when an overly long process path is detected.
      - Increasing limits to define shortnames and executable paths to more than 100 chars.

- Maintenance:
   - SemVer:
      - Major release EXM 2.X due to Flatbuffers rollout.
      - EXM working with Flatbuffers latest major release.
      - Harmonizing SemVer strategy with rest of XAAP modules by using ranges instead of fixed versions to dependent packages.
      - Added VariantDataPackageVersion in azure pipeline yml files.
   - Removing dependency to EcuCfg from EXM. Only Flatbuffers are supported.

- Variants:
   - Supported variants so far: QNX and Linux, RCAR and x86.

- Coming improvements (in progress): RT_4 QT
   -  New test-framework integration done (not yet rolled out for this release)
   -  First pilot QTs running with the new Test-Framework on QNX and Linux (not yet rolled out for this release)

***************************
R22-08
***************************

- New features:
   - SWS_EM_01001
      - Execution dependency error between FunctionGroups done as per AUTOSAR 21-11.
   - SWS_EM_01006
      - Terminated Process State implementation done as per AUTOSAR 21-11.
      - Note: until previous release, the implementation had a deviation to the AUTOSAR standard. The debiation was not impacting the EXM external behavior.
   - Migration from EcuCfg to Flatbuffers
      - done for ARXML 21-11.
   - Software Architecture and concept for ProcessStateClient API library ready and agreed with Platform Health Management.

- Minor:
   - Updating SWS status based on current implementation and running QTs.
   - Templates for test-specifications for Qualification Tests are ready.
   - First review and update of extended requirements, updating status, adding rejected reason for obsolvete and rejected requirements.
   - Updated SWS Matrix, where each SWS can be mapped to its implemented AUTOSAR version.
   - Execution Management working with lastest EXM_DSL ar-21-11 version.
   - Preparing Execution Management for handling semantic version done. First stable packages created.
   - Removed unnecessary dependency to UCM-ipc from ExecutionClient library.

- Maintenance
   - 8 Binary tests using ARXML 20-11 migrated to ARXML 21-11, running and passing.
   - Rest of Binary tests fixed and running on pipline.
   - Target reached for >80% Code Coverage at Execution Management repository based only on Unit Tests.

- Variants:
   - Supported variants so far: QNX and Linux, RCAR and x86.

- Coming improvements (im progress): RT_4 strategy Progress at QT level (verified vs implemented requirements)
   -  The existing binary tests from Execution Management, after review, are cathegorized as binary tests.
   -  A new strategy for Qualitication Tests was defined
      -  Templates for test-specicifcations are ready
      -  First integration of pilot QTs within the new test-framework done but not part of these release

***************************
R22-06
***************************

- New features:
   - SWS_EM_02103
      - CPU usage control via ResourceGroup.cpuUsage configuration at ARXML level for Linux and QNX. Base AUTOSAR 21-11.
   - SWS_EM_02247, SWS_EM_02248, SWS_EM_02249
      - Handling of global environment variables at Machine level for QNX and Linux. Based AUTOSAR 21-11.
   - API migration to AUTOSAR 21-11 for:
      - all API headers (excluding Deterministic client headers)
      - ExecutionClient API.
      - ExeuctionClient responses to Processes.
      - StateClient API.
      - StateClient responses to State Management.
      - note: for exact affected SWSs please refer to the SWSs status and SWS-Matrix.
   - ARXML migration to AUTOSAR 21-11.

- Minor:
   - Setting Safety level to QM to all AUTOSAR SWSs and Binaries based on first analyze with Safety Manager.
   - Updating SWS status based on current implementation and running QTs.
   - Migration to AUTOSAR SWSs AUTOSAR 21-11 at documentation level.
   - Updated SWS Matrix, where each SWS can be mapped to its implemented AUTOSAR version in EXM code.
   - EXM_DSL ar-21-11 file reviewed and updated into tooling repository.
   - Execution Management code prepared with several Conanfiles in order to compile separately using the "target" approach:
      - daemon, state-client lib, execclient lib, unit tests, component tests and qualification tests.

- Variants:
   - Supported variants so far: QNX and Linux.
   - Additionally: AUTOSAR ar-21-11 enabled at ARXML and API level, as well as as Conan package.

- Maintenance
   - 31/38 QTs are fixed. Last mandatory changes (usage of ARXML configuration and validation of tested SWSs) will come in next release.
   - Target reached for "Zero SCA warnings level 9".
   - Target reached for >80% Code Coverage at Execution Management repository based only on Unit Tests.
   - Migration of several Component tests to Unit tests in order to reach the RT_4 Code Coverage target.

- Known Limitations and challenges
   - Documentation (except for FAQ and IPC inside EXM chapters) is outdated. A rework will be planned for future releases.
   - Test-Specifications rework planned for comming release.
   - No Linux test-framework available, therefore SWSs not yet verified for Linux. First Linux verification planned for next release.
   - Existing QTs using the deprecated library ExMConfig for manual configuration. Migration to ARXML R21-11 configuration planned for comming release.
   - Most of the Software Architecture diagrams for Software Components are missing. The migration to DocsAsCode or creation of them is planned for the comming releases.


***************************
R22-04
***************************

- New feature:
   - SWS_EM_02106, SWS_EM_02107, SWS_EM_02108
       - Maximum heap and Maximum system memory usage configuration available for Linux.
   - SWS_EM_02255, SWS_EM_02260, SWS_EM_02280
       - Process start-up and termination time-out reaction based on numberOfRestartAttempts configuration.

- Defect fix:
   - https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_workitems/edit/19281 Safety Manual was removed.

- Concepts:
   - First draft for ProcessStateClient API between EXM and PHM for Alive Supervision of Processes.

- Minor:
   - FAQ section added to Documentation.
   - Setting target to EXM Binaries to ASIL B.
   - Updating SWS status based on current implementation and running QTs.
   - Updating SWS with added Security Level atttribute.
   - First draft for SWS Matrix, where each SWS can be mapped to its implemented AUTOSAR version in EXM code.
   - Main update to Known Limitations chapter.
   - Fixing Test-Specification display in DocsAsCode. In previous release 13/36 QTs had Test-Specifications in DocsAsCode.

- Maintenance
   - Migration from 6 QTs from AUTOSAR R19-11 to AUTOSAR R20-11.
   - 17/36 QTs are compiled using Conan and are running with a common framework on Azure pipeline for QNX.
   - 18/34 CTs are running with a common framework on Azure pipeline for QNX.
   - 11/13 UTs are running with a common framework on Azure pipeline for QNX.

- Known Limitations and challenges
   - Documentation (except for FAQ and IPC inside EXM chapters) is outdated. A rework will be planned for future releases.
   - Test-Specifications rework planned for comming release.
   - No Linux test-framework available, therefore SWSs not yet verified for Linux. No short-term solution known.
   - Existing QTs using the deprecated library ExMConfig for configuration. Migration to ARXML R21-11 configuration planned for comming release.
   - Most of the Software Architecture diagrams for Software Components are missing. The migration to DocsAsCode or creation of them is planned for the comming releases.


***************************
R22-01
***************************

- New features:
     - AR 20-11 execution client changes -> clients shall not report kTerminating anymore
     - AR 20-11 State client changes -> wrt constructor and GetExecutionError API
     - EXM SCA fixes for majority of level 9 warnings and clang errors
     - 50% of EXM Component tests are available on UT framework running on Azure pipeline for QNX
     - User documentation is docs-as-code updated (EXM Integration hints, safety manual and wiki content take over)
     - Support for Multiple startup configurations for a process
     - ResourceGroup limits configuration for RAM available for Linux
     - Application update available with FG state removal use case

- Defect fixes:
     - https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_workitems/edit/14083 Fixing Core Affinity on Linux


***************************
R21-10
***************************

- New features:
    - EXM UTs available on Azure Pipeline for QNX
    - EXM SCA, CC reports available on Azure Pipeline
    - EXM available with CONAN packaging
    - EXM requirements, architecture, detailed level design, test specifications available as part of repo in Doc-As-Code format
    - Application update available with FG and FG state with Linux
    - EXM compiles with C++14 changes on feature branch
    - State client Callback Constructor, Error handling Enums available
    - AR20-11 ECUCFG adaptions (DLT log removal) available

- Limitation:
    - Removal of a FunctionGroup state from an existing Function group is not considered.

***************************
R21-08
***************************

- New features:
    - EXM repo code base is migrated to QNX 7.1
    - EXM AR1911 requirements are migrated to the repo as code
    - Boost dependency is removed from the repo
    - UCM trigger response implementation as part of Dynamic SOTA
    - Addition , removal and update of a process is supported with reloading of ECUCFG as part of Dynamic SOTA
    - EXM code compiles on Linux
    - Execution Error Event header interface available in EXM code base
    - EXM code base supports retrieving process parameters on demand for spawning
    - EXM supports daemon mode (with all flags enabled in procmgr_daemon API)
