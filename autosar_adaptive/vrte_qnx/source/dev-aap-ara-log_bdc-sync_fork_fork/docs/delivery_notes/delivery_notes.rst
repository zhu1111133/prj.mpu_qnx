##############
Delivery Notes
##############

******************************
5.2.14 hotfix (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Minor
-----
- Add safety option to conan recipe
- Modify pinned version to ranges for the GoogleTest package

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages (v5.0.20)
===========================

Minor
-----
- Add safety option to conan recipe
- Modify pinned version to ranges for the GoogleTest package

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


*******************************
5.2.13 release (AUTOSAR R21-11)
*******************************

log-framework-if and log-framework-core
=======================================

Defect Fix
----------
- Revert the umask value after creation of the Application-Control FIFO (AZB #73976)
- Fix behavior of the ``WithLocation()`` API when some message payload is already present in the log buffer (AZB #74177)

  - Please refer to the :ref:`API example use-case <withloc_api_example>` for more details on its behavior

Minor
-----
- Enable Ringbuffer Node class move ctor for cpp17 compatibility
- Replace ``Abort()`` calls in the case of recoverable error scenarios with improved error-handling
- Improvements in testing of corner-cases and traceability to requirements
- Resolve all sanitizer (address, leak, UB, thread) issues from UT/BT/CTs execution
- Add test execution logs for UT/CT/BTs as evidence for process compliance
- Update UML diagrams for initialization and deinitialization sequences, Safe IPC communication
- *Infrastructure:* Migrate to swe-aap template ``v10.2.2``

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages (v5.0.19)
===========================

Defect Fix
----------
- Revert the umask value after creation of the Log-Message and Application-Control FIFO (AZB #73976)

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


*******************************
5.2.12 release (AUTOSAR R21-11)
*******************************

log-framework-if and log-framework-core
=======================================

Defect Fix
----------
- Fix the LOG terminating issue in cleaning-up resources (AZB #71353)

Documentation Status
--------------------
- Cleanup OS-Adapter extension requirements
- Update os-security & ara-log thread lifecycle document
- Address VersionInfo requirement

Minor
-----
- Improve code quality: support leak & UB sanitizers, resolve CT execution with sanitizers, add CTC++ annotations and add flatcfg API mocks
- Reset the timestamp value when timestamp overflow happens in ara-log
- Fix process/quality compliance to ASPICE SWE.1 to 6 areas & ISO26262
- Implement Qualification tests for LOG OS-Adaptors
- *Infrastructure:* Migrate to ``vrte_fs`` tooling ``v10.17.1``

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages (v5.0.18)
===========================

Defect Fix
----------
- Fix CVE-2023-36321 in DLT-Daemon (AZB #73190)

Minor
-----
- Disable shell command execution support in ``dlt-system`` for security reasons
- *Infrastructure:* Migrate to googletest-vrte ``v1.12.5``, swe-aap template ``v10.2.0``

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
5.2.11 hotfix (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Minor
-----
- *Infrastructure:* Updated VariantDataPackage version to ``~2.19.0``

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages (v5.0.17)
===========================

Minor
-----
- *Infrastructure:* Updated VariantDataPackage version to ``~2.19.0``

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
5.2.10 hotfix (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Minor
-----
- *Infrastructure:* Update exm-executionclient-lib package to ``v8.0.0``

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages (v5.0.16)
===========================

Minor
-----
- *Infrastructure:* Update exm-executionclient-lib package to ``v8.0.0``

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
5.2.9 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Minor
-----
- Rework Coverity SCA-warning justifications in case of true-positives to adhere with the latest process work instructions
- Minor corrections in product & user documentation for improved readability

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
5.2.8 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Minor
-----
- Update UT/CT/BT test-specs to conform with the latest process-work-instructions
- Improve unit-test coverage for ``Abort()`` scenarios
- Improve stability of tests on the pipelines

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages (v5.0.15)
===========================

Defect Fix
----------
- Fix log level issue with Console and File sinks being overridden by Remote sink log level post context registration (AZB 64825)

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
5.2.7 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Minor
-----
- Rework consumer/receiver thread logic to remove heap allocations after ``Initialize()``
- Deprecate usage of variable length arrays to support new CMake toolchain rollout
- Perform, review and verify Impact Analysis for FFI redesign
- Rework extension requirements spec to comply with ISO26262 expectations
- Close BT test-spec gaps, rework traceability to test-specs and fix standard-reports deviations
- *Infrastructure:* Adapt test arxml configuration to support new use-cases and tool version
- *Infrastructure:* Enable native Linux build support and cleanup doc build warnings

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


*****************************
5.2.6 hotfix (AUTOSAR R21-11)
*****************************

log-framework-if and log-framework-core
=======================================

Minor
-----
- *Infrastructure:* Update pytatoo framework to ``v4.1.0`` to support Yocto Kirkstone testing

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


*****************************
5.2.5 hotfix (AUTOSAR R21-11)
*****************************

log-framework-if and log-framework-core
=======================================

Minor
-----
- Remove ``log-ecucfg-adaptor`` as a package requirement in conan recipe
- *Infrastructure:* Update core-types package to ``v4.0.0``

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages (v5.0.14)
===========================

Minor
-----
- *Infrastructure:* Update core-types package to ``v4.0.0``

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


*****************************
5.2.4 hotfix (AUTOSAR R21-11)
*****************************

log-framework-if and log-framework-core
=======================================

Minor
-----
* Add ``log-ecucfg-adaptor`` as a requirement in conan recipe (AZB 68240)

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
5.2.3 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Defect Fix
----------
- Replace usage of ``at()`` API on an ``std::unordered_map`` instance with alternate business logic, to prevent the
  throwing of uncaught exceptions leading to process termination (AZB 68035)

Minor
-----
- Replace usage of NULL for ``const char*`` type comparison to ``nullptr``
- Replace all usage of ``strlen`` with ``strnlen`` for length safety
- Change placement ``new()`` operator with its ``nothrow`` version for improved exception-safety
- Improvements to internal log message prints to easily identify module + source of origin, for end-user readability
- Add an extension requirement for ``GetId()`` API of the ``Logger`` class
- Complete overhaul of the build + test workflow using ``ara-dev`` for improved build, test & deployment times
- Update BT test-spec documentation according to the latest process release
- Improve code quality with SCA fixes and correct traceability deviations in standard reports
- *Infrastructure:* Migrate to pytatoo ``v4.0.0`` and ``vrte_fs`` tooling ``v10.10.3``

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages (v5.0.13)
===========================

Defect Fix
----------
- Fix the trigger for reading of flatbuffers configuration in DLT-Daemon with a singleton invocation of the respective
  ``log-ecucfg-adaptor`` API (AZB 67076)

Minor
-----
- *Infrastructure:* Update variant data package to ``v2.18.0``.

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


*****************************
5.2.2 hotfix (AUTOSAR R21-11)
*****************************

log-framework-if and log-framework-core
=======================================

Minor
-----
- *Infrastructure:* Update variant data package to ``v2.18.0``.

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
5.2.1 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Minor
-----
* Fix memory leak in UTs and BTs
* Fix deviations in implementation from SWS_LOG_00004
* Update `exm-executionclient-lib` package to version `^7.0.0`
* Improvements to code quality from fixes for SCA warnings, relating to AUTOSAR C++14 and MISRA rulesets
* Improvements to Safety chapter in Product Documentation
* *Infrastructure:* Update to ara-dev v2.1.0, swe-aap template v10.0.0 and pytatoo v3.4.3

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages (v5.0.12)
===========================

Minor
-----
* Update exm-executionclient-lib to version `^7.0.0`.

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
5.2.0 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

New Features
------------
* All heap allocations occurring from the ara-log libraries after the user process reports ``kRunning`` to EXM have now
  been deprecated, with the integration of the safe memory allocator from core-types

Minor
-----
* Improvements to code quality from fixes for SCA warnings, relating to AUTOSAR C++14 and MISRA rulesets
* Better formatting and content of internal log-library prints to standard output/error, for improved readability
* TPS_Manifest requirements relating to LOG configuration have now been imported and qualified accordingly
* Complete rework of SW Architecture documentation, in accordance with the latest process (v7.1.0)
* Component test-specifications have been reworked to align with the latest process

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


***************************************
5.1.5 release (Hotfix) (AUTOSAR R21-11)
***************************************

log-framework-if and log-framework-core
=======================================

Defect Fix
----------
* Use final LOG message FIFO configuration path when setting SGID for App Control FIFO (AZB #63692)

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


***************************************
5.1.4 release (Hotfix) (AUTOSAR R21-11)
***************************************

log-framework-if and log-framework-core
=======================================

Minor
-----
- *Infrastructure:* Update to swe-aap version 9.2.1 (no software change)

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages (v5.0.10)
===========================

Minor
-----
- *Infrastructure:* Update to swe-aap version 9.2.1 (no software change)

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
5.1.3 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Defect Fix
----------
* Use GID of log message FIFO to set GID of control FIFO without using chown (AZB #61524)

Minor
-----
* Improvements to Product Documentation and Known Limitations chapters
* Fix license-strings in conan-recipe files for SBOM generation using SPDX
* Update ara-dev config file regarding excluded SCA directories, build and test commands
* Integrate new CodeCoverage solution with CTC++ tool
* Align SWE.2 docs to the latest process & add DisableLogging Ext Requirement

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages (v5.0.9)
==========================

Defect Fix
----------
* Use gid of log message FIFO to set gid of control FIFO so that chown ability is not used (AZB #61524)

Minor
-----
* Introduce SPDX license file for automated SBOM generation
* Exclude the ``-pedantic`` compiler option when building DLT
* Fix ``dlt-system`` infinite wait issue using valid open fd count for poll syscall

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
5.1.2 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Minor
-----
* Improve code SCA quality regarding rules A5-0-4, A7-1-6, M5-0-6, M5-0-4, A0-1-1, A0-1-3, A12-7-1, A7-1-5, A12-1-6, A8-5-0 and CERT EXP53-CPP, M0-1-3, M0-1-9, A2-10-4
* Improve C0/C1 code coverage metrics to 96/96%
* Remove force_host_context for vrte_fs in conan-recipe files
* Fix compiler warnings/errors with -Wpedantic flag
* Enforce code order for Sync_BT console
* Add injection test for dlt-system/dlt-qnx-system with dlt-receive test utility
* Enable all binary test-cases for Logger_BT
* Update test infrastructure

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


***************************************
5.1.1 release (Hotfix) (AUTOSAR R21-11)
***************************************

log-framework-if and log-framework-core
=======================================

Defect Fix
----------
* Pin `log-framework-core` packages to version `^5.1.0` to overcome infrastructure issue

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


***************************************
5.1.0 release (Hotfix) (AUTOSAR R21-11)
***************************************

log-framework-if and log-framework-core
=======================================

Defect Fix
----------
* Fix dataraces in RingBuffer & consumer thread during msg enqueue/dequeue (AZB #56863)

Minor
-----
* Configure CTC++ and SCA exclude directories
* Update test infrastructure
* Add vrte_fs_processor_cli as build dependency in conan recipes
* Improve code quality
* Refactor internal-logging implementation
* Update arxml for next tooling release
* Update `core-types` packages to version `3.0.0`
* Update `flatcfg-lib` packages to version `5.1.0`
* Update `log-dlt-*` package to version `5.0.5`
* Update `exm-executionclient-lib` package to version `6.2.5`

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages
=================

Minor
-----
* Update `core-types` packages to version `3.0.0`

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


***************************************
5.0.7 release (Hotfix) (AUTOSAR R21-11)
***************************************

log-framework-if and log-framework-core
=======================================

Defect Fix
----------
* Fixed leak of dlt.h into a public header (AZB #55700)

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
5.0.6 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Minor
-----
* Infrastructure related updates
* Improved user and product documentation
* Improved code quality and fixed deviations in standard reports
* Added and improved internal logs
* Extend internal-log statements for better debugging hints
* Introduced system call mocks
* Added OS Security hints
* Migrated to pytatoo 3.2 for testing
* Added document safety relevance of DLT injection functionality

Defect Fix
----------
* Move conversion maps as static const objects into function space (AZB #55072)

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


***************************************
5.0.5 release (Hotfix) (AUTOSAR R21-11)
***************************************

log-framework-if and log-framework-core
=======================================

Defect Fix
----------
* Apply hotfix to resolve the issue of incorrect Application IDs for some processes (AZB #53249)

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
5.0.4 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Minor
-----
* Allow runtime configuration of IPC path using env var `DLT_PIPE_DIR`
* Update review templates to process v6.0.0
* Update limitation and public api in product documentation
* Apply required group security permissions to App Ctrl FIFO file
* Re-enable LogMessage_UT test cases

Defect Fixes
------------
* Fix for streaming a StringView payload in case of no null termination character
* Resolve sporadic fail by FileLogging_BT
* Fix ECU, APP and CTX ID size and character copy bugs
* "ExcludeCoverageAdapter.h" is included only when test build is enabled

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages
=================

Defect Fixes
------------
* Correct log-dlt-daemon pkg binaries to remove tools under "/utils"
* Deploy ctx.json file for dlt-qnx-system
* Apply required group security permissions to log msg FIFO file

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


***************************************
5.0.3 release (Hotfix) (AUTOSAR R21-11)
***************************************

log-framework-if and log-framework-core
=======================================

Defect Fix
----------
* Apply hotfix to solve the build issue when ``DEBUG_FLATCFG`` build-switch is enabled

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
5.0.2 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Minor
-----
* Infrastructure related updates
* Improved user and product documentation
* Improved code quality and fixed deviations in standard reports
* Added support to print internal logs when message log level is below configured sink log level

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages
=================

Defect Fixes
------------
* Add ``log-dlt-utils`` as a separate conan package
* Configure permissions for message buffer
* Introduce build switch for control unix socket creation

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
5.0.1 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Minor
-----
* Update software requirement specification and product documentation
* Improve code quality and traceability
* Configure permission for shared memory
* Centralize IPC path across tests
* Infrastructure-related changes are made in this release.

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
5.0.0 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

New Features
------------
* Deprecate the creation of sub-directories inside ``DLT_USER_IPC_PATH``. All IPC files are now directly created under "/tmp".
* Update `core-types` packages to version `2.0.0`.
* Update `flatcfg-lib` packages to version `5.0.0`.
* Update `log-dlt-*` package to version `5.0.0`.

Defect Fix
----------
* Update mandatory parameter in arxml model

Minor
-----
* Improvements to product documentation
* Improvements to code quality (SCA warning fixes)

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages (5.0.0 release)
=================================

New Features
------------
* Deprecate the creation of sub-directories inside ``DLT_USER_IPC_PATH``. All IPC files are now directly created under ``/tmp``
* Update `core-types` package to version `2.0.0`.
* Update `flatcfg-lib` packages to version `5.0.0`.

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
4.0.8 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Minor
-----

* Improve test documentation traceability and fix issues with standard reports
* Fixed test arxmls to correct the attributes that are mandatorily checked as part of vrte_fs (VRTE_AS_161)

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages
=================

* No changes compared to previous release


******************************
4.0.7 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Bug Fixes
---------

* Update mandatory parameters in config model
* Improve documentation

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages
=================

Bug Fixes
---------

* Infrastructure-related changes are made in this release.
* Allow group to access log message FIFO

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

******************************
4.0.6 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Bug Fixes
---------

* Apply hotfix on mismatch flatcfg version

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

log-dlt* packages
=================

* No changes compared to previous release

******************************
4.0.5 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Bug Fixes
---------

* Infrastructure-related changes are made in this release.
* Remove memory allocation by String
* Improve documentation
* Improve code quality
* Adapt mandatory parameters for flat configuration

log-dlt* packages
=================

* No changes compared to previous release

******************************
4.0.4 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Bug Fixes
---------

* Fix Application ID below 4 characters issue

log-dlt* packages
=================

Bug Fixes
---------

* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* Dev-aap-dlt's users can skip updating to this release

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

******************************
4.0.3 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Bug Fixes
---------

* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* dev-aap-ara-log's users can skip updating to this release

log-dlt* packages
=================

Bug Fixes
---------

* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* dev-aap-dlt's users can skip updating to this release

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

******************************
4.0.2 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Bug Fixes
---------

* Improve code quality

log-dlt* packages (4.0.2 release)
=================================

Bug Fixes
---------

* Fix deployment ruleset.

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

******************************
4.0.1 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Documentation
-------------

* Add documentation related to the remove OnDemand configuration.

Bug Fixes
---------

* Clean up IPC Implementation.
* Improve test quality.
* Harmonize log level helpers.
* Update `exm-executionclient-lib` package to version `5.0.0`.

log-dlt* packages (4.0.1 release)
=================================

Bug Fixes
---------

* Update `exm-executionclient-lib` package to version `5.0.0`.

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

******************************
4.0.0 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Breaking Changes
----------------

* Change in the runtime behavior of logging with multiple sinks configured with different log levels.
* Change in the runtime behavior of reading flatcfg configuration.
* Fixed inconsistent API naming from `IsLogEnabled()` to `IsEnabled()`.
* Read context description from flatcfg configuration with the highest priority.
* Update `flatcfg`, `flatbuffers` packages to version `4.0.0`.
* Update `log-ecucfg-adaptor` package to version `3.0.0`.

New Features
------------

* Add support to stream log messages to multiple sinks with different log levels.

    * The LogLevel for each individual LogSink under a LogChannel can now be configured independently
    * DLT injection functionality, that was previously not working in the 3.x release for remote sinks, now behaves as expected
    * The LogLevel being injected from the client side is still per LogChannel, and would be changed for all registered LogSinks

* Add support to read flatcfg configuration on the first call to either `CreateLogger()` or `ara::core::Initialize()`.

Documentation
-------------

* Update design documentation for reading configuration on first use of LOG APIs.
* Add documentation related to the latest runtime behavior of logging with multiple sinks defined.

Bug Fixes
---------

* Verify disable logging behavior with a component test.
* Verify if the configuration can be loaded successfully using `CreateLogger()` API with a binary test.
* Verify logging with multiple sinks defined at different log levels for all three sinks (console, network, file).
* RT_8 relevant: Add unit tests to maintain code coverage metrics (>=90%)

log-dlt* packages (4.0.0 release)
=================================

Breaking Changes
----------------

* Update `flatcfg`, `flatbuffers` packages to version `4.0.0`.
* Update `log-ecucfg-adaptor` package to version `3.0.0`.

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


***************************************
3.1.5 release (Hotfix) (AUTOSAR R21-11)
***************************************

log-framework-if and log-framework-core
=======================================

Bug Fixes
---------

* Fix the version details in delivery notes.

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
3.1.4 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Documentation
-------------

* Add the documentation related to dlt-daemon configuration parameters in `dlt.conf`.

Bug Fixes
---------

* Fix buffer overflow issue while copying log message buffer.
* Improvements: Refactored fifo transport state handling.
* Verify the behavior of `ara::log::Sync()` API with a binary test.

log-dlt* packages (3.0.4 release)
=================================

Bug Fixes
---------

* Code quality improvements.

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
3.1.3 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Documentation
-------------

* Document the default parameters with their values used in LOG.

Bug Fixes
---------

* Change IPC path to `/tmp/dev-aap-dlt/data/dlt-sockets`.
* Verify the behavior of FileLogging With and Without DltContext Element Defined.

log-dlt* packages
=================

Bug Fixes
---------

* Incorporation of latest patches from oss.
* Update TCP connect
* Update default ipc path

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
3.1.2 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Bug Fixes
---------

* Code quality improvements
* Fix LogLevelChange Mechanism To Support Remote Contexts Correctly
* Update FAQ for system log usecase
* Upgrade googletest to version 1.12.2

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


***************************************
3.1.1 release (Hotfix) (AUTOSAR R21-11)
***************************************

log-framework-if and log-framework-core
=======================================

Bug Fixes
---------

* Infrastructure-related changes are made in this release.
* There are no updates made to the LOG software and users can skip updating to this release.

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
3.1.0 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Features
--------

* Backward compatibility support for reading log levels from multiple sinks has been added, in preparation for future functionality `[AZB #24561]`.

Bug Fixes
---------

* RT8 relevant: Increase code coverage of the IPC folder to (>95%/95%).
* Improvements: Review/Modify IPC classes to ensure code quality and reliability.
* Added example test application to showcase the usage of console logging, providing a step-by-step guide.
* Verify SWE Levels for Remote Connection State Handler Implementation.
* Update verification criteria of requirement `SWS_AUTOSAR_LOGANDTRACE_EXT_181108` correctly.

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
3.0.1 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Bug Fixes
---------

* Update the major version of exm-executionclient-lib to 4.0.0

log-dlt* packages
=================

Bug Fixes
---------

* Update the major version of exm-executionclient-lib to 4.0.0

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

******************************
3.0.0 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Features
--------

* Used DSLs from log-ecucfg-adaptor to generate flatcfg configuration

Documentation
-------------
* Documentation on how to add SDG parameters using Adaptive Studio
* Added documentation related to offline log storage overwrite strategy in configurable LOG parameters

Bug Fixes
---------

* Improvements: Verified the behavior of DISCARD_OLD overwrite strategy in DLT OfflineLogstorage
* Update the major version of the DLT library and DLT Daemon to 3.0.0
* Update the major version of log-ecucfg-adaptor to 2.0.0
* Renamed FileLogging_BT to FileLoggingSync_BT

log-dlt* packages
=================

Features
--------

* Offline LogStorage: Configured overwrite strategy with new SDG parameter `offlineLogstorageOverwriteStrategy`

Bug Fixes
---------

* Update the major version of log-ecucfg-adaptor to 2.0.0

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

******************************
2.1.3 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Documentation
-------------

* Improvements: Update version swe-aap to 6.1.0

Bug Fixes
---------

* RT_8 relevant: Verified LogConfigFlatcfg operations with unit tests implemented

log-dlt* packages
=================

Bug Fixes
---------

* Reduce the critical/error/warning message on startup of dlt-daemon

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

******************************
2.1.2 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Bug Fixes
---------

* Fix CreateLogger blocking call with kRemote/kFile configured and DLT Daemon not running
* Improvements: Verified injecting loglevel feature with multiple contexts defined

log-dlt* packages
=================

Bug Fixes
---------

* Offline LogStorage: Fix null check for context-id to support FileLogging without DLT-CONTEXT element

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


******************************
2.1.1 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Bug Fixes
---------

* RT8 relevant: Verify the behavior of Flush(), IsLogEnabled(), Output stream for null terminated string
* Improvements: Verify FileLogging synchronization `ON_FILE_SIZE` functionality
* Revert (Add documentation related to offline log storage overwrite strategy) which caused regressions
* Update the major version of the DLT library to 2.0.0

log-dlt* packages
=================

Breaking Changes
----------------

* Update the major version of the execution client library to 3.0.0

Bug Fixes
---------

* Revert (Configure overwrite strategy with new SDG parameter `offlineLogstorageOverwriteStrategy`) which caused regressions

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

******************************
2.1.0 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Documentation
-------------

* Add documentation on how to add SDG parameters using Adaptive Studio
* Add documentation related to offline log storage overwrite strategy in configurable LOG parameters

Bug Fixes
---------

* Fix missing default switch case while streaming LogLevel
* Fix possible losses of log messages in RingBuffer
* Add the LOG DSL package as a dependency
* Update the major version of the execution client library to 3.0.0

log-dlt* packages
=================

Features
--------

* Offline LogStorage: Configure overwrite strategy with new SDG parameter `offlineLogstorageOverwriteStrategy`

Bug Fixes
---------

* Offline LogStorage: Fix config generation to support FileLogging without the DLT-CONTEXT element defined
* Offline LogStorage: Fix the issue that underscore can not be used in the file path
* Update the major version of the execution client library to 3.0.0

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

******************************
2.0.2 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Bug Fixes
---------

* RT8 relevant: Fix SCA warnings
* Improvements: Add BTs for verified FileLogging synchronization functionality
* Update patch versions of pytatoo and funtatoo

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

******************************
2.0.1 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Bug Fixes
---------

* Update major version of log-framework-core

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

******************************
2.0.0 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

* Major: Remove `remoteClientState` API support to fetch the connection state from the DLT back-end.
* New Features: Add support to register a callback to be invoked whenever the connection state changes with `RegisterConnectionStateHandler`.

**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


*******************************
R22-11 release (AUTOSAR R21-11)
*******************************

log-framework-if and log-framework-core
=======================================

New Features
------------

* None

Minor
-----

* Technical Debt Reduction - R20-11 support has been deprecated
* Improved binary & component tests for R21-11 arxml configuration
* Revamped Product Documentation for R21-11 configuration
* Detailed How-To section added in docs for the benefit of users

log-dlt* packages
=================

New Features
------------

* None

Minor
-----

* Technical Debt Reduction - R20-11 support has been deprecated

Defect Fixes
------------

* AZB #31636: Fix Segmentation Fault occurring in DLT Daemon when invalid logfile path specified in dlt.conf file

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


*******************************
R22-08 release (AUTOSAR R21-11)
*******************************

log-framework-if and log-framework-core
=======================================

New Features
------------

* API Migration to R21-11 Autosar Adaptive Standard (Only changed requirements in scope)

Minor
-----

* Requirements Update to R21-11 completed
* Technical Debt Reduction - Migrate binary tests, component tests for R21-11 configuration
* All SCA level9 and compiler warnings fixed

log-dlt* packages
=================

New Features
------------

* log-dlt-system module introduced, to collect syslog messages on Linux Domains and forward to DLT Daemon

Defect Fixes
------------

* AZB #28442: Issue of partial message data handling inside DLT Daemon receiver buffer fixed in upstream DLT, available in this release
* AZB #28810: Fix for DLT CVE 2022-31291 cherry picked from OSS DLT into this release

**Release based on**: COVESA v2.18.8 upstream, C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.


*******************************
R22-06 release (AUTOSAR R20-11)
*******************************

ara-log
=======

New Features
------------

1. No Changes

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

DLT
===

New Features
------------

1. No Changes

Released based on: COVESA v2.18.8 release, C, QNX 7.1, aarch64 and x86_64 architecture

log-ecucfg-adaptor
==================

New Features
------------

1. No Changes

Released based on: C, QNX 7.1, aarch64 and x86_64 architecture


*******************************
R22-04 release (AUTOSAR R20-11)
*******************************

ara-log
=======

New Features
------------

1. Remove dependency to `librb-dlt.so`.
2. Use named pipes instead of unix domain sockets for IPC.

Minor
-----

1. Upgrade googletest to version 1.11

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

DLT
===

New Features
------------

1. Use named pipes (fifo) instead of unix domain sockets for IPC.

Minor
-----

1. Upgrade googletest to version 1.11

Released based on: COVESA v2.18.8 release, C, QNX 7.1, aarch64 and x86_64 architecture

log-ecucfg-adaptor
==================

New Features
------------

1. No Changes

Minor
-----

1. Upgrade googletest to version 1.11

Released based on: C, QNX 7.1, aarch64 and x86_64 architecture


*******************************
R22-01 release (AUTOSAR R20-11)
*******************************

ara-log
=======

New Features
------------

1. Introduction of the 'libQueueSize' SDG parameter in ecucfg, allowing users to configure the ara-log library ringbuffer size.
2. Refactored the internal design and classes of the core component, with the ara::core::Initialize() callback performing most of the initialization tasks as expected.

Defect Fixes
------------

1. AZB-16810: Stream Operator Support for core::ErrorCode type moved outside the LogStream class, into the general ara::log namespace.

Minor
-----

1. Technical Debt Reduction - Requirements Status and Traceability Update was completed.

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

DLT
===

New Features
------------

1. DLT Daemon is now configured to call the log-ecucfg-adaptor APIs with the Daemon operation mode enum set, for ecucfg.

Defect Fixes
------------

1. AZB-14033: Prevent re-initialization of the DLT library static objects post the invocation of the `atexit()` handler inside the process context.

Released based on: COVESA v2.18.8 release, C, QNX 7.1, aarch64 and x86_64 architecture

log-ecucfg-adaptor
==================

New Features
------------

1. APIs extended to read in the new 'libQueueSize' SDG from ecucfg and provide this to the ara-log library.

Released based on: C, QNX 7.1, aarch64 and x86_64 architecture


*******************************
R21-10 release (AUTOSAR R20-11)
*******************************

ara-log
=======

New Features
------------

1. ara-log R20-11 has been rolled out on the platform, and for all users of the logging framework.
2. R20-11 central configuration has been integrated into ara-log. The Log&Trace configuration parameters are now read in via ecucfg, the previous mechanism of reading them via the ExecutionClient interface and environment variables has been deprecated.
3. File and Network Logging are both supported concurrently now, by using the DLT OfflineLogStorage functionality. Users can configure the required File Logging related parameters via Adaptive Studio, and the DLT Daemon will now log to file instead of the previous design where the DLT library performed this task.
4. A new `ara::log::Sync()` API has been made available, which upon invocation immediately flushes all buffered log messages to the console. This is a blocking call, and is intended for use-cases where the developer's application/test expects some console logs to be validated immediately to determine the corresponding results.
5. The option to disable logging via configuration in ecucfg is now supported, by way of the 'Disable Logging' parameter which is accessible to users via Adaptive Studio.

Released based on: C++11, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

DLT
===

New Features
------------

1. R20-11 central configuration has been integrated into DLT. By using the ecucfg-c-adaptor library APIs, the DLT Daemon is able to open and read its own Log&Trace configuration parameters from the LOG__*nodeData.ecucfg file.
2. File and Network Logging are both supported concurrently now, by using the DLT OfflineLogStorage functionality. Users can configure the required File Logging related parameters via Adaptive Studio, and the DLT Daemon will now log to file instead of the previous design where the DLT library performed this task.

Released based on: COVESA v2.18.7 release, C, QNX 7.1, aarch64 and x86_64 architecture

log-ecucfg-adaptor
==================

New Features
------------

1. Initial release, non AUTOSAR-module. Implemented to provide c-wrapper interfaces around C++ ECUCFG APIs, for integration into c-based DLT-daemon.

Released based on: C, QNX 7.1, aarch64 and x86_64 architecture
