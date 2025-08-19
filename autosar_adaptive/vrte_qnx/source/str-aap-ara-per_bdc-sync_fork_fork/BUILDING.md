
## Pre-requisites

- Conan v1 is installed, with VRTE remotes (needed to build)
- QNX compiler is installed (needed to build)
- QEMU is installed (needed to test)

If you haven't done the following, instructions exist. Follow:
- `docs/internal_doc/windows_setup.md` (all steps)
- `docs/internal_doc/tests_on_qemu_image.md` (pre-setup step)

**All commands below should be run on the Linux instance with the pre-requisites installed.**


## Quick

```shell
make build    # builds library and all tests in _build and installs to _bin
make install  # installs tests from _bin onto QEMU image
make run      # runs all tests on QEMU image and copies results to _test_reports
```

## Setup

Before building, you need to install the conan package with the system variant profiles:
```shell
make conan/install/variants
```

We can now install the conanfile you wish to build (this will run the previous command if not already run):
```shell
make conan/install/conanfile
```

In the Makefile, there are two variables `$(CONANFILE)` and `$(PRP)`, corresponding to the conanfile you wish to build,
and the variant profile it should use.

These are user-customisable, but the default values should be fine for 99% of use cases.


## Build and Install

To build everything that the conanfile builds by default, you can run:
```shell
make conan/build/conanfile
```
This command has the benefit of running the previous command to install the conanfile if it hasn't already been installed.

Internally, the following command will be run (possibly with a different conanfile if you changed the Makefile):
```shell
conan build conanfile.py
```

The Conan build step will effectively execute the following CMake commands:
```shell
source activate.sh
# configure
cmake -S . -B _build --toolchain=<path> -G=<gen> <cache-variables>...
# build
cmake --build _build
# install
cmake --install _build --prefix=_bin
```

It is recommended that you use the `Ninja` generator rather than the standard `Unix Makefiles` generator, as it is
significantly faster. This can be done by setting the environment variable `CONAN_CMAKE_GENERATOR=Ninja`.

The toolchain path is present in the `environment.sh.env` as the environment variable `CONAN_CMAKE_TOOLCHAIN_FILE`.

The cache variables are mostly user defined, and are specified in the conanfile you installed (`conanfile.py` by default)
as well as in `conanfile_base.py`. They are defined and documented in the CMake files `cmake/OptionVariables.cmake` and
`tests/cmake/OptionVariables.cmake`.

#### Note:
If you change a generic cache variable that has an `ARA_PER` equivalent (e.g. `BUILD_TESTING` and `ARA_PER_BUILD_TESTING`)
you will need to also set the `ARA_PER` equivalent

This is because that's the one that's used internally, and updating the generic cache variable will not automatically 
update the `ARA_PER` equivalent (they're called *cache* variables for a reason).

Alternatively, you can just remove the `_build` directory before rebuilding, and then all cache variables are reset.


## Setup Tests

Before setting up any tests (i.e. creating test images to run on QEMU), you will need to have actually built said tests.

You should set up a virtual environment (so as not to pollute your system environment) with the required packages
installed:
```shell
python3 -m venv ./env --system-site-packages
. env/bin/activate; pip3 install --requirement ./requirements-dev.txt
```
It is necessary that you install the dev requirements because they specify where to find privately hosted Python
packages such as `pytattoo`.

TODO: finish in conjunction with the makefile during hackathon.

