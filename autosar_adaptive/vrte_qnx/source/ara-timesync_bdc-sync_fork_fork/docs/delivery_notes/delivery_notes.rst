##############
Delivery Notes
##############

******************************
6.0.3 release (AUTOSAR R21-11)
******************************

tsync-daemon / tsync-lib / tsync-ptp-lib
========================================

Minor
-----
- Add safety option to conan recipe
- Modify pinned version to ranges for the GoogleTest package

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
6.0.2 release (AUTOSAR R21-11)
******************************

tsync-daemon / tsync-lib / tsync-ptp-lib
========================================

Minor
-----
- Update E2E test to handle multiple configuratíons and allow for SubTLV and CRC validations

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
6.0.1 release (AUTOSAR R21-11)
******************************

tsync-daemon / tsync-lib / tsync-ptp-lib
========================================

Minor
-----
- Add ``SequenceId`` parameter into the CRC time flag configuration structure

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
6.0.0 release (AUTOSAR R21-11)
******************************

tsync-daemon / tsync-lib
========================

New Features
------------
- Extend the TSYNC ecucfgdsl schema to introduce CRC and SubTLV configuration support

Minor
-----
- Provide mocks for flatcfg APIs to be used in the Daemon flatcfg UTs
- Migrate E2E test-framework to pytatoo ``v4.1.0``

tsync-ptp-lib
=============

New Features
------------
- Add CRC and SubTLV configuration support and move SubTLV configuration into a separate structure

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
5.0.7 release (AUTOSAR R21-11)
******************************

tsync-daemon / tsync-lib / tsync-ptp-lib
========================================

Minor
-----
- Updated VariantDataPackageVersion to [~2.19.0]

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
5.0.6 release (AUTOSAR R21-11)
******************************

tsync-daemon / tsync-lib
========================

Minor
-----
- Add a new timebase domain to the E2E test configuration files
- *Infrastructure:* Bump exm-executionclient-lib dependency package to ``v8.0.0``

tsync-ptp-lib
=============

Minor
-----
- Include SubTLV parameters in the tsync configuration data structure

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
5.0.5 hotfix (AUTOSAR R21-11)
*****************************

tsync-daemon / tsync-lib / tsync-ptp-lib
========================================

Minor
-----
- Clean up CMake link policies to resolve linker warnings during compilation

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
5.0.4 release (AUTOSAR R21-11)
******************************

tsync-daemon / tsync-lib
========================

Minor
-----
- Rework the TSYNC Timebase Identifier mapping structures to support the configuration of Consumers/Providers with different
  shortnames associated with the same ``GlobalTimeDomain``.
- Use the ``GlobalTimeDomain`` shortname as the shared-memory time-domain identifier.
- Add a new modeled software component element for the TSYNC Daemon module.
- Fixes for SCA warnings and standard-report traceability issues for QM process compliance.
- Rework the unit and binary tests for improved stability.

tsync-ptp-lib
=============

Minor
-----
- Replace usage of ``std::exit`` with ``ara::core::Abort()`` in non-recoverable error scenarios.

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
5.0.3 hotfix (AUTOSAR R21-11)
*****************************

tsync-daemon / tsync-lib / tsync-ptp-lib
========================================

Minor
-----
- Skip tests as a temporary measure for the Linux Kirkstone variant to support its rollout, until migration to pytatoo
  ``v4.1.0`` is complete.

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
5.0.2 hotfix (AUTOSAR R21-11)
*****************************

tsync-daemon / tsync-lib
========================

No Changes
----------

tsync-ptp-lib
=============

Minor
-----
- Correct CMake syntax in exported ``tsync-ptp-libConfig.cmake`` file

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
5.0.1 release (AUTOSAR R21-11)
******************************

tsync-daemon / tsync-lib
========================

Minor
-----
- Adapt E2E test-framework to support the new timebase configuration
- Extend conan and CMake build options and cleanup exported CMake configuration variables
- Fix cfg generation errors arising from migration to new vrte_fs ``v10.13.x``
- *Infrastructure:* Update core-types package to ``v4.0.0``

tsync-ptp-lib
=============

Minor
-----
- *Infrastructure:* Update core-types package to ``v4.0.0``

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
5.0.0 release (AUTOSAR R21-11)
******************************

tsync-daemon / tsync-lib
========================

New Feature
-----------
- Rework of the DSL file and TSYNC configuration structures (backward-incompatible, DSL file ``v2.0`` can now only be used with TSYNC pkg ``v5.x`` and greater)

Minor
-----
- New generic overview image added to product documentation
- The timesync ErrorDomain Id has been aligned with the Adaptive AUTOSAR specification

tsync-ptp-lib
=============

New Feature
-----------
- The tsync-ptp-lib package now follows the same semantic versioning as the tsync-lib/daemon, since they are compiled and deployed from the same sources.
- New API ``TSync_GetTimebaseConfiguration()``, together with its related data structures & extension requirement are introduced

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
4.1.1 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====
- *Infrastructure:* Update the variant_config_set to version 2.18.0

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
4.1.0 release (AUTOSAR R21-11)
******************************

