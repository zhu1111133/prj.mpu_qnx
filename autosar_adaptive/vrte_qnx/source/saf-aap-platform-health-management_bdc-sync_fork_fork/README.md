# Introduction
The Platform Health Management (PHM) is responsible to supervise the execution of applications, monitor their status
and accordingly notify the State Manager about the status or trigger a watchdog action in case there is no response
from State Manager.

# Documentation

Documentation (requirements, architecture, specification) is based on

* [process work instructions for VRTE](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/process-work-instructions?path=%2FREADME.md&_a=preview)

Building the documentation is possible via a Docker container or in a native environment directly on the host PC
(please refer to the documentation in the process work instructions). Dockerized build is preferred, as it does not
pollute the host system. The Docker container contains everything mandatory in an isolated environment.

Please follow the [Docs-As-Code in a Repo](https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki?pageId=18456&friendlyName=Integrate-Docs-As-Code-in-a-Repo#)
guide to install the sphinx-needs Docker image for documentation generation.

## Build

The documentation will be generated under `_doc`. Possible make targets:

* `make html`: Generates the HTML documentation (sphinx-build and doxygen) in `_doc/html`
* `make html.sphinx`: Only invokes the sphinx-build for HTML documentation (`_doc/html`)
* `make latex`: Generates the Latex documentation (sphinx-build and doxygen) in `_doc/latex`

These make targets can be invoked from within the running sphinx-needs Docker container.

Generation of the documentation via a terminal for Windows and Linux:

```console
# Following step needs to be performed once, so the dockeruser may write the generated artefacts to _doc
$ mkdir _doc
$ chmod 777 _doc # so that dockeruser has access from inside the docker container
$ conan install "vrte-process-bundle/[^x.0.0]@vrte-ci/stable" -u

# Docker image with a given version is fetched from cloudia registry
$ docker run --rm -it -v $(pwd)/vrte-docs-conf:/conf -v $(pwd):/sphinxneeds cloudia5customerdtr.azurecr.io/vrte-build-images/ubuntu2004-extended:2.11.0 bash
$ cd /sphinxneeds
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
- librb-phm.so
  - The shared library which should be linked to the PHM-monitored applications.
- Header files:
  - Supervised Entity
  - Mocks for Supervised Entity (testing purposes)
- FTL / DSL files:
  - Supervised Entity instance specifier support header generation
  - PHM flatbuffer schema generation

## Package : phm-recovery-lib
This package provides the following:
- librb-phm-recovery-notification.so 
  - The shared library which shall be linked to the State Management process
    to receive the recovery notifications from the PHM daemon.
- Header files:
  - Recovery Action
  - Mocks for Recovery Action (testing purposes)

## Package : phm-daemon
This package provides the following:
- rb-phmd 
  - This executable is called the PHM daemon and it is responsible for monitoring the health of the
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
- [Conan, CMake](https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/2365/Development-environment)
- Compiler used for Linux: gcc/g++
- Compiler used for QNX: qcc/q++
- [Install ara-dev](https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Infrastructure/ara-dev/latest/doc/userguide/installation.html#installation)
  **NOTE**: Version according to [requirements.txt](./requirements.txt)

## Usage of conan lockfile

`conan install [conanfile] -u [profile]` will use the most recent dependencies that satisfy the required package references.
In case of an incompatible update of dependent packages (that was done as a minor or bugfix release), the build will fail.
To make conan use a prior combination of dependencies, a lockfile can be provided for the `conan install` command.
The lockfile from a successful build can be downloaded from the pipeline artifacts _dep_metadata/<hash>/swe/<package>/.../<variant>/conan.lock

Usage Example:
  `conan install ./conanfile-daemon-bt.py --lockfile=_tmp/conan.lock`

where `--lockfile` points to the recipe specific lock file (conanfile-daemon-bt.py specific conan.lock) that was downloaded 
from the pipeline. No variant information needs to be provided if a lockfile is used.

## Run Software build with Conan via ara-dev

## Build Steps
  **NOTE:** ara-dev provides a convenient wrapper for managing dependencies using Conan.
1. Fetch the PHM sources from the repository.
   - `git clone https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management`
   - `cd saf-aap-platform-health-management`
2. Install system variant profiles and configure domain, variants, ...
   - **QNX:** `ara-dev setup --package phm-daemon -d VRTEonQNX -v prp_class1_qnx_qemu_x86 --install-variant-package -e [^2.0.0]@vrte-ci/stable`
   - **LINUX:** `ara-dev setup --package phm-daemon -d VRTEonLinux -v prp_class1_linux_qemu_x86 --install-variant-package -e [^2.0.0]@vrte-ci/stable`
  **Note**:
    - Domain, Variant and Version is optional.
      - Default Domain[-d]  : VRTEonQNX
      - Default variant[-v] : prp_class1_qnx_qemu_x86
      - Default version[-e] : [^2.0.0]@vrte-ci/stable
    - Package name is mandatory
      - Package name[--package]: phm-daemon or phm-lib or phm-recovery-lib
    - **For more info check `ara-dev setup --help`**
3. Conan lock (optional)
   - `ara-dev setup -l _tmp/conan_build.lock` (specific build conan.lock)
3. Install and build PHM package using the corresponding Conan file
   - `ara-dev build-software-binaries --install` (Do install for provided conanfiles from the PHM package configured via 
   [ara-dev-config.yml](./ara-dev-config.yaml))
4. To Software Re-Build
   - `ara-dev build-software-binaries`

 ## Run software/test build with CMake

 - Addition of special targets to only build/install certain parts is now possible
 - These can be invoked with:
    - _build> cmake --build . --target <target>
 - Different installation options are available for the software/test packages with cmake build
 - For example, to build a specific UT, it can be done as follows:
    - cmake --build _build/ --target PhmDaemon_UT

# Static Code Analysis instructions

## Pre-requisites
- [ara-dev installed](#pre-requisites)
- VsCode extension Task Explorer available

## Setup
- Setup astree license server
    ```shell
    $ export AI_LICENSE=rb-lic-astree.de.bosch.com@42424
    From astree version 23.10
    $ export AI_LICENSE_TLS=rb-lic-astree.de.bosch.com@42426
    ```
- Setup Converity license
  To request for a license (1 day needed), follow the instructions at this link at "For RB/ETAS colleagues" point
  [Install coverity wiki](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_wiki/wikis/VRTE-Infrastructure.wiki?pagePath=/COP%20CPP/How%252DTos/Coverity/Knowledge%20Coverity&anchor=1.-install-coverity). 
  Then do **not** proceed with the script mentioned below in the wiki.


## Execute ara-dev SCA as VsCode Task

- Copy .vscode/tasks.jsontmpl into user specific .vscode/task.json
- Run ara-dev SCA task for the entire project or for single files

![Alt text](docs/images/ReadMe_TaskExplorer.png)

- The results can be seen in VsCode 
- The reports are generated in the **_sca** directory in the project.

## Execute ara-dev SCA via command line 
- Refer to [How to run ara-dev SCA](https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Infrastructure/ara-dev/latest/doc/userguide/howtos/howto_run_sca.html#static-code-analysis)


## Detect unassessed warnings on command line
- This step is intended for local machine.
- Preparation: run script for getting extended sca report
- From root folder, run below command to get unassessed SCA warnings.
  - `python3 ./tests/saf_process_check/sca_check_local_machine.py`

# Verification of dsl changes within PHM repo

- Since release 3.2.0 of PHM, the PHM.ecucfgdsl is delivered as part of the phm-lib package.
- When changes are done to the PHM.ecucfgdsl file, then the dsl file shall be validated and expected results must be updated

## Run test validation script for dsl changes

  - conan install tests/studioartifacts/conanfile.py --update
  - source activate.sh
  - python3 -u tests/studioartifacts/dsls/test_dsl.py

  After the changes in actual vs. expected output have been analyzed, the python script shall be executed as

  - python3 -u tests/studioartifacts/dsls/test_dsl.py --overwrite 

  This will then overwrite the expected files with the actual output.

# Verification of Recovery Action Deployment Generator (Model2Model transformation)

The file `CommunicationDeployment.java` is used for generating explicit IPC deployment and grants for configured RecoveryAction usage.
To validate this generation, several test cases are maintained at `tests/phm_m2m`.
Tests can be executed locally using the following commands:

  - conan install tests/phm_m2m/conanfile.py --update
  - source activate.sh
  - python3 tests/phm_m2m/test_m2m.py -j $PWD/studioartifacts/ar-21-11/m2m/src/xaap/phm/CommunicationDeployment.java -a tests/phm_m2m/actual_test_output/ -e tests/phm_m2m/expected_test_output/ -c tests/phm_m2m/test_configuration

The command will execute the model transformation for all projects under `tests/phm_m2m/test_configuration` and store the output at `tests/phm_m2m/actual_test_output`. The test result is obtained by comparing the actual output against the `tests/phm_m2m/expected_test_output`.

For overwriting the expected test output with the actual test output, you can append `--overwrite` flag when executing `test_m2m.py`.
You can execute only a single test case by appending `-t <test case name>` to the text execution.

# Software Test Instructions

## Pre-requisites
- Consistent dependencies for software build are installed.
- Software build is finished.
- Python version >= 3.8 installed
- `pip install -r requirements.txt`

## Run Unit, Component or Binary Tests and generate Code Coverage via ara-dev
## Test Build Steps
- Build Software Build for Unit, Component or Binary Tests
  - `ara-dev setup --package phm-daemon --install-variant-package -e [^2.0.0]@vrte-ci/stable`
  - **QNX:** `ara-dev setup --package phm-daemon -d VRTEonQNX -v prp_class1_qnx_qemu_x86`
  - **Linux:** `ara-dev setup --package phm-daemon -d VRTEonLinux -v prp_class1_linux_qemu_x86`
  - **Conan lock** `ara-dev setup -l _tmp/conan_build.lock -r _tmp/test_runtime.lock` (specific build and ut/ct/bt runtime conan.lock)
  - SYNTAX: `ara-dev build-test-binaries --test-type <unit or component or binary> --install`
    - Example: `ara-dev build-test-binaries --test-type unit --install`
- Install dependencies for image creation, create image and assemble tests
  - SYNTAX: `ara-dev build-test-environment --test-type <unit or component or binary>`
    - Example: `ara-dev build-test-environment --test-type unit`
## Test Execution Steps
- Run all Tests
  - SYNTAX: `ara-dev run-tests --test-type <unit or component or binary>`
    - Example: `ara-dev run-tests --test-type unit`
- Run single Test (respective target must be running for UT and CT)
  - SYNTAX: `python3 tests/start_qemu.py <ut or ct>` (Only once, keep running in background)
    - Example: `python3 tests/start_qemu.py ut`
  - Run single UT Test
    - `ara-dev run-tests -t unit -- --ut=<unit test name without _UT>`
      - Example: `ara-dev run-tests --test-type unit -- --ut=Alive`
  - Run single CT Test
    - `ara-dev run-tests -t component -- --ct=<component test name without _CT>`
  - Run single BT Test
    - `ara-dev run-tests -t binary -- -k <test file or test method name>`
- Generate Code Coverage
  - `ara-dev cc run`
    **NOTE**: Code coverage shall be generated only for unit tests

## Run Package Test (phm-lib, phm-recovery-lib, phm-daemon)
- [Build the respective package](#build-steps) (phm-daemon or phm-lib or phm-recovery-lib)
- Export Package to local conan cache, e.g.
  - **QNX:**
    - `conan export-pkg -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality ./conanfile-daemon.py phm-daemon/1.0.0@user/test -f`
    - `conan export-pkg -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality ./conanfile-lib.py phm-lib/1.0.0@user/test -f`
    - `conan export-pkg -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality ./conanfile-recovery-lib.py phm-recovery-lib/1.0.0@user/test -f`
  - **Linux:**
    - `conan export-pkg -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality ./conanfile-daemon.py phm-daemon/1.0.0@user/test -f`
    - `conan export-pkg -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality ./conanfile-lib.py phm-lib/1.0.0@user/test -f`
    - `conan export-pkg -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality ./conanfile-recovery-lib.py phm-recovery-lib/1.0.0@user/test -f`
- Execute Conan Test
  - **QNX:**
    - `conan test tests/VRTE_PT/phm-daemon/conanfile.py phm-daemon/1.0.0@user/test -tbf=tests/VRTE_PT/phm-daemon/_build -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality`
    - `conan test tests/VRTE_PT/phm-lib/conanfile.py phm-lib/1.0.0@user/test -tbf=tests/VRTE_PT/phm-lib/_build -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality`
    - `conan test tests/VRTE_PT/phm-recovery-lib/conanfile.py phm-recovery-lib/1.0.0@user/test -tbf=tests/VRTE_PT/phm-recovery-lib/_build -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality`
  - **Linux:**
    - `conan test tests/VRTE_PT/phm-daemon/conanfile.py phm-daemon/1.0.0@user/test -tbf=tests/VRTE_PT/phm-daemon/_build -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality`
    - `conan test tests/VRTE_PT/phm-lib/conanfile.py phm-lib/1.0.0@user/test -tbf=tests/VRTE_PT/phm-lib/_build -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality`
    - `conan test tests/VRTE_PT/phm-recovery-lib/conanfile.py phm-recovery-lib/1.0.0@user/test -tbf=tests/VRTE_PT/phm-recovery-lib/_build -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality`

## Resource Measurement
For details about the measured resources, see tests/framework/docs/resource_monitor-arch.rst

### Run Stress Tests (Intended for local verification)
- [Build the Binary Test(phm-daemon) package](#test-build-steps)

- Optional: To enable graph plotting of the measurement results, you need to activate a virtualenv environment for python:
    - `python3 -m virtualenv venv && source venv/bin/activate && pip install -r requirements-top-level.txt`

- Execute Stress Test
  - Run ALL Tests
    - `pytest -c pytest_stress_test_bt.ini`
  - Run Single Test
    - `pytest -c pytest_stress_test_bt.ini -k test_stress_scenario1_idle`
- Results are stored under [data folder](./data)
  - [stress_test_bt_report.xml](./data/stress_test_bt_report.xml)
  - [stress_test_bt_report.html](./data/stress_test_bt_report.html)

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
    - {root_folder}/.vscode/settings.jsontmpl -> {root_folder}/.vscode/settings.json
    - {root_folder}/.vscode/launch.jsontmpl -> {root_folder}/.vscode/launch.json
    - {root_folder}/.vscode/tasks.jsontmpl -> {root_folder}/.vscode/tasks.json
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
- `sudo apt install clang-format-12`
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
