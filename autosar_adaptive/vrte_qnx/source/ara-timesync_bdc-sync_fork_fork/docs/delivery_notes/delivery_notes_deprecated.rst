###########################
Delivery Notes (deprecated)
###########################

.. note::
   This delivery note once belonged to the old tsync-ptp-lib package.
   It is now deprecated as the new "tsync-ptp-lib" package versions are aligned with the tsync-lib/tsync-daemon
   packages and use the same delivery notes.

**********************
1.2.0 (AUTOSAR R21-11)
**********************

New Feature
===========
* Introduce a new interface to set kTimeout status for a timebase
* Set kSynchronized for the timebases when they are synchronized

Minor
=====
* Integrate new CodeCoverage solution with CTC++ tool

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


***********************
1.1.18 (AUTOSAR R21-11)
***********************

Minor
=====
* Infrastructure: Update to variant data package version 2.17.0 (no software change).


***********************
1.1.17 (AUTOSAR R21-11)
***********************

Minor
=====
* Improved product documentation: Splunk traceability issues


***********************
1.1.16 (AUTOSAR R21-11)
***********************

Minor
=====
* Update build-pipeline template to v9.1.0 for R24-01 release


***********************
1.1.15 (AUTOSAR R21-11)
***********************

Minor
=====
* Infrastructure related updates: increase timeout in connection, update test framework, add parameter condition for sca comment


***********************
1.1.14 (AUTOSAR R21-11)
***********************

Minor
=====
* Clean-up impertinent files from Code-Coverage metrics reporting


***********************
1.1.13 (AUTOSAR R21-11)
***********************

Minor
=====
* Process related updates
* Infrastructure related updates
* Improved user and product documentation


***********************
1.1.12 (AUTOSAR R21-11)
***********************

Minor
=====
* changed permissions assigned to the named semaphore created for provider timebase resources
* removed code for initialization and destruction of read/write-locks as this is handled by tsync-daemon
* migrated to pytatoo v3.1.2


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

Minor
=====
* only documentation related updates


**********************
1.1.8 (AUTOSAR R21-11)
**********************

Minor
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

Released based on: C99, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*******************************
R22-08 release (AUTOSAR R20-11)
*******************************

Minor
=====
* Bugfix: Fixed EINTR handling for sem_wait calls.
* Bugfix: Fixed time conversion for TSync_GetCurrentVirtualLocalTime. This bug led to interpolation errors.

Released based on: C99, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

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

Released based on: C99, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib
