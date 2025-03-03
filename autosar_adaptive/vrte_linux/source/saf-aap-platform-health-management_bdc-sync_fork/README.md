# Introduction
The Platform Health Management (PHM) is responsible to supervise the execution of applications, monitor their status
and accordingly notify the State Manager about the status or trigger a watchdog action in case there is no response
from State Manager.

# Documentation

Documentation (requirements, architecture, specification) is based on

* Sphinx-Needs [Bosch Sphinx-Needs Basics](https://github.boschdevcloud.com/docs-as-code/community)
* and the [process work instructions for VRTE](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/process-work-instructions?path=%2FREADME.md&_a=preview)

Building the documentation is possible via a Docker container or in a native environment directly on the host PC
(please refer to the documentation in the process work instructions). Dockerized build is preferred, as it does not
pollute the host system. The Docker container contains everything mandatory in an isolated environment.

Please follow the [Local Developer Setup](https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-Infrastructure/process-work-instructions/docs/Local-developer-setup.html)
guide to install the VRTE sphinx-needs Docker image for documentation generation.

## Build

The documentation will be generated under `_doc`. Possible make targets:

* `make html`: Generates the HTML documentation (sphinx-build and doxygen) in `_doc/html`
* `make html.sphinx`: Only invokes the sphinx-build for HTML documentation (`_doc/html`)
* `make latex`: Generates the Latex documentation (sphinx-build and doxygen) in `_doc/latex`

These make targets can be invoked from within the running sphinx-needs Docker container.

Generation of the documentation via a terminal for Windows and Linux:

```console
# Linux
# Following step needs to be performed once, so the dockeruser may write the generated artefacts to _doc
$ mkdir _doc
$ chmod 777 _doc # so that dockeruser has access from inside the docker container
$ conan install "vrte-process-bundle/[^1.0.0, include_prerelease=True]@vrte-ci/feature" -u

# If sphinxneeds container has been built locally
$ docker run --rm -it -v $(pwd):/sphinxneeds sphinxneeds:latest bash
$ make html

# If the prebuilt Docker image with a given version is fetched from cloudia registry
$ docker run --rm -it -v $(pwd)/vrte-docs-conf:/conf -v $(pwd):/sphinxneeds cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:2.1.0 bash
$ make html

# Windows (cmd)
$ docker run --rm -it -v %cd%:/sphinxneeds sphinxneeds:latest bash
$ make html

# Windows (Powershell)
$ docker run --rm -it -v ${PWD}:/sphinxneeds sphinxneeds:latest bash
$ make html
```

# Standards and Specifications

## Development standards used
- Adaptive AUTOSAR R21-11.

## Development languages used
- C++ is the language used for development as per Adaptive AUTOSAR specifications

# What is provided
The files provided are distributed by the following packages:
- phm-lib
- phm-recovery-lib
- phm-daemon

These packages can be downloaded independently from each other from the repospitory server (e.g. Artifactory).

All packages are supporting the following package options (variants):
-  Option _ARA_VERSION_ = _ar-21-11_: PHM follows the Adaptive AUTOSAR R21-11 standard
## Package : phm-lib
This package provides the following:
- librb-phm.so - The shared library which should be linked to the PHM-monitored applications.
- Header files:
  - supervised_entity.h - ARA PHM interfaces (class ara::phm::SupervisedEntity) which must be included in the
  PHM-monitored applications.
  - SupervisedEntityImplWrapper.h - Bosch internal implementation wrapper class for SupervisedEntity APIs
- API's mocks:
  - MockSupervisedEntity.hpp - Gmock of ara::phm::SupervisedEntity class (currently NOT usable)
  - MockSupervisedEntityImplWrapper.hpp - Gmock of internal implementation class ara::phm::SupervisedEntityImpl
- Example applications which demonstrate the usage of PHM functionalities.
These applications are obtained at following directory after a successful Conan build of the phm-lib package:
  -_buildJobArtifacts_V_\<variant name\>\_bin\dynamic\apps\swtests\PHM_SmokeTest

## Package : phm-recovery-lib
This package provides the following:
- librb-phm-recovery-notification.so - The shared library which shall be linked to the State Management process
  to receive the recovery notifications from the PHM daemon.
- Header files:
  - recovery_action.h - PHM interfaces (class ara::phm::RecoveryAction) to State Management for Recovery notification
  functionalities for supervision failures
  - supervised_entity.h - ARA PHM interfaces (class ara::phm::SupervisedEntity) which must be included in the
  PHM-monitored applications.
  - SupervisedEntityImplWrapper.h - Bosch internal implementation wrapper class for SupervisedEntity APIs
  - phm_error_domain.h - PHM specific error code functionalities. Only included if the package option for Adaptive AUTOSAR R21-10 is set.
- API's mocks:
  - MockRecoveryAction.hpp - Gmock of internal implementation class ara::phm::RecoveryActionImpl
  - MockSupervisedEntity.hpp - Gmock of ara::phm::SupervisedEntity class (currently NOT usable)
  - MockSupervisedEntityImplWrapper.hpp - Gmock of internal implementation class ara::phm::SupervisedEntityImpl

## Package : phm-daemon
This package provides the following:
- rb-phmd -  This executable is called the PHM daemon and it is responsible for monitoring the health of the
  applications and notifies the State Manager about the supervision status.

# Folder Structure Details
The following is the folder structure details of PHM Git repository:
- Folder "source" contains source files relevant for PHM libraries and PHM daemon.
- Folder "include" contains the header files relevant for PHM libraries and PHM daemon.
- Folder "cmake" contains the exported CMake files which will be used by other components who want to use PHM
interfaces
- Folder "docs" shall contain the requirements, test specifications & architecture documents for PHM
- Folder "data" contains the offline test results for PHM (e.g. qualification tests and software component
tests)
- Folder "model" contains the fixed-configuration HADL files to generate proxy-skeleton framework for
recovery notification functionalities
- Folder "tests" contains the sources for various tests - for e.g. unit tests, component tests,
qualification tests, etc.
- Folder "tools" contains miscellaneous tools which are relevant for PHM (e.g. ECUCFG
excel-to-nodeStructure generator)
- Folder "integration" contains the files which include the deployment rulesets.

# Software Build Instructions

## Pre-requisites
- CMake, version >= v3.8.2
- Compiler used for Linux: gcc/g++
- Compiler used for QNX: qcc/q++

## Run Software Build with Conan
1. Fetch the PHM sources from the repository.
  - `git clone https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management`
  - `cd saf-aap-platform-health-management`
2. Install system variant profiles
  - `conan install  system_variant_profiles/[^2.0.0]@vrte-ci/stable -u`
3. Install and build every PHM package using the corresponding Conan file (conanfile-daemon.py, conanfile-lib.py,
conanfile-recovery-lib.py) like example below:
    - **QNX:** `conan install ./conanfile-daemon.py -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality`
    - **Linux:** `conan install ./conanfile-daemon.py -u -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality`
    - `conan build conanfile-daemon.py`

   **Notes**:
   - When running the build via Conan CMake is configured with debug/verbose output so the console will show more
   output compared to a plain CMake execution

 ## Run software/test build with CMake

 - Addition of special targets to only build/install certain parts is now possible
 - These can be invoked with:
    - _build> cmake --build . --target <target>
 - Different installation options are available for the software/test packages with cmake build
 - For example, to build a specific UT, it can be done as follows:
    - cmake --build _build/ --target PhmDaemon_UT

# Static Code Analysis instructions

## Setup

- Setup xrdp service is up and running
  - Follow the steps 1 - 5 in this link: https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/2365/Development-environment?anchor=wsl-2-advanced-installation%3A-debugging-setup#
- Before executing the following steps, ensure venv is activated
## Execute astree on command line

- Source the script and run run_astree_sca.sh:
  - cd tools/sca_helper_script
  - source run_astree_sca.sh
  - Use option 1 for static code analysis report
  - Use option 2 for extended sca report

## Execute astree with GUI

- Start xrdp service
- Initiate remote desktop connection to localhost:3390
- Open an xfce terminal, execute run_astree_sca.sh:
  - cd tools/sca_helper_script
  - source run_astree_sca.sh
  - Option 3 for starting up the Astree GUI
- On the GUI, Preprocess and Start Analysis

## Execute astree using CMake

- Different CMake targets are automatically created to run the SCA analysis with limited scope on the console:

* `make sca` to run the full SCA analysis
* `make sca_<component>`, e.g. `make sca_daemon`, `make sca_watchdog`, etc. to run the SCA analysis only for that component
* `make sca_diff` to run the SCA analysis only for file that changed compared to origin/develop-vrte

The results will be directly printed on the console. Already categorized violations and violations of generated files are excluded.

Note that there are some caveats:

* The analysis is based on the content of compile_commands.json file. If you have disabled certain parts in your cmake file (e.g. only building the phm-lib or only building the recovery-lib) the SCA analysis is not possible for those parts. It is recommended to have all targets enabled in CMake to get all information in the compile_commands.json
* The analysis cannot be executed for C++ header files alone, since those files are not represented in the compile_commands.json file. This also applies to components which solely exists of header files.
* With reduced analysis scope, there might be false positives stating e.g. that a constant is only used once even though it is used again outside the analysis scope.

## Detect unassessed warnings on command line
- This step is intended for local machine.
- Preparation: run script for getting extended sca report
- From root folder, run below command to get unassessed SCA warnings.
  - `python3 ./tests/saf_process_check/sca_check_local_machine.py`

# Verification of dsl changes within PHM repo

- Since release 3.2.0 of PHM, the PHM.ecucfgdsl is delivered as part of the phm-lib package.
- When changes are done to the PHM.ecucfgdsl file, then the dsl file shall be validated and expected results must be updated

## Run test validation script for dsl changes

  - conan install tests/studioartifacts/conanfile.txt --update
  - . activate.sh
  - python3 -u tests/studioartifacts/dsls/test_dsl.py

  After the changes in actual vs. expected output have been analyzed, the python script shall be executed as

  - python3 -u tests/studioartifacts/dsls/test_dsl.py --overwrite 

  This will then overwrite the expected files with the actual output.
  
# Software Test Instructions

## Pre-requisites
- Consistent dependencies for software build are installed.
- Software build is finished.
- Python version >= 3.8 installed
- `pip install -r requirements.txt`

## Run Unit Tests
- Build Software Build for Unit Tests
  - `conan install  system_variant_profiles/[^2.0.0]@vrte-ci/stable -u`
  - **QNX:** `conan install ./conanfile-daemon-unittest.py -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality`
  - **Linux:** `conan install ./conanfile-daemon-unittest.py -u -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality`
  - `source activate.sh`
  - `cmake -S . -B _build -DBUILD_PACKAGE_TEST_UT="ON" -DCMAKE_TOOLCHAIN_FILE="$CONAN_CMAKE_TOOLCHAIN_FILE"`
  - `cmake --build _build -j12`
  - `cmake --install _build`
  - `source deactivate.sh`
- Install dependencies for image creation
  - **QNX:** `python3 tests/VRTE_UT/scripts/setup_image.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86`
  - **Linux:** `python3 tests/VRTE_UT/scripts/setup_image.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86`
- Create image and assemble tests
  - **QNX:** `python3 tests/VRTE_UT/scripts/setup_image.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86`
  - **Linux:** `python3 tests/VRTE_UT/scripts/setup_image.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86`
- (**Azure Pipeline**) Run all Unit Tests
  - `pytest -c pytest_ut.ini _ut/`
- (**Developer usecase**) Run single Unit Tests
  - `python3 tests/start_qemu.py ut` (Only once, keep running in background)
  - `pytest -c pytest_ut.ini --ut=Deadline`

## Run Software Component Tests
- Build Software Build for Component Tests
  - `conan install  system_variant_profiles/[^2.0.0]@vrte-ci/stable -u`
  - **QNX:** `conan install ./conanfile-daemon-comptest.py -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality`
  - **Linux:** `conan install ./conanfile-daemon-comptest.py -u -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality`
  - `source activate.sh`
  - `cmake -S . -B _build -DBUILD_PACKAGE_TEST_CT="ON" -DCMAKE_TOOLCHAIN_FILE="$CONAN_CMAKE_TOOLCHAIN_FILE"`
  - `cmake --build _build -j12`
  - `cmake --install _build`
  - `source deactivate.sh`
- Install dependencies for image creation
  - **QNX:** `python3 tests/VRTE_SCT/scripts/setup_image.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86`
  - **Linux:** `python3 tests/VRTE_SCT/scripts/setup_image.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86`
- Create image and assemble tests
  - **QNX:** `python3 tests/VRTE_SCT/scripts/setup_image.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86`
  - **Linux:** `python3 tests/VRTE_SCT/scripts/setup_image.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86`
- (**Azure Pipeline**) Run all Software Component Tests
  - `pytest -c pytest_ct.ini _ct/`
- (**Developer usecase**) Run single Component Tests
  - `python3 tests/start_qemu.py ct` (Only once, keep running in background)
  - `pytest -c pytest_ct.ini --ct=Supervision`

## Run Binary Tests
- Build Software Build for Binary Tests
  - `conan install system_variant_profiles/[^2.0.0]@vrte-ci/stable -u`
  - **QNX:** `conan install ./conanfile-daemon-binarytest.py -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality`
  - **Linux:** `conan install ./conanfile-daemon-binarytest.py -u -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality`
  - `source activate.sh`
  - `cmake -S . -B _build -DBUILD_PACKAGE_TEST_BT="ON" -DBUILD_PACKAGE_DAEMON="ON" -DBUILD_PACKAGE_LIB="ON" -DBUILD_PACKAGE_RECOVERY_LIB="ON" -DCMAKE_TOOLCHAIN_FILE="$CONAN_CMAKE_TOOLCHAIN_FILE"`
  - `cmake --build _build -j12`
  - `cmake --install _build`
  - `source deactivate.sh`
- Install dependencies for image creation
  - **QNX:** `python3 tests/VRTE_BT/scripts/setup_image.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86`
  - **Linux:** `python3 tests/VRTE_BT/scripts/setup_image.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86`
- Create image and assemble tests
  - **QNX:** `python3 tests/VRTE_BT/scripts/setup_image.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86`
  - **Linux:** `python3 tests/VRTE_BT/scripts/setup_image.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86`
- (**Azure Pipeline**) Run all Binary Tests
  - `pytest -c pytest_bt.ini _bt/`
- (**Developer usecase**) Run a specific Binary Test which is in tests/VRTE_BT folder
  - `pytest -c pytest_bt.ini -k <some test>`

## Run Conan Package Test (phm-lib, phm-recovery-lib)
- Build for the respective package is finished
- Export Package to local conan cache e.g.
  - `conan export-pkg ./conanfile-lib.py phm-lib/1.0.0@user/test -f`
  - `conan export-pkg ./conanfile-recovery-lib.py phm-recovery-lib/1.0.0@user/test -f`
- Execute Conan Test
  - `conan test tests/VRTE_PT/phm-lib/conanfile.py phm-lib/1.0.0@user/test -tbf=tests/VRTE_PT/phm-lib/_build -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality`
  - `conan test tests/VRTE_PT/phm-recovery-lib/conanfile.py phm-recovery-lib/1.0.0@user/test -tbf=tests/VRTE_PT/phm-recovery-lib/_build -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality`

## Resource Measurement
For details about the measured resources, see tests/framework/docs/resource_monitor-arch.rst

### How to run Stress Tests
Follow the instructions in the `Run Binary Tests` section first.

Optional: To enable graph plotting of the measurement results, you need to activate a virtualenv environment for python:
 - `python3 -m virtualenv venv && source venv/bin/activate && pip install -r requirements-top-level.txt`

You can execute the stress tests as follows:
 - `pytest -c pytest_bt.ini -k test_stress_scenario`

Measurement results and graphs (if executed in venv) can be found in `_bt/pytest/Performance/stress_test` after the tests have finished executing.

## Debugging
VSCode based GUI debugging is explained for QNX and Yocto Linux targets. 

### Tools
- VSCode

### Preparation:
- It is recommended that "venv" and "conanenv" are set for every debugging session. This ensures availability of all tools.
    - Following code can be added at the end of ~/.bashrc.  Please note that debug session starts its own terminal.
    ```
    source ~/venv/bin/activate
    if [ -e ./activate.sh ]
    then
    echo Activating conan environment for debugger
    . ./activate.sh
    fi
    ```

### Instructions
- Identify required test binary for debugging
- Copy template files and update as below.
    - {root_folder}/.vscode/settings_tmpl.json -> {root_folder}/.vscode/settings.json
    - {root_folder}/.vscode/launch_tmpl.json -> {root_folder}/.vscode/launch.json
    - {root_folder}/.vscode/tasks_tmpl.json -> {root_folder}/.vscode/tasks.json
- Update {root_folder}/.vscode/settings.json for test binary which is to be debugged.
- Build UT/SCT/BT tests and start qemu
    - For BT, you may need to add `time.sleep(50000)` before `if restart_process(ssh, phmd, get_os_info)` in {root_folder}/tests/conftest.py so as to enable debugging.  Caution: Please revert this change before commit.
- Place breakpoints for required source files of test binary
- Iterative step: On VSCode sidebar, choose 'Run and Debug' -> select required debug config -> Start debugging
    - QNX: Debug Console: You may see test output here.
    - Yocto Linux: Task window: You may notice the preparation for SSH connection, gdbserver installation. Gdbserver is installed only for debugging purpose.
    - Yocto Linux: Task window: You may see "Listening on port 1234" once gdbserver is started.
    - Yocto Linux: Task window: Hint: In the background, old ssh connection is forgotten and new ssh connection is built. This is to avoid ssh error for each new Qemu run.
    - Yocto Linux: Task window: You may see test output here.

### Common issues for debug environment
- Build target should match to the target in selected debug configuration.
    - Test binary for QNX environment with Linux debug configuration will produce incomprehensible errors.
- Environment "venv" and "conanenv" shall be set.
    - Missing conanenv will produce error "QNX environment is not set".
- rb-phmd BT test:  Currently rb-phmd will enter cyclic loop for positive test.  If you exit rb-phmd debug session, shared memories are not deleted automatically. (because of abrupt exit)  Before next debug session, you need to clear shared memories in /dev/sh* manually.
- If you debug along with WinSCP file explorer and view remote target,  please refresh frequently.  This tool might show old folder view from old session. Trying to access old folder content will produce an error.
- After setting up automatic activation of conanenv in .bashrc: if you notice missing environment, you can close VScode and reopen VScode with `code .` from root folder of PHM.

# Integration Hints

## Linker flags
- For QNX platform, no specific linker flags are required to link with PHM libraries (librb-phm.so and
librb-phm-recovery-notification.so).
- For Linux platform, the applications need to use the linker flags "-lrt" to link with PHM libraries
(librb-phm.so and librb-phm-recovery-notification.so).

## Installing configuration files in separate folders
- At the user side, each process configuration file (the .bin file for each process) should be installed
in a separate folder in the target. This ensures that only a single cluster is loaded by the phm library
for process supervision.

## Miscellaneous
- The executable rb-phmd shall be run after arapipcd is successfully up and running

# Important Links

- Link to delivery notes:
  - Relative path in Git: ./docs/delivery_notes.rst
- Link to known limitations:
  - Relative path in Git: ./docs/known_limitations.rst
- Links to product documentation:
  - Relative path in Git: ./docs/product_doc.rst

# Working with Binaries/Executables

Execution of PHM daemon: `rb-phmd [optional_parameters ...] &`

Optional parameters:

- **-v**: Displays the version of PHM daemon executable.
- **-h**: Displays help information for execution of PHM daemon.

For test purposes the PHM daemon can be manually terminated and re-started as follows:
- Terminate the PHM daemon: `slay rb-phmd` or `kill <pid_of_rb-phmd_process>`
- Re-start the PHM daemon: `LOGTRACEDEFAULTLOGLEVEL=info LOGTRACELOGMODE=network LOGTRACEPROCESSID=PHM ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg rb-phmd <optional_parameter ...> &`

# Version Check for PHM Libraries and Binaries

Please execute the QNX SDK executables ntoaarch64-readelf.exe or ntox86_64-readelf.exe as follows to see the
dump of section ".VersionInfo":
- `<path_to_executable>\ntoaarch64-readelf.exe –x .VersionInfo <path_to_PHM_binary>`
OR
- `<path_to_executable>\ntox86_64-readelf.exe –x .VersionInfo <path_to_PHM_binary>`

# Code Formatting

## Pre-requisites

Install required tools
- `sudo apt install clang-format-10`
- `pip install pre-commit`

Make sure to install the exact version, as different clang-format versions will format the code slightly differently even if the .clang-format config is the same.

## Run formatter manually

- Stage source code file in git
- `pre-commit run`

## Format entire codebase

Caution! Only format the entire codebase when there are no major pull requests open as formatting changes may introduce a lot of merge conflicts.

- `make clang-format`

## Run formatter on save

The following options need to be added to the local workspace `.vscode/settings.json`:

```json
  "editor.formatOnSave": true,
  "C_Cpp.formatting": "clangFormat"
```

These changes need to be performed manually by the individual developer as `.vscode` is on `.gitignore`.

By default, `clang-format` should use the existing `.clang-format` file of this repository which defines the layout
settings.

# Clang-tidy

Clang-tidy is an open source static analysis tool that can be configured with different rulesets in the .clang-tidy config file.

Prerequisite: Install clang-tidy-13
- `sudo apt install clang-tidy-12`

Execute clang-tidy via CMake / Make
- `make clang-tidy`

Caveats:
 - Note that currently there are error message because of compiler flags which are unknown to clang (but known to gcc and qcc).
   Those errors should however not influence the results.
 - Clang-tidy is only used for suggested changes, but is not mandatory. The SCA results from Astree always take precendence in case of confliect.

# Cppcheck

Cppcheck is an open source static analysis tool that checks for bugs and undefined behavior.

Prerequisite: Install cppcheck
- `sudo apt install cppcheck`

Execution:
- cppcheck is configured as pre-commit hook and automatically executed for changed files
- cppcheck can be invoked on the complete project with `./run_cppcheck.sh all`

# Using Compiler Sanitizer

Compiler sanitizer instrument the code during compilation and will detect and report various problems during binary execution.
Note: Compiler sanitizer are only supported for Linux builds

## Step 1: Compile with Sanitizer 

You can compile with sanitizer support by enabling different CMake options:
Note: Follow the steps decribed in `Run Unit Tests`, `Run Component Tests` or `Run Binary Tests` first.

  - `cmake -S . -B _build -DENABLE_SANITIZER_ASAN=ON`
  - `cmake -S . -B _build -DENABLE_SANITIZER_TSAN=ON`
  - `cmake -S . -B _build -DENABLE_SANITIZER_UBSAN=ON`

You can enable a sanitizer for unit tests, component tests or binary tests. 
TSAN and ASAN cannot be configured at the same time.

## Step 2: Qemu image without debug symbol stripping

After executing the `Install dependencies for image creation` step mentioned in `Software Test Instructions` chapter, open (_ut_tools|_ct_tools|_bt_tools)/system_variant_software_test/jspl.yaml and comment out the task with name "Strip binaries and create symbol files". 

## Step 3: Test binary deployment with sanitizer environment

The instrumented binaries require specific shared libraries to be available. Additionally, we need to configure the sanitizers with further settings, suppressions, etc.

When deploying the binaries to qemu in the step `Create image and assemble tests`, pass the `--sanitize` flag followed by `(address,thread, undefined)` to extend the test environment with additional environment variables for sanitzer execution.
Note: The sanitizer(s) you select for test execution must be the same that you selected in CMake when compiling the tests.

Examples:

- UT: `python3 tests/VRTE_UT/scripts/setup_image.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86 --sanitize address`
- SCT: `python3 tests/VRTE_SCT/scripts/setup_image.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86 --sanitize thread`
- BT: `python3 tests/VRTE_BT/scripts/setup_image.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86 --sanitize address`

Afterwards, execute test cases as usual.

## Known Issues

- Compilation of unit tests with undefined behavior sanitizer is not working, leading to `undefined reference to vtable` compiler errors
- Thread sanitizer for binary tests is not working
    - Instrumented TED plugins are not working with TED binary. Loading the plugins fails, leading to (almost) all tests failing
- Some unit tests and component tests are failing when compiled with address sanitizer, likely due to overwriting of system calls/new operator in the tests
- Unit test SharedMemory_UT is stuck when executing with address sanitizer

## Suppressions

In case of warnings coming from external libraries or false positives you may add a suppression to the respective sanitizer suppression file:

- Address sanitizer: `tools/debug/debug_apps/asan_suppresssions.txt`, see [format](https://clang.llvm.org/docs/AddressSanitizer.html#suppressing-errors-in-recompiled-code-ignorelist)
- Leak sanitizer (part of address sanitizer): `tools/debug/debug_apps/lsan_suppresssions.txt`, see [format](https://github.com/google/sanitizers/wiki/AddressSanitizerLeakSanitizer#suppressions)
- Thread sanitizer: `tools/debug/debug_apps/tsan_suppresssions.txt`, see [format](https://github.com/google/sanitizers/wiki/ThreadSanitizerSuppressions)
- Undefined behavior sanitizer: `tools/debug/debug_apps/ubsan_suppresssions.txt`, see [format](https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html#issue-suppression)

# Support
- Function cluster owner: Shady Mohamed
- Email ID of FC owner: shady.mohamed@de.bosch.com
- Email ID of PHM team: VRTESafetyTeam@bcn.bosch.com
