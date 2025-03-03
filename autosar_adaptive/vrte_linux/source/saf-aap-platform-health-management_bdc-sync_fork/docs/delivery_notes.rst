###############
Delivery Notes
###############

***************************************
9.0.1 release (AUTOSAR R21-11)
***************************************

- Defect fix: Problem #46016 Update of mandatory attributes for function group in ARXML configuration

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
9.0.0 release (AUTOSAR R21-11)
***************************************

- Major: Configurable PHM shutdown behavior using PHM machine configuration

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
8.0.3 release (AUTOSAR R21-11)
***************************************

- Minor: Fix for missing yocto-devtools package

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
8.0.2 release (AUTOSAR R21-11)
***************************************

- Minor: Fix for PhmLib_SCT failure

- Minor: Addition of Design decision for proxy skeleton

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
8.0.1 release (AUTOSAR R21-11)
***************************************

- Minor: Update of mandatory attributes wrt vrte-fs-processor-cli 8.x upgrade

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
8.0.0 release (AUTOSAR R21-11)
***************************************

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
7.1.0 release (AUTOSAR R21-11)
***************************************

- Minor: Azure pipeline template version update 
- Minor: Stress test Implementation
- Minor: Mode Dependency tests based on enhanced test framework 
- Minor: SCA extended warning fixes and incorporation of SCA ext. warning count as a PR comment
- Minor: Code complexity metrics false positive warnings comments
- Minor: Variant configuration version update

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
7.0.0 release (AUTOSAR R21-11)
***************************************

- Minor: Version update wrt major version rollout of crypto
- Improvement: enhanced code coverage to 100% line and statement coverage
- Defect fix: Problem #38619 Correct local/global supervision status in case process is restarted in same daemon cycle 
- Defect fix: Defect fix #41116 Correct enum values for local/global supervision status 
- Improvement: Enhancements to the vrte_fs invocation with dsl/ftls from own repo
- Minor: package_info() method update in conan recipe for phm lib

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
6.0.2 release (AUTOSAR R21-11)
***************************************

- Minor: Variant configuration version update (fix for the error on main)

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
6.0.1 release (AUTOSAR R21-11)
***************************************

- Minor: Variant configuration version update

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
6.0.0 release (AUTOSAR R21-11)
***************************************

- Major: Adaptions wrt Log major version update 
- Minor: update to googletest 1.12.2
- Improvement: Addition of noexcept true/false documentation for internal API's
- Improvement: Addition of EXM test plugin

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
5.1.1 release (AUTOSAR R21-11)
***************************************

- Improvement: update to latest pipeline template tags 

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
5.1.0 release (AUTOSAR R21-11)
***************************************

- Minor: Enable logical supervision feature for user
- Improvement: closure of gaps for component tests
- Defect fix: Defect #36716 False positive by ecucfgdsl in Logical Supervision config verification, 2nd issue
- Improvement: update to latest pipeline template tags and yml parameters

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
5.0.0 release (AUTOSAR R21-11)
***************************************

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

***************************************
3.3.0 release (AUTOSAR R21-11)
***************************************

- Minor: PHM ecucfgdsl file used for configuration generation now include verfication for 
  logical supervision configuration
- Improvement: New Logger that does not use heap memory.
- Improvement: Improve component test for RecoveryNotification class.
- Defect fix: Problem #34643 - Remove potential invalid memory access.
- Defect fix: Defect #33121 - FindService takes too long
- Defect fix: Defect #33137 - PHM Daemon cycle time disturbed by signals.

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

***************************************
3.2.0 release (AUTOSAR R21-11)
***************************************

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

***************************************
3.0.0 (R22.11) release (AUTOSAR R21-11)
***************************************

- Major: Remove obsolete Autosar AR20-11 API's
- New feature: Add PHM interface to watchdog driver file 
- Improvement: All Binary tests automated in pipeline
- Improvement: Reduction of SCA extended warnings (RT-8 relevant)

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******************************
2.0.3 release (AUTOSAR R21-11)
******************************

- Minor: Introduce ENABLE_WATCHDOG option for PHM (activation not yet possible)

Released based on: C++14, QNX 7.1, x86_64 architecture, LLVM C++ lib

******************************
2.0.2 release (AUTOSAR R21-11)
******************************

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
