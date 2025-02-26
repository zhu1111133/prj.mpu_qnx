# Introduction
This is a common repository used for joint development of ARA crypto stack between Bosch and Denso.

# CryptoAPI usage instructions for other FCs

CryptoAPI library can be included by other FCs via the CMake `find_package` mechanism.

Here's a code snippet for how to use it:

``` cmake
# search for crypto package
find_package(crypto REQUIRED CONFIG)

# here, for debug purposes, you can check the crypto_FOUND variable to see if the package was found

# define your executable(or library)
add_executable(crypto_user main.cpp)

# add include dirs
target_include_directories(crypto_user PRIVATE ${CRYPTO_INCLUDE_DIRS})

# link crypto_api library into your executable
target_link_libraries(crypto_user PRIVATE ${CRYPTO_LIBRARIES})
```

# Code style guide

## C++

All new code must follow the rules laid out [here](./docs/guides/crypto_style_guide.md).

## Python

For python code(conan recipes, SWE framework scripts or any other python code in this project), the steps/rules laid out [here](./docs/guides/python_style_guide.md) must be performed before pushing the code.

# Folder Structure
```
arxml: contains ara::com service defnition arxml files
cmake: contains the cmake.in files for package resolution
docs: space for User Documentation
source:
	/crypto_api/inc: public headers necessary to invoke any cryptographic algorithm
	/crypto_api/src: library side implementation of cryptographic algorithm

	/crypto_ipc/inc: headers required by crypto daemon for communication with crypto library
	/crypto_ipc/src: implementation of IPC for lib-daemon communication
tests: test cases
```

# Environment Setup

## Pre-requisites:
1. QNX target: QNX License, VRTE standard build setup
1. Linux target:
    * cmake > v3.12
    * GNU C++ compiler suite

## Building the project:
1. Clone the project

```
     git clone https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Security/_git/sec-aap-crypto-common
```

2. Project can be compiled and built using the do build scripts. The build scripts are specific to the environments.
    * `do_build_linux.sh`:    Host - Linux, Target - Linux
    * `do_build_qnx.sh`:      Host - Linux, Target - QNX
    * `do_build_qnx.bat`:     Host - Windows, Target - QNX

```
    do_checkout_dependencies.bat
    do_build_<TARGET>.bat
```

3. The output artifacts are located in folder `_bin_<TARGET>_<ARCH>`.

# Testing
tbd
