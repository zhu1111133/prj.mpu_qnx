##############
Delivery Notes
##############

*****
3.3.4
*****

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Update saftey option to conan recipe

*****
3.3.3
*****

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Update build pipeline to use swe-aap-template v11.

*****
3.3.2
*****

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - Updated build pipeline template (10.2.0)

*****
3.3.1
*****

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - Updated build pipeline template (10.1.1)

*****
3.3.0
*****

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - New CMake alias/import target ``vrte::crc`` provided to replace variables.
   - CMake package, binary, cmakedir, and includedir are all versioned; this does not affect users consuming the package through Conan.
   - New CMake options added (see ``(tests/)cmake/OptionVariables.cmake``; this does not affect users building the package through Conan.
   - Symbols that are not part of the public API are now hidden from the linker.

*****
3.2.0
*****

- New Features:

   - ``SONAME`` in library binary now includes major version (previously it was version-less).

- Defect fix:

   - None

- Minor:

   - None

******
3.1.19
******

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Corrected API documentation for ``Crc_CalculateCRC8H2F`` and ``Crc_CalculateCRC8`` - incorrect type for ``Crc_Length``.
   - Added 'C compatible' definitions for the types used by the library. See note in *Known Limitations* section of the documentation.

******
3.1.18
******

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Testing framework updated to Pytatoo 4

******
3.1.17
******

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated ara-dev to 2.1.0

******
3.1.16
******

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated Pytatoo framework to 3.4
   - Bumped Conan Base Package version

******
3.1.15
******

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated variant config version to 2.17

******
3.1.14
******

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated swe pipeline template version to 9.1.0

******
3.1.13
******

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Minor changes to code to address SCA violations (doesn't affect library).
   - Add spdx license to conanfile

******
3.1.12
******

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated pipeline template
   - Updated tests to use Pytatoo 3.1.2
   - Fixed issues flagged by static code analysis
   - Updated test conanfiles

******
3.1.11
******

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Cleaned up standard reports

******
3.1.10
******

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated pipeline template
   - Fixed issues flagged by static code analysis

*****
3.1.9
*****

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated pipeline template
   - Improved architecture tracing

*****
3.1.8
*****

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated definitions in `std_types.h`.
   - Corrected architecture traceability

*************
3.1.7 Release
*************

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Corrected BT Test Spec formatting for traceability.

*************
3.1.6 Release
*************

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated pipeline template references

*************
3.1.5 Release
*************

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated pipeline template references

*************
3.1.4 Release
*************

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Reverted back name mangling that caused issues with Linux variant consumers

*************
3.1.3 Release
*************

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated Unit Tests
   - Updated Binary Tests
   - Improved Code coverage metrics
   - Code refactor (removing redundant files and updating type definitions)
   - Removed unused GetVersionInfo API
   - Static Code Analysis improvements

*************
3.1.0 Release
*************

- New Features:

   - AUTOSAR test cases added

- Defect fix:

   - Incorrect definition of uint16 (#39832)

- Minor:

   - TBC

*************
3.0.1 Release
*************

- New Features:

   - Deployment location of CRC headers has changed in line with the delivery name.

- Defect fix:

   - None

- Minor:

   - None

*************
2.0.7 Release
*************

- New Features:

   - None

- Defect fix:

   - None

- Minor:

   - Imported requirements document from AUTOSAR CP.
   - Added test execution framework

*************
2.0.6 release
*************

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Update of Azure pipeline template

*************
2.0.5 release
*************

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Update of Azure pipeline template

**************
R22-08 release
**************

- New features:

   - Support for CRC32P4 Algorithm

- Defect fix:

   - none

- Minor:

   - Source code aligned with AR Classic
   - Roll-out of DocAsCode
