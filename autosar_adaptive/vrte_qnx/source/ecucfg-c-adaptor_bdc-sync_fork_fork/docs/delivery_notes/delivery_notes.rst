##############
Delivery Notes
##############

******************************
4.1.15 hotfix (AUTOSAR R21-11)
******************************

Minor
=====
- *Infrastructure:* Add safety option to conan recipe & Modify pinned version to ranges for the GoogleTest package

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
4.1.14 hotfix (AUTOSAR R21-11)
******************************

Minor
=====
- *Infrastructure:* Update swe-aap to ``v10.2.0``

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
4.1.13 release (AUTOSAR R21-11)
*******************************

Minor
=====
- Fixes for traceability issues in the detailed-design documentation
- *Infrastructure:* Update to pytatoo ``v4.1.0``, vrte_fs to ``v10.14.4`` and adapt ara-dev in development

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
4.1.12 hotfix (AUTOSAR R21-11)
******************************

Minor
=====
- Updated VariantDataPackage version to ``~2.19.0``

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
4.1.11 release (AUTOSAR R21-11)
*******************************

Minor
=====
- Deploy CMake config file for users to reference LOG DSLs
- Adapt test arxml configuration to support new use-cases and tool version

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
4.1.10 hotfix (AUTOSAR R21-11)
******************************

Minor
=====
* Skip tests as a temporary measure for the Linux Kirkstone variant to support its rollout, until migration to pytatoo
  ``v4.1.0`` is complete

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
4.1.9 release (AUTOSAR R21-11)
******************************

Minor
=====
* Infrastructure-related updates: core-types packages to version `4.0.0`.

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
4.1.8 release (AUTOSAR R21-11)
******************************

Minor
=====
- Fix arxml configuration generation warnings and enable DSL validation of constraint-checks
- Remove irrelevant artifacts from the system integration process within the PRP image/SDK
- Replace test JSON cfg files with ARXML for the `flatc` to `vrtefs` migration, along with documentation updates
- *Infrastructure:* Update vrte_fs_processor_cli to ``v10.10.3``

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
4.1.7 release (AUTOSAR R21-11)
******************************

Minor
=====
* Enforce LOG constraints validation in DSL, fix test arxmls and update version of vrte_fs_processor_cli to `10.9.0`.
* Infrastructure-related update: Bump variant data package to version `2.18.0`.

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
4.1.6 release (AUTOSAR R21-11)
******************************

Minor
=====
* Infrastructure-related update: Update to pytatoo version 3.4.3, and activate new SCA SARIF output format (no software change).

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
4.1.5 hotfix (AUTOSAR R21-11)
******************************

Minor
=====
* Infrastructure: Update to swe-aap version 9.2.1 (no software change).

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
4.1.4 release (AUTOSAR R21-11)
******************************

Minor
=====
* Infrastructure-related updates: bump variant data package to version `2.17.0`, integrate new code coverage solution with CTC++ tool.

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
4.1.3 release (AUTOSAR R21-11)
******************************

Minor
=====
* Fixes for traceability issues in the engineering and product documentation

******************************
4.1.2 release (AUTOSAR R21-11)
******************************

Minor
=====
* Infrastructure related updates: increase timeout in connection, update test framework, add parameter condition for sca comment

******************************
4.1.1 release (AUTOSAR R21-11)
******************************

Minor
=====
* Improvements to code-quality with multiple SCA warning fixes for Astree/Coverity

******************************
4.1.0 release (AUTOSAR R21-11)
******************************

Minor
=====
* Bump core-types packages to version `3.0.0`.
* Add vrte_fs_processor_cli as build & package dependency in conan recipe.
* Add log-swcl in expected result.

******************************
4.0.3 release (AUTOSAR R21-11)
******************************

Minor
=====
* Clean-up impertinent files from Code-Coverage metrics reporting

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
4.0.2 release (AUTOSAR R21-11)
******************************

Minor
=====
* Infrastructure-related changes are made in this release.
* Improve code quality.
* Suporting ecucfgdsl Validation
* Adding validation trigger in LOG ecucfgdsl
* Fixing CCov Report Artifacts collection

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
4.0.1 release (AUTOSAR R21-11)
******************************

Minor
=====
* Updated flatcfg generation log.
* Infrastructure-related changes are made in this release.
* Improve code quality.
* Replacing C-style dynamic memory allocation for flatcfg params with static allocation

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
4.0.0 release (AR21-11 schema)
******************************

Breaking Changes
================
* Bump core-types packages to version `2.0.0`.

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
3.0.6 release (AUTOSAR R21-11)
******************************

Bug Fixes
=========
* Fixed UT failure. Test script changes only.

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
3.0.5 release (AUTOSAR R21-11)
******************************

