<!-- Markdown: https://help.github.com/en/github/writing-on-github -->
<!--
(c) 2018-2022 Robert Bosch GmbH. All rights reserved.
(c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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
cmake -DCMAKE_BUILD_TYPE=Debug ..
```

### For Debug Mode with Unittest (GTest) call and Code Coverage Generation using GCOV call ###

```
cmake -DCMAKE_BUILD_TYPE=Debug -DBUILD_COVERAGE="gcov" ..
```

### For CMake-Target with Debug Mode with Unittest (GTest) call and Code Coverage analyses using GCov call ###

```
cmake -DCMAKE_BUILD_TYPE=Debug -DBUILD_COVERAGE_GCovTarget=ON ..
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
cmake -DCMAKE_BUILD_TYPE=Debug -DCMAKE_TOOLCHAIN_FILE=../YOUR/Toolchain/Toolchain-aarch64-gcc.cmake ..
```

If you are not running on a Debian-like system you have to adjust `CMAKE_FIND_ROOT_PATH` to point to your target enviroment, e.g.
by passing `-DCMAKE_FIND_ROOT_PATH=/usr/aarch64-linux-gnu` on Debian-like systems.

```
cmake -DCMAKE_BUILD_TYPE=Debug -DCMAKE_FIND_ROOT_PATH=/usr/aarch64-linux-gnu -DCMAKE_TOOLCHAIN_FILE=../CMakeModules/Toolchain/Toolchain-aarch64-gcc.cmake ..
```


### For QNX: Using Toolchain File ###

```
cmake -DCMAKE_BUILD_TYPE=Debug -DCMAKE_TOOLCHAIN_FILE=../YOUR/Toolchain/Toolchain-x86_64-pc-nto-qnx7.0.0.cmake ..
```



### Build Doxygen documentation ###

To build the Doxygen documentation for µCore you can call `make doxygen`.

### Build User documentation ###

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

We provide the possibility to change some configurations by providing a file with name `TargetCompileDefinitions.cmake`.

This configuration file should be located beside your main CMakeLists.txt file.


```
# uCore Compile definitions -- used for FeatureToggles
#
target_compile_definitions (dia_ukernel PUBLIC DEFINE_FEATURE_LOGGER_START_ENABLED=1)
target_compile_definitions (dia_ukernel PUBLIC DEFINE_DEFAULT_QNX_THREAD_PRIORITY=10)
target_compile_definitions (dia_ukernel PUBLIC DEFINE_DEFAULT_QNX_THREAD_SCHEDULER=2)
target_compile_definitions (dia_ukernel PUBLIC DEFINE_DEFAULT_LINUX_THREAD_PRIORITY=0)
target_compile_definitions (dia_ukernel PUBLIC DEFINE_DEFAULT_LINUX_THREAD_SCHEDULER=0)
target_compile_definitions (dia_ukernel PUBLIC DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT=1)
target_compile_definitions (dia_ukernel PUBLIC DEFINE_FEATURE_LOGGER_START_LOG_LEVEL=LogLevel::Minimal)

target_compile_definitions (dia_coreplugin_engine PUBLIC DEFINE_FEATURE_READ_MULTIPLE_DID=1)
target_compile_definitions (dia_coreplugin_engine PUBLIC DEFINE_FEATURE_P2COUNTERMAX_FROM_CONFIG=1)
target_compile_definitions (dia_coreplugin_engine PUBLIC DEFINE_FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF=1)
target_compile_definitions (dia_coreplugin_engine PUBLIC DEFINE_FEATURE_SESSIONCHANGE_SUPPRESS_DEFAULT2DEFAULT=0)
target_compile_definitions (dia_coreplugin_engine PUBLIC DEFINE_SERVICE_IS_SUPPORTED_AUTHENTICATION=0)
target_compile_definitions (dia_coreplugin_engine PUBLIC DEFINE_DUMMY_VALIDATOR_AUTHENTICATION=0)

target_compile_definitions (dia_coreplugin_dem_base PUBLIC DEFINE_FEATURE_DEM_EVENT_MEMORY_DISABLE_CLEAR_DTC_BY_MASK=1)
target_compile_definitions (dia_coreplugin_dem_base PUBLIC DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG=1)
target_compile_definitions (dia_coreplugin_dem_base PUBLIC DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1=0)
target_compile_definitions (dia_coreplugin_dem_base PUBLIC DEFINE_FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA=0)
target_compile_definitions (dia_coreplugin_dem_base PUBLIC DEFINE_FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA=1)
target_compile_definitions (dia_coreplugin_dem_base PUBLIC DEFINE_FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD=0)

target_compile_definitions (dia_coreplugin_doip PUBLIC DEFINE_FEATURE_COMMCHANNEL_DOIP_ETHERNETNAME_INIT_VALUE=eth0)
```

## Building Using Eclipse 4.9 (Not Tested Frequently) ##

```
cmake -DCMAKE_BUILD_TYPE=Debug  -G "Eclipse CDT4 - Unix Makefiles" -DCMAKE_DEBUG_POSTFIX:STRING= -DCMAKE_ECLIPSE_VERSION=4.9  ..
```

Now you can import the created workspace into Eclipse.
```
File → Import ... → General (Existing Project into Workspace)
```
Select CMake's `BUILD_FOLDER` (`src/build`) as `ROOT`.


# Running our Unittests -- GTest #

To list all supported tests run

```
./UNITTEST_BINARY_UT --gtest_list_tests
```

e.q.:

```
./dia_coreplugin_dem_base_UT --gtest_list_tests
./dia_coreplugin_dem_base_UT --gtest_filter=dia_UTDemEngine.demEngineSetup
```


# Code Coverage (needs GCOV, LCOV, GENHTML) #

You can use our Makefile from the ROOT directory via call `make codeCoverage`.

This will perform the following cmake calls:

```
cmake -DBUILD_COVERAGE=gcov ..
cmake --build . --parallel 8 --target dia_core_coverage
```

Afterwards you can find the report in the build folder `build/dia_core_coverage/index.html`