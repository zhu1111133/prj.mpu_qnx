##############
Delivery Notes
##############

******************************
3.0.6 release (AUTOSAR R21-11)
******************************

Bug Fixes
=========
* Fixed UT failure. Test script changes only.

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
3.0.5 release (AUTOSAR R21-11)
******************************

Bug Fixes
=========
* Fixed test arxmls to correct the attributes that are mandatorily checked as part of vrte_fs (VRTE_AS_161)

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
3.0.4 release (AUTOSAR R21-11)
******************************

Bug Fixes
=========
* Infrastructure-related changes are made in this release.
* Improve documentation
* Improve code quality

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
3.0.3 release (AUTOSAR R21-11)
******************************

Bug Fixes
=========
* Infrastructure-related changes are made in this release.
* Improve documentation
* Apdapt mandatory parameters for flat configuration

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
3.0.2 release (AUTOSAR R21-11)
******************************

Bug Fixes
=========
* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* Log-ecucfg-adaptor's users can skip updating to this release

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
3.0.1 release (AR21-11 schema)
******************************

Bug Fixes
=========
* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* Log-ecucfg-adaptor's users can skip updating to this release

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
3.0.0 release (AR21-11 schema)
******************************

Breaking Changes
================
* Bump flatcfg and flatbuffers packages to version `4.0.0`.
* Remove abort signal on cfg-adaptor when loading different FC configuration or wrong version.
* Restrict loading and return error if different FC configuration or wrong version is deployed.

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
2.0.3 release (AR21-11 schema)
******************************

Bug Fixes
=========
* Update config-adaptor for improved memory safety and usability

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
2.0.2 release (AR21-11 schema)
******************************

Bug Fixes
=========
* Code quality Improvements

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
2.0.1 release (AR21-11 schema)
******************************

Bug Fixes
=========
* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* Log-ecucfg-adaptor's users can skip updating to this release

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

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

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.2 release (AR21-11 schema)
******************************

Bug Fixes
=========
* Remove dependency to DLT library

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.1 release (AR21-11 schema)
******************************

Bug Fixes
=========
* DSL: Export correct DSL directory/files variable
* DSL: Revert (Added a new SDG parameter `offlineLogstorageOverwriteStrategy`) which caused regressions
* config-adaptor: Revert (Added a new configuration value `vrte_overwrite_strategy`) which caused regressions

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.0 release (AR21-11 schema)
******************************

Features
========
* DSL: Added a new SDG parameter `offlineLogstorageOverwriteStrategy` to configure overwrite strategy
* config-adaptor: Added a new configuration value `vrte_overwrite_strategy` to read overwrite strategy

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.3.5 release (AR21-11 schema)
******************************

Bug Fixes
=========
* exported conan array ``user_info.dsls`` variable includes ``LOG.ecucfgdsl`` file path.

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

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

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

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

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-06 release (AR20-11 schema)
*******************************
* Please refer to the log-ecucfg-adaptor section in the Delivery Notes chapter of the log-framework-core documentation

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-04 release (AR20-11 schema)
*******************************
* Please refer to the log-ecucfg-adaptor section in the Delivery Notes chapter of the log-framework-core documentation

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22-01 release (AR20-11 schema)
*******************************
* Please refer to the log-ecucfg-adaptor section in the Delivery Notes chapter of the log-framework-core documentation

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

**************
R21-10 release
**************
* Please refer to the log-ecucfg-adaptor section in the Delivery Notes chapter of the log-framework-core documentation

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib
