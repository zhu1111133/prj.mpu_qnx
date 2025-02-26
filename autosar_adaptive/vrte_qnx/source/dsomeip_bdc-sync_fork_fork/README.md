# dsomeip

Welcome to the home of the DSOMEIP repo!

Further docs & information about DSOMEIP are provided as rst documents in the docs folder.

## Development Environment

This section serves as guidance to (new) developers to set up the IDE and provide Best Practices for efficient development within DSOMEIP.

IDE
===

It is strongly recommended to use VS Code for development, as it provides nice integration and many functionalities are supported
through the IDE. If you haven't done yet, get VS Code and install the following extensions:

- C/C++               : Support for building & debugging, code completion etc.
- Clang-Format        : Auto-format source files
- clangd              : Better linting & code completion (replacement for Microsoft's IntelliSense)
- CMake               : CMake file linting
- CMake Tools         : Configuring & building CMake projects
- Draw.io Integration : Drawing drawio diagrams
- PlantUML            : Drawing PlantUML diagrams

Note that some of these extensions require the associated binaries to be installed as well.
For clangd VS Code will prompt you in the IDE to install it. clang-format you might have to install
manually if you don't have it yet, 'sudo apt install clang-format'.

Build
=====

DSOMEIP uses conan for its build.
Building with conan works the way it is described in the VRTE documentation (https://inside-docupedia.bosch.com/confluence/display/VRTE/User+Guide+-+Build+with+Conan+and+Cmake+on+developers+machine).


Building with VS Code
---------------------

Building is straightforward via VS Code; a conan toolchain is supported via the GUI out of the box.
Simply select the conan toolchain kit and hit VS Code's build button.
Note that you need to do a conan install and then select the conan toolchain in the GUI (see more info below in *Building with conan*).

VS Code also supports building single targets in the GUI, which is especially helpful if you are developing only a certain test or component.


Building with conan
-------------------

If you like to build DSOMEIP via conan (thus also the same way it is built on the VRTE pipeline),
you can follow the instructions in https://inside-docupedia.bosch.com/confluence/display/VRTE/User+Guide+-+Build+with+Conan+and+Cmake+on+developers+machine.

Update DSOMEIP submodules:
- ``git submodule update --init --recursive``

To configure conan in order to get another version of sys_variant_profile:
- ``conan config install https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/conan-config --type git --args "-b develop-vrte"``

Install sys variant profile in the dsomeip folder:
- ``conan install "system_variant_profiles/[^2.0.0]@vrte-ci/stable" -u``

Call conan install with wanted profile (and testing_mode):

- QNX on x86 and want to test with vvc (default):
  - ``conan install . -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality``

- Linux:
  - ``conan install . -u -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality``

Trigger the build:
- ``conan build .``


Generate the documentation
==========================
For creating the documentation, we provided the script 'do_build_doc.sh', check it out.


Test
====

Testing with Pytatoo (as in pipeline)
-------------------------------------

In order to test using the test-framework (a.k.a. pytatoo) provided by the test-automation-tooling focus team, some pre-requisites have to be met:

- Consistent dependencies for software build are installed.
- Software build is finished. (Either using conan or cmake. In case of cmake, make sure to execute "cmake --install . " too.)
- Python version >= 3.8 installed
- Setup azure credentials, see https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-Infrastructure/test-automation-tooling/doc/userguide.html. DONT install pytatoo!
- Install a specific version of pytatoo:
  - ``pip3 install -r requirements.txt``

The logging level of pytest is set to INFO by default. If you need more information for debugging, you can override the log level with the command line parameter ``--log-cli-level``.
For example:

  - ``pytest --log-cli-level=DEBUG -c pytest_ut.ini``

**Running Unit Tests**

The principle for Unit test execution is the following:

1. A qemu image already containing all UTs (fetching them from "_bin" folder) is generated for the selected sys_variant
2. The qemu image is started using pytatoo 
3. The UTs are started in batches for parallel execution
4. After the UT execution, the test results as well as the code-coverage report is fetched into the "_test_reports" folder

- Build UT

  - QNX: ``./dev/ut/build/ut_build.sh qnx``
  - Linux: ``./dev/ut/build/ut_build.sh linux``

- Initial setup for test execute environment

  - QNX: ``python3 tests/VRTE_UT/scripts/ut_setup.py -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_UT/scripts/ut_setup.py -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

- Install dependencies for image creation

  - QNX: ``python3 tests/VRTE_UT/scripts/ut_setup.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_UT/scripts/ut_setup.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

- Create image and fetch tests

  - QNX: ``python3 tests/VRTE_UT/scripts/ut_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_UT/scripts/ut_setup.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

- Run all Unit Tests (start qemu image, run tests, fetch results)

  - ``cd _ut``
  - ``python3 ut_run.py``

**Run Binary Tests (Integration Tests)**

- Preparing for build and run build
  - QNX: `./dev/bt/build/bt_build.sh qnx`
  - Linux: `./dev/bt/build/bt_build.sh linux`
  Hint: if you need to just rebuild the tests without conan install, just add another argument to `bt_build.sh` e.g.:
    `./dev/bt/build/bt_build.sh linux 1`
- Install conan packages for libsomeip
  - QNX: `conan install . -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality`
  - Linux: `conan install . -u -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality`
- Install conan packages for tests of libsomeip
  - QNX: `conan install tests/COMMON_BT -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality`
  - Linux: `conan install tests/COMMON_BT -u -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality`
- Build BT
  - `conan build tests/COMMON_BT/`
- Install the scapy image, provided by the jspl team
  - `./dev/bt/build/bt_install_scapy_image.sh` (only needed once)
- (Optional) source activate.sh. This is only needed to print core dump inforation at the end of the test 
- Run all Binary Tests (Integration Tests) by triggering pytest to run all tests at the test path, specified in the ini file
  - `pytest -c pytest_bt_scapy.ini`

- If only specific tests shall be executed, add the path of the test file
  - `pytest -c pytest_bt_scapy.ini tests/COMMON_BT/scapy/py_tests/test_scapy_radar.py` --- for radar tests
  - `pytest -c pytest_bt_scapy.ini tests/COMMON_BT/scapy/py_tests/test_scapy_fusion.py` --- for fusion tests
- The tests to execute are specified as pytest parameters within the respective test files

