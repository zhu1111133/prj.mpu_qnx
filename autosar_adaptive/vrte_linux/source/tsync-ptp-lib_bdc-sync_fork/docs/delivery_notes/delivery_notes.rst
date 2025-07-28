##############
Delivery Notes
##############

***********************
1.1.10 (AUTOSAR R21-11)
***********************

Minor
=====
* Updated status of modelled architecture elements
* Fixed traceability issues between requirements & architecture
* Updated test specification documentation to fix standard reports

**********************
1.1.9 (AUTOSAR R21-11)
**********************

Patch
=====
* only documentation related updates

**********************
1.1.8 (AUTOSAR R21-11)
**********************

Patch
=====
* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* Tsync-ptp-lib's users can skip updating to this release

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

**********************
1.1.7 (AUTOSAR R21-11)
**********************

Minor
=====
* Improvement of code quality and report

Released based on: C99/CPP++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

**********************
1.1.6 (AUTOSAR R21-11)
**********************

Minor
=====
* Improvement of UT code coverage

Released based on: C99/CPP++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

**********************
1.1.2 (AUTOSAR R21-11)
**********************

Minor
=====
* Switch to c++ for functionality implementation (c interface is still offered)
* Bugfix for shared memory object. It now identified by a name of the form /somename.

Released based on: C99/CPP++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-11 release (AUTOSAR R21-11)
*******************************

Minor
=====
* Bugfix for locking shared memory in TSync_BusGetGlobalTime
* Introduction of Standard Reports to documentation
* Rollout of new testing framework
* Improvement of UT code coverage

Released based on: C 99, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-08 release (AUTOSAR R20-11)
*******************************

Minor
=====
* Bugfix: Fixed EINTR handling for sem_wait calls.
* Bugfix: Fixed time conversion for TSync_GetCurrentVirtualLocalTime. This bug led to interpolation errors.

Released based on: C 99, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-06 release (AUTOSAR R20-11)
*******************************

New Features
============
* introduce support for user data in Timebase structure

Minor
=====
* add optional CMake switch to enable -Werror flag
* add deployment-rule-set
* introduce a clang-format in the repo
* remove Jenkins infrastructure related files
* adapt Review Checklists to Latest Process release

Released based on: C 99, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib
