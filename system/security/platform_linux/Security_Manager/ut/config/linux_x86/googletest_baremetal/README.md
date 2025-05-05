# GoogleTest Baremetal
* [About](#about)
* [Maintainers](#maintainers)
* [License](#license)
* [How to use it](#use)
* [How to build and test it](#build)
* [How to contribute](#contribute)
* [Used 3rd party Licenses](#licenses)
* [Feedback](#feedback)

## <a name="about">About</a>
This GoogleTest Baremetal (GoogleTest/GoogleMock) version is provided by XC-AD/ESW for usage in Bosch projects.
This version is based on the official [GoogleTest version 1.11.0](https://github.com/google/googletest/tree/release-1.11.0) and contains [modifications](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/compare/diff?targetBranch=refs/tags/release-1.11.0.org&sourceBranch=refs/heads/master) to run tests on bare metal targets common at Bosch (compilers ARMClang and Green Hills).

## <a name="use">How to use it</a>
Before usage you need to make yourself familiar with the GoogleTest Baremetal [Safety Manual](test_package/qualification_documents/safety_manual.md) and follow the instructions.

See of how to write unit tests with GoogleTest e.g. the [GoogleTest User’s Guide](https://google.github.io/googletest).

### main() function for GoogleTest Baremetal
For usage of the GoogleTest Baremetal for bare metal, you have to provide
supplement argc/argv dummys to the InitGoogleTest() call e.g. like this:

    #include <cstdint>
    #include "gtest/gtest.h"

    std::int32_t main(/*int argc, char **argv*/)
    {
        int ac = 1;
        char* av[1] = { "test" };

        testing::InitGoogleTest(&ac, av);
        RUN_ALL_TESTS();

        return 0;
    }


## <a name="build">How to build</a>

> **_NOTE:_** This section is mostly intended for developers of Googletest Baremetal. Use [Safety Manual](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_package/browse/safety_manual.md) if you need to integrate it in your project.

Before usage you need to make yourself familiar with the GoogleTest Baremetal [Safety Manual](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_package/browse/safety_manual.md) and follow the instructions.

Ensure your project specific environment test results from a run of the [Qualification Kit](test_package) is available and possible restrictions known to not lose the qualification for ASIL-D for GoogleTest Baremetal.

### Build using Conan

This option is useful if you just want to build and not planning to use it in other project as a Conan package. First, setup build environment:
```
scripts\environment\setup.bat
```
Then you have several options depending on your needs.
#### Option 1. Cross-Build for Supported Platform
Pre-configured build tasks are available from [.vscode integration](.vscode/tasks.json).
If you're not using VS Code, then you can use a build script. Example of usage for ArmClang 6.6.2 A53:
```
scripts\conan\build.bat arm662_a53
```
List of supported platforms can be found [here](.vscode/tasks.json).

#### Option 2. Build for Host Platform
If you need to build for your current(host) platform, then you can invoke Conan directly:
```
conan install . --install-folder build
conan build . --build-folder build
```

> **_NOTE:_** Conan(and eventually CMake) will auto-detect and use your host platform's default toolchain. Therefore, it is your responsibility to ensure that it is configured.

### Package using Conan
This option is useful if you want to build custom version, store it in your local Conan cache and use it in another Conan project locally. First, setup build environment:
```
scripts\environment\setup.bat
```
Then you have several options depending on your needs.

#### Option 1. Cross-Package for Supported Platform
Pre-configured package tasks are available from [.vscode integration](.vscode/tasks.json).
If you're not using VS Code, then you can use a package script. Example of usage for ArmClang 6.6.2 A53:
```
scripts\conan\build.bat arm662_a53 local --qualify
```
This will create Conan package for `arm662_a53` in `local` Conan channel and will automatically run qualification for it.
List of supported platforms can be found [here](.vscode/tasks.json).

#### Option 2. Package for Host Platform
If you need to package for your current(host) platform, then you can invoke Conan directly:
```
conan create . swq/local -tf=None
```
> **_NOTE:_** -tf=None will skip qualification because it is only available for supported platforms. If you still want to run qualification, use `-tf=test_package` instead.  

### Build using CMake
This project also supports plain CMake build. First, setup build environment:
```
scripts\environment\setup.bat
```
Then you have several options depending on your needs.

#### Option 1. Cross-Build for Supported Platform
For this option you need to provide CMake with:
1. Toolchain configuration for Supported Platform. Needed to tell CMake what is the target platform.
2. Pre-Configured cmake file with definitions. Needed to tell GoogeTest Baremetal how it should be configured(for example, some features may not work on some platforms, therefore, they shall be turned off).

Toolchain configurations for Supported Platforms are stored in [cmake_toolchains](https://sourcecode.socialcoding.bosch.com/projects/UTAC/repos/cmake_toolchains/browse) project. They are not part of GoogleTest Baremetal. Therefore, clone(or just download) them anywhere on your computer:
```
git clone ssh://git@sourcecode.socialcoding.bosch.com:7999/utac/cmake_toolchains.git
```

Information about definitions can be found in [Definitions](###Definitions) section.

Now, use one of the toolchain configurations with definitions file. For example, i've checked out toolchains to `C:\Users\vov3sh\Desktop\repos\cmake_toolchains` and want to build for ArmClang 6.6.2 A53. Then i'll use:
```
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:\Users\vov3sh\Desktop\repos\cmake_toolchains\src\armclang6_a53.profile.cmake -DGTB_DEFINES_FILE=..\cmake\defines\baremetal.cmake
cmake . --build
```
Here, `C:\Users\vov3sh\Desktop\repos\cmake_toolchains\src\armclang6_a53.profile` is a toolchain file and `cmake\defines\baremetal.cmake` is corresponding definitions file.

#### Option 2. Build for Host Platform
Just as plain as using CMake:
```
mkdir build
cd build
cmake ..
cmake . --build
```

> **_NOTE:_** GoogleTest Baremetal will use default options. Therefore, it is your responsibility to configure it for your platform.

#### Option 3. Build with your custom toolchain
If you have your own toolchain, you can inject it in same way as pre-configured one.
```
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=path/to/your/custom/toolchain.cmake -DGTB_DEFINES_FILE=path/to/your/custom/defines.cmake
cmake . --build
```

> **_NOTE:_** For additional information about toolchains, use [Oficial CMake Documentation](https://cmake.org/cmake/help/latest/manual/cmake-toolchains.7.html).

### Definitions
For the bare metal builds the following defines have to be set for the compiler run (for building the gtest/gmock library AND for building your full unittest code which is using gtest/gmock!):

                GTEST_HAS_CLONE=0
                GTEST_HAS_EXCEPTIONS=0
                GTEST_HAS_POSIX_RE=0
                GTEST_HAS_PTHREAD=0
                GTEST_HAS_RTTI=0
                GTEST_HAS_STD_WSTRING=0
                GTEST_HAS_SEH=0
                GTEST_HAS_STREAM_REDIRECTION=0

For the target compilers ARMClang & Greenhills you have to set the following additional define:

                GTEST_OS_BARE_METAL=1

More information about defines can be found [here](cmake\defines\readme.md).

## <a name="publishing-conan-packages">Conan Packages Artifacts</a> 
Conan packages are published to Artifactory in [onepmt-swq-conan-local](https://rb-artifactory.bosch.com/ui/repos/tree/General/onepmt-swq-conan-local) repository.

[User](https://docs.conan.io/en/latest/reference/conanfile/attributes.html#user-channel) that we're using for publishing is [swq](https://rb-artifactory.bosch.com/ui/repos/tree/General/onepmt-swq-conan-local/swq).

There are two [channels](https://docs.conan.io/en/latest/reference/conanfile/attributes.html#user-channel) we're using for distribution of conan packages:
- `release` - Fully qualified, ready to be used packages. Considered to be ready to be used by clients.
- `testing` - Experimental or not-qualified version. Considered primary for internal usage. [Example](https://rb-artifactory.bosch.com/ui/repos/tree/General/onepmt-swq-conan-local/swq/googletest_baremetal/1.11.0/testing).

## Platform specific issues
### tms320c6
TI tms3206 platform uses cl6x compiler. It has several issues:

* partially support of C++14
* no built-in `strcasecmp()` function. We have implemented `strcasecmp()`, and it has some limitations:
    1. no utf-* support
    2. no non-latin symbols support
    3. single-byte encodings only
* no built-in `std::atomic` support. We have dummy implementation of `std::atomic`, but it is not thread-safe
* cl6x c++ compiler has issue with function templates: while deriving types with `decltype()` it is possible to use function with "ignored" arguments (gtest-internal.h : 1204), but cl6x fails here

Implementations of `strcasecmp()` and `std::atomic` are placed in `lib/` directory. Please note that if you want to use your own implementations of these features, you should care about preventing collisions.

### Available GTEST flags

Googletest has its internal set of macros that might be configured differently depending on the target. See more information in [cmake/defines](./cmake/defines/readme.md).

## <a name="codestye">Code style</a>

Code style rules and tools applied in this project is described in [scripts/codestyle](./scripts/codestyle/readme.md).
## <a name="contribute">How to contribute</a>
If you want to use this code or contribute, please first contact the [Maintainers](#maintainers).

## <a name="licenses">Used 3rd party Licenses</a>
Software | License
------------------
[GoogleTest](https://github.com/google/googletest) | [BSD 3-Clause "New" or "Revised" License](https://github.com/google/googletest/blob/master/LICENSE) 

## <a name="maintainers">Maintainers</a>

* [Pro XC DOIT Software Quality Team](mailto:CC-ADPJ-DoitSoftwareQualityTeam@bcn.bosch.com)

## <a name="feedback">Feedback</a>

Get in contact with the [Maintainers](#maintainers), e.g. via email.