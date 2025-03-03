###########################
Delivery Notes EXM
###########################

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

