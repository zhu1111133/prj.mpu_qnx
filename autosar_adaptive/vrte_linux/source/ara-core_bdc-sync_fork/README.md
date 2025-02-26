# Core Types for the AUTOSAR Adaptive Platform

* [About](#about)
* [Setup](#setup)
* [Usage](#usage)
* [Init/Deinit](#init)

## <a name="about">About</a>
Core types consists of the AUTOSAR reference
implementation which is - for the most part - relying on STL
types.


## <a name="setup">Setup</a>
### Dependencies

Build and install VRTE gtest.
```bash
$ git clone https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/vrte-googletest
$ cd vrte-googletest
$ mkdir -p build && cd build
$ cmake .. -DBUILD_SHARED_LIBS=ON -DCMAKE_INSTALL_PREFIX=/usr
$ make -j`nproc`
$ sudo make install
$ cd ../../
```

### Build

```bash
$ git clone https://bosch-cap@dev.azure.com/bosch-denso-common/VRTE-Central/_git/ara-core
```
### Native Tool-Chain
This project uses ```cmake``` as a build system generator.
A simple setup can be created using these commands:
```bash
$ cd  ara-core
$ mkdir -p _build && cd _build
$ cmake -DCMAKE_INSTALL_PREFIX=/usr --warn-uninitialized -DCMAKE_BUILD_TYPE=RelWithDebInfo -DARA_VERSION=ar-20-11 '-DCMAKE_CXX_FLAGS=-Wall -Wextra -pedantic -ggdb' ..
$ make -j`nproc`
$ cd ..
```

### Conan Build

If you tried out the build with the native tool-chain, a clean up of the build artifacts is required to successfully continue with the next steps.
```bash
$ rm -rf _bin _build
```
### Build prp_class1_qnx_qemu_x86_VRTEonQNX
```bash
$ conan install -u "system_variant_profiles/[^=2.0.0, include_prerelease=True]@vrte-ci/stable" # version "^=2.0.0, include_prerelease=True" and release information "stable" needs to be updated regularly here
$ conan install conanfile.py  -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality -o DO_COVERAGE=OFF # "DO_COVERAGE=ON" requires a CTC license
$ . activate.sh
$ conan build conanfile.py
$ . deactivate.sh
```

The `_sys_variants` folder contains all variants and domains. The commands of this section have to be executed inside the ara-core folder.
## Testing

Pytatoo, a custom python module is used for testing. Pytatoo is short for [test-automation-tooling](https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-Infrastructure/test-automation-tooling/index.html).
Pytatoo requires [python3.8](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/test-automation-tooling?path=/README.md&_a=preview&anchor=getting-started) and `pip3.8`. Ensure python3.8 and pip3.8 is installed
```bash
$ pip3.8 --version
$ python3.8 --version
```

if not execute the following commands

```bash
sudo apt-get install python3.8
python3.8 -m pip install pip==22.1
````

Note that if you are developing on ubuntu 20.04 python3.8 is the default.
It is possible to make python3.8 the system default with `update-alternatives`, which is not
recommended in case you require an older version of python for other tasks. After modifying your [Pip.config](https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-Infrastructure/test-automation-tooling/doc/userguide.html#pip-config). Ensure that you added your azure user and azure token into the pip.conf file.

```bash
$ pip3.8 config debug
...
/home/<user>/.pip/pip.conf, exists: False
/home/<user>/.config/pip/pip.conf, exists: True
    global.index-url: https://<username>:<token>@pkgs.dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_packaging/python/pypi/simple/
    global.extra-index-url: https://<username>:<token>@pkgs.dev.azure.com/bosch-denso-common/_packaging/python-common/pypi/simple/
```

here `<username>` and `<token>` are your azure user and an azure token.
If .config/pip/pip.conf not found by pip config debug use .pip/pip.conf instead.

It is recommend to use `virtualenv`
```bash
$ pip3.8 install virtualenv
```

```bash
$ mkdir ~/pytatoo_venv
$ virtualenv ~/pytatoo_venv/ # Ensure you are seeing a similar output to:
created virtual environment CPython3.8.0.final.0-64 in 204ms
  creator CPython3Posix(dest=/home/pquiring/projects/org/test/ara-core/venv, clear=False, no_vcs_ignore=False, global=False)
  seeder FromAppData(download=False, pip=bundle, setuptools=bundle, wheel=bundle, via=copy, app_data_dir=/home/pquiring/.local/share/virtualenv)
    added seed packages: pip==22.0.4, setuptools==62.1.0, wheel==0.37.1
  activators BashActivator,CShellActivator,FishActivator,NushellActivator,PowerShellActivator,PythonActivator
```

important here is to see `CPython3.8`, `pip==22.0.4`, `setuptools==62.1.0` and `wheel==0.37.1`.

Install pytatoo and all additional required packages into the `pytatoo_venv`.
```bash
$ . ~/pytatoo_venv/bin/activate
$ pip3.8 install pytatoo
$ pip3.8 install colorama pyyaml jinja2 antlr4-python3-runtime==4.9.3 pexpect pydantic paramiko scp pytest-html # additional dependencies
```

For installing, creating and assembling the test image run

```bash
$ pip3.8 install funtatoo
$ python3.8 -m funtatoo.setup_tests install -p _sys_variants -v prp_class1_qnx_qemu_x86 -d VRTEonQNX
$ python3.8 -m funtatoo.setup_tests image -p _sys_variants -v prp_class1_qnx_qemu_x86 -d VRTEonQNX
$ python3.8 -m funtatoo.setup_tests assembly -p _sys_variants -v prp_class1_qnx_qemu_x86 -d VRTEonQNX
```

all three steps are automatically executed using
```bash
$ python3.8 -m funtatoo.setup_tests -p _sys_variants -v prp_class1_qnx_qemu_x86 -d VRTEonQNX
```

To run all test at once execute:
```bash
$ pytest
```

To run the tests and generate the pytest execution record:
```bash
$ pytest tests/VRTE_UT/ -c tests/pytest-ut.ini
$ pytest tests/VRTE_BT/ -c tests/pytest-bt.ini
```

A singe test can be run using the `-k` option:
```bash
$ pytest -s -k"test_initdeinit.py"
```
using `-s` captures print statements. The official pytest documentation can be found [here](https://docs.pytest.org/en/7.1.x/).

Next to (variant,domain) = (prp_class1_qnx_qemu_x86, VRTEonQNX),
```bash
$ python3.8 -m funtatoo.setup_tests -p _sys_variants -v xxx -d VRTEonUbuntu # <xxx> needs to be replaced with the correct variant, as soon as VRTEonUbuntu is officially supported
```
can be used, enabling development with the native SDK. Domain VRTEonUbuntu requires the following setup on your development machine

    1. cd ~/.ssh
    2. ssh-keygen -t rsa
    # You will be asked for a file name to save the key. Use xaap_testing_rsa as a file name.
    # Press enter for each line
    3. cat ~/.ssh/xaap_testing_rsa.pub >> ~/.ssh/authorized_keys
    4. chmod og-wx ~/.ssh/authorized_keys
    5. verify that "ssh localhost -i ~/.ssh/xaap_testing_rsa" does not ask for a password

for test execution.

#### FAQ on ssh key usage -

When the tests are trying to be executed, I get the following errors -

1. paramiko.PasswordRequiredException 

**Reason** -
Either the id_rsa or xaap_testing_rsa private-key file is encrypted. This can be confirmed by running "openssl rsa -in ~/.ssh/id_rsa"
If a passphrase is requested, the encryption is confirmed.
         
**Solution** -
Run ssh-keygen again and hit enter through all the prompts, to prevent any encryption of the private key file.

2. paramiko.ssh_exception.SSHException: Server 'localhost' not found in known_hosts

**Reason** -
The key required for establishing the ssh session connection is not available.

**Solution** -
Please repeat steps 1 to 5 above, and validate the same with Step 6 first!

### Additional Information

Cmake supports a lot of different generators to integrate with your favorite IDE:
[https://cmake.org/cmake/help/v3.13/manual/cmake-generators.7.html](https://cmake.org/cmake/help/v3.13/manual/cmake-generators.7.html)
For Eclipse you could add ```-G"Eclipse CDT4 - Unix Makefiles"```.

Add ```-DCMAKE_BUILD_TYPE=Debug``` to ```cmake``` to enable asserts and optimize for debugging.

Clang can be used by setting the ```CXX``` environment variable bevore invoking cmake.
E.g. Ubuntu:
```bash
$ sudo apt install clang-6.0
$ export CXX=clang++-6.0
```

To use ```ara::core``` in your applications it needs to be found by ```find_package``` by other ```cmake``` projects.
Use DESTDIR for cross compilation contexts.
```bash
$ sudo make install
```

### Build Docs

with local tools
```bash
$ ./build_docs.sh
```

with docker

```bash
$ conan install vrte-docs-conf/1.0.0@vrte-ci/tools
$ conan install docs_as_code_theme/1.1.1@vrte-ci/tools
$ docker run --rm -it --user $(id -u ${USER}):$(id -g ${USER}) -v $(pwd)/vrte-docs-conf:/conf \
    -v $(pwd):/sphinxneeds cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:2.0.0 \
    ./build_docs.sh
```

See [here](https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-Infrastructure/process-work-instructions/docs/Local-developer-setup.html#local-developer-setup) for more information.
## <a name="usage">Usage Notes</a>

Some hints for commonly encountered problems.

#### String Type

:warning: **For the String(size_type, CharT, Allocator) constructor, the Allocator object is NOT injected to the underlying basic_string class.**

This is due to an issue with the basic_string header from LLVM in the QNX 7.1 SDP, which is documented as part of Problem AZB1131 created to the BSP Team in bosch-cap.
Until such time the fix is received from QNX, this workaround will remain in place - meaning that the String object is always created with std::allocator<CharT>
instead of the user-injected Allocator object passed (if any).

#### StringView Type

* Please ensure, as a developer, that the underlying data used to create the StringView type remains valid for its entire lifetime.
  Otherwise, this could lead to serious issues like invalid memory access errors - when the underlying data goes out of scope, and the StringView is still used.

* Creating a StringView from a String/std::string should be done with care, as any modification of the string might invalidate the StringView type.

#### Variant Type

* The variant type does not support arrays as an internal member.
  This can cause issues when initializing variants with C style strings, e.g:
  `Variant<std::string, const char*> var{"abc"};`
  In this case there could be an error (depending on the compiler), that there is no constructor.
  The workarount could be to add a `static_cast<const char*>("abc")`.

### <a name="init">*ara::core::Initialize* and *ara::core::Deinitialize*</a>

:warning: **If you want to use this feature, then you need to link against `libcore-types.so`**

The `Initialize` and `Deinitialize` APIs of `ara::core` manage the global
initialization and shutdown functions that initialize resp. deinitialize data
structures and threads of the AUTOSAR Runtime for Adaptive Applications.

Prior to the ARA initialization, no interaction with the ARA APIs is possible.
This `Initialize()` call must be made inside of main(), i.e., in a place where
it is guaranteed that static memory initialization has completed.

#### For application developers

```c++
// find_package(core-types REQUIRED)
// add_executable(main main.cpp)
// set_target_properties(main PROPERTIES CXX_STANDARD 14)
// target_link_libraries(main PRIVATE ${core-types_LIBRARIES})
// target_include_directories(main PRIVATE ${core-types_INCLUDE_DIRS})

#include <iostream>
#include <ara/core/initialization.h>

int main()
{
    ara::core::Result<void> rt;

    /**
     * ara::core::Initialize() SHALL be called before all other ARA APIs,
     * according to the ADAPTIVE AUTOSAR specification.
     **/
    rt = ara::core::Initialize();
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        /**
         * An error in Initialize is according to specification not
         * recoverable, we are in an undefined state and ARA APIs SHALL not be
         * called.
         **/
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    /* ==================================== */
    /* Your application code should go here */
    /* ==================================== */
    std::cout << "main.cpp\n";

    rt = ara::core::Deinitialize();
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    return 0;
}
```

#### For library developers

:warning: **Do not insert `const char * ` into the feature set** QCC will optimize in a way, where the object cannot be deleted and we get an error when destroying the set.

```c++
// find_package(core-types REQUIRED)
// add_library(lib SHARED lib.cpp)
// set_target_properties(lib PROPERTIES CXX_STANDARD 14)
// target_link_libraries(lib PRIVATE ${core-types_LIBRARIES})
// target_include_directories(lib PRIVATE ${core-types_INCLUDE_DIRS})

#include <iostream>
#include <ara/core/initialization.h>

/**
 * This function will be called by ara::core::Initialize(), if it is part of a
 * loaded shared library. The feature set contains already loaded
 * initialization features.
 *
 * The result is not returned directly, because returning a C++ type in an C function is not allowed.
 **/
extern "C" void
ara_core_fcinit(
    ara::core::Set<ara::core::String>* features,
    ara::core::Result<ara::core::InitializationStatus> *result)
{
    std::cout << "lib1: init invoked\n";

    ara::core::Set<ara::core::String> needed{
        "lib2_feature_x",
    };

    /**
     * Check if all the features that are needed for the initialization are
     * present and return with DEP_NEEDED, if that is not the case.
     **/
    if (std::all_of(needed.cbegin(), needed.cend(), [features](ara::core::String s) {
            return features->find(s) != features->end();
        }))
    {
        /* ==================================== */
        /* Your FC init code should go here     */
        /* ==================================== */
        std::cout << "lib1: init\n";

        /** !!!
         * The ara::core::String here is important,
         * QCC will do strange things when a string literal is passed!
         **/
        features->insert(ara::core::String("libmylib_feature"));

        *result = ara::core::Result<InitializationStatus>{ ara::core::InitializationStatus::DONE };
        return;
    }
    else
    {
        std::cout << "lib1: deferred, need feature X\n";
        /**
         * This function will be called again until it returns DONE, an error
         * occurs or the dependencies cannot be resolved.
         **/
        *result = ara::core::Result<InitializationStatus>{ ara::core::InitializationStatus::DEP_NEEDED };
        return;
    }
    /**
     * If an error is returned, then the initialization is aborted and the
     * error will be returned via ara::core::Initialize().
     **/
    #if 0
    *result = ara::core::Result<ara::core::InitializationStatus>(
        ara::core::ErrorCode(CoreErrc::kInvalidArgument));
    return;
    #endif
}

/**
 * Deinitialization functions are invoked in the reverse order, that the
 * inititialization functions returned DONE.
 **/
extern "C" void ara_core_fcdeinit(ara::core::Result<void> *result)
{
    /* ==================================== */
    /* Your FC deinit code should go here   */
    /* ==================================== */
    std::cout << "lib1: deinit invoked\n";
    *result = ara::core::Result{};
    return;
}
```
#### ara::core::String Type -

* ara::core::stof: for float, we theoretically have maximum value is 3.40282e+38 and minimum value is 1.17549e-38. However practical minimum value is only 1.17550e-38. This is also the limitation of std::stof.

* ara::core::stod: for double, we theoretically have maximum value is 1.79769e+308 and minimum value is 2.22507e-308. However practical minimum value is only 2.22508e-308. This is also the limitation of std::stod.

* ara::core::stold: for long double, we theoretically have maximum value is 1.79769e+308 and minimum value is 2.22507e-308. However practical minimum value is only 2.22508e-308. This is also the limitation of std::stold.

* for all stof, stod and stold, result will have additional digits and an approximation when conversion happens. So please consider to use rounding method (round) to avoid unexpected digit.


## <a name="docs">Documentation</a>

- Requirements under `docs/requirements`


## <a name="docs">Documentation</a>

- Requirements under `docs/requirements`
- Software Architecture under `docs/architecture`
- Test specifications/results under `tests`
