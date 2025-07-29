<!-- Markdown: https://help.github.com/en/github/writing-on-github -->
<!--
  \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
-->

[TOC]

# Tasks #

This is the "heart" of our Diagnosis solution. The uCore handles loading, installation, activation, verification and so on of all adapters and modules.

Tested with Ubuntu 16.04 (Bosch OSD 4).

# Runtime and Build Dependencies #
- Building
    - cmake
    - gcc
- Libraries
    - QNX
        - RT -- librt
    -Linux
        - Threads -- pthreads or any other posix compatible thread handling library. 
        - Sockets -- libsocket

# Unittest Runtime & Build Dependencies #

- Testing
    - Google Tests (will be downloaded via CMake if not installed)
- Codecoverage
    - gcov
    - lcov
- Include dependencies
    - dia_coreplugin_engine -- UT -- \TODO: verify if really necessary. 

# Sourced-Code Documentation #

For documentation we are using Doxygen and therefore, this needs to be installed on the system.
    - doxygen
    - dot

# User Documentation incl. Configuration #

You can find all details about the configuration parameters of this plugin within the User Documentation inside the *doc* folder.

# Building #

For building instruction we want to refer the interested reader to: README file provided here [Related Pages](pages.html "Related Pages").