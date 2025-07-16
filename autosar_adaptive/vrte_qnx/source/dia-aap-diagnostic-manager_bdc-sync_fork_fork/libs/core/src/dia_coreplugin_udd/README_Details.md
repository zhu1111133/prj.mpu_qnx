<!-- Markdown: https://help.github.com/en/github/writing-on-github -->
<!--
  \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
-->

[TOC]

# Tasks #

The responsibility of this plugin is to provide an abstract interface to query for communication channels and to get access to them.
A communication channel typically encapsulates a tranport protocol layer stack to connect the diagnostics application to an external
tester via ethernet, CAN or custom TPs

Tested with Ubuntu 16.04 (Bosch OSD 4).

# Dependencies #
- Building
    - cmake
    - gcc
- Testing
    - Google Tests (will be downloaded via CMake if not installed)
- Documentation
    - doxygen
    - dot
- Codecoverage
    - gcov
    - lcov
- Libraries
    - dia_ukernel
    - dia_coreplugin_props

![UDD Package Diagram](dia_coreplugin_udd/docs/model/package-udd.png)

# Building #

For building instruction we want to refer the interested reader to: README file provided here [Related Pages](pages.html "Related Pages").
