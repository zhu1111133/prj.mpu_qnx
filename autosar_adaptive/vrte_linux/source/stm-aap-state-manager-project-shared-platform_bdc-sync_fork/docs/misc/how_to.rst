******
How-To
******

The how-to briefly describes the below listed activities of the STM development process.

The how-to mainly focuses on the practical aspects like the usage of the tools and their related commands to execute them.

The theoretical parts like a deeper background of the tools purposes is intentionally **not** described by this how-to.

.. toctree::
    :maxdepth: 2
    
    ./how_to/setup.rst
    ./how_to/repositories.rst
    ./how_to/configuration.rst
    ./how_to/build.rst
    ./how_to/test.rst
    ./how_to/documentation.rst
    ./how_to/deploy.rst

Please find a list of tools and script/description-languages which are used during the development process of the STM software.

.. note::
   The listed tools and languages are **not** described in detail within the above how-tos. Deeper knowledge about them needs to be gathered from other resources.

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
   * - Astrée
     - Tool
     - Build
     - Static Code Analysis
   * - Make
     - Tool
     - Build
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

