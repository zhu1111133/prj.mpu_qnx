##############
Delivery Notes
##############

******
5.3.1
******

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - add safety option to conan recipe
   - update version requirements for googletest-vrte

*****
5.3.0
*****

- New features:

   - New CMake alias/import target ``vrte::flatcfg`` provided to replace variables.
   - CMake package, binary, cmakedir, and includedir are all versioned; this does not affect users consuming the package through Conan.
   - New CMake options added (see ``(tests/)cmake/OptionVariables.cmake``; this does not affect users building the package through Conan.
   - Symbols that are not part of the public API are now marked EXPORT if someone wants to compile the library with ``-fvisibility=hidden``,
     but by default (and in the packaged library) all symbols are visible by default.
   - Demo example is removed.

- Minor:

   - Added manual testing specification, and adjusted some requirement classification.
   - Analyzed dynamic memory allocation in APIs, added the results to the product documentation.
   - Update build pipeline to use swe-aap-template v11.

*****
5.2.2
*****

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - Updated build pipeline template (10.2.0)

*****
5.2.1
*****

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - Updated build pipeline template (10.1.1)

*****
5.2.0
*****

- New features:

   - ``SONAME`` in library binary now includes major version (previously it was version-less).

- Minor:

  - None

******
5.1.10
******

- New features:

   - None

- Minor:

   - Update documentation.
   - Updated to core-types/4.0.0.

*****
5.1.9
*****

- New features:

   - None

- Minor:

   - Fixed segfault when loading from dlopen.

*****
5.1.8
*****

- New features:

   - None

- Minor:

   - Updated Safety-level of requirements.
   - Removed unnecessary dynamic memory allocations

*****
5.1.7
*****

- New features:

   - None

- Minor:

   - Updated test runners to use Pytatoo 4

*****
5.1.6
*****

- New features:

   - None

- Minor:

   - Updated ara-dev version

*****
5.1.5
*****

- Minor:

   - Bumped Conan Base Package version

*****
5.1.4
*****

- New features:

   - None

- Minor:

   - Updated Pytatoo framework to 3.4

*****
5.1.3
*****

- New features:

   - None

- Minor:

   - Updated swe pipeline data variant package version to 2.17 (via hotfix)

*****
5.1.2
*****

- New features:

   - None

- Minor:

   - Update swe pipeline template version to 9.1.0

*****
5.1.1
*****

- New features:

   - None

- Minor:

   - Update swe pipeline template version to 9
   - Add spdx license to conanfile

*****
5.1.0
*****

- New features:

   - None

- Minor:

   - Updated to Core-Types 3.0.0

*****
5.0.1
*****

- New features:

   - None

- Minor:

   - Updated test framework to Pytatoo 3.1.2
   - Updated test conanfiles
   - Fixed issues flagged by static code analysis

*****
5.0.0
*****

- New features:

   - None

- Minor:

   - Updated used version of core-types to 2.0.0
   - Updated some requirement tracing
   - Changed API to mock class

*****
4.0.4
*****

- New features:

   - None

- Minor:

   - Corrected delivery note

*****
4.0.3
*****

- New features:

   - Fix bug in FlatCfg::getSwClusterList() returning error due to matching files it shouldn't

- Minor:

   - Add Makefile and devtool support to make building project easier

- Note:

   - Version 4.0.2 skipped because Conan package with that version already exists.

*****
4.0.1
*****

- New features:

   - None

- Minor:

   - Improvement to code coverage

*****
4.0.0
*****

- New features:

   - Implement implicit compatibility checking of binary file
   - Update to flatbuffers-lib/[^4.0.0]
   - Rework of FlatCfg constructor API
   - Rework of FlatCfg::load(...) implementation

- Minor:

   - Changes in documentation to match new features
   - New migration guide to aid in adopting breaking changes

*****
3.0.6
*****

- New features:

   - None

- Minor:

   - Removal of unused test function

*****
3.0.5
*****

- New features:

   - None

- Minor:

   - Update to build templates

*****
3.0.4
*****

- New features:

   - None

- Minor:

   - Update to build templates
   - Improvements to BT


**************
R22-11 release
**************

- New features:

   - UT Automation on Azure using pytatoo framework
   - Custom allocator for shared pointer

- Minor:

   - Improvements in UT


**************
R22-08 release
**************

- New features:

   - BT Automation on Azure

- Minor:

   - Process gaps closed in areas: Requirements analyses, Architecture, BT and User documentation


**************
R22-06 release
**************

FlatCfg is available as very mature engineering drop. No changes in this release.


**************
R22-04 release
**************

FlatCfg is available as very mature engineering drop.

- New features:

   - Complete rework of FlatCfg
   - Available APIs:  GetList() and Load(SWCluster)
   - Removed APIs: Initialize() and Release()
   - CMake wrapper for generation of FlatBuffers files

- Minor:

   - Delivered QTs and UTs for implemented APIs
   - Documentation improvement: Architecture and Integration manual
   - Demo / Example project available


**************
R22-01 release
**************

- New features:

   - None

- Minor:

   - Requirements elicitation
   - Setup of test environment
   - Update to Gtest v1.11
   - Cleanup of MISRA Level 9 warnings


**************
R21-10 release
**************

- New features:

   - First engineering drop of FlatCfg
   - Implemented APIs:
      - Initialize
      - GetList
      - Load
      - Release

- Minor:

   - Initial setup of DocAsCode
   - Initial setup of UT framework
