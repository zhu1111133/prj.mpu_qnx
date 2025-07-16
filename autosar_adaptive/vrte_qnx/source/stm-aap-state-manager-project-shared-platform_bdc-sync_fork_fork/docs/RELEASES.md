# Release Notes stm-project-daemon

## PI-2024-III / Release 24-06 / 04.06.2024 - 12.08.2024

### Release 13.3.3 / 21.08.2024

+ add safety option to conan recipe

### Release 13.3.2 / 20.08.2024

+ Fixed new SCA errors

### Release 13.3.1 / 14.08.2024

+ Updated Known Limitations

### Release 13.3.0 / 09.08.2024

+ Update delivery notes
+ DiagnosticMonitor migrated to explicitIPC

### Release 13.2.1 / 06.08.2024

+ Update delivery notes

### Release 13.2.0 / 05.08.2024

+ Implementation of UpdateRequest::ResetMachine with implicit IPC
+ Fix handling UCM plugins as DIA plugins
+ Agent StateMachine startup independent to startup of Controller StateMachine
+ Heap allocations fixed or justified

### Release 13.1.1 / 23.07.2024

+ Update dia version to 13
+ Fixed vrte fs errors in configuration
+ Removed outdated docker image
+ Disabled diagnostic monitors for STM

### Release 13.1.0 / 16.07.2024

+ PersistencyHandler added to StateMachineManager
+ Changes in configuration to solve new vrte_fs errors
+ BTs added for testing parallel calls and GetExecutionError function
+ Fixed missing STM Instantiation in SwCls in test_project
+ Aligments for kirkstone build variant

### Release 13.0.4 / 08.07.2024

+ Updated variant data package version to 2.19

### Release 13.0.3 / 1.07.2024

+ Fixed typo for ServiceInstanceToPortPrototyeMapping 

### Release 13.0.2 / 27.06.2024

+ Fixed some of the new errors from the vrte_fs based on the changes in the STM schema validation

### Release 13.0.1 / 26.06.2024

+ Changed path of ecucfgdsl file in conan package

### Release 13.0.0 / 19.06.2024

+ Explicit IPC changes for StateMachineService, TriggerOut_SM and UpdateAllowedService
+ Resolve coverity warnings
+ Resolve Astree warnings
+ Handling of wrong Function Groups sent from PHM
+ Revert ARXML BT configuration generation
+ Update AUTOSAR 24-11 CONSTR and SWSs
+ Remove safe-json-parser and vrte-ctc from cmake
+ Remove unwanted linker flags
+ Add known limitations for PWI
+ Fix coverage gaps
+ Remove safety_level tag for rejected requirements
+ Harmonize with async calls diagrams in tests
+ Harmonize seq diag for async calls - miscellaneous
+ Fix handling UCM plugins as DIA plugins
+ Fix network instantiation configuration with NM SDG schema
+ Add workaround in known limitations for Defect 67241
+ Fix CT test specs
+ Disable ecu reset due to it not being used with state machine approach
+ R24-06 delivery notes update
+ Migration to EXM 8.0.0
+ Migration to COM 11.0.0
+ Migration to PHM 12.0.0

## PI-2024-II / Release 24-04 / 26.03.2024 - 03.06.2024

### Release 12.1.2 / 28.05.2024

+ Migration to dia-diagnostic-manager 12.0.0

### Release 12.1.1 / 15.05.2024

+ Migration to core types 4.0.0

### Release 12.1.0 / 16.04.2024

+ Update over DSLS expected results
+ Migration from flatc to vrte_fs flatc
+ Enabled BT log errors
+ Added implementation and test changes for parallel FG
+ Update Variant Config Version to 2.18.0

### Release 12.0.1 / 03.04.2024

+ Remove log erros
+ Remove compiler warnings
+ Reactivate skipped SOTA BT

### Release 12.0.0 / 29.03.2024

+ Introduce State Machine concept for State Management

## PI-2024-I / Release 24-04 / 16.01.2024 - 25.03.2024

### Release 11.6.1 / 26.03.2024

+ Fix missing DLT logs for STM process, dummy apps, example apps

### Release 11.6.0 / 22.03.2024

+ Adapt to Pytatoo 4.0.0
+ Add doc for semaphore
+ Increase the level of detail in the heap allocation summary report
+ Update product-documentationfor R24-04
+ Fix exception while reporting SCA result in PR
+ Fix destructing UpdateRequest IF
+ Fix UT coverage gap in configmanagerproject
+ Add final FMEA document ready for review and confirmation
+ Update SCA SARIF format
+ Synchronize between Diag Monitor initialisation and report kRunnning
+ Update document product limitation
+ Fix timeout implementation
+ Cleanup STM mocks
+ Update conan base class to version 1.8.1
+ Remove workaround for COM future promise issue
+ Make ECU Reset interface async
+ Remove required interfaces from documentation
+ Cleanup heap tracer
+ Remove flatcfg-configuration from dependencies
+ Remove ara core String cleanup
+ Add missing deinitialize_ara_core() calls in main()
+ Add PHM RecoveryAction-ExecutionError restriction to KnownLimitations
+ Remove some uneeded conversion from String to ara::core::String

### Release 11.5.1 / 15.03.2024

+ Migrate to EXM 7.0.0
+ Adapt to vrte_fs 10.10.2

### Release 11.5.0 / 20.02.2024

+ Adapt to DIA 11.6.0
+ Remove stringstream from events.cpp and stringutils.cpp
+ State transition based on AR paths
+ Fix trace checker
+ Restore unexpected error trace check in QTs
+ Resolve further SCA warnings
+ Remove Diagnostic Conversations
+ Replace std::chrono::steady_clock by ara::core::SteadyClock
+ Rename QT's to BT's
+ Add new AI_LICENSE_TLS environment variable
+ Fix Coverity INVALIDATE_ITERATOR
+ Workaround for PHM recovery action crash
+ Switch to new CodeCoverage solution (1.5.0)
+ Replace unique pointers
+ Implement delta patch configuration handling
+ Resolve coverity warnings
+ Use safe allocator to allocate shared objects in Recovery Action Plugin
+ Remove localtime from logging
+ Add tool for analysing and catgorise heap allocations
+ Add report for coverity
+ Remove std::list from generated code
+ Std::string quote removement
+ Rework the SCA A8-5-2 fixing for type auto
+ SC_STM_TimeOutSystem created
+ Enable vrte_fs cache on pipeline
+ Update SCA monitoring tool paths
+ Rework of CTimeout (using only one thread)

## PI-2023-V / Release 24-01 / 24.10.2023 - 15.01.2024

### Release 11.4.2 / 19.01.2024

+ Add missing header file to STM conan package

### Release 11.4.1 / 03.01.2024

+ Add hotfix for error log when calling COM's API Update() before OfferService()

### Release 11.4.0 / 21.12.2023

+ Descrease logs of heap allocation in tracing
+ Activate Coverity in the pypeline
+ Add command for using conan install with lockfile
+ Update license information for sbom
+ Adaptations to PHM 11.x.y and COM 10.x.y
+ Check for fatal or error traces in QTs logs
+ Stop alive supervision at graceful shutdown
+ Track heap allocation in Pull Requests
+ Improve STM documentation for topic "configuration" (part 2)
+ Replace std::set by PMR set
+ Replace std::map with PMR map
+ Resolve remaining Astree and Coverity warning
+ Change safe memory pool size from 256 to 8MB
+ Fix get_logger and getTimeString use heap allocation
+ Remove mq process dependency from configuration
+ Replace std::vector with PMR vector
+ Update StateMachine documentation
+ Complete componenttest documentation
+ Replace std::string with ara::core::string
+ Fix Coverity issues in file diagnosticmonitorimpl.cpp
+ Add UTs for extras application
+ Fix Coverity issues in file pluginmanager.cpp
+ Summarize heap logs in the pipeline
+ Fix incorrect STM DLT context configuration
+ Resolve SCA in multiple files
+ Analyze and fix violation rules by Adaptive Studio
+ Treat attempt to change into a FG we are already in as success
+ Replace std::queue with pmr std::queue
+ Add PrepareRollback issue to known limitations
+ Fix Coverity issues in file eventhandlerproject.cpp
+ Remove mockConstructor and mockDestructor
+ Store heap allocation logs in a human-readable format in the pipeline
+ Re-enable alive supervision of the FGM subsystem
+ Remove warnings generated by -pedantic
+ Update documentation for ASIL-B
+ Update DSL file to support configuration which generated from schema file
+ Retry finding when network service is not available
+ Modify logs for better customer understanding
+ Add heap trace library
+ Replace std::array with ara::core::array

### Release 11.3.0 / 14.11.2023

- Migrate core-types 3.0.0
- Resolve Coverity A8-5-2 warnings
- Enable conan lock file on pipeline
- Prototype "Safe memory allocation" for events
- Update tets scripts to use pytatoo classes
- Support SCA report (Locally)
- Fix all vrte_fs warning logs in DSL test
- Resolve remaining SCA for astree
- Make afterruntimeout abortable
- Make Conan download cache work again in dsl test pipeline to reduce costly traffic from Artifactory

## PI-2023-IV / Release 23-10 / 15.08.2023 - 23.10.2023

### Release 11.2.1 / 24.10.2023

- Fix all vrte_fs warning logs in DSL test to adapt vrte_fs 9.7.0

### Release 11.2.0 / 12.10.2023

- Make eventhandler code coverage metrics visible in reports
- Fix missing source files in coverage report
- Fix missing sequence diagrams
- Add FMEA document
- Remove generic repo references from docs as code

### Release 11.1.0 / 10.10.2023

- Improve STM documentation for topic "configuration"
- Merge StateMachine concept documentation
- Finalize code coverage for event.cpp
- Create doxygen documentation
- Fix rb-stm crashes sometimes in SOTA_ResetMachine_QT
- Update persistency CT
- Fix missing CT/UT test report
- Adde Pipeline SCA warning monitoring
- Add detailed SCA warnings in PR comment
- Test parallel FG state changes
- Make UpdateRequestIF->startupTimeout configurable
- Combine stm-generic repo and stm-project repo into one
- Refactor Shutdown sequence on receiving SIGTERM
- Update to pytatoo 3.*
- Make RapidShutdown Flag is not persisted
- Fix splunk report issues due to removed CM
- Let UTs of SupervisionHandlerProject use new STM mock templates
- Finalize code coverage for NetworkState classes
- Fix safety level of SB_LIB_PHM_REPORTER
- Implement UTs for remaining uncovered files
- Fixing standard report issues
- Adapt CT and QT for stm error reaction of Function group
- Rework phmrecoveraction_UT
- Resolve SCA warnings in files "libs/sh/.../alivesupervision.hpp + .cpp"
- Resolve SCA warnings in generated eventids.hpp - remove unused events
- Resolve SCA warnings in startupmanager module
- Resolve SCA warnings in updatepersistency, event, eventhandler, stringutils
- Resolve SCA warnings in Operational State Manager
- Resolve SCA warnings in updaterequestinterfaceimpl files
- Resolve SCA warnings in networkmanagerproject
- Resolve SCA warnings in functiongroup and functiongroupmanager
- Resolve SCA warnings in logging
- Resolve SCA warnings in sehecustreqplugin and sehecustreqimp
- Resolve SCA warnings in funtiongroupmanagerproject files
- Resolve SCA warnings in functiongroupproject
- Resolve SCA warnings in processconfig.hpp, network_state_impl.cpp, shutdown_handler.cpp
- Resolve SCA warnings in triggerin and triggerinout plugin classes
- Resolve SCA warnings in multi-files

### Release 11.0.4 / 12.09.2023

- Fix issue loading configuration with multiple SWCLs

### Release 11.0.3 / 06.09.2023

- Fix accessing to deallocated config buffer

### Release 11.0.2 / 14.08.2023

- Fix stm-project-daemon build failed from released package

### Release 11.0.1 / 09.08.2023

- Fix EXM logs are not showing on DLT

## PI-2023-III / Release 23-08 / 06.06.2023 - 14.08.2023

### Release 11.0.0 / 05.08.2023

+ Active NMhandle triggers FGs changes PWI
+ Update QT config to adapt vrte_fs 9.0.1
+ Improve RecoveryAction Notification Result
+ Add usage of NetworkState ARXML provided by NM package
+ Improve peristency coverage
+ Fix missing OSM DetailedDesign as PCC finding
+ Update Product documentation for R23-08
+ Deactivate ComponentManager
+ Fix SCA terminates unexpectedly during analysis
+ Remove ComponentManager documentation
+ Fix NetworkManager Findings
+ Update test framework to support multiple QT configuration
+ Add studioartifacts/dsls/CMakeLists.txt to source package
+ Resolve SCA in main.cpp
+ Improve seh_ecu_rst coverage
+ Resolve SCA in functiongroupmanagerproject.cpp/hpp
+ Improve osm coverage
+ Fix missing OSM testspec as PCC finding

### Release 10.0.0 / 25.07.2023

+ Migrate core-types 2.0.0
+ Improve seh_ecu_rst coverage
+ Resolve SCA in functiongroupmanagerproject.cpp/hpp
+ Improve osm coverage
+ Fix missing OSM testspec as PCC finding
+ Finalize STM how-to documentation
+ Improve eh coverage
+ Fix fgm_fmea CT failed
+ Do not block recovery actions during an update session
+ Remove feature "cross build stm-generic" on pipeline
+ Fix path to core files
+ Cleanup QT test setup
+ Make reloadEcuCfg() to become thread-safe
+ Build up main_UT again
+ Improve UT for NM
+ Fix StartupManager UTs
+ Simplify STM log level configuration
+ Resolve sca warning for ecuresetrequestimpl
+ Remove PINTEAM_LINUX defines from common since they are no longer used
+ Remove delay on extif-unload
+ Refactor UT mocks
+ Adjust safety level according FMEA
+ Fix TriggerInOut_MachineState initial state
+ Solve SCA warnings for configmanagerproject.cpp
+ Fix SCA warnings in "diagnosticmonitorimpl" files
+ Fix SCA warnings in "triggerinoutwrapper" file
+ Make fgm::handleexecution error thread safe

## PI-2023-II / Release 23-06 / 28.03.2023 - 05.06.2023

### Release 9.0.1 / 31.05.2023

+ Update DSL file to filter configuration not belong to STM

### Release 9.0.0 / 30.05.2023

+ Fix post-build findings
+ Clean up ExampleApps
+ Reject update when PlatformFG is in FGList
+ Change deployment path of DSL file in stm-project-daemon package
+ Add missing mandatory configuration items in QT config and update QT test case to adapt EXM 5.0.11
+ Make STM SDK build FG plugins
+ Update docs as code PI-II-2023
+ Extend documentation by a "How-To" for the STM development
+ Improve Makefile
+ Improve phmrecovery event match
+ Update product documentation for r23-06
+ Prevent update when persistency is not initialized successfully
+ Harmonize timeout values for function group management
+ Refine phmrecovery notification result

### Release 8.0.0 / 11.05.2023

+ Migrate to Flatbuffers 4.0.0
+ Remove extended SCA warnings non-boolean-if-condition
+ Check availability of mocks from stm dependencies
+ Fix SCA warnings of "src/main.cpp"
+ Increase max_deadline for startup supervision in QT configuration
+ Make "OSM State Change Timeout" and "Shutdown Prevention" use Logfile in QT
+ Update QT .arxmls to adapt vrte_fs 8.0.0
+ Use PHM config item EXPECTED-ALIVE-INDICATIONS
+ Abort STM QT-pipeline stage when Smoketest fails
+ Fix linking of test-results to test-specs
+ Prohibit state krunning  without config
+ Block an incoming FG state change request in an inappropriate state
+ Create dlt.all.txt with traces received from dltd
+ Cleanup user manuals for common,cm and eh
+ Switch UpdateRequestSkeleton to single event
+ Cleanup CMake
+ Fix FMEA finding w.r.t. ECUResetRequest failed FGstate change
+ Add CT test cases for OSM components

### Release 7.1.0 / 17.04.2023

+ Remove extras/external_interfaces directory
+ Cleanup STMOverview document
+ Correct ext. requirements with respect to persisted SOTA FG lists
+ Improve SOTA Dynamic Update QT Test Description
+ Implement new DLT receive mechanism
+ Add SMM docs-as-code concept
+ Update NM-adminData
+ Increase UT coverage of configmanagerproject
+ List uncovered and covered files
+ Add CT test cases for EcuResetRequest
+ Migrate to SMC v4.7.5
+ Remove redundant configuration generation step
+ Remove extended SCA warnings: function-return-unuse
+ Fix Ecuresetrequest_CT and supervisionhandler_CT fail sporadically
+ Fix component test report

## PI-2023-I / Release 23-04 / 17.01.2023 - 27.03.2023

### Release 7.0.0 / 14.03.2023

+ Force a STM reset via the FGMs alive supervision
+ Migrate Diag 7.0.0
+ Pass CIConfigManager as const
+ Add product documentation r23-04
+ Integrate code coverage pipeline monitor tool
+ Update Architecture PI_I_2023
+ Split and create stm-project-shared-platform-if repository
+ Fix member-function-in-struct
+ Let a PHM-Recovery-Action react on a failed FG state change
+ Refactor OSM plugins
+ Fix QT- test specification
+ Fix PHM API generator failed
+ Fix T.metrics violations
+ Increase UT code coverage
+ Remove overly verbose trace in CM FSM plugin
+ Fix overriding package_info
+ Remove SCA warning "parameter name match"
+ Remove SCA warning - implicit override
+ Fix T.metrics violations
+ Cleanup FAQ and other docs issues
+ Fix SCA Underlying-cvalue-warning
+ Add SCA diff report generator
+ Re-activate Diagnostic Conversation interface
+ Remove stm-generic from LD_LIBRARY_PATH
+ Stop explicitly calling StopOffer
+ Remove deadline supervision QT dependency
+ Fix passing env vars to gdbserver

### Release 6.1.1 / 10.03.2023

+ Fix PHM API generator failed
+ Add rapid_shutdown_session persistency key to QT configuration

### Release 6.1.0 / 24.02.2023

+ Fix error VRTE_AS_204 from vrte_fs tool
+ Transfer hardcode value into configuration file
+ Update CTriggerInOutWrapper
+ Clean up UT, CT and QT
+ Update gtest to 1.12.2
+ Speed up the execution time of QT test cases
+ Add requirement for deadline supervision, timeout UCM and update SW-Requirements
+ Update Alive-Supervision documentation
+ Use flatcfg for Alive-Supervision period instead of hard-coded value
+ Support rb-exmd in debug.py
+ Move reporting to ExM and PHM to a later point of time in STM main()

### Release 6.0.0 / 20.02.2023

+ Update DIA major version
+ Update major version from COM, LOG, EXM, PHM
+ Replace ecucfg-configuration package with MachineManifest package
+ Input FTL files to vrte_fs for ComApi and PhmApi generation in Cmake
+ Sync QT configuration with Configuration repo
+ Increase UT coverage of SMC generated FSM files
+ Solve alarms member function missing static
+ Implement QT for Alive-Supervision
+ Implement CT for Alive-Supervision
+ Update ARXML 22-11 via AdminData document
+ Remove vrteb_fs_cli_stm.cmake file

### Release 5.0.0 / 01.02.2023

+ Link stm-generic library statically
+ Fix conflicting FSM UT coverage report
+ Update QTs to refactored example apps
+ Increase structural coverage
+ Remove SCA warnings - inaccessible-external-function
+ Update armxl files to use ar-21-11
+ Fix compiler warnings
+ Update Non-extended SCA GUI mode env, var.
+ Minor fixes to QT utils.py
+ Remove dependency to lib-crc
+ Enable UTs for class sh::CSupervisionHandlerProject
+ Integrate SCA tool procedures into Makefile
+ Fix Enable rapid shutdown sporadic failing CT
+ Update existing documentation and SW Arch diagrams
+ Mention PWI number in SCA Rule Checker comment
+ Extension of Diag API by EnableRapidShutdown method and implementation of afterRun timer
+ Enable the STM Alive-Supervsion
+ Extend and Cleanup conanhacks.py
+ Publish QT artifacts even when QTs hit the timeout
+ Change Azure pipelines swe pipeline template reference from 6.1.0 to 6.1
+ Update QT Testcase "STM_EcuResetRequest_QT_PRP"
+ Add debug.py to support debugging.
+ Add assert_dlt_condition function in the qt base class
+ Fix the local QT build
+ Update QT Testcase "STM_ShutdownRestart_Prevention_QT_PRP"
+ Update arxml configuration files for QT
+ Change dlt Log-level-threshold of STM to DEBUG
+ Remove UNIT_TEST macro in main UT
+ Changes for AR21-11 Update of COM-API
+ Add CM component tests
+ Update QT Testcase "PHM_Recovery_Handler"
+ Increase coverage for configmanagerproject
+ Update sequence Diagrams for dynamic FG registration at DiagnosticMonitorIF
+ Correct interface name: ComponenState to ComponentState

## PI-2022-V / Release 23-01 / 25.10.2022 - 16.01.2023

### Release 4.1.1 / 10.01.2022

+ Update azure pipeline template version

### Release 4.1.0 / 21.12.2022

+ Update dsl for afterrun timer
+ Product documentation updated according to release 23-01
+ Update QT STM_RequestFunctionGroupStateChanges_QT_PRP
+ Fix requirement id

### Release 4.0.0 / 20.12.2022

+ Update major version for COM, DIA, PHM
+ Made UpdateRequest timeout configurable.
+ Fixed crash when calling createExternalInterfaces() twice
+ Added RULECHECKER_comment
+ Added wait STM startup before starting ExampleApp in QT testcase: STM_NetworkHandle_Configuration.py

### Release 3.1.1 / 12.12.2022

+ Provided hotfix for STM crashed on configmanagerproject.cpp


### Release 3.1.0 / 08.12.2022

+ Integrate NM feature into STM
+ Add UTs, CTs and QTs for NM feature
+ Remove unnecessary dependency execution_manager_configuration
+ Update QT testcase OSM-StateChangeTimeout - derive from test-base-class
+ Resolve inconsistent Thread definition SCA warning

### Release 3.0.0 / 05.12.2022

+ Update major versions for COM, DIA, PHM, PER, EXM, LOG
+ Add SW Arch for OSM default afterrun shutdown
+ Update QT Testcase "Trigger_StateChanges_via_External_Event"
+ Generate flagcfg binaries of STM test apps automatically
+ Update QT Testcase "DiagnosticErrorReportingInterface"
+ Update QT Testcase "PHM_Deadline_Supervision_Failure"
+ Convert SOTA QTs to new base class
+ Fixing CTs
+ Updating SmokeTest and ResetMachine_001
+ Update Plugins loading order
+ Add stateClientCallback to CFunctionGroup
+ Move user documentation from generic to project
+ Support for PlatformFG in DiagnosticMonitor
+ Move STM docs from generic to project
+ Reject UpdateRequest if MachineFg is in the udpated FG list
+ Align Requirements for both repos

### Release 2.1.2 / 25.11.2022

+ Update UT mocks to adapt with DIA v2.3.0
+ Fix CT failed on Sota and Configmanager's testcases
+ Use fixed version of EXM dependencies
+ Revert log version to be compatible with EXM library 2.0.16

### Release 2.1.1 / 21.11.2022

+ Fix stm-interfacesConfig.cmake deployment incorrectly

### Release 2.1.0 / 18.11.2022
+ Update code to adapt with new CIConfigManager interface
+ Add Unit test for empty transactions
+ Implement Dynamic FunctionGroups in DiagnosticMonitor
+ Start supervision handler with disabled supervision for all clients
+ Add Component Test for StartupManager subcomponent
+ Build UT and CT using CMake phony targets
+ Implement qualification test for Recovery Handler with pytatool
+ Centralize the qt testing arxml configuration
+ Add CT for configuration component
+ Implementation of execution errorevent_handling
+ Automatically store conan.lock file in case of a successfull conan install
+ Move DSL file to STM package
+ Use setup-qnx-license-template.yml (setup-qnx-license.yml is deprecated)
+ Update expected result for Adaptive Studio tool output

## PI-2022-IV / Release 22-11 / 16.08.2022 - 24.10.2022

### Release 2.0.4 / 18.10.2022
+ Update solution for cross build stm-generic with same branch name
+ Fix Component Test failed for persistency
+ Fix sporadically failing updaterequiestinterfaceimpl_UT
+ Remove direct dependency to com-someip
+ Update EXM libs to version 2.x.x
+ Update dependency to PHM version 3.x.x
+ Remove direct dependency to ecucfg-lib, ecucfg-header
+ Add direct dependency to flatcfg-lib, flatbuffers

### Release 2.0.3 / 05.10.2022
+ Update to use major changes from PHM version 3.0.0
+ Update to use major changes from DIA version 2.0.0
+ Update ARXMLs to AR21-11 schema
+ Remove AR20-11 option from STM code
+ Add FGM component tests
+ Fix PCC findings-update-tests
+ Move hardcoded FunctionGroup and FG stateconfiguration to corresponding plugins
+ Closing UT coverage gaps
+ Add Component Test for persistency subcomponent

### Release 2.0.2 / 26.09.2022
+ Enable STM qualification tests
+ Ingore versioninfo.cpp in SCA

### Release 2.0.1 / 12.09.2022
+ Fix UT testcases phmrecoveryaction_UT phmrecoveryactionplugin_UT crashed
+ Update mock files
+ Improve the parsing way for test result
+ Apply new test framework for running QT
+ Fix SEH UT failing sporadically
+ Move getFGRecoveryAction to configmanagerproject
+ Add new mock method in StubCIConfigManager class

## PI-2022-III / Release 22-08 / 07.06.2022 - 15.08.2022

### Sprint A / 07.06.2022 - 20.06.2022
+ Fix the FG state recovery when translation state fails
+ AZB-25242 : unit tests for recovery action configuration
+ AZB-25242: initial configuration implementation
+ Fix Linux build
+ AZB-25242: get project-shared-platform compilable again  [Ulrich Schulz]
+ Refactor FGM plugins
+ fsm_parser with classes
+ Centralize ARA::COM instance identifier configuration
+ Update .IgnoreSrcItemList
+ Revert event generation in cmake config stage
+ Fix crash in UT functiongrouproject AR-21-11
+ Update release version in the CMakeLists.txt
+ Improve UT generation out of SMC state machine *.fsm files
+ Add tool for callstack generation and script for evaluation
+ Fix SCA warnings
+ Fix InstanceSpecifier::Create in linux
+ Fix errors when compiling with C++14 without O3

### Sprint B / 21.06.2022 - 04.07.2022
+ Fix compiler warnings
+ Updating Code For Extension kDisabled Enum along AR R21-11 In InitMonitorReason
+ Fix pipeline errors for the new nm component
+ changing testspec w.r.t. covered SWS
+ Prepare for PIPC migration
+ Fix seh dependency to event names
+ Implement ecuresetreq feature
+ Unit Test For main.cpp
+ Fix ut failed with latest googletest package

### Sprint C / 05.07.2022 - 18.07.2022
+ ECU Reset Request Unite Test for SEH
+ Consistence Of Used Thread Model Over STM Libs And Binaries
+ Update DiagMonitorMockApp According To The New Change Of The DiagMonitor API
+ AZB 27891 Rollout new version of ecucfg-configuration and ecucfg-headers
+ Filter duplicated header check

### Sprint D / 19.07.2022 - 01.08.2022
+ Apply new test framework for UT, CT
+ Remove old build files
+ AZB-25242 : configuration of phmrecoveryhandler port
+ Remove VersionInfo code from all subcomponents and repositories
+ Enable the build AR21-11 on Azure
+ Remove PHM process dependency from binary test
+ Simplify FGM plugin communication

## PI-2022-II / Release 22-06 / 29.03.2022 - 06.06.2022

### Sprint A / 29.03.2022 -11.04.2022
+ Extend OSS ignore list
+ Improve the readability of handled event traces
+ Increase code coverage of non-plugin parts of STM by additional unit tests
+ Feauture switch for ar_20_11 introduced
+ Update dia-aap-diagnostic-manager name in cmake configuration
+ Add flatcfg library as a dependent library in the conafile-deamon
+ Increase coverage of FunctionGroupManagerProject with new unit tests
+ Refactor UpdateRequestIF plugin
+ Use reStructuredText directive "literalinclude" for SOTA ResetMachine QTs
+ Fix SCA errors
+ Removed OSM timeout for UCM kIdle state

### Sprint B / 12.04.2022 - 25.04.2022
+ Add UT for ecuresetrequestimpl
+ SOTA component tests are extended by additional cases
+ Update sys variants using conan install instead of git pull in the makefile
+ Add SOTA CTs
+ Deploy a new function group PlatformFG
+ Support unload FG plugins parallel in SOTA prepare update
+ Add testspec for SmokeTest
+ Add STM_USES_STATIC_LINKING macro when building plugins used in both CT and UT
+ Add QT test case for full DynamicSotaUpdate sequence

### Sprint C / 26.04.2022 - 09.05.2022
+ UpdateRequest IF - Change reload ecucfg behavior at VerifyUpdate
+ Update return value to update request interface
+ Add direct dependency to ecucfg-configuration
+ Revise Trigger StateChanges via External Event QT
+ Link test results of TriggerStateChangeViaExternalEvent QT into docs-as-code
+ Reorganize STM docs-as-code chapter structure
+ Add CTs to scripts/do_run_tests_remote.sh
+ Resolve compiler warnings
+ Enable Trigger State Changes via External Event QT test suite in pipeline
+ Stop eventloop in the destructor of derived classes
+ Remove getThePlugin
+ Fix ~EcuResetRequest() not available in UT
+ Add ruleset file deployment-ruleset.yml
+ Add UpdateSession Timeout testcase
+ Add prototypical implementaton PHM RecoveryHandling
+ Update test specification in diagnostic error reporting interface QT
+ Add  QT test results statically to docs as code
+ Add CPlugin

### Sprint D / 10.05.2022 - 23.05.2022
+ Add phmrecovery unittests and local framework
+ Update review checklist
+ Add user_documentation.md into detailed_design.rst
+ Update test specification of STM-QT-OSM-StateChangeTimeout
+ Extend project repo unit tests to reduce coverage gap - FSM
+ Update test specifications of test cases RequestFGStateChange
+ Update deployment ruleset(s) and deployment rulesets to conanfile package method.
+ Align Docs-As-Code documentation to VRTE standard layout
+ Support local code coverage report
+ Update AR-21-11 EXM StateClient API in the FunctionGroup and FunctionGroupState
+ Adapt to stm_generic SM API changes
+ Converted arxml files to AR20-11
+ Add codecoverage package dependency
+ Hotfix: Dummy implementation for getFaultDetectionCounter() callback to avoid exception in DIAG
+ Enable synchronized build for stm_generic and stm_project
+ UpdateRequest IF - Clear persisted value of verify-fg-list at PrepareRollback
+ Remove test code from coverage metrics on Azure pipeline
+ Refactor test_runner.sh

## PI-2022-I / Release 22-04 / 01.18.2022 - 03.28.2022

### Sprint A / 18.01.2022 -31.01.2022
+ Adapt OSM logic for UpdateRequest ResetMachine
+ Make updaterequest mock app traces visible and analysible in qual tests
+ Added limitation of Cmake path length on Windows build in FAQ
+ Use CPluginManager::get with plugin type in EH
+ Remove ucm package manager interface
+ Use RemoveFromList in componentgroup.cpp
+ Add algorithm for std::find
+ SOTA Stitching
+ Added generated source code from SCM for AddFG, RemoveFG
+ Usage of SOTA events in Update Request implementation
+ Remove cmake/aracomStubsGenerator.cmake
+ Update Makefile
+ Introduce new function group to support dynamic SOTA tests

### Sprint B / 01.02.2022 - 14.02.2022
+ Fix stmcheck.py
+ Fix smcosmvrte_UT
+ Fix pre-commit-config for supporting cscanner invokation on Windows
+ Deny StartUpdate when not in OSM RUN
+ Update pre-commit hook
+ Use special state request for AFTER_UPDATE
+ Disable SCA on IF package creation
+ Add quotes to persistency handler traces
+ Remove prefix "osm::" from consumers of generic OSM events
+ Change dependency from googletest to googletest-vrte

### Sprint C / 15.02.2022 - 28.02.2022
+ Remove invalid  emails in the Jenkins file
+ Fixing ara/phm include
+ Remove CM Reference from EH
+ Remove Windows bat files from Dev repos
+ Use SMC generator 4.7.2 instead of 4.6.1
+ Replace strevent() with getEventInfo() calls
+ Fix failed build on azure pipeline
+ Update Mock class of Persistency Handler and use it in update interface unit tests
+ Return value removed in ReportMonitorAction
+ Fix out-of-bounds access
+ Add parameterized SOTA CTs
+ Filter compile warnings and publish them
+ Improve wait for state transition at UpdateRequest
+ Fix failed build because of changing dlt lib path
+ Introduce event parser in STM project

### Sprint D / 01.03.2022 - 14.03.2022
+ Fixed issue OSM not run into UPDATE state after requesting UpdateRequest ResetMachine
+ Adjusting the Update Request timeout logic
+ QT for PrepareUpdate
+ Remove obsolete "old style" event definition header files
+ Add QT test case for VerifyUpdate
+ Add QT testcases for Dynamic SOTA StartUpdate session
+ Add a bunch of event definition files
+ First implementation of ECUResetRequest interface
+ Add port configuration for ECUREsetRquest Interface.
+ Remove unused CT main.cpp
+ Inheritance in FGM project
+ Synchronize with event parser changes in STM generic
+ Activate readme-files for docs as code
+ Add DLT logs for UpdateRequest IF to be used for QTs
+ Add QT testcase 0005 Dynamic SOTA Negative Response
+ Exclude *.rst file when creating qt image on Jenkins
+ Improve QT documentation in docs as code
+ Support to create subfolders in the QT testsuite folder
+ Add SOTA QTs for the "ResetMachine" command
+ Fix path of QT reports in the Azure artifacts
+ Allow alternative path to generic lib in copy_to_target.sh
+ Fixing QTs because traces in CM changed
+ Adapt to DIA AR21-11 interface (for monitor + conversation)
+ Fix Persistency initialization issue on QT test cases
+ Do not create Interfaces twice in update request procedure
+ Fixing the linking error of stm to phm libs
+ Fixing error of the build on the RCAR variant
+ Remove dependency to PHM lib from UTs
+ Consider exported STM generic event definitions for FGM and SM

## PI-2021-V / Release 22-01 / 19.10.2021 - 13.12.2021

### Sprint A / 19.10.2021 - 01.11.2021
+ Add new tool to support running QT in the STM
+ Updated doxygen documentation for OSM source code in stm-project
+ First adjustments on UpdateRequest handling event string-based logic
+ Adding unit tests for fsmupdatefgimpl_UT and triggerinout_updatefg_UT
+ Updating event handling logic on UpdateFG as DefaultFG
+ Modify persistency CT as per deployed config
+ SCA Fixed "undefined-externs" and "check_definition_duplicate" errors
+ Renaming DynamicSotaFg unto UpdateFG
+ Fix qualification tests as per ecucfg 20-11 changes
+ Update sca include paths after conan rollout
+ Modify helper scripts in accordance with conan changes
+ Deploy stm binaries in /opt/vrte/stm-project/ folder
+ Adjustments to ResetMachine after last SprintIP changes
+ Fix includes for SCA
+ Added flag to not discard library
+ Removed lines causing STM build hang
+ Support conan build
+ Added dummy application to be assigned to default FG

### Sprint B / 02.11.2021 - 15.11.2021
+ Adding new tests caused by the introduction of the StartUpdate on helper and implementation, and modifiy the old ones
+ Remove legacy code in the triggerinoutwrapper
+ Create detailed design description for FGM in docs as code
+ 1aa6d9f Merged PR 7299: Implementation of features azb-14078 and azb-14079
+ Updated Jenkinsfile_VRTE_stm-aap-state-manager-project-shared-platform-if - increased timeout for high-load situations
+ Split FunctionGroup lists in regards to specific update sequence calls
+ Improve qualification test

### Sprint C / 16.11.2021 - 29.11.2021
+ Add new phm library in dependency file
+ Change Function Group "MachineState" to "MachineFG"
+ Add phm-recovery-lib to conanfile
+ SWQT - Create Test ECUcfg using ARXML files
+ UpdateRequest handling event requests using event and data
+ Fix pipeline build failure with mockrecovery & new re-define osm events
+ Fix build failure of updaterequest feature
+ Unittest: Fix build failure of MockRecoveryAction
+ Prototype the PHM Recovery Handling in STM
+ Fixing pre-commit findings
+ Fixing clang-format and stmcheck.py findings
+ Initial CT test for SOTA
+ Remove C++11 setting from CMakeLists
+ Add sequence diagram stmrecoveryhandler
+ Add event configuration for SOTA according to the SOTA sequence diagrams in stm generic documentation

### Sprint D / 30.11.2021 - 13.12.2021
+ Disabling PersistencyHandler at unit tests level
+ Fix OSM state transition failed
+ Enable QTs on Azure
+ Updated to ecucfg-configuration=1.1.2
+ Com ar20-11 migration
+ Don't report kTerminating to EXM as per AR20-11
+ Persistency handling at update request plugin
+ Adapte the EXM stateclient AR 20-11
+ Handling return value after ecucfg reload during VeriyUpdate call
+ Provide composite component description
+ Updated FAQs
+ Fix namespace usage
+ Add return value to method reloadEcuCfg()
+ Fixing failing unit tests after removing getFGDataInfoList()
+ Renamed googletest to googletest-vrte and verified.
+ Trigger EcuCfg reload when UpdateRequest::VerifyUpdate is called
+ Solving SCA warnings update request

## PI-2021-IV / Release 21-10 / 10.08.2021 - 18.10.2021
### Sprint A / 10.08.2021 - 23.08.2021
+ Updated azure-pipelines_stm-aap-state-manager-project-shared-platform-if.yml
+ Updated azure-pipelines_stm-aap-state-manager-project-shared-platform.yml
+ Merged PR 4508: [Story 5183] Rollout of new Azure pipeline development concept
+ Merged PR 4524: azb-9084-Migrating-UpdateRequest-Part_1_Unit_tests_into_develop-vrte
+ Merged PR 4625: Fixes for graceful shutdown
+ Merged PR 4748: Moved generation of ara::com files to central folder for 2 plugins
+
### Sprint B / 24.08.2021 - 06.09.2021
+ Merged PR 4877: Story #8352: Move VRTE platform to LOG R20-11
+ Merged PR 4954: setup doxygen for docs as code
+ Merged PR 4758:  Addtional error handling in TriggerInOut_{StateGroup} interface
+ Merged PR 4385: [Story #9836] Update OSM to adapt SOTA update sequences
+ Merged PR 4637: Add the business implementation of ConfigManager component
+ Merged PR 4748: Moved generation of ara::com files to central folder for 2 plugins
+ Merged PR 4625: Fixes for graceful shutdown
+ Merged PR 4524: azb-9084-Migrating-UpdateRequest-Part_1_Unit_tests_into_develop-vrte
+ Rollout of new Azure pipeline development concept

### Sprint C / 07.09.2021 - 20.09.2021
+ Load external interface plugin based on config
+ Updated sca custom include path
+ Use stm_generic lib from stm-aap-state-manager folder
+ Changes requires to get codecoverage
+ Dynamic Function Group Update for the Trigger of the Function Group States
+ Fix the copy path of libctchota.so in do_run_tests_remote.sh file
+ Implement the data reading from ECUCFG 20-11
+ Update SCA custom config file

### Sprint D / 21.09.2021 - 04.10.2021
+ Update request interface reset Machine implementation and unit test
+ ComponentManager Plugin Reload
+ Update stmcheck.py to accept PiNTeam copyright header
+ The business implementation of FGM plugin reloading
+ Added copyright information to cpp files in PiNTeam code.
+ Initial commit for copyright correction
+ Updated EH documentation
+ Include src, libs folders for Static Code Analysis
+ Implement reloading ECUCFG in Verify session
+ Update the project version in the cmake
+ Migrated usage of ara::phm::SupervisedEntity class to ar20-11

## PI-2021-III / Release 21-08 / 01.06.2021 - 09.08.2021
+ STM project repository is able to build against Linux Ubuntu 18.04 assuming the right SDK (Pin-Team) is available
+ STM supports an additional FunctionGroup "DynamicSotaFg" for first demonstration of Dynamic Sota use cases
+ first implementation of UpdateRequest-20-11 Interface for UCM interaction
+ STM-SWQT are running in VRTE Jenkins pipeline now
+ Docs as code: Requirements, user documentation migrated, architecture: basic folder structure created.
+ Codebase migrated to QNX7.1
+ Diagnostic Monitor Interface migrated to AR20-11
+ Diagnostic Conversation Interface migrated to AR20-11
+ string type used in several Service Interfaces
+ Safety:multiple returns are removed

## Known limitations
+ UpdateRequest --> StartUpdate session not completely supported
+ Dynamic Sota MachineReset uses case not supported yet
+ Unit tests for UpdateRequest Interface not complete
+ comprehensive architectural description via docs as code is missing
+ Safety:with expectations for a new Misra rules update dynamic casts are not removed

### Sprint A / 01.06.2021 - 14.06.2021
+ Use string type in TriggerInOut Interface
+ update externalLibraries.cmake
+ Moved external interface common implementation to src and include folder
+ multi-package rollout ara-log/dlt
+ Remove dependency to MachineManifest
+ Use CTimeoutThread in FSM Manager OSM
+ Update for ExM thread
+ Create the prototype for restart use case on PRP
+ Fix compiler warnings
+ Boost Removal
+ Add setter for TriggerInOutWrapper timeout duration
+ Speed up fsmmanagerosm UT
+ Remove dynamic casts
+ Fixing stmcheck.py and clang-format warnings

### Sprint B / 15.06.2021 - 28.06.2021
+ Support data field for events
+ Use string type in ComponentStateStatus and ComponentStateRequest
+ Change interface names to I<Foo>
+ Add stopExtenalInterfaces function to destroy external interfaces
+ Synchronized build mechanism for generic and project in Azure
+ De-register plugins with EH on exit
+ Fix for getPluginName

### Sprint C / 29.06.2021 - 12.07.2021
+ Modified ara::diag::Convsersation header mock in accordance with DIA changes
+ MockEcuCfg: sync with the change from ecucfg team
+ MockEcuCfg: sync with the change from ecucfg team
+ Increased timeout for diag inactivity in fsmmanagerosm_UT
+ Remove dependency to aapcel. Use Platform_types directly from vrte_fs tool.
+ QNX 7.1 migration
+ Migrated ara::diag::Conversation interface to ar20-11 standard
### Sprint D / 13.07.2021 - 26.07.2021
+ Migration of DynamicSotaFg implementation
+ ReleaseNotes and Know Limitations from Feature perspective  added for release21-08
+ Update change using plugin from shared_ptr to weak_ptr
+ Excluse VRTE_CT folder when running coverage
+ Support to run SWQT testcases on cloudia
+ Migrate persistency handler to ara::per ar20-11
+ Multi return functions turned into single return
+ STM-project Linux additions
+ Migrate Diagnostic Monitor to ar20-11 version
+ AddingARXML and Hadl files for UpdateRequest R20-11
+ Create prototype implementation for ecucfg component
+ include review checklist templates

### Sprint IP / 27.07.2021 - 09.08.2021
## PI-2021-II / Release 21-06 / 23.03.2020 - 31.05.2021
### Sprint A / 23.03.2021 - 06.04.2021
+ Add the script to check the comparison of the memory (binary and libraries) size
+ FSM UT
+ fgm: Improve error handler of Preconstruct StateClient
+ Change PluginManager from DynamicLinking to StaticLinking
+ sdk_release: correct the vrte dependencies sdk path
+ osm: mapping the shutdown event
+ fgm: fix the name of defaultfg plugin
+ FsmParser: Add FSM Parser to create png image
+ Rollout CScanner version 2.4.0
+ Run debug plugins in main()

## PI-2021-I / Release 21-03 / 12.01.2020 - 22.03.2021
### Sprint A / 12.01.2021 - 26.1.2021

+ Fsm_Parser: Add fsm_parser script
+ Test framework: Remove sudo permission of docker commands
+ Test framework: Add first smoke test case
+ OsmStateNotifier plugin
+ Update unittest for osm project RTC1-1024066 Update testcase for OSM project to pass coverage
+ Do not glob files in stmcheck.py
+ Fix stmcheck image parsing.
+ Arxml Update
+ vrteb module update
+ Test framework: SWQT - update dlt logs
+ Doc: Add fsm diagram to Doxygen (HTML/PDF) documentation
+ Update unittest for OSM Fsms
+ FGM unittest: remove MockExecErrorDomain
+ Add option "disable-ctc" in the do_run_tests_remote.sh
+ Doc: Run fsm_parser again to update pictures
+ Doc: Add graphs for all statemachines
+ Remove outdated setup for checking forbidden keyworks

### Sprint B / 26.01.2021 - 09.02.2021

### Sprint C / 09.02.2021 - 23.02.2021
+ Merged PR 423: MVP for rollout of AAP SWE middleware pipeline to Common ADO org
+ Merged PR 655: Sync develop_prp with Azure
+ Event Handler Refinement
+ Sync changes from develop branch of CM-Gerrit to mainline branch of azure repo
+ Remove unnecessary events.

### Sprint D / 23.02.2021 - 09.03.2021
Build script
TriggerIn_Generic Interface
Meged PR 807: [ WI 559498 ] Deprecation of InitLogging() API
Corrected the package name for interface arxml
