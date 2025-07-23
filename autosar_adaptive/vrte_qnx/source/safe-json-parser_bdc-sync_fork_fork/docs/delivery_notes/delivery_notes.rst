##############
Delivery Notes
##############

*****
2.4.4
*****

- New features/Breaking Change:

   - None

- Defect fix:

   - None

- Minor

   - add safety option to conan recipe
   - update version requirements for googletest-vrte and ctc

*****
2.4.3
*****

- New features/Breaking Change:

   - None

- Defect fix:

   - None

- Minor

   - Removed unnecessary code in string parsing.
   - Update build pipeline to use swe-aap-template v11.
   - Improve internal reporting.
   - Analyzed dynamic memory allocation in APIs, added the results to the product documentation.

******
2.4.2
******

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - Updated build pipeline template (10.2.0)

*****
2.4.1
*****

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - Updated build pipeline template (10.1.1)

*****
2.4.0
*****

- New features/Breaking Change:

   - None

- Defect fix:

   - None

- Minor

   - CMake 3.21 is now the minimum version required.

*****
2.3.1
*****

- New features/Breaking Change:

   - None

- Defect fix:

   - Symlinks are packaged properly by Conan rather than copied as new files.

- Minor

   - None

*****
2.3.0
*****

- New features/Breaking Change:

   - None

- Defect fix:

   - None

- Minor

   - New CMake alias/import target ``vrte::json`` provided to replace variables.
   - CMake package, binary, cmakedir, and includedir are all versioned; this does not affect users consuming the package through Conan.
   - New CMake options added (see ``(tests/)cmake/OptionVariables.cmake``; this does not affect users building the package through Conan.
   - Symbols that are not part of the public API are now hidden from the linker.

******
2.2.19
******

- New features/Breaking Change:

   - None

- Defect fix:

   - Fixing Kirkstone Linux BT failure.

- Minor

   - None

******
2.2.18
******

- New features/Breaking Change:

   - None

- Defect fix:

   - None

- Minor

   - Updating documentation regarding UT test specs

******
2.2.17
******

- New features/Breaking Change:

   - None

- Defect fix:

   - None

- Minor

   - Updated test framework to Pytatoo 4

******
2.2.16
******

- New features/Breaking Change:

   - None

- Defect fix:

   - None

- Minor

   - Removed SCA warnings
   - Updated ara-dev version
   - Updated safety level to ASIL-B in requirements file

******
2.2.15
******

- New features/Breaking Change:

   - None

- Defect fix:

   - None

- Minor

   - Hotfix, updating variant config

******
2.2.14
******

- New features/Breaking Change:

   - None

- Defect fix:

   - None

- Minor

   - Updated Pytatoo framework to 3.4
   - Bumped Conan Base Package version

******
2.2.13
******

- New features/Breaking Change:

   - None

- Defect fix:

   - None

- Minor

   - Update swe pipeline template version to 9.1.0

******
2.2.12
******

- New features/Breaking Change:

   - None

- Defect fix:

   - None

- Minor

   - Add spdx license to conanfile

******
2.2.11
******

- New features/Breaking Change:

   - None

- Defect fix:

   - None

- Minor

   - Update swe pipeline template version to 9

******
2.2.10
******

- New features/Breaking Change:

   - The namespace of ``JsonError`` has been changed to ``JsonError::``. For example, instead of ``JSON_NO_ERROR``, use ``JsonError::JSON_NO_ERROR``.

- Defect fix:

   - None

- Minor

   - None

*************
2.2.9 release
*************

- New features:

   - None

- Defect fix:

   - None

- Minor

   - Updated build pipeline template.
   - Added manual test specification
   - Updated test framework to Pytatoo 3.1.2
   - Updated test conanfiles
   - Fixed issues flagged by static code analysis

*************
2.2.8 release
*************

- New features:

   - None

- Defect fix:

   - None

- Minor

   - Cleaned up standard reports tracing

*************
2.2.7 release
*************

- New features:

   - None

- Defect fix:

   - None

- Minor

   - Updated build pipeline template.
   - Updated test framework to Pytatoo 2.0.0
   - Added manual test specification

*************
2.2.6 release
*************

- New features:

   - None

- Defect fix:

   - None

- Minor

   - Updated variant config set reference.

*************
2.2.5 release
*************

- New features:

   - None

- Defect fix:

   - None

- Minor

   - Updated build template reference.

*************
2.2.4 release
*************

- New features:

   - None

- Defect fix:

   - None

- Minor

   - Updated build template reference.

*************
2.2.3 release
*************

- New features:

   - None

- Defect fix:

   - None

- Minor

   - Updated build template reference.

*************
2.2.2 release
*************

- New features:

   - None

- Defect fix:

   - None

- Minor

   - Updated build template reference.


*************
2.2.1 release
*************

- New features:

   - None

- Defect fix:

   - Fixed missing headers in conan-package


*************
2.2.0 release
*************

- New features:

   - None

- Deprecated:

   - conan: parameter ENABLE_LOGGER is deprecated and no longer used


**************
R22-11 release
**************

No changes in this release.


**************
R22-08 release
**************

- New features:

   - None

- Minor:

   - BT Automation in AZ Pipeline
   - User docu was improved
   - UT and BT results are available in documentation
   - SW Architecture was aligned with process work instructions


**************
R22-06 release
**************

No changes in this release.


**************
R22-04 release
**************

- New features:

   - None

- Minor:

   - CMake: Separate targets for library and tests


**************
R22-01 release
**************

- New features:

   - None

- Minor:

   - Initial setup of DocAsCode
   - Update to Gtest v1.11
   - Cleanup of MISRA Level 9 warnings
