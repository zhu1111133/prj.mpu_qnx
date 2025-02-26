.. _how_to-reference-label:

******
How-To
******

The how-to describes the STM development process and the tools which are used in each of the stages.

The how-to mainly focuses on the usage of the tools and their related commands to execute them.

A detailed description of the tools and their purposes is intentionally **not** given within this how-to.

.. toctree::
    :maxdepth: 3
    
    ./how_to/setup.rst
    ./how_to/repositories.rst
    ./how_to/configuration.rst
    ./how_to/runtimecontrol.rst
    ./how_to/build.rst
    ./how_to/sca.rst
    ./how_to/test.rst
    ./how_to/deploy.rst
    ./how_to/documentation.rst

Please find a list of tools and scripts/description-languages which are used during the development process of the STM software.

.. note::
   The following tools and languages are intentionally **not** described in detail. More detailed information must be gathered from other resources.

.. list-table:: Tools and languages
   :widths: auto
   :header-rows: 1

   * - Name
     - Type
     - Development phase
     - Description
   * - Conan
     - Tool
     - Build + Deploy
     - Package Manager
   * - JFrog Artifactory
     - Tool
     - Deploy
     - Artifact repository manager
   * - Astrée
     - Tool
     - Static Code Analysis
     - Static Code Analysis
   * - coverity
     - Tool
     - Static Code Analysis
     - Static Code Analysis
   * - ara-dev
     - Tool
     - runs: build, SCA, tests
     - Wrapper for CI and local build and run of tests
   * - Make
     - Tool
     - Build, SCA, Test
     - Software build system
   * - CMake
     - Tool
     - Build
     - Software build system
   * - ARXML
     - Description language
     - Configuration
     - Standardized XML-based format for AUTOSAR
   * - ECUCFGDSL
     - Description language
     - Configuration
     - Language to transfer ARXML into JSON files which used to generate FLATCFG binary files
   * - Python
     - Script language
     - Code generation + Coding guidelines verification
     - High-level programming language used for various purposes
   * - Adaptive-Studio
     - Tool
     - Configuration
     - GUI to generate ARXML files with the help of various editors
   * - Sphinx/Sphinx-Needs
     - Tool
     - Documentation
     - Python based documentation framework
   * - reStructuredText
     - Markup language
     - Documentation
     - Markup language used by the Sphinx document generator
   * - Pytatoo
     - Script language
     - Test
     - Collection of Python building blocks for test automation
   * - Docker
     - Tool
     - Documentation
     - Tool to manage and deploy applications within containers
   * - QEMU
     - Tool
     - Test
     - Virtualizer to run an OS designed for one machine architecture on another