Bug Fixes
=========
* Fixed test arxmls to correct the attributes that are mandatorily checked as part of vrte_fs (VRTE_AS_161)

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
3.0.4 release (AUTOSAR R21-11)
******************************

Bug Fixes
=========
* Infrastructure-related changes are made in this release.
* Improve documentation
* Improve code quality

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
3.0.3 release (AUTOSAR R21-11)
******************************

Bug Fixes
=========
* Infrastructure-related changes are made in this release.
* Improve documentation
* Apdapt mandatory parameters for flat configuration

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
3.0.2 release (AUTOSAR R21-11)
******************************

Bug Fixes
=========
* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* Log-ecucfg-adaptor's users can skip updating to this release

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
3.0.1 release (AR21-11 schema)
******************************

Bug Fixes
=========
* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* Log-ecucfg-adaptor's users can skip updating to this release

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
3.0.0 release (AR21-11 schema)
******************************

Breaking Changes
================
* Bump flatcfg and flatbuffers packages to version `4.0.0`.
* Remove abort signal on cfg-adaptor when loading different FC configuration or wrong version.
* Restrict loading and return error if different FC configuration or wrong version is deployed.

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
2.0.3 release (AR21-11 schema)
******************************

Bug Fixes
=========
* Update config-adaptor for improved memory safety and usability

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
2.0.2 release (AR21-11 schema)
******************************

Bug Fixes
=========
* Code quality Improvements

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
2.0.1 release (AR21-11 schema)
******************************

Bug Fixes
=========
* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* Log-ecucfg-adaptor's users can skip updating to this release

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
2.0.0 release (AR21-11 schema)
******************************

Breaking Changes
================
* Split LOG DSL To Machine And SWCL DSL Config
* Extend ConfigAdaptor to support multiple SW Clusters per machine

Features
========
* DSL: Added a new SDG parameter `offlineLogstorageOverwriteStrategy` to configure overwrite strategy
* config-adaptor: Added a new configuration value `vrte_overwrite_strategy` to read overwrite strategy

Documentation
=============
* Update sequence diagrams for open, load, and unload interaction with config-adaptor
* Add user guide documentation on how to use dsls to generate configuration for log

Bug Fixes
=========
* RT_8 relevant: Improve/Achieve 100% code coverage with additional unit tests
* Enable LogCfgAdaptorLoadMultipleClusters_BT binary test

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.2 release (AR21-11 schema)
******************************

Bug Fixes
=========
* Remove dependency to DLT library

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.1 release (AR21-11 schema)
******************************

Bug Fixes
=========
* DSL: Export correct DSL directory/files variable
* DSL: Revert (Added a new SDG parameter `offlineLogstorageOverwriteStrategy`) which caused regressions
* config-adaptor: Revert (Added a new configuration value `vrte_overwrite_strategy`) which caused regressions

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.0 release (AR21-11 schema)
******************************

Features
========
* DSL: Added a new SDG parameter `offlineLogstorageOverwriteStrategy` to configure overwrite strategy
* config-adaptor: Added a new configuration value `vrte_overwrite_strategy` to read overwrite strategy

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.3.5 release (AR21-11 schema)
******************************

Bug Fixes
=========
* exported conan array ``user_info.dsls`` variable includes ``LOG.ecucfgdsl`` file path.

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-11 release (AR21-11 schema)
*******************************

New Features
============
* None

Minor
=====
* Technical Debt Reduction - R20-11 schema + ecucfg support has been deprecated
* All compiler warnings from production code fixed

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-08 release (AR21-11 schema)
*******************************

New Features
============
* Uses flatcfg mechanism internally instead of ecucfg-lib

Minor
=====
* Added extension requirements since it is a non-AUTOSAR module
* Technical Debt Reduction - Improvement of architecture and detailed design documentation
* Technical Debt Reduction - Improvement of tested Requirements ratio with binary tests
* Technical Debt Reduction - Improvement of code coverage > 80%/80% achieved
* All SCA level9 and compiler warnings fixed

Efficiency Improvements
=======================
* log_cfg_load_daemon() API now calls core::Abort() when the deployed configuration is not associated with LOG function cluster

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-06 release (AR20-11 schema)
*******************************
* Please refer to the log-ecucfg-adaptor section in the Delivery Notes chapter of the log-framework-core documentation

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-04 release (AR20-11 schema)
*******************************
* Please refer to the log-ecucfg-adaptor section in the Delivery Notes chapter of the log-framework-core documentation

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-01 release (AR20-11 schema)
*******************************
* Please refer to the log-ecucfg-adaptor section in the Delivery Notes chapter of the log-framework-core documentation

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

**************
R21-10 release
**************
* Please refer to the log-ecucfg-adaptor section in the Delivery Notes chapter of the log-framework-core documentation

**Released based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib
