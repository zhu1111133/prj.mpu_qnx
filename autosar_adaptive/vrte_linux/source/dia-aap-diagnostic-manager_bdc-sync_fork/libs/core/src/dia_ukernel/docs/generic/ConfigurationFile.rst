.. 
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


Build Configuration
===================

To customize the configuration process of the **µCore**, a configuration file can be specified or 
the parameters can be passed directly to the call.


Overview of Configuration Parameters
------------------------------------

We have different types of parameters to configure the build process.

Path
~~~~

Path to a directory.

.. list-table:: Path variables
   :widths: 25 50 25
   :header-rows: 1

   * - Name
     - Description
     - Default Value
   * - CUSTOM_CMAKE_RUNTIME_OUTPUT_DIRECTORY
     - Path where runtime will be stored during building
     - ``${CMAKE_BINARY_DIR}/../../bin``
   * - CUSTOM_CMAKE_LIBRARY_OUTPUT_DIRECTORY
     - Path where all libraries will be stored during building
     - ``${PROJECT_SOURCE_DIR}/../../lib``
   * - CUSTOM_RUNTIME_DIR_INSTALL
     - Path where runtime will be stored after installation call
     - ``bin``
   * - CUSTOM_LIBRARY_DIR_INSTALL
     - Path where libraries will be stored after installation call
     - ``lib``
   * - CUSTOM_ARCHIVE_DIR_INSTALL
     - Path where archives will be stored after installation call
     - ``lib``
   * - CUSTOM_HEADER_DIR_INSTALL
     - Path where headers will be stored after installation call
     - ``inc``
   * - CUSTOM_DOCUMENTATION_DIR_INSTALL
     - Path where documentation will be stored after generation call
     - ${UCORE_SDK_ROOT_DIR}/doc


Options
~~~~~~~

Boolean ON/OFF (TRUE/FALSE) value.

.. list-table:: Option variables
   :widths: 25 50 25
   :header-rows: 1

   * - Name
     - Description
     - Default Value
   * - CUSTOM_LIBRARY_DIR_INSTALL_PRESERVE_DIR_STRUCTURE
     - If ON we will keep the folder structure during installation process of the libraries.
     - TRUE/ON
   * - CUSTOM_ARCHIVE_DIR_INSTALL_PRESERVE_DIR_STRUCTURE
     - If ON we will keep the folder structure during installation process of the archives.
     - TRUE/ON
   * - CUSTOM_HEADER_DIR_INSTALL_PRESERVE_DIR_STRUCTURE
     - If ON we will keep the folder structure during installation process of the headers.
     - TRUE/ON
   * - CUSTOM_LIBRARY_NAME_ADD_VERSION_NUMBER
     - If OFF we will not add the version of the Plugin/Adapter to the library name.
     - FALSE/OFF
   * - BUILD_TESTING
     - If ON we will build UTs.
     - FALSE/OFF
   * - HANDLE_WARNING_AS_ERROR
     - If ON we will handle build warnings as errors.
     - TRUE/ON
   * - CMake_RUN_CLANG_TIDY
     - If ON we run clang-tidy with the compiler.
     - FALSE/OFF
   * - CMake_RUN_CPPCHECK
     - If ON we run cppcheck with the compiler.
     - FALSE/OFF
   * - CMake_RUN_CPPLINTCHECK
     - If ON we run cpplint with the compiler.
     - FALSE/OFF


Strings
~~~~~~~

Generic string value.

.. list-table:: String variables
   :widths: 25 50 25
   :header-rows: 1

   * - Name
     - Description
     - Default Value
   * - CUSTOM_CMAKE_CXX_FLAGS_DEBUG
     - Adding custom CXX_Flags
     - 
   * - CUSTOM_RELWITHDEBINFO_POSTFIX
     - Postfix added to binary for Release with Debug Info build
     - ``_RDI``
   * - CUSTOM_DEBUG_POSTFIX
     - Postfix added to binary for Debug Build Mode build
     - ``_DBG``
   * - CUSTOM_UNITTEST_EXEC_POSTFIX
     - Postfix added to UnitTest executable
     - ``_GTEST``


