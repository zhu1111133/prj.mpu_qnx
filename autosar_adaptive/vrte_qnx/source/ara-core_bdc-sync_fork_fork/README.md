# Adaptive Platform Core ("core-types")

* [About](#about)
* [Setup](#setup)
* [Hints](#hints)


## <a name="about">About</a>
Adaptive Platform Core (commonly referred to as "core-types") defines common data-types and functionality that is meant to
be used by platform FCs as well as Adaptive Applications, as part of their public interfaces and internal implementation.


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
$ conan install -u "system_variant_profiles/[^=2.0.0, include_stable=True]@vrte-ci/stable" # version "^=2.0.0, include_stable=True" and release information "stable" needs to be updated regularly here
$ conan install conanfile.py  -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality -o ARA_TEST_CTC_COVERAGE=OFF # "ARA_TEST_CTC_COVERAGE=ON" requires a CTC license
$ . activate.sh
$ conan build conanfile.py
$ . deactivate.sh
```

The `_sys_variants` folder contains all variants and domains. The commands of this section have to be executed inside the ara-core folder.
## Testing

Pytatoo, a custom python module is used for testing. Pytatoo is short for [test-automation-tooling](https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Infrastructure/test-automation-tooling/latest/index.html).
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
recommended in case you require an older version of python for other tasks. After modifying your [Pip.config](https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Infrastructure/test-automation-tooling/latest/doc/user/installation.html#pip-config). Ensure that you added your azure user and azure token into the pip.conf file.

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


# Test Execution using `ara-dev` Commands

Install pytatoo and all additional required packages into the `pytatoo_venv`.
```bash
$ . ~/pytatoo_venv/bin/activate
$ pip3 install -r requirements.txt # requirements.txt is generated from requirements-top-level.txt to provide the pinned versions of all the dependencies
```

## Installation

Install a specific version of `ara-dev`:

```bash
ara-dev variants install --version [^2.0.0]@vrte-ci/stable

## Build and Setup Test Environment

### QNX Variant

```bash
ara-dev setup -b ./ara-dev-config.yaml -v prp_class1_qnx_qemu_x86 -d VRTEonQNX


### LINUX Variant

```bash
$ ara-dev setup -b ./ara-dev-config.yaml -v prp_class1_linux_qemu_x86 -d VRTEonLinux

## Test Execution

### Unit Test

Install software dependencies:

```bash
ara-dev install-deps --dependency-type unittest

Build, compile, and run unit tests:

```bash
ara-dev build -t unit --install
ara-dev run-tests --test-type unit

### Binary Test

Install software dependencies:

```bash
ara-dev install-deps --dependency-type binarytest

Build, compile, and run binary tests:

```bash
ara-dev build -t binary --install
ara-dev run-tests --test-type binary

### Component Test

Install software dependencies:

```bash
ara-dev install-deps --dependency-type componenttest

Build, compile, and run component tests:

```bash
ara-dev build -t component --install
ara-dev run-tests --test-type component


# Test Execution using `python` Commands

Install pytatoo and all additional required packages into the `pytatoo_venv`.
```bash
$ . ~/pytatoo_venv/bin/activate
$ pip3 install -r requirements.txt # requirements.txt is generated from requirements-top-level.txt to provide the pinned versions of all the dependencies
```

For installing, creating and assembling the test image run (For UTs)

```bash
$ python3.8 tests/VRTE_UT/ut_setup.py install -p _sys_variants -v prp_class1_qnx_qemu_x86 -d VRTEonQNX
$ python3.8 tests/VRTE_UT/ut_setup.py image -p _sys_variants -v prp_class1_qnx_qemu_x86 -d VRTEonQNX
$ python3.8 tests/VRTE_UT/ut_setup.py assembly -p _sys_variants -v prp_class1_qnx_qemu_x86 -d VRTEonQNX
```
For UTs, BTs, and CTs, all three steps are automatically executed using

```bash
$ python3 tests/VRTE_UT/ut_setup.py -p _sys_variants -v prp_class1_qnx_qemu_x86 -d VRTEonQNX
$ python3 tests/VRTE_BT/bt_setup.py all -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86
$ python3 tests/VRTE_CT/ct_setup.py all -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86
```

To run all the unit tests, generate the pytest execution report and the CTC code-coverage report:
```bash
$ python3 ./tests/VRTE_UT/ut_run.py  -s ./_ut/variant-store.tar.gz
```

To run the binary and component tests and generate the pytest execution report:
```bash
$ python3 ./tests/VRTE_BT/bt_run.py  -s ./_bt/variant-store.tar.gz
$ python3 ./tests/VRTE_CT/ct_run.py  -s ./_ct/variant-store.tar.gz
```

A single test can be run using:
```bash
$ pytest ./tests/VRTE_BT/Abort_BT/ -c ./tests/pytest-bt.ini -s
```
using `-s` captures print statements. The official pytest documentation can be found [here](https://docs.pytest.org/en/7.1.x/).

Next to (variant,domain) = (prp_class1_qnx_qemu_x86, VRTEonQNX),
```bash
$ python3.8 tests/VRTE_UT/ut_setup.py -p _sys_variants -v xxx -d VRTEonUbuntu # <xxx> needs to be replaced with the correct variant, as soon as VRTEonUbuntu is officially supported
```
can be used, enabling development with the native SDK. Domain VRTEonUbuntu requires the following setup on a development machine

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

See [here](https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki?pageId=18450&friendlyName=Local-Setup-for-Documentation#) for more information.


## <a name="hints">Usage Notes</a>

Some hints for commonly encountered problems.

### String Type

:warning: **For the String(size_type, CharT, Allocator) constructor, the Allocator object is NOT injected to the underlying basic_string class.**

This is due to an issue with the basic_string header from LLVM in the QNX 7.1 SDP, which is documented as part of Problem AZB1131 created to the BSP Team in bosch-cap.
Until such time the fix is received from QNX, this workaround will remain in place - meaning that the String object is always created with std::allocator<CharT>
instead of the user-injected Allocator object passed (if any).

### StringView Type

* Please ensure, as a developer, that the underlying data used to create the StringView type remains valid for its entire lifetime.
  Otherwise, this could lead to serious issues like invalid memory access errors - when the underlying data goes out of scope, and the StringView is still used.

* Creating a StringView from a String/std::string should be done with care, as any modification of the string might invalidate the StringView type.

### Variant Type

* The variant type does not support arrays as an internal member.
  This can cause issues when initializing variants with C style strings, E.g: `Variant<std::string, const char*> var{"abc"};`

* In this case there could be an error (depending on the compiler), that there is no constructor.
  The workaround could be to add a `static_cast<const char*>("abc")`.