New Features
============
- Introduced timeout monitoring of timebase resources in tsync-daemon

  - The timeout value considered for timeout monitoring is currently the configured ``followUpTimeoutValue`` of the ``GlobalTimeSlave``.
  - This will be changed to the ``syncLossTimeout`` of the ``GlobalTimeDomain`` in the next major release.

- The ``GetTimeWithStatus()`` API of SynchronizedTimeBaseConsumer now returns the correct synchronization status value

Minor
=====
- *Infrastructure:* Update to swe-aap v10.0.0, pytatoo v3.4.3 and ara-dev v2.1.0

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
4.0.8 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====
* Infrastructure: Update to swe-aap version 9.2.1 (no software change)

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
4.0.7 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====
* Infrastructure: Update to variant data package version 2.17.0 (no software change)

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
4.0.6 release (AUTOSAR R21-11)
******************************

Minor
=====
* Update build-pipeline template to v9.1.0 for R24-01 release


*****************************
4.0.5 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====
* Infrastructure-related changes (update swe-aap template)


******************************
4.0.4 release (AUTOSAR R21-11)
******************************

Minor
=====
- *Infrastructure:* Update core-types package to v3.0.0 and related changes


******************************
4.0.3 release (AUTOSAR R21-11)
******************************

Minor
=====
* Infrastructure-related changes
* Updated google test as conan_runtime_dependencies
* Fixed exported CMake variable
* Fixed Conan download cache in dsl test pipeline
* Harmonized compiler-options with central toolchain
* Improved product documentation for public API and known limitation
* Deployed DSL files into SDK from tsync-lib package
* Added current implementation status
* Added OS Security v1 and v2 documentation


******************************
4.0.2 release (AUTOSAR R21-11)
******************************

Minor
=====
* Ownership and lifecyle management of read/write locks is now exclusively handled by tsync-daemon
* Product documentation updated and deviations in standard reports fixed
* Migrated to pytatoo v3.1.2


******************************
4.0.1 release (AUTOSAR R21-11)
******************************

Minor
=====
* umask is being set to 007 by tsync daemon as per request from SEC team
* Product documentation has been updated with information regarding safe use of tsync APIs
* The architecture diagram has been updated for clarity
* Infrastructure-related changes


******************************
4.0.0 release (AUTOSAR R21-11)
******************************

Major
=====
- *Infrastructure:* Update core-types package to v2.0.0, exm-executionclient-lib package to v5.0.0

New Features
============
* introduce ECU configuration of TSYNC using flat-configuration

Minor
=====
* modify shared momery access permissions
* improve documentation


******************************
3.1.0 release (AUTOSAR R21-11)
******************************

Minor
=====
* The OsSemOpen() method is redesigned from being variadic to overloaded (2 & 3 args)
* Gaps in standard reports and traceability to test documentation have been fixed

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
3.0.6 release (AUTOSAR R21-11)
******************************

Minor
=====
* Infrastructure-related changes are made in this release.
* There are no updates to the TSync software in this release
* Ara-timesync's users can skip updating to this release


******************************
3.0.5 release (AUTOSAR R21-11)
******************************

Minor
=====
* Infrastructure-related changes are made in this release.
* There are no updates to the TSync software in this release
* Ara-timesync's users can skip updating to this release


******************************
3.0.4 release (AUTOSAR R21-11)
******************************

Minor
=====
* Infrastructure-related changes are made in this release.
* Internal changes were done in preparation for handling TSync ecu configuration


******************************
3.0.3 release (AUTOSAR R21-11)
******************************

Minor
=====
* Infrastructure-related changes are made in this release.
* There are no updates to the TSync software in this release
* Ara-timesync's users can skip updating to this release

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
3.0.2 release (AUTOSAR R21-11)
******************************

Minor
=====
* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* Ara-timesync's users can skip updating to this release

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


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

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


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

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*******************************
R22-08 release (AUTOSAR R20-11)
*******************************
No functional changes

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*******************************
R22-06 release (AUTOSAR R20-11)
*******************************

New Features
============
* SynchronizedTimeBaseProvider: userData is now stored with timebase data. This is relevant for SetTime, UpdateTime, SetUserData and GetUserData.
* SynchronizedTimeBaseConsumer: userData is now stored with timebase data. This is relevant for GetTimeWithStatus.

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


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
* Provider demo application - rb-tsync-provider - is removed from daemon package

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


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

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*******************************
R21-10 release (AUTOSAR R20-11)
*******************************
No functional changes

**Release based on:** C++11, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*******************************
R21.08 release (AUTOSAR R20-11)
*******************************

Initial release.

New Features
============
* The ara-timesync module is built in a multi-package manner, and provides the timesync library and timesync provider/daemon modules as separate dependency packages.
* The basic PoC implementation of ara-timesync based on R20-11 is available. The Synchronized Time Base Consumer and Provider API declarations have been provided.
* The timebases are currently instantiated in an area of shared memory by the ara-timesync provider/daemon module, which can be accessed by clients.

**Release based on:** C++11, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib
