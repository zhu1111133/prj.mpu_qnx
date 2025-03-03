<!-- Markdown: https://help.github.com/en/github/writing-on-github -->
<!--
(c) 2018-2020 Robert Bosch GmbH. All rights reserved.
-->

[TOC]

# Building #

## Building Using our Makefile-Script (check file for CMake calls) ##

We assume you are right now in the folder (__src__) of this README file!


### Linux Build ###

#### Perform Debug Build ####

```
make debug 
```

#### Perform Release Build ####

```
make release
```

#### Perform Unittest Build ####

```
make unittest
```

#### Perform all Building Tests ####

Perform Debug, Release and Unittest build:
```
make all
```

#### Perform CodeCoverage Build Generating Report ####

```
make codeCoverage
```



### Build Documentation (Doxygen) ###

```
make doxygen
```


## Configuration Using CMake ##

We assume you are right now in the folder (__src__) of this README file!

Create a directory for building (we will use `build`).

```
mkdir build
cd build
```

### For Release Mode Use ###

```
cmake -DCMAKE_BUILD_TYPE=Release ..
```

### For Debug Mode Use ###

```
cmake -DCMAKE_BUILD_TYPE=Debug ..
```

### For Debug Mode with UnitTests (Google Tests) build use ###

```
cmake -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=On ..
```

### For Debug Mode with Unittest (GTest) call and Code Coverage Generation using GCOV call ###

```
cmake -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON -DBUILD_COVERAGE="gcov" ..
```

### For CMake-Target with Debug Mode with Unittest (GTest) call and Code Coverage analyses using GCov call ###

```
cmake -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON -DBUILD_COVERAGE_GCovTarget=ON ..
```

## Configuration Using CMake (Cross Compilation) ##

### For Linux: Using Toolchain File ###
If you are running e.g a X86 system as Host you need to install aarch64 toolchain. 

Install aarch tool chain on Debian based systems:
```
sudo apt-get install g++-aarch64-linux-gnu
```

Now you can use CMake to generate the build setup:

```
cmake -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON -DCMAKE_TOOLCHAIN_FILE=../YOUR/Toolchain/Toolchain-aarch64-gcc.cmake ..
```

If you are not running on a Debian-like system you have to adjust `CMAKE_FIND_ROOT_PATH` to point to your target enviroment, e.g.
by passing `-DCMAKE_FIND_ROOT_PATH=/usr/aarch64-linux-gnu` on Debian-like systems.

```
cmake -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON -DCMAKE_FIND_ROOT_PATH=/usr/aarch64-linux-gnu -DCMAKE_TOOLCHAIN_FILE=../CMakeModules/Toolchain/Toolchain-aarch64-gcc.cmake ..
```


### For QNX: Using Toolchain File ###

```
cmake -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON -DCMAKE_TOOLCHAIN_FILE=../YOUR/Toolchain/Toolchain-x86_64-pc-nto-qnx7.0.0.cmake ..
```



### Build Doxygen documentation for a single coreplugin ###

To build the Doxygen documentation for a single plugin you can call `make docUserDocu_PLUGINNAME`. 
Here we give a few example of plugins and how to build the Doxygen documentation.

```
make docDoxygen_dia_coreadapter_app_state_management
make docDoxygen_dia_coreadapter_trace
make docDoxygen_dia_coreadapter_trace_aralog
make docDoxygen_dia_coreplugin_command
make docDoxygen_dia_coreplugin_dem_base
make docDoxygen_dia_coreplugin_dem_srvhdl
make docDoxygen_dia_coreplugin_doip
make docDoxygen_dia_coreplugin_dynamic_loader
make docDoxygen_dia_coreplugin_ecureset
make docDoxygen_dia_coreplugin_engine
make docDoxygen_dia_coreplugin_props
make docDoxygen_dia_coreplugin_props_v2
make docDoxygen_dia_coreplugin_routines
make docDoxygen_dia_coreplugin_security
make docDoxygen_dia_coreplugin_srvhdl_internal
make docDoxygen_dia_coreplugin_udd
make docDoxygen_dia_coreplugin_updownload
make docDoxygen_dia_ukernel
```

### Build User documentation for a single coreplugin ###

```
make docUserDocu_dia_coreadapter_app_state_management
make docUserDocu_dia_coreadapter_trace
make docUserDocu_dia_coreadapter_trace_aralog
make docUserDocu_dia_coreplugin_command
make docUserDocu_dia_coreplugin_dem_base
make docUserDocu_dia_coreplugin_dem_srvhdl
make docUserDocu_dia_coreplugin_doip
make docUserDocu_dia_coreplugin_dynamic_loader
make docUserDocu_dia_coreplugin_ecureset
make docUserDocu_dia_coreplugin_engine
make docUserDocu_dia_coreplugin_props
make docUserDocu_dia_coreplugin_props_v2
make docUserDocu_dia_coreplugin_routines
make docUserDocu_dia_coreplugin_security
make docUserDocu_dia_coreplugin_srvhdl_internal
make docUserDocu_dia_coreplugin_udd
make docUserDocu_dia_coreplugin_updownload
make docUserDocu_dia_ukernel
```


## Output Folder ##

All destination can be configured via cmake config file (__src/CMakeModules/Config.txt__)


The libraries are build to:
```
/ROOT/../lib
```

