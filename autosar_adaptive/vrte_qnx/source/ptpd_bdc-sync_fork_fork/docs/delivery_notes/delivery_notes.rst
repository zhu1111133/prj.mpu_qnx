##############
Delivery Notes
##############

*************
1.2.6 release
*************

Minor
=====
- Introduce new "safety" option in Conan recipe
- Update Known Limitations chapter for improved readability


*************
1.2.5 release
*************

Minor
=====
- Update product documentation with PTP ``Sync`` and ``Followup`` message format layouts according to AUTOSAR
- Finalize SubTLV message handling after tests with different configuration permutations


*************
1.2.4 release
*************

Minor
=====
- All the SubTLVs except Status and OFS are now supported
- CRC support is introduced for the SubTLVs
- In Consumer mode, default handling is introduced for Status SubTLV


**********************
1.2.3 release (hotfix)
**********************

Minor
=====
- *Infrastructure:* Update swe-aap to ``v10.2.0``


*************
1.2.2 release
*************

Minor
=====
- Updated VariantDataPackageVersion to [~2.19.0]


**********************
1.2.1 release (hotfix)
**********************

Minor
=====
- Fix the ptpd termination in provider mode


*************
1.2.0 release
*************

New Features
============
- Introduce message compliance for IEEE 802.1 AS & AUTOSAR extensions
- Introduce CRC package dependency into ptpd & sanity check of CRC APIs

Defect Fix
==========
- Enable conditional generation of configuration header based on underlying SDK and supported features (AZB 68716)

Minor
=====
- *Infrastructure:* Clean up collateral dependencies from conan recipe


***********************
1.1.16 release (hotfix)
***********************

Minor
=====
- *Infrastructure:* Update to variant data package ``v2.18.0``


***********************
1.1.15 release (hotfix)
***********************

Minor
=====
- Correct ``tsync-ptp-daemon`` binary name to ``rb-aptpd2``


**************
1.1.14 release
**************

Minor
=====
- Migrate from legacy autoconf to CMake-based meta-build tooling
- *Infrastructure:* Update to swe-aap ``v10.0.0``, ara-dev ``v2.1.0`` and pytatoo ``v3.4.3``


**************
1.1.13 release
**************

Minor
=====
- *Infrastructure:* Update to pytatoo version 3.4.2 (no software change).


**************
1.1.12 release
**************

Minor
=====
- *Infrastructure:* Update to variant data package version 2.17.0 (no software change).


**************
1.1.11 release
**************

Minor
=====
- Update build-pipeline template to v9.1.0 for R24-01 release
- Introduce SPDX license file for SBOM generation


**************
1.1.10 release
**************

Minor
=====
- Import R21-11 AUTOSAR Protocol Requirements Specification
- Adapt deployment-ruleset file to the latest version
- Modify Disclaimer in the home documentation page
- Miscellaneous cleanup tasks
- Introduce Known Limitations chapter & COPYRIGHT as part of product documentation


*************
1.1.9 release
*************

Minor
=====
- Update pipeline-template reference and conan recipe


*************
1.1.8 release
*************

Minor
=====
- Adding COPYRIGHT file to conan package
- Modifying Disclaimer in release documentation


*************
1.1.5 release
*************

Minor
=====
- Improvement of code quality and reporting


**************
R22.11 release
**************

New Features
============
- None

Defect Fix
==========
- The population of Seconds, SecondsHi and Nanoseconds fields into PTP frame's PreciseOriginTime field, had alignment issues.
  Due to this, the time interpreted by the Consumer was incorrect. This issue is now fixed.

Minor
=====
- Cleanup with respect to API names and variable names


**************
R22.08 release
**************

New Features
============
- PTPd can now be executed in the Provider mode
- SubTLV support (Userdata) is now introduced. It is available for both Provider and Consumer modes

Defect Fix
==========
- None

Minor
=====
- To distinguish PTPd Bosch implementation from the Open Source code, the binary is now renamed to ``rb-aptpd``, where 'a' stands for 'adapted'
- The Bosch adapted files have been renamed to follow above naming conventions
- Classic Autosar terms have been replaced with their Adaptive Autosar equivalent
