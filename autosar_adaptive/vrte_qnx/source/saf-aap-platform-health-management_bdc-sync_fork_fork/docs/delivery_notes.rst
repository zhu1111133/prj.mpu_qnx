###############
Delivery Notes
###############

****************************************
12.3.2 (R24-08) release (AUTOSAR R21-11)
****************************************

Internal:
---------
- Minor: #75509 Fix version info

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
12.3.1
******

Internal:
---------
- Minor: #75509 add safety option to conan recipe
- Minor: #75509 update version requirements for googletest-vrte

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
12.3.0
******

Internal:
---------
- Problem: #73443 Fixed standard report issues and include stress test results into documentation

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
12.2.0
******

- Minor: Updated communication deployment files for SDK
- Minor: Updated documentation for configuring ara::com thread-pool size for RecoveryAction API

Internal:
---------
- Minor: Replaced custom process handler code with pytatoo functions
- Minor: Replaced custom wait_for_matches with pytatoo functions
- Minor: Reduced technical debt for test methods

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
12.1.1
******

Internal:
---------
- Problem: #73520 Fixed pipc-sa compiler error.
- Problem: #73456 Deactivated the compiler option for converting compiler warnings to errors (short-term workaround)

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
12.1.0
******

- Problem: #71631 Restructured known limitations documentation to be compliant to the template.
- Problem: #71025 Removed obsolete FTL file for health channel as health channels are not supported.

Internal:
---------
- Minor: Reduced technical debt for test methods
- Minor: Migrated to swe-aap 11.3.0
- Minor: Updated variant config to use Yocto Kirkstone
- Minor: Introduced heap allocation measurement in binary tests
- Minor: Updated stress tests
- Minor: Replaced test startup scripts with Pytatoo 4 functions
- Minor: Updated configuration elements according to process work instructions
- Problem: #71849 Fixed PHM documentation issue
- Executed delta FMEA for v.11.0.0

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
12.0.4
******

Internal:
---------

- Problem: #73064 Fix RecoveryAction_UT

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
12.0.3
******

Internal:
---------

- Minor: Fix failing unit test.

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
12.0.2
******

Internal:
---------

- Minor: Migrated to VariantDataPackageVersion ~2.19.0

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

****************************************
12.0.1 (R24-06) release (AUTOSAR R21-11)
****************************************

Internal:
---------

- Problem: #72038 Fix wrong executable path in phm-rb_phmd-executable.arxml
- Problem: #72044 Fix compiler warnings in SCT

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

*******
12.0.0
*******

- Explicit IPC migration: switched to COM instance specifier in RecoveryAction
    - No API changes
    - vrte_fs model update command needs to be executed on the ARXML project if recovery notification is configured.
      For further details, please refer to **RecoveryAction Model2Model update** from :doc:`product_doc`

- Introduced changes in generated headers of PHM:
    - Introduced get methods for supervised entity instance specifier and recovery action instance specifier.

- Migrated to ara::core::pmr::thread_safe_memory_resource

Internal:
---------

- Minor: Adapted future/promise to use custom allocator
- Minor: Migration from flatc to vrte-fs
- Minor: DLT log messages are improved
- Minor: Reduced technical debt for test methods
- Minor: Code adaptation for gcc11
- Minor: Upgraded to vrte-fs 10.16.0
- Minor: Improved stability of PHM pipeline
- Minor: Removed PhmEcuCfgTranslator class
- Minor: VRTE.path SDG was added to phm-rb_phmd-executable.arxml as workaround for problem #67648

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
11.6.1
******

Internal:
---------

- Minor: Upgraded to vrteb 8

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
11.6.0
******

Internal:
---------

- Minor: Upgraded to core-types 4.x and pipc-sa 3.x

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
11.5.0
******

- VRTE M2M update for RecoveryAction migration to explicit IPC.
  For further details, please refer to **RecoveryAction Model2Model update** from :doc:`product_doc`
- Defect fix: #62945 Forwarding process executionErrorCode in RecoveryHandler to STM is supported. 
- Defect fix: #64288 Logical Supervision graph is reset when the supervised process terminates.

Internal:
---------

- Minor: Reduced technical debt for test methods
- Minor: Migrated to Pytatoo 4
- Minor: Updated changes for Bulid Flag Harmonization

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

****************************************
11.4.1 (R24-04) release (AUTOSAR R21-11)
****************************************

- Defect: #67589 Fixed incorrect functionGroupMetaModelIdentifier for Recovery Notification

Internal:
---------

- Minor: Migrated to VariantDataPackageVersion 2.18.0

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
11.4.0
******

Internal:
---------

- Minor: Implementation of changes in ProcessStateClient API
- Minor: Reduce technical debt for test methods
- Minor: Migration to swe-aap 10.0.0
- Minor: Activation of new SCA SARIF output format
- Minor: Pilot of ara-dev in pipelines for build and test usecases
- Minor: Added new AI_LICENSE_TLS environment variable
- Documentation: Update FMEA to PHM version >= 10.2.0 
- Problem: #63343 Solved failures from unstable component test and binary test

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
11.3.0
******

- Problem: #62106 Removed duplicate validation from EcuCfg DSLs

Internal:
---------

- Minor: Reduce technical debt for test methods
- Minor: Migrated to pytatoo 3.4, VariantDataPackageVersion 2.17.0 and swe-aap 9.2.1
- Problem: #63343 Solved failures from unstable component test and binary test

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
11.2.0
******

* Minor: EXM supervision is autostarted after PHM initialization is complete.
* Minor: Disabled API RecoveryAction::GetGlobalSupervisionStatus(). API will always return error code ara::phm::PhmErrc::kServiceNotAvailable
  For further details please refer to :doc:`known_limitations`

* Defect fix: #62290: Removed partial implementation of API RecoveryAction::GetGlobalSupervisionStatus().
* Defect fix: #48712: Crashed processes supervision failures are now detected and handled.
* Defect fix: #61824: Fix invalid exit code in case Incorrect PHM daemon start behavior.
* Defect fix: #60060: Fix generation erorr for referencing supervision checkpoints in multiple SWCL's.

Internal:
---------

* Minor: Document and Improve test methods applicablity.
* Minor: Add binary integration tests.
* Minor: prepare migration to vrte-fs v11.x.y.
* Problem: #61543 Fixed memory overflow under stress tests.
* Problem: #59009 Remove duplicate DSL warnings.
* Problem: #58195 Global supervision now only considers change of process state to INITIALIZING or RUNNING (Termination is ignored).

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
11.1.2
******

Internal:
---------

* Minor: Upgraded to VariantDataPackageVersion ~2.17.0

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

****************************************
11.3.0 (R24-01) release (AUTOSAR R21-11)
****************************************

* Problem: #61249 Solved requirement coverage issue 

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
11.1.0
******

* Minor: Adapt to COM package release 10.x.x
* Minor: Increased requirements coverage
* Minor: Upgraded to swe-aap 9.1.0 and ara-dev 2.0.7

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
11.0.1
******

* Defect fix: #59134 Fixed missing installation of header thread_safe_memory_resource.h in conan package

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
11.0.0
******

* Major: Changed the signature of the method RecoveryHandlerAsync(...) in the RecoveryAction Interface
    - ``virtual PmrFuture<bool> RecoveryHandlerAsync(const ara::exec::ExecutionErrorEvent& executionError, 
      TypeOfSupervision supervision)``
    - RecoveryHandlerAsync(...) now uses a pre-allocated memeory for promise resp. future.

* Minor: Extension of RecoveryAction interface and changed existing behaviour: RecoveryAction uses now core types pmr allocator for promise resp. future.
    - Already existing constructor uses a fixed size memory_resource (see ``ara::phm::kDefaultMemoryResourceSize``):
      - ``explicit RecoveryAction(const ara::core::InstanceSpecifier& instance) noexcept(false);``
    - Possibility to set memory_resource size via additional constructor:
      - ``RecoveryAction(const ara::core::InstanceSpecifier& instance, std::size_t memory_resource_size) noexcept(false);``
    - Further details are available here: :ref:`RecoveryAction<ara-phm-recoveryaction>`

Internal:
---------

* Minor: PHM is adapted to IPC deployment changes.
* Minor: Required changes for os-security v2 are implemented.
* Minor: Updated concept, requirements and architecture for EXM supervision.
* Minor: Verification of safety-concept related software requirements
* Minor: Changed string datatype to char array in RecoveryHandlerWrapper.
* Minor: Enabled conan lock for test stages
* Minor: vrte_fs is added as build dependency to conan recipe.
* Minor: Warnings for compiler option "-pedantic" are removed. 
* Minor: AliveReferenceCycle is reduced to check binary testcases with reduced time tolerance.
* Minor: Applied test methods for global supervision
* Minor: Migrated funtatoo to pytatoo
* Minor: Removed SCA warnings (phase 2 and 3) for supervision
* Minor: Updated ASIL rating in software requirements
* Minor: Legacy manual binary tests are removed.
* Documentation: Reporting of requirement-based test is implemented.
* Defect fix: #54449 Maximum values of configuration parameters are checked in DSL file.
* Problem: #57791 Fixed random failure in binary tests for flatbuffer compatibility.
* Problem: #57793 False warning for ExpiredSupervisionTolerance=0 is removed.
* Problem: #57844 Fixed warning for missing attribute <recovery> of <Phm Recovery Action Interface>.
* Problem: #54746 Design decisions are reworked according to process. (PCC findings)
* Problem: #56731 Errors vrte_fs 11.* for are removed.
* Documentation Status: Documented

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
10.2.3
******

Internal:
---------

* Minor: Upgraded to core-types 3.x and pytatoo 3.3.1
* Minor: Upgraded to swe-aap 7.3.1 and VariantDataPackageVersion ~2.16.0

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

****************************************
10.2.2 (R23-10) release (AUTOSAR R21-11)
****************************************

Internal:
---------

* Problem: Solved unintended version changes on main line

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
10.2.1
******

* Defect fix: #48711 Process state notifications for INITIALIZING and RUNNING states are fixed.
    - Process state INITIALIZING is consistently notified to PHM.
    - Timestamp for process state RUNNING is correctly reported to PHM.

Internal:
---------

* Problem: #54670 Updated conan install with option "--update" to fetch remote packages
* Minor: Adapted DSL expected results according to vrte_fs_processor_cli 9.2.0
* Documentation Status: Documented

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
10.2.0
******

* Robustness measure: Configuration values are verified with additional plausibility rules.
    - Detection of missing recovery action for configured supervision of process which is not affiliated to STM/EXM.
    - Detection of very small values of time parameters with respect to PHM daemon cycle
    - Problem #52341: Detection of missing STM affiliation for a process which has a configured recovery notification

Internal:
---------

* Defect fix: #52157 Solved missing transition to expired state if target is not reported before process deactivation in 
  current daemon cycle
* Defect fix: #53315 Solved traceability findings for architecture and documentation
* Problem: #48566 Reduced the delay in reporting checkpoint events in binary tests
* Problem: #51224 Improved conan builds with download cache
* Problem: #48536 Stored FMEA results
* Minor: Extended/Improved test methods for unit tests for Logical supervision, Deadline supervision, Local supervision 
  and Factory component.
* Minor: Tagged test methods for unit tests and component tests
* Minor: Updated concept and requirements for handling of crashed processes
* Minor: Upgraded to com-communication-manager 9.x and pytatoo 3.2.1
* Minor: Downgraded to swe-aap 7.1.1 to avoid documentation/reporting problems
* Minor: Removed SCA warnings for watchdog, logging, recovery, timers, phmlib, common, ifappl, ifexm, factory, 
  daemon and ipc
* Minor: Adapted DSL expected results according to vrte_fs_processor_cli 9.4.0
* Minor: Updated stress tests for mode dependent supervisions 
* Documentation: Updated customized sphinx report for tagging test method
* Robustness measure: Updated robustness measures for supervision
* Robustness measure: Removed obsolete MockExecutionClientExt header
* Robustness measure: Removed potential false positive tests
* Robustness measure: Replaced legacy ISafetyLogger with PhmLogger
* Robustness measure: Fixed Daemon_SCT testcase
* Efficiency improvement: Reduced frequency of trigger pipelines and limited number of branches
* Efficiency improvement: Updated conan lock feature
* Documentation Status: Documented

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

******
10.1.2 
******

Internal:
---------
* Dependency upgrade: updated pipc-sa 2.x and saf-psx-watchdog 0.3.1

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

****************************************
10.1.1 (R23-08) release (AUTOSAR R21-11)
****************************************

Internal:
---------
* Problem: Solved build failure from MockExecutionClient

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib

****************************************
10.1.0 (R23-08) release (AUTOSAR R21-11)
****************************************

* New feature: PHM supervisions are activated/deactivated based on configured supervision modes. Supervision modes are 
  triggered by configured process states and function group states. PHM gets notification from EXM for every change in
  process state and function group state. PHM activates/deactivates supervisions based on all relevant changes in 
  process state and function group state.

      - Further concept details are available here: :ref:`Mode dependency concept<mode-dependency-concept>`

* Minor: Extension of RecoveryAction interface is provided via method RecoveryHandlerAsync(...) for supporting 
  asynchronous report of RecoveryActionNotification.

      - ``virtual ara::core::Future<bool> RecoveryHandlerAsync(const ara::exec::ExecutionErrorEvent& executionError,
        TypeOfSupervision supervision)``
      - Further details are available here: :ref:`RecoveryAction<ara-phm-recoveryaction>`

Internal:
---------
* New feature: Standalone pIPC from com is used for IPC communication between phm-lib and phm-daemon.
  Previously used legacy solution in the form of a custom shared memory IPC implementation is removed.
* Minor: Migration to pytatoo 3.1 (testing framework)
* Minor: Logging of error message for watchdog reaction
* Minor: Added configuration hints for recovery action timeout
* Minor: Document extended requirements for EXM-PHM interaction
* Minor: Problem #48184 Handling of errors when reading of process states fails
* Defect fix: Defect #47996 Solved traceability issues in architecture
* Defect fix: Defect #48838 Solved package test failure

Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib


******
10.0.0
******

- Minor: SupervisedEntity constructor now throws exception in case of error while configuration file is loaded.
    - The path of configuration file is specified by environment variable ECUCFG_ENV_VAR_ROOTFOLDER.
        - e.g., ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/process1/etc/ecu-cfg
    - The configuration file is generated by adaptive studio or vrte_fs from a PHM (arxml) configuration.
        - e.g., phm_process1_swcluster1_flatcfg.bin

Internal:
---------
- Major: Adaptions wrt core-types 2.x upgrade
- Minor: Introduction of wrapper for pIPC
- Minor: Update of architecture for logger initialization
- Minor: Problem #47992 Update of cmake target dependency for parallel processing in stress test generation
- Defect fix: Defect #46865 Removal of Cmake warnings
- Defect fix: Defect #45623 Correction of requirement states
- Improvement: Refactoring of process state handling in supervision
- Improvement: Refactoring of resource analysis scripts
- Improvement: Code coverage metrics
- Documentation: Documentation of supervision timing diagrams

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
9.0.1 (R23-06) release (AUTOSAR R21-11)
***************************************

- Defect fix: Problem #46016 Update of mandatory attributes for function group in ARXML configuration

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
9.0.0 
******

- Major: Configurable PHM shutdown behavior using PHM machine configuration

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
8.0.3 
******

- Minor: Fix for missing yocto-devtools package

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
8.0.2 
******

- Minor: Fix for PhmLib_SCT failure

- Minor: Addition of Design decision for proxy skeleton

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
8.0.1 
******

- Minor: Update of mandatory attributes wrt vrte-fs-processor-cli 8.x upgrade

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
8.0.0 
******

- Major: Adaptions wrt Flatbuffers 4.x upgrade
- Minor: Addition of Test for behaviour of shared memory when phm is killed
- Minor: Problem #42283 Improve the implementation to handle ring buffer overflow
- Minor: Variant configuration version update
- Minor: Make available PHM Machine configuration DSL and SDG definitions 
- Minor: CONAN USER variable introduced in the recipe
- Minor: Problem #44040 Use DLT SDG libqueuesize to hold more log messages used in Binary test
- Defect fix: Defect #43786 Update to missing known limitation wrt Mode Dependency
- Defect fix: Defect #43756 Global Supervision with only Logical Supervision leads to invalid configuration
- Defect fix: Defect #43967 Improve signal handlers implementation to handle only SIGTERM and SIGINT
- Defect fix: Defect #42157 Removal fo standard reports violations
- Improvement: Align SignalHandler UT with the test spec of current process template
- Improvement: Report an info message on the configured watchdog timeout and time left from timeout value
- Documentation: Add Watchdog Integration Manual Document

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
7.1.0 (R23-04) release (AUTOSAR R21-11)
***************************************

- Minor: Azure pipeline template version update 
- Minor: Stress test Implementation
- Minor: Mode Dependency tests based on enhanced test framework 
- Minor: SCA extended warning fixes and incorporation of SCA ext. warning count as a PR comment
- Minor: Code complexity metrics false positive warnings comments
- Minor: Variant configuration version update

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
7.0.0 
******

- Minor: Version update wrt major version rollout of crypto
- Improvement: enhanced code coverage to 100% line and statement coverage
- Defect fix: Problem #38619 Correct local/global supervision status in case process is restarted in same daemon cycle 
- Defect fix: Defect fix #41116 Correct enum values for local/global supervision status 
- Improvement: Enhancements to the vrte_fs invocation with dsl/ftls from own repo
- Minor: package_info() method update in conan recipe for phm lib

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
6.0.2 
******

- Minor: Variant configuration version update (fix for the error on main)

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
6.0.1 
******

- Minor: Variant configuration version update

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
6.0.0 
******

- Major: Adaptions wrt Log major version update 
- Minor: update to googletest 1.12.2
- Improvement: Addition of noexcept true/false documentation for internal API's
- Improvement: Addition of EXM test plugin

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
5.1.1 (R23-01) release (AUTOSAR R21-11)
***************************************

- Improvement: update to latest pipeline template tags 

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
5.1.0 
******

- Minor: Enable logical supervision feature for user
- Improvement: closure of gaps for component tests
- Defect fix: Defect #36716 False positive by ecucfgdsl in Logical Supervision config verification, 2nd issue
- Improvement: update to latest pipeline template tags and yml parameters

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
5.0.0 
******

- Minor: Adaptions to AR21-11 COM API changes
- Minor: Daemon: Prepared supervised entity interfaces to be read depending on process state (mode dependency)
- Defect fix: Defect #35873 False positive by ecucfgdsl in Logical Supervision config verification


Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
4.0.0 release (AUTOSAR R21-11)
***************************************

- Minor: Logical supervision construction now available in the factory 
- Minor: Prepared supervision mode relevant data distribution using stub for EXM library
- Minor: Logging improvements for Supervisions, failure details are now available
- Improvement: Usage examples for phm-lib and phm-recovery-lib
- Defect fix: Defect #34700 - Enable unit test usability for PHM provided mocks
- Defect fix: Defect #35405 - Incorrect sorting of checkpoints under certain circumstances

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
3.3.0 
******

- Minor: PHM ecucfgdsl file used for configuration generation now include verfication for 
  logical supervision configuration
- Improvement: New Logger that does not use heap memory.
- Improvement: Improve component test for RecoveryNotification class.
- Defect fix: Problem #34643 - Remove potential invalid memory access.
- Defect fix: Defect #33121 - FindService takes too long
- Defect fix: Defect #33137 - PHM Daemon cycle time disturbed by signals.

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
3.2.0 
******

- Minor: PHM ecucfgdsl file used for configuration generation is now part of phm-lib package
- Minor: Add xAAP specific watchdog requirements.
- Improvement: Removal of obsolete code todo's.
- Improvement: Exception handling in main function of PHM daemon 
- Defect fix: Defect #32895 - PHM ecucfgdsl causes generator failure...

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
3.1.0 (R22.11) release (AUTOSAR R21-11)
***************************************

- New feature: Enable VIRTUAL Watchdog reaction (write to watchdog driver file)
- RT8 relevant: SCA extended warning fixes
- Improvements: Improve UT code against potential faults (memory leaks, heap buffer overflow, etc.. )
- Minor: Calculate Local/Global supervision status according to AR21-11

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
3.0.0 
******

- Major: Remove obsolete Autosar AR20-11 API's
- New feature: Add PHM interface to watchdog driver file 
- Improvement: All Binary tests automated in pipeline
- Improvement: Reduction of SCA extended warnings (RT-8 relevant)

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
2.0.3 
******

- Minor: Introduce ENABLE_WATCHDOG option for PHM (activation not yet possible)

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******
2.0.2 
******

- Improvement: Internal package dependency improvement

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
2.0.1 (R22.08) release (AUTOSAR R21-11)
***************************************

- New feature: Support for flatcfg configuration from lib and daemon sides
- New feature: Alive supervision support 
- New feature: First version of Design for Watchdog interface is available
- RT4 relevant release : in terms of coverage for BT/SCT/UT
- Minor: p-ipc adaptions
- Improvement: Documentation improvements 
- Improvement: Release packages with semantic version

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

************************************************
1.0.0 (R22.06) release (AUTOSAR R20-11 / R21-11)
************************************************

- Improvement: CMake build now supports different binaries and quality packages.
- Improvement: Automation of UT, SCT, BT tests in the pipeline
- Defect fix: Fix Out of bound access in RecoveryActionImpl::getRecoveryHanderPortName(...)
- Defect fix: For AR21-11 variant PHM daemon shall load ECUCFG files from AR21-11 folder (format remains AR20-11)
- Minor: Cleanups in the repo

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

************************************************
0.7.0 (R22.04) release (AUTOSAR R20-11 / R21-11)
************************************************

- New feature: Trigger Recovery Notification to STM upon failures in Global Supervision

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

- New feature: Introduce R21-11 API headers

***************************************
0.6.0 (R22.01) release (AUTOSAR R20-11)
***************************************

- Minor: More than one platform health management contribution is supported

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
0.5.0 (R21.10) release (AUTOSAR R20-11)
***************************************

- Major: Migration of SupervisedEntity APIs to ARA 20-11 specification
- Major: Deprecation of HealthChannel APIs (External health channel functionalities)
- Major: Support of RecoveryAction APIs with dummy functionalities
- Major: Migration of configuration loader to ARA 20-11 specification partially
- Minor: Internal re-design of Inter Process Communication
- Minor: Internal re-design of Global Supervision

Released based on: C++11, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

***************************************
0.4.0 (R21.08) release (AUTOSAR R19-11)
***************************************

- Major: Support of QNX 7.1, discontinue QNX 7.0 support
- Major: Support Linux target
- Minor: Merge requirements, architecture, detailled design and reports in one HTML documentation

Released based on: C++11, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

***************************************
0.3.0 (R21.06) release (AUTOSAR R19-11)
***************************************
- Minor: Change in deployment directory of PHM demonstrator Apps to /dynamic/apps/swtests/PHM_SmokeTest/bin
- Minor: Split existing deliverables to multi-package (separated Library and Daemon)
- Minor: Support for LLVM C++ lib
- Minor: Internal re-design

***************************************
0.2.0 (R21.03) release (AUTOSAR R19-11)
***************************************

- Major: Migration of ara::phm:: HealthChannel class to Autosar specification AR19-11
- Major: provide ara-phm-example app in Adaptive Studio
- Defect fix: rb-phmd cycle time issues
- Minor: Improved DLT log message category
- Minor: Updates in the logged messages incase of mqueue server is not running and if another instance of PHM daemon is running
- Minor: Update in CMake package name from 'saf-aap-platform-health-management' to 'ara-phm'
- Quality: Updates in unit tests to improve the test coverage

***************************************
0.1.0 (R21.01) release (AUTOSAR R19-11)
***************************************

- Major: ECUCFG Migration - Removal of JSON configuration workaround (and boost library dependencies) from PHM library
- Major: Migration of ara::phm::SupervisedEntity class to Autosar specification AR19-11
- Defect fix: Handle and avoid core dump issue in case of invalid RPortPrototype shortName

*******************************
R20.10 release (AUTOSAR R19-11)
*******************************

- Major: ECUCFG Migration - Removal of JSON configuration workaround from PHM daemon
- Major: Migration to AR19-11 ara::exec (execution client) interface
- Defect fix: Handle invalid health channel arguments configured in a logical expression
- Defect fix: Handle null pointers during configuration loading from ECUCFG files
- Defect fix: Handle PHM daemon execution when no action lists are configured
- Minor: Supervised Entity, Health channel data exchange - IPC redesign based on RingBuffer concept
- Minor: Removal of ECUCFG library dependencies from PHM unit tests

*******************************
R20.08 release (AUTOSAR R19-11)
*******************************

- Major: Partial migration to AUTOSAR Release R1911 version
- Major: Updation of "InterfaceType" to uint32_t type as a workaround to instance specifier

*******************************
R20.04 release (AUTOSAR R18-10)
*******************************

- Major: Reading of Health channel configurations using ECUCFG instead of JSON

*******************************
R20.02 release (AUTOSAR R18-10)
*******************************

- Minor: Reading of PhmArbitration configurations using ECUCFG instead of JSON
- Minor: Reading of PhmAction configurations using ECUCFG instead of JSON

***Note***:

- ECUCFG configuration items are not yet used for supervision monitoring
- RB_LoggingPhmActionItem is not supported in this release of PHM

## R19.09 release (AUTOSAR R18-10)

- Minor: Utility functions to read some configuration items from Ecu-Configuration file.

***Note***:

- ECUCFG configuration items are not yet used for supervision and health channel monitoring

*******************************
R19.06 release (AUTOSAR R18-10)
*******************************

- Major: Triggering of configured DLT-logging(RB-specific) action based on Rule evaluation
- Minor: Provided shared plugin library framework for interfacing with VRTE Ecu-Configuration function cluster
  for configuration data access
- Major: Supported consecutive report of checkpoint in deadline supervision
- Minor: Supported persistent logging into eMMC with a minimum periodicity of 10 seconds
  and in case of termination
- Minor: Version information support for PHM libraries and binaries
- Minor: Provided a compile time debug switch to switch on/off the logging of debug
  messages from PHM
- Minor: Supported early app configuration (arxml format) to schedule PHM daemon in required machine states

***Note***:

- Triggering of error recovery action items based on Rule evaluation will be
  supported in upcoming release.

*******************************
R19.03 release (AUTOSAR R18-10)
*******************************

- Minor: Implementation of POSIX signal handling in PHM daemon
- Major: Logical expression and Rule evaluation: This feature provides
  facility to check multiple Health channel conditions by combining
  them using logical operator AND, OR, XOR or NAND. Logical operator
  NOT is also supported (Note: NOT can be applied on single Health
  channel condition).

***Note***:

- Triggering of configured actions based on Rule evaluation will be
  supported in upcoming release.
- Nested Logical expression (configuring Logical expression as one of
  the argument in another Logical expression) is not supported in
  this release.

*******************************
R18.12 release (AUTOSAR R18-03)
*******************************

- Major: Deadline Supervision enhancement: Detection of the error condition -
  Target checkpoint never reported for Deadline supervision.
- Major: Multiple Global Supervision status: Each global supervision status
  being a combination of one or more configured local
  supervision status. Usage: One Global Supervision per
  software subsystem.
- Major: Usage of DLT for information and error logging from PHM daemon.
- Minor: Reporting of PHM daemon state to Execution Manager (Running and
  Terminating because of SIGTERM and SIGINT signals)

***Note:***

- Currently only states of OK and EXPIRED are used for Local
  Supervision Status and Global Supervision status. In the next
  releases other states like FAILED (for Local and Global), STOPPED
  (for Global) will be supported.
- Other Supervision mechanisms (Logical, Alive) will be supported in
  the upcoming releases.

VRTE R18.12 also includes the following feature with respect to Error Management

- Evaluation of health channel condition: Health channel inputs from
  supervision of applications and external health status information
  are compared with expected (configured) status.

***Note***:

- In R18-12 PHM release, performing rule-based evaluation of health
  channel condition (based on configured Logical expression) and
  triggering of configured actions is not supported. It will be provided
  in the upcoming releases.

*******************************
R18.09 release (AUTOSAR R18-03)
*******************************

- Major: Deadline Supervision
- Major: Local Supervision status for each Supervised entity prototype
- Major: Global Supervision status

***************
R18.06 release
***************

- Major: Dummy interfaces to report Checkpoints and Health status
