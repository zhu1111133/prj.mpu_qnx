##############
Delivery Notes
##############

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


*****
4.0.2
*****

- New features:

   - None

- Minor:

   - Update to build templates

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
