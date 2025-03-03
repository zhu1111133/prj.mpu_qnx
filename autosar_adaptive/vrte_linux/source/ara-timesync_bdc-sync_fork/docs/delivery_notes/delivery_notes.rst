##############
Delivery Notes
##############

******************************
3.1.0 release (AUTOSAR R21-11)
******************************

Minor
=====
* The OsSemOpen() method is redesigned from being variadic to overloaded (2 & 3 args)
* Gaps in standard reports and traceability to test documentation have been fixed

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
3.0.6 release (AUTOSAR R21-11)
******************************

Patch
=====
* Infrastructure-related changes are made in this release.
* There are no updates to the TSync software in this release
* Ara-timesync's users can skip updating to this release


******************************
3.0.5 release (AUTOSAR R21-11)
******************************

Patch
=====
* Infrastructure-related changes are made in this release.
* There are no updates to the TSync software in this release
* Ara-timesync's users can skip updating to this release


******************************
3.0.4 release (AUTOSAR R21-11)
******************************

Patch
=====
* Infrastructure-related changes are made in this release.
* Internal changes were done in preparation for handling TSync ecu configuration


******************************
3.0.3 release (AUTOSAR R21-11)
******************************

Patch
=====
* Infrastructure-related changes are made in this release.
* There are no updates to the TSync software in this release
* Ara-timesync's users can skip updating to this release

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
3.0.2 release (AUTOSAR R21-11)
******************************

Patch
=====
* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* Ara-timesync's users can skip updating to this release

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
3.0.1 release (AUTOSAR R21-11)
******************************
No functional changes

Minor
=====
* Improvement of code quality and documentation


******************************
3.0.0 release (AUTOSAR R21-11)
******************************
No functional changes

Major
=====
* exm-executionclient-lib 4.x.x is used

Minor
=====
* Improvement of code quality
* added missing core-types linkage


******************************
2.0.0 release (AUTOSAR R21-11)
******************************
No functional changes

Major
=====
* exm-executionclient-lib 3.x.x is used
* added end to end test setup

Minor
=====
* cleaned up remainders of PoC time


Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-11 release (AUTOSAR R21-11)
*******************************
No functional changes

New Features
============
* Switched to timesync AR-21-11 types

Minor
=====
* Fixed compiler warnings
* Introduction of Standard Reports to documentation
* Test artifacts are now included in the documentation
* Rollout of new testing framework
* Improvement of UT code coverage


Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-08 release (AUTOSAR R20-11)
*******************************
No functional changes

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-06 release (AUTOSAR R20-11)
*******************************

New Features
============
* SynchronizedTimeBaseProvider: userData is now stored with timebase data. This is relevant for SetTime, UpdateTime, SetUserData and GetUserData.
* SynchronizedTimeBaseConsumer: userData is now stored with timebase data. This is relevant for GetTimeWithStatus.

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-04 release (AUTOSAR R20-11)
*******************************

New Features
============
* SynchronizedTimeBaseProvider - new APIs: GetCurrentTime, UpdateTime, SetTime

Minor
=====
* Requirement status update
* Switch to gtest 1.11
* Provider demo application - rb-tsync-provider - is removed form daemon package

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-01 release (AUTOSAR R20-11)
*******************************

New Features
============
* Introduction of the SynchronizedTimeBaseConsumer class, which has been fully qualified according to the latest process, to support clients of ara-timesync.
* Implementation of the GetCurrentTime() API, to be used by clients for retrieval of timestamp data from the shared timebases.

Minor
=====
* Technical Debt Reduction - Rework of the PoC design and introduction of a system level architectural overview.
* Implementation of a demo application for mother companies, complete with relevant detailed documentation.

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R21-10 release (AUTOSAR R20-11)
*******************************
No functional changes

Released based on: C++11, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R21.08 release (AUTOSAR R20-11)
*******************************

Initial release.

New Features
============
* The ara-timesync module is built in a multi-package manner, and provides the timesync library and timesync provider/daemon modules as separate dependency packages.
* The basic PoC implementation of ara-timesync based on R20-11 is available. The Synchronized Time Base Consumer and Provider API declarations have been provided.
* The timebases are currently instantiated in an area of shared memory by the ara-timesync provider/daemon module, which can be accessed by clients.

Released based on: C++11, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib
