##############
Delivery Notes
##############

***********************************************
Latest summary of changes from user perspective
***********************************************

- Only minor changes.

*************
Release 5.14.4
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - adapt test scripts for QOS variant

*************
Release 5.14.3
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - add safety option to conan recipe
  - update swe template to 11.1.2
  - update version requirements for googletest-vrte

*************
Release 5.14.2
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - Fixed NM.ecucfgdsl file to resolve unexpected rb-nm daemon terminated.

*************
Release 5.14.1
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - Test adaptation to new Linux distribution Kirkstone.

*************
Release 5.14.0
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - | Migrate to swe-aap-ext template v11.0.0
    | Added ara-meta v1.2.3 to centrally manage ara-dev and pytatoo version package.
    | Updated vrte-conan-base version to 2.0.0.
  - | Setup ara-dev configuration.
    | Removal of glue code in azure-pipelines.yml file.

*************
Release 5.13.0
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - CT build and BT failure fixes for kirkstone variant

*************
Release 5.12.2
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - Updated system variant profile version 2.18.x to 2.19.x.

*************
Release 5.12.1
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - Updated com-communication-manager version to 11.x.x.
  - Updated exm-executionclient-lib version to 8.x.x.
  - Updated cscanner version 2.4.0 to 2.5.1.

*************
Release 5.12.0
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - Flatbuffers Migration from "flatc" to vrte-fs (flatc -cpp and flatc -bin)
  - Modification of sequence diagram.

*************
Release 5.11.2
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - Update core-types 4.0.0

*************
Release 5.11.1
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - Remove tool warnings caused by vrte-fs/10.13.0.

*************
Release 5.11.0
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - Update VariantDataPackageVersion to 2.18.0.

**************
Release 5.10.0
**************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - Fix trigger Pipeline warnings.
  - Recreate conanfile.py for tests.
  - Preparation for new CodeCoverage solution.
  - | Add ctc to conan recipe.
  - Update vrte-conan-base version 1.8.1.
  - Activate new SCA SARIF output format.
  - | Updated swe-aap version to 10.0.0.
  - | Updated ara-dev version to 2.1.0.
  - Use the exm-executionclient-lib 7.0.0.

*************
Release 5.9.0
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - Update VariantDataPackageVersion to 2.17.0.

*************
Release 5.8.0
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - Updated com-communication-manager version to 10.x.x.
  - Adaption to IPC-Deployment.
  - Setting up pipeline to check there Real C0/C1.
  - Activate Coverity in SWE Pipeline.
  - |Updated swe-aap version to 9.1.0.
  - |Updated ara-dev version to 2.0.7.
  - Update Conan package license information.
  - Fix stub for UT and CT.

*************
Release 5.7.1
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - Input direct version in BTs/conanfile.py because there are differences in the com-communication-manager version between the BT build and the main build.

*************
Release 5.7.0
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - Updated swe-aap version to 7.3.5.
  - Updated to pytatoo3.3.1.
  - Updated conan recipe.
  - | Add vrte_fs_processor_cli 10.x.x.

*************
Release 5.6.0
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - Updated core-types version to 3.x.x.
  - Fixed SCA findings of CERT-L1 and CWE (Coverity).

*************
Release 5.5.0
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - None

- Minor:

  - Fixed "Release Docu findings".
  - Removed unnecessary checks in BT.

*************
Release 5.4.0
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Documentation Status:

  - Review and tagging method of class tests (COM/Config/Message) : Documented (:doc:`../../tests/index`)

- Minor:

  - Review and tagging method of class tests (COM/Config/Message).
  - Added FMEA Analysis Report and Verification review.

*************
Release 5.3.0
*************

- New feature:

  - None

- End User Impact:

  - NO Impact

- Defect fix:

  - Missing ECUCFGDSL file in SDK.

- Documentation Status:

  - Improved error handling of Udp socket binding : Documented (:doc:`../architecture/class-diagram-entire`)
  - Design decision migration : Documented (:doc:`../architecture/architecture`)

- Minor:

  - Updated com-communication-manager version to 9.x.x.
  - Removed assert from EcuCfgDsl.
  - Updated vrte_fs_processor_cli version for DSL tests.
  - Harmonized compiler options.
  - Improved error handling of Udp socket binding.
  - Updated to pytatoo3.1.2.
  - Design decision migration.
  - Updated pull requests template.

*************
Release 5.2.0
*************

- New feature:

  - None

- Minor:

  - Improved UT coverage.

*************
Release 5.1.0
*************

- New feature:

  - None

- Minor:

  - Supported gathering dsl files for flatcfg in CMake.
  - Adapted to process of requirements verification with code review.
  - Improved of architectural design documentation (Public Interface).
  - Migrated to flatcfg from json NM config.

*************
Release 5.0.0
*************

- New feature:

  - Improved the structure of the service interface hadl/arxml.

- Minor:

  - Adjusted conan lock feature.
  - Added FMEA finding tests.
  - Improved of architectural design documentation (Dependencies).
  - Updated to the new Astree version (system_variant_profiles 2.14)

*************
Release 4.0.0
*************

- New feature:

  - Updated core-types version to 2.x.x.

- Minor:

  - Improved to filter out loopback NM messages.
  - Improved architectural design documentation (NM Binaries, NM Component).
  - Added reject_reason for rejected status.
  - Created ecucfgdsl file in NM repository and updated design documents to migrate to flatcfg from json NM config.
  - Added conan lock functionality.

*************
Release 3.2.0
*************

- New feature:

  - None

- Minor:

  - Updated BTs after initial event feature on COM.

*************
Release 3.1.0
*************

- New feature:

  - None

- Minor:

  - Added BTs caused by defining verification criteria.
  - Added CTs.
  - Corrected wrong descriptions and typos of verification criteria in PRS.
  - Update VariantDataPackageVersion to 2.13.0.

*************
Release 3.0.0
*************

- New feature:

  - Updated flatbuffers version to 4.x.x: flatbuffers, flatcfg-lib.
  - Updated log-framework-if version to 4.x.x.

- Defect fix:

  - DEFECT 44081: Fixed problem of sending NMMessage with missing data when PN is disabled and Cbv or Nid is OFF.

- Minor:

  - Updated com-communication-manager version to 7.x.x.
  - Added some BTs and CTs. (not yet completed)
  - Updated conan recipe.
  - | Updated docs as code.
    | - Introduced work-items.
    | - Added product documentation figures.
    | - Added security relevant status for all SWS/PRS.
    | - Improved some limitation descriptions.

*************
Release 2.1.0
*************

- New feature:

  - None

- Minor:

  - Updated known limitations.
  - Added Unit test reports and code coverage reports to documentation.
  - Improved description of thread multiplicity.

*************
Release 2.0.0
*************

- New feature:

  - None

- Minor:

  - Major version update due to COM major version update.
  - Added Nm JSON configuration description to product documentation.

*************
Release 1.0.1
*************

- New feature:

  - None

- Minor:

  - Corrected a typo in product documentation.

*************
Release 1.0.0
*************

- New feature:

  - NetworkManagement (channel)

- Minor:

  - None

