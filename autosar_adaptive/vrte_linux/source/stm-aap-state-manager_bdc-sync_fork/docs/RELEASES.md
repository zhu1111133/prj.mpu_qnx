# Release Notes

## PI-2023-II / Release 23-06 / 28.03.2023 - 05.06.2023

### Release 9.0.0 / 30.05.2023

+ Include event parser in SDK
+ Update CIPersistencyHandler interface to verify persistency initialization
+ Harmonize timeout values for function group management
+ Remove extended SCA warnings non-boolean-if-condition

### Release 8.0.0 / 11.05.2023

+ Update EXM version to 5.0.0
+ Implement new mocks for CIFunctionGroup and CFunctionGroup
+ Move subdir creating from config to build stage
+ List of uncovered and covered files for codecoverage
+ Integrate code coverage pipeline monitor tool

## PI-2023-I / Release 23-04 / 17.01.2023 - 27.03.2023

### Release 7.0.0 / 27.02.2023

+ Pass CIConfigManager as const
+ Fix member-function-in-struct SCA warning
+ Allow forced STM reset via FGM Alive-Supervision
+ Remove extended SCA warnings: function-return-unused
+ Refactor OSM plugins
+ Resolve SCA warning - check_invalid_directive
+ Add SCA diff report generator
+ Increase UT coverage
+ Improve CMake to not always build UTs together with library

### Release 6.1.0 / 23.02.2023

+ Support to transfer hardcode to configuration

### Release 6.0.0 / 20.02.2023

+ Update EXM version to 4.0.0
+ Update gtest version to 1.12.2
+ Remove SCA Violations in T.Metric
+ Remove SCA warning - implicit override
+ Remove SCA warning parameter name match
+ Solve underlying-cvalue-conversion alarms
+ Remove member-function-missing-static alarms
+ Remove SCA warning - bitop type
+ Remove fortify source compiler warning
+ Fix remaining compiler warnings
+ Integrate SCA tool procedures into Makefile

### Release 5.0.0 / 11.01.2023

+ Change stm-generic-lib to static library
+ Remove stm-generic-ut library
+ Remove excluding duplicate files from SCA configuration file

### Release 4.0.0 / 06.01.2023

+ Finalize Alive-Supervision to be ready for use by to be supervised clients
+ Resolve "duplicate file in preprocessor config" SCA error

## PI-2022-V / Release 23-01 / 25.10.2022 - 16.01.2023

### Release 3.5.0 / 20.12.2022

+ Support the STM configuration parameters in the configmanager class
+ SCA warning resolution - Establish threading library consistency across source and test artifacts

### Release 3.4.1 / 14.12.2022

+ Change log level for Alive supervision failure

### Release 3.4.0 / 06.12.2022

+ Add NmConfig class to stm-generic and update configManager API with the new method

### Release 3.3.0 / 05.12.2022

+ Update EXM version to 3.x.x
+ Cleanup doc as code - moved to stm-project
+ Resolve type conversion compiler warnings in EH queue utilization calculation

### Release 3.2.0 / 18.11.2022

+ Update CIConfigManager interface
+ Fix SCA warning by splitting thread class in EXM and STD headers

### Release 3.1.1 / 14.11.2022

+ Event Queue size increased to 20 based on current FGs(defaultfg, machinefg an platformFG) implementation

### Release 3.1.0 / 08.11.2022

+ Update SW architecture documentation for STM-NM
+ Cleanup conan recipe
+ Add feature automatically store conan.lock file for every successfully "conan install"

### Release 3.0.0 / 24.10.2022

+ Extend EH to support the Alive-Supervision

## PI-2022-IV / Release 22-11 / 16.08.2022 - 24.10.2022

### Release 2.1.1 / 18.10.2022

+ Add standard report
+ Fix requirement status
+ Update architecture doc
+ Add Admin data and respective EXT_Req to NM
+ Remove dependency from stm-common to stm-eh

### Release 2.1.0 / 13.10.2022

+ Specify VariantDataPackageVersion for the swe-aap-exttemplate.yml
+ Update EXM libs version to 2.x.x
+ Add breaking changes gitflow for semantic versioning
+ Suppress M2008.3.2.2-required, M2008.3.2.4-required in thread.hpp
+ Add function convert string to uint64
+ Build UT and CT usings CMake phony targets
+ Closing UT coverage gaps

### Release 2.0.2 / 19.09.2022

+ Use range version for dependencies

### Release 2.0.1 / 30.08.2022

+ Create conan_list_stable_versions.py
+ Updated UT mock files to be consistent in file name and namespace
+ Add missing build dependency from unit test modules to event_name_generator
+ Add more traces to the build process.
+ Add missing mock method getFGRecoveryAction
+ Introduce subcomponent "Supervision Handler"
+ Add method getFGRecoveryAction to CIConfigManager

## PI-2022-III / Release 22-08 / 07.06.2022 - 15.08.2022

### Sprint A / 07.06.2022 - 20.06.2022
+ Fix ut failed with latest googletest package
+ Update functiongrouphelper and funcgroupeventobj class
+ Move implementation of method from header file to cpp file
+ Fix eventname generation
+ Refactoring FGM Plugins
+ Add m_recoveryActions to FunctionGroupInfo
+ Extend component diagram of the component manager
+ Update doc configuration recovery handling
+ Update .IgnoreSrcItemList
+ Revert event generation in cmake config stage
+ Update new version of stm-generic-lib
+ Remove unused CIStaticPluginsHandler
+ Move find_package for executionclient to externalLibraries.cmake
+ Fix SCA warning

### Sprint B / 21.06.2022 - 04.07.2022
+ Extend detailed design of the "Alive-Supervision" - Part 2
+ Create a detailed design (draft) for the "Alive-Supervision"
+ NM subcomponent implementation on stm-generic
+ Changed status of SWS_SM00203

### Sprint C / 05.07.2022 - 18.07.2022
+ Extend detailed design of the "Alive-Supervision" - Part 5
+ Updated nm.events
+ Extend detailed design of the "Alive-Supervision" - Part 4
+ task 24074 migrating STM-NM SW Arch
+ ECU Reset Request Documentation
+ Fixed all PWI findings w.r.t. Product documentation
+ Task 26852 Added new events and updated UT test file
+ Fix sca error related to nm due to file duplication
+ Extend detailed design of the "Alive-Supervision" - Part 3
+ Consistence of Used Thread Model Over STM Libs and Binaries

### Sprint D / 19.07.2022 - 01.08.2022
+ Update architecture documentation
+ Enable the build AR-21-11 on Azure
+ Simplify FGM plugin communication
+ Remove old build files
+ Apply SWE test framework for running UT.

## PI-2022-II / Release 22-06 / 29.03.2022 - 06.06.2022

### Sprint A / 29.03.2022 -11.04.2022
+ IgnoreSrcItemList extended
+ Update Makefile to use conan install for sys variants changes
+ Reorganize STM docs-as-code chapter structure
+ Got rid of events related to UCM Idle state timeout
+ Updated SOTA sequences
+ Remove unsued OSM client code
+ Only trace actually handled events
+ Add CMockPersistencyHandler
+ Remove component state dependencies from StartupManager
+ Remove CIStartupManagerClient
+ Remove obsolete "old style" event definition header files

### Sprint B / 12.04.2022 - 25.04.2022
+ Add ruleset file deployment-ruleset.yml
+ Use of Known-limitation template in docs as code
+ Update SWS to AR_SWS_SM-21-11_16852
+ Stop Eventloop in destructor to avoid further callback invocation
+ Add CPlugin
+ Remove _bin in make clean and fix a compiler warning
+ Remove duplicate header install
+ Rename CEventInterface to CIEventAcceptor
+ Introduce transition from Prepare_Update and Prepare_Rollback to Stop state in docs
+ Doc / Add cross references from SC to related Detailed-Design
+ Extend user documentation of CM
+ Rename CEventInterface to CIEventAcceptor
+ Updated req to 21-11 including status update
+ Extend user documentation of CM
+ Deploy a new function group PlatformFG

### Sprint C / 26.04.2022 - 09.05.2022
+ Initial concept for RecoveryHandling
+ UpdateRequest IF - Change reload ecucfg behavior at VerifyUpdate
+ Docs-As-Code / Show doxygen documentation of "tests" (namespace "testing")
+ Add work around solution to avoid getting external interface plugin error of PlatformFG
+ Remove getThePlugin
+ Update ext + vrte requirements

### Sprint D / 10.05.2022 - 23.05.2022
+ Update detail design description for CM in doc-as-code
+ Update deployment ruleset(s), add deployment rulesets to conanfile package method.
+ Update detail design description for CM in doc-as-code
+ Incorportate the UT results into the generated documentantion
+ Align Docs-As-Code documentation to VRTE standard layout
+ Stop sleeping in SM
+ Support local code coverage report
+ Create detailed design description for EventHandler in docs as code
+ UpdateRequest IF - Clear persisted value of verify-fg-list at PrepareRollback

## PI-2022-I / Release 22-04 / 18.01.2022 - 28.03.2022

### Sprint A / 18.01.2022 -31.01.2022
+ Introduce event parser
+ Rename UCM-DIAG-MockApp to DIAG-MockApp in documentation
+ Remove osm ucm_activity_idle/not_idle event
+ Add getter to CPluginManager to be able to filter for type.
+ Remove osm ucm_activity_idle/not_idle event
+ Stitching SOTA
+
### Sprint B / 01.02.2022 - 14.02.2022
+ Consolidate event parser and introduce class "CEventNames"
+ Fix pre-commit-config for supporting cscanner invokation on Win machines
+ Update pre-commit hook
+ Run event parser in cmake config stage instead of cmake build stage
+ Document Build Instructions
+ Add missing statemachine ID in "eh.events"
+ Add statemachine-mask define to generated event header
+
### Sprint C / 15.02.2022 - 28.02.2022
+ Add missing export of files "fgm.events" and "sm.events"
+ Add event definition file for FGM and SM
+ Remove invalid email in the Jenkins file
+ Remove CM reference from EH
+ Add unit tests for class CEventNames
+ Remove Windows bat files from Dev repos
+ Access event names via class CEventHandler
+ Increase polling interval for startup state
+ Add "make install-library-qemu"
+ Filter compiler warnings and publish them
+ ECUResetRequest sequences

### Sprint D / 01.03.2022 - 14.03.2022
+ Remove error message in stm_unittest()
+ Inheritance in FGM
+ Add event definition file "cm.events" for CM
+ Create detailed design description for PluginManager in docs as code
+ Update known limitations and cleanup tests
+ Fix for binaries vs components in docs-as-code
+ Move ComponentStateStatus events to EH
+ Create detailed design description for common in docs-as-code
+ Fix sender of component state response events


## PI-2021-V / Release 22-01 / 19.10.2021 - 13.12.2021

### Sprint A / 19.10.2021 - 01.11.2021
+ Update SW architecture, SW component in docs as code for ConfigManager
+ Create detailed design description for osm as docx-as-code
+ Update PR Review templates
+ Fixed copy_to_project.sh script to adapt new path of rb-stm on teh target
+ FGM: update userdoc in as docx -as-code
+ Support conan build

### Sprint B / 02.11.2021 - 15.11.2021
+ Created reports on DocsAsCode
+ Updated Jenkinsfile_VRTE_stm-aap-state-manager - increased timeout for high-load situations
+ Add State Diagram for SOTA
+ adding first test documentation to docs-as-code

### Sprint C / 16.11.2021 - 29.11.2021
+ Diasbling USE_EXM_THREADS on Linux
+ Make EH handleEvent method virtual to be able to override it at project side
+ Requirements Update + Verification Criteria added
+ Remove C++ 14 compiler flag
+ Fix bug in FGM when handling invalid fg event strings
+ Create detailed design description for FGM in docs as code
+ Update sequence diagrams
+ Filter FG events

### Sprint D / 30.11.2021 - 13.12.2021
+ Removed deprecated docs/md_copy
+ Known-limitations file added to documentation to make it transparent to the user
+ Matching SOTA diagram StopUpdateSession to AR-2011
+ Adding persistency Start/Stop and SystemStartup sequence
+ Create detailed design for StartupManager in docs-as-code
+ Update SOTA diagrams with UCM and PersistencyHandler
+ Improve event broadcast traces
+ functiongroup: change name of getstate action
+ Create virtual default constructors
+ Fixed general systemstartup sequences; add system startup sequence considering update session
+ Add return value to method reloadEcuCfg()
+ Updated conanfile-lib.py: Renamed googletest to googletest-vrte and check the changes working or not.

## PI-2021-IV / Release 21-10 / 10.08.2021 - 18.10.2021

### Sprint A / 10.08.2021 - 23.08.2021
+ Updated azure-pipelines_VRTE_stm-aap-state-manager.yml
+ Rollout of new Azure pipeline development concept
+ Build stm_generic lib as shared lib
### Sprint B / 24.08.2021 - 06.09.2021
+ Setup doxygen for docs as code
+ Add SOTA sequence diagrams
+ Modified sequence diagram of TriggerInOut_{StateGroup} handling
+ Business implementation of Plugin manager functionality: dynamic reloading plugins
+ Add the business implementation of ConfigManager component

### Sprint C / 07.09.2021 - 20.09.2021
+ Added new plugin types for external interface plugins
+ FGM : Support data field for events
+ Update User documentation for Common part in docs as code
+ Update User documentation for StartupManager in docs as code

### Sprint D / 21.09.2021 - 04.10.2021
+ ComponentManager Plugin Reload
+ Update stmcheck.py to accept PiNTeam copyright header
+ Update EH documentation
+ The business implementation of FGM plugin reloading
+ Include libs for SCA
+ Update user documentation for ConfigManager in docs as code
+ Update User documentation for OSM in docs as code
+ Add requirements for UpdateRequest feature
+ Docs - Autosar_SWS_Statemanagement AR-20-11 migrated to mainline
+ Implement reloading ECUCFG in Verify session
## PI-2021-III / Release 21-08 / 01.06.2021 - 09.08.2021
### Sprint A / 01.06.2021 - 14.06.2021
+ Update for ExM Thread
+ Boost Removal
+ Fix bug in component manager

### Sprint B / 15.06.2021 - 28.06.2021
+ Support data field for events
+ Add minor modifications in requirements for better documentation toctree
+ Added productive requirements file.
+ Preparation for requirements import
+ Align interface names
+ Add function to stop external interface
+ Initial setup of docs as code
+ Sw-components added exemplarly
+ Add very basic docs
+ Initial setup for x as code

### Sprint C / 29.06.2021 - 12.07.2021
+ review templates + arc folder structure added
+ Removed redundant test in timeoutthread_UT
+ Remove the lines for testing purpose in the build script
+ Changes for QNX7.1
+ Merge to develop-vrte Linux Additions for PINTeam infrastructure

### Sprint D / 13.07.2021 - 26.07.2021
+ Add feature unload and reload plugins to pluginManager
+ Excluse VRTE_CT folder when running coverage on Jenkins pipeline
+ Introducing local flag, handling permision access in pinteam pipeline
+ Multi return functions turned into single return
+ Update do_clang_format.sh and add empty UT for ecucfg
+ Create prototype base class for ecucfg component

### Sprint IP / 27.07.2021 - 09.08.2021

## PI-2021-II / Release 21-06 / 23.03.2020 - 31.05.2021
### Sprint A / 23.03.2021 - 06.4.2021

+ Fix build for LLVM
+ Add option to load plugins statically not using dlopen
+ Jenkins: Create review of changed documentation
+ Readme: Change pathes in ReadmeFile to match repo names
+ Add missing header
+ Rollout CScanner version 2.4.0
+ Doxygen: Also make sure _log dir is created
+ Readme: Correct script to generate Readme documents
+ Doxygen: Correct doxygen generation errors
+ Allow CM plugins to broadcast events
+ Add 'debug' plugin type

### Sprint B / 06.04.2021 - 20.04.2021
+ Fix crash in CComponent
+ Update stmcheck.py
+ Phm Interface changes
+ Update script for rqm integration
+ Publish SCA report in the quality package.

### Sprint C / 20.04.2021 - 04.05.2021
+ Fix crash in OSM UT
+ Add /opt/vrte/lib path to UT
+ Fix do_checkout_dependencies* script exit with failure

### Sprint D / 04.05.2021 - 18.05.2021
+ Improve traces
+ Fix bug in CTimeoutThread
+ Add notes on template testing to CThread UT

## PI-2021-I / Release 21-03 / 12.01.2020 - 22.03.2021
### Sprint A / 12.01.2021 - 26.1.2021

+ README:After review with Denso FAQ added
+ Split FsmManager OSM into 2 plugins
+ Doc: move log file to _log folder
+ Add option "disable-ctc" in the do_run_tests_remote.sh
+ Doxygen: Move generated files also into _release_doc folder
+ Change name of utesteventhandler.cpp to eventhandler_UT.cpp for uploading to RQM
+ ReadmeDoc: Add all png-images in stm_project also to the readme.zip
+ Remove outdated setup for checking forbidden keyworks

### Sprint B / 26.01.2021 - 09.02.2021

### Sprint C / 09.02.2021 - 23.02.2021
+ Merged PR 661: rollout of astree
+ wi 562742 Merged PR 422: MVP for rollout of AAP SWE middleware pipeline to Common ADO org
+ Event Handler Improvements
+ fgm: update readme of review points pin team
+ fgm: improve unittest coverage
+ Merged PR 450: wi 480444 multi-package for EXM
+ Merged PR 509: [Story 535583] CScanner migration to common org
+ Updated Jenkinsfile_VRTE_stm-aap-state-manager to introduce Astree in pipeline
+ Removed CodeGuide as Astree will be SCA tool. astree and sca-wrapper are added
+ Applied autofix
+ Merged PR 355: [Story 525939] Rename Forbidden Keyword Scanner as CScanner

### Sprint D / 23.02.2021 - 09.03.2021
+ Update the unit tests for Startup Manager component
+ ComponentManager Redesign
