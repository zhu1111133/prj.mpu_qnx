##############
Delivery Notes
##############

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
* Bump `exm-executionclient-lib` package to version `5.0.0`.

log-dlt* packages (4.0.1 release)
=================================

Bug Fixes
---------

* Bump `exm-executionclient-lib` package to version `5.0.0`.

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
* Bump `flatcfg`, `flatbuffers` packages to version `4.0.0`.
* Bump `log-ecucfg-adaptor` package to version `3.0.0`.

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

* Bump `flatcfg`, `flatbuffers` packages to version `4.0.0`.
* Bump `log-ecucfg-adaptor` package to version `3.0.0`.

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

* Change IPC path to `/tmp`.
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

* Bump the major version of exm-executionclient-lib to 4.0.0

log-dlt* packages
=================

Bug Fixes
---------
* Bump the major version of exm-executionclient-lib to 4.0.0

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
* Bump the major version of the DLT library and DLT Daemon to 3.0.0
* Bump the major version of log-ecucfg-adaptor to 2.0.0
* Renamed FileLogging_BT to FileLoggingSync_BT

log-dlt* packages
=================

Features
--------
* Offline LogStorage: Configured overwrite strategy with new SDG parameter `offlineLogstorageOverwriteStrategy`

Bug Fixes
---------
* Bump the major version of log-ecucfg-adaptor to 2.0.0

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
* Bump the major version of the DLT library to 2.0.0

log-dlt* packages
=================

Breaking Changes
----------------
* Bump the major version of the execution client library to 3.0.0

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
* Bump the major version of the execution client library to 3.0.0

log-dlt* packages
=================

Features
--------
* Offline LogStorage: Configure overwrite strategy with new SDG parameter `offlineLogstorageOverwriteStrategy`

Bug Fixes
---------
* Offline LogStorage: Fix config generation to support FileLogging without the DLT-CONTEXT element defined
* Offline LogStorage: Fix the issue that underscore can not be used in the file path
* Bump the major version of the execution client library to 3.0.0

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
* Bump patch versions of `pytatoo`` and `funtatoo`
**Release based on**: C/C++14, QNX 7.1, aarch64 and x86_64 architecture, QNX and Linux.

******************************
2.0.1 release (AUTOSAR R21-11)
******************************

log-framework-if and log-framework-core
=======================================

Bug Fixes
---------

* Bump major version of log-framework-core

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