Configuration via ConfigFile
----------------------------

A configuration file can be passed to the build process via:

.. code-block:: bash

   # Build DEBUG mode with a custom configuration file
   cmake -DCMAKE_BUILD_TYPE=Debug -DCUSTOM_CONFIG_FILE=/This/is/my/File.cmake ..

Here you can see an example configuration file:

.. code-block:: cmake

   set (CUSTOM_CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/../../bin CACHE PATH "Path where runtime will be stored during building")
   set (CUSTOM_CMAKE_LIBRARY_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/../../lib CACHE PATH "Path where all libraries will be stored during building")

   set (CUSTOM_CMAKE_CXX_FLAGS_DEBUG CACHE STRING "Adding custom CXX_Flags")

   set (CUSTOM_RUNTIME_DIR_INSTALL bin                      CACHE PATH "Path where runtime will be stored after installation call")
   set (CUSTOM_LIBRARY_DIR_INSTALL lib                      CACHE PATH "Path where libraries will be stored after installation call")
   set (CUSTOM_ARCHIVE_DIR_INSTALL lib                      CACHE PATH "Path where archives will be stored after installation call")
   set (CUSTOM_HEADER_DIR_INSTALL  inc                      CACHE PATH "Path where headers will be stored after installation call")
   set (CUSTOM_DOCUMENTATION_DIR_INSTALL ${REPONAME}/doc    CACHE PATH "Path where documentation will be stored after generation call")

   option (CUSTOM_LIBRARY_DIR_INSTALL_PRESERVE_DIR_STRUCTURE "If ON we will keep the folder structure during installation process of the libraries." OFF)
   option (CUSTOM_ARCHIVE_DIR_INSTALL_PRESERVE_DIR_STRUCTURE "If ON we will keep the folder structure during installation process of the archives." OFF)
   option (CUSTOM_HEADER_DIR_INSTALL_PRESERVE_DIR_STRUCTURE  "If ON we will keep the folder structure during installation process of the headers." OFF)

   set (CUSTOM_DEBUG_POSTFIX          "_d"       CACHE STRING "Postfix added for Debug Build Mode")
   set (CUSTOM_RELWITHDEBINFO_POSTFIX "_rd"      CACHE STRING "Postfix added for Release with Debug Info")

   option (CUSTOM_LIBRARY_NAME_ADD_VERSION_NUMBER "If OFF we will not add the version of the Plugin/Adapter to the library name." OFF)

   set (CUSTOM_UNITTEST_LIBS_POSTFIX  "_UTLib"   CACHE STRING "Postfix added to libraries build for UnitTests")
   set (CUSTOM_UNITTEST_EXEC_POSTFIX  "_UTest"   CACHE STRING "Postfix added to UnitTest executable")


Configuration via CMake Command Line
------------------------------------

.. code-block:: bash

   cmake -DCMAKE_INSTALL_PREFIX=/PATH/TO
   cmake -DCMAKE_BUILD_TYPE=Release ..
   cmake -DCMAKE_BUILD_TYPE=Debug ..
   cmake -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON ..
   cmake -DCMAKE_BUILD_TYPE=Debug -DBUILD_COVERAGE:STRING=gcov ..
   cmake -DCMAKE_BUILD_TYPE=Debug -DCUSTOM_HEADER_DIR_INSTALL_PRESERVE_DIR_STRUCTURE=ON ..
   ...


Enabling/Disabling Building of Plugins
======================================

Sometimes it is not necessary to build *all* plugins which are available. The enabled/disabled plugins can be given like:

.. code-block:: bash

  # to turn off dia_coreadapter_trace: add   -DBUILD_DIA_COREADAPTER_TRACE=Off   to your cmake configuration call
  cmake ..... -DBUILD_DIA_COREADAPTER_TRACE=Off