The binaries for UnitTests are build to:
```
/ROOT/../bin
```

The Doxygen documentation is build to:
```
/ROOT/../doc
```

## Custom Config File {#custom-config-file} ##

We provide the possibility to change some configurations by pointing a configuration file to CMake.

```
cmake ... -DCUSTOM_CONFIG_FILE=/This/is/my/File.cmake ...
```

This configuration supports to this day, following capabilities:

```
SET (CUSTOM_CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/../../myBin CACHE PATH "Path where runtime will be stored during building")
SET (CUSTOM_CMAKE_LIBRARY_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/../../myLib CACHE PATH "Path where all libraries will be stored during building")

SET (CUSTOM_CMAKE_CXX_FLAGS_DEBUG CACHE STRING "Adding custom CXX_Flags")

SET (CUSTOM_RUNTIME_DIR_INSTALL myBin CACHE PATH "Path where runtime will be stored after installation call")
SET (CUSTOM_LIBRARY_DIR_INSTALL myLib CACHE PATH "Path where libraries will be stored after installation call")
SET (CUSTOM_ARCHIVE_DIR_INSTALL myLib CACHE PATH "Path where archives will be stored after installation call")
SET (CUSTOM_HEADER_DIR_INSTALL  myInc CACHE PATH "Path where headers will be stored after installation call")

SET (CUSTOM_DEBUG_POSTFIX          "_myD"          CACHE STRING "Postfix added for Debug Build Mode")
SET (CUSTOM_RELWITHDEBINFO_POSTFIX "_myRelWithDeb" CACHE STRING "Postfix added for Release with Dbg Info")
SET (CUSTOM_UNITTEST_LIBS_POSTFIX  "_myUTLib"      CACHE STRING "Postfix added to libraries build for UnitTests")
SET (CUSTOM_UNITTEST_EXEC_POSTFIX  "_myUTest"      CACHE STRING "Postfix added to UnitTest executable")

SET (CUSTOM_LIBRARY_DIR_INSTALL_PRESERVE_DIR_STRUCTURE  TRUE      CACHE BOOL "If TRUE we will keep the folder structure during installation process of the libraries.")
SET (CUSTOM_ARCHIVE_DIR_INSTALL_PRESERVE_DIR_STRUCTURE  TRUE      CACHE BOOL "If TRUE we will keep the folder structure during installation process of the archives.")
SET (CUSTOM_HEADER_DIR_INSTALL_PRESERVE_DIR_STRUCTURE   TRUE      CACHE BOOL "If TRUE we will keep the folder structure during installation process of the headers.")
```

## Building Using Eclipse 4.9 (Not Tested Frequently) ##

```
cmake -DCMAKE_BUILD_TYPE=Debug  -G "Eclipse CDT4 - Unix Makefiles" -DBUILD_TESTING=ON -DCMAKE_DEBUG_POSTFIX:STRING= -DCMAKE_ECLIPSE_VERSION=4.9  ..
```

Now you can import the created workspace into Eclipse.
```
File → Import ... → General (Existing Project into Workspace)
```
Select CMake's `BUILD_FOLDER` (`src/build`) as `ROOT`.


# Running our Unittests -- GTest #

To list all supported tests run

```
./UNITTEST_BINARY_GTEST --gtest_list_tests
```

e.q.:

```
./dia_coreplugin_dem_base_GTEST --gtest_list_tests
./dia_coreplugin_dem_base_GTEST --gtest_filter=dia_UTDemEngine.demEngineSetup
```


# Code Coverage (needs GCOV, LCOV, GENHTML) #

You can use our Makefile from the ROOT directory via call `make codeCoverage` or if you want to take calls from different plugins into account
`make codeCoverageAll` which will execute ALL unit tests and afterwards it generates an overall code coverage report.

```
make coverage_dia_ukernel_GTEST
make coverage_dia_coreplugin_dem_base_GTEST
make coverage_dia_coreplugin_dem_srvhdl_GTEST
make coverage_dia_coreplugin_doip_GTEST
make coverage_dia_coreplugin_engine_GTEST
make coverage_dia_coreplugin_props_GTEST
make coverage_dia_coreplugin_routines_GTEST
make coverage_dia_coreplugin_security_GTEST
make coverage_dia_coreplugin_srvhdl_internal_GTEST
make coverage_dia_coreplugin_udd_GTEST
make coverage_dia_coreplugin_updownload_GTEST
```

Afterwards you can find the report for each module:

```
firefox ./coverage_dia_ukernel_GTEST_dir/index.html
firefox ./coverage_dia_coreplugin_dem_base_GTEST_dir/index.html
firefox ./coverage_dia_coreplugin_dem_srvhdl_GTEST_dir/index.html
firefox ./coverage_dia_coreplugin_doip_GTEST_dir/index.html
firefox ./coverage_dia_coreplugin_engine_GTEST_dir/index.html
firefox ./coverage_dia_coreplugin_props_GTEST_dir/index.html
firefox ./coverage_dia_coreplugin_routines_GTEST_dir/index.html
firefox ./coverage_dia_coreplugin_security_GTEST_dir/index.html
firefox ./coverage_dia_coreplugin_srvhdl_internal_GTEST_dir/index.html
firefox ./coverage_dia_coreplugin_udd_GTEST_dir/index.html
firefox ./coverage_dia_coreplugin_updownload_GTEST_dir/index.html
```