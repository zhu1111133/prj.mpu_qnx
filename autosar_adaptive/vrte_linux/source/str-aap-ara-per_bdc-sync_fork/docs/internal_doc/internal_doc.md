# Internal documentation

## Preamble

**This documentation is intended purely for the FC developers.<br/>
It shall not be part of any documentation that is delivered to the customer.**

This documentation describes the usage of tools, best practices and hints.<br/>
As VS Code is the editor of choice for DATA-team, the largest section deals with using it.<br/>
For reference the usage of tools without VS Code is also described.

## Folders & Filenames

### Naming of files/folders **OUTDATED - only for reference**

- Folder: lowercase with underscores
- Codefiles: lowercase with underscores
- Documentation files: lowercase with underscores
- PlantUML files: lowercase with underscores
- Test folder: pascal case (Naming according to class names)
- Test files: pascal case (Naming according to class names)
- Toolchain/Infrastructure files: Defined globally

- **Exception:** Files delivered from Autosar keep their case
- **Exception:** Tests have to be post-fixed with ```_UT```/```_SWQT```, as otherwise the automation does not work
- **Exception:** Uppercase is needed within ```tests``` folder, as otherwise the automation does not work

### Structure

This is derived from the new process

```
/
├── docs                              # public documentation
├── include                           # public headers (delivered to the customer)
├── source                            # sources and private headers
│   ├── component_a
│   │   ├── docs                      # detailed design (component level)
│   │   │   ├── readme.md
│   │   │   ├── other.md
│   │   │   ├── detail_design.puml
│   │   │   └── other_diagrams.puml
│   │   ├── my_comp1.cpp
│   │   ├── helper_class.cpp
│   │   └── my_private_header.hpp
│   ├── my_comp2
│   └── my_comp3
├── tests
│   ├── VRTE_BT                       # **Future** home of the qualification tests. Currently only for the test specifications
│   ├── VRTE_CT                       # Old component tests that have to be migrated **DO NOT USE FOR NEW TESTS**
│   ├── VRTE_SCT                      # Old system tests that have to be migrated **DO NOT USE FOR NEW TESTS**
|   |
│   ├── VRTE_UT                       # Unit Tests
│   │   ├── Descr_UT                  # Each UT goes into a separate folder
│   │   ├── MyClass1_UT               # UT for class MyClass1
│   │   ├── MyClass2_UT               # UT for class MyClass2
│   │   └── ...
│   ├── VRTE_SCT                      # software component tests (tests on component level = integration test)
│   │   ├── MyComp                    # Each SCT goes into a separate folder
│   │   └── ...
│   └── VRTE_QT                       # software qualification tests
│       ├── MyCoolSwqt_QT             # Each QT goes into a separate folder
│       └── ...
└── tools                             # tools/scripts needed only for this repository
```

## UT specification and implementation

### Best practices

- Use mocks from `include`-folder
- Create mocks for everybody in `include`-folder

- Set up the SW before the test case is started (Do not expect certain states, the order of the tests may vary)
- Clean up after each test case
  - Use `Mock::VerifyAndClearExpectations` to clear the EXPECT_CALLs
  - Delete the files that were created
  - Set the state of the SW back to the initial state

- Check the order of the EXPECT_CALLs by using `InSequence`

  ``` cpp
  {
      InSequence requireOrderedCallSequence;

      EXPECT_CALL(...);
      EXPECT_CALL(...);
      EXPECT_CALL(...);
  }
  ```

- Do not test too much in one test case as this renders the test unmaintainable
- Add comments to the test so it can be easily understood why things are done

## QT specification and implementation

### QT Migration from RQM to RST

Once a test in RQM is set to *retired* it must no longer be modified.

*Retired* means that the test specification was either migrated to RST or that it was decided to no longer maintain this test.
Please check if a test specification in RST exists and modify that.

### Work Instructions/Process definition

This chapter is a clarification of the official process. It defines the details of the process where the main process gives the FC-teams freedom.

In RST one test is specified with the need `test_spec`.

Each test specified in RST has to have an implementation (unless stated otherwise in the section **Test Execution**, no automated tests without implementation!).

Template for the QT test specification:

``` rst

.. test_spec:: <shortdescription/name>
   :id: TEST_ID
   :status: accepted
   :tests: TESTED_REQ_IDs
   :satisfied_by: TESTRESULT_ID

   **Test Design**

      <What does this test do and which methods are applied/used>


   **Test Details**

      #. <What is tested?>

         **Expected Result**

         <What is the expected outcome>


      #. <What is tested?>

         **Expected Result**

         <What is the expected outcome>


   or

      - <testscenario>

        <optional short description>

        #. <short description of the step>

           **Description**

              <What shall be done in this step>

           **Expected Result**

              <What is the expected outcome>


        #. <short description of the step>

           **Description**

              <What shall be done in this step>

           **Expected Result**

              <What is the expected outcome>


      - <testscenario>

        <optional short description>

        #. <short description of the step>

           **Description**

              <What shall be done in this step>

           **Expected Result**

              <What is the expected outcome>


   **Test Execution**

      <How to execute the test specification manually / run the automated test>

   or

      #. <short description of the step>

         **Description**

            <What shall be done in this step>

         **Expected Result**

            <What is the expected outcome>


      #. <short description of the step>

         **Description**

            <What shall be done in this step>

         **Expected Result**

            <What is the expected outcome>

```

The RST containing the test specification(s) shall be located in the same folder as the sources implementing it.<br />
The name of the RST shall be `testspec.rst.inc`<br />

If a manual test was specified, a folder named with the `<TEST_ID>` shall be created, that only contains the RST with the test specification.

Each test specification should be implemented as own binary, unless there are multiple small tests that can be grouped meaningful into one binary.<br />
Examples:

- The stream-status-bits (eof(), bad(), good(), fail()) could be grouped into one binary (eg. StreamStatus).
- OpenKeyValueStorage() and seek() shall not be grouped as they do not belong together and both are quite large.

If multiple tests are contained in one binary the respective test specifications shall be stored in one RST in the same folder containing implementation.

To be able to automatically link the test specifications and the test implementation (results), the following rules have to be followed.<br />
These apply for googletest only. If something else is used, it has to be checked how linking can be established.

- The `TestSuiteName`/`TestFixtureName` shall be the ID of the testcase
- The `TestName` shall be a descriptive name. If the `testpart` exists the `TestName` shall be prefixed with the `testpart`

## VS Code

This sections deals with VS-Code related topics.

### Highlights

- Syntax-Highlighting
- Code completion
- Automatic clang-format execution on save
- GIT integration: Directly commit/push/update from the IDE
- Compilation inside the IDE
- Warning/Error-Highlighting after compilation
- Docker integration:
  - Start and use vVC-Image to run tests inside a QNX-domain
  - relevant folders are already mapped into the QNX-domain, no more need to copy the files
- Connect to QNX (SSH) from inside the IDE
- PlantUML-Integration
- Supports Windows and Linux

### Download and Setup

- Get Visual Studio Code from <https://code.visualstudio.com/> and install it to your machine
- Install Docker (see [Docker Setup](#setup))
- Configure SSH to skip key-check for localhost (see [Get rid of "WARNING: REMOTE HOST IDENTIFICATION HAS CHANGED!"](#get-rid-of-warning-remote-host-identification-has-changed))
- Start VS Code and open your the root folder of the local GIT workspace with `Open Folder`
- Open the Extensions-View and install all Extensions that are in the group `Workspace recommendations` (Search for `@recommended`)
- Configure clang-format-plugin (Currently clang-format is not available via dependency-downloader, so we have to do some manual steps):
  - Download the binary for your system from this [repository](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/vrte-pre-commit-hooks?path=%2Fvrte_hooks%2Fdata), on Windows rename and add `.exe`, and store it outside the project directory (it will be used for all projects)
  - Configure VS Code to use the downloaded binary:
    - Open the configuration (`Ctrl-,`)
    - Search for `clang-format.executable`
    - For the `User`-config enter the path to the installed clang-format binary (from above).
      **Do not enter it into the `Workspace`-config, as this is the config that is stored with the project in AZURE/GIT**

### Working with VS Code

#### Prepared tasks for ara-per-Repository

There are multiple tasks prepared already to be able to work efficiently.<br/>
The tasks can either be accessed using the `Show all commands` shortcut (`Ctrl-Shift-P` -> `Tasks: Run Task`) or using the Task Explorer, that is visible on the Explorer-View (there on the left side, the last item)

The following tasks are currently available:

- `docker/vvc`
  - `0 Start Image: 1.4.8`: Start the docker Container
  - `1 Run Plain QNX`: Start a plain QNX domain inside the Docker container (Docker container has to be started before!)
  - `2 Bootstrap (Plain QNX)`: Prepare the "Plain QNX"-VM to run ara-per in it (eg. for QT) (executes `/tools/vvc_ws/docker-bootstrap`)

- `Build Software`: (executes `conan build .`)
- `Clean`: Clean up (executes `make clean` in `_build`)
- `Conan install (Linux config)`: Run docker install with the Linux config
- `Conan install (QNX config)`: Run docker install with the QNX config
- `DocAsCode/Generate HTML`: Run doxygen and Sphinx to generate the documentation (inside a docker container)
- `Run Astrée interactive`: Run Static Code Analysis tool in interactive mode (with GUI)

#### Connect to a running QNX-Docker

Once a QNX is running it is possible to connect to it by running `Ctrl-Shift-P` -> `SSHExtension: Open SSH Connection` -> `QNX-Docker`. An SSH connection will be opened.

Inside the QNX, various folders are mapped from the project-directory (all under `/shared/host/`).
For a list of mapped folders see [Make folders available in QNX](#make-folders-available-in-qnx)

#### PlantUML

An extension for PlantUML creation and visualisation is also integrated in VS Code.

More information about PlantUML can be found on the [PlantUML website](https://plantuml.com/).
The preferred extension for the files is `.puml`.

It is not recommended to use a PlantUML server outside Bosch organisation, thus currently PlantUML in Markdown cannot be rendered directly.

- Previewing a puml-file:
  - Right click in the diagram file and select `Preview Current Diagram`
  - `Ctrl-Shift-P` -> `PlantUML: Preview Current Diagram`
  - probably the shortcut `Alt-D` works, too

- Generating an image from a puml-file (image is created into `<workspaceRoot>/out`):
  - Right click in the diagram file and select `Export Current Diagram` -> select `png`
  - `Ctrl-Shift-P` -> `PlantUML: Export Current Diagram` -> select `png`

Content of a minimalistic puml-file:

```plantuml
@startuml diagramname
actor client
node app
database db

db -> app
app -> client
@enduml
```

## Other tools

This section describes the usage of tools without/outside/additionally to VS Code.<br/>

### Docker

This sections deals with Docker-related topics.

#### Setup

- Install Docker Desktop from https://www.docker.com/products/docker-desktop

#### Run it

- Run the vVC Docker image (see also [vVC Docker + QEMU Documentation](https://inside-docupedia.bosch.com/confluence/pages/viewpage.action?pageId=1064986396#vVCDocker+QEMUDocumentation-RunoneQNXdomain,connecttoitthroughSSH)) (replace `${workspaceRoot}` with the correct path!):<br/>
  `docker run --rm -it --name vvc_c_1 -v ${workspaceRoot}/vvc_ws:/shared/vvc -v ${workspaceRoot}/_build_qnx_x86_64:/shared/build_qnx --privileged -p 2210:2210 -p 8010:8010 -p 3500:3500 rb-dtr.de.bosch.com/one-sil/vvc:vcup-r20-10`

#### Make folders available in QNX

It is quite useful to map folders from the host into the running QNX to be able to eg. exchange data, or directly use the data stored in that folder without the need to copy.<br/>
This can be done as follows (as example the folder `_build_qnx_x86_64` is used):

- The folder to map has to exist
- The configuration for vVC is stored in `tools/vvc_ws`
- Add to the docker-run command the following:<br/>
  `-v ${workspaceRoot}/_build_qnx_x86_64:/shared/build_qnx`<br/>
  This maps the folder `_build_qnx_x86_64` into the docker container (location `/shared/build_qnx`)<br/>
  <br/>
  Full command (already two folders are mapped):<br/>
  `docker run --rm -it --name vvc_c_1` **`-v ${workspaceRoot}/vvc_ws:/shared/vvc -v ${workspaceRoot}/_build_qnx_x86_64:/shared/build_qnx`** `--privileged -p 2210:2210 -p 8010:8010 -p 3500:3500 rb-dtr.de.bosch.com/one-sil/vvc:vcup-r20-10`
- Extend the vVC config to map the folder from the container to QNX.<br/>
  Edit the file `/shared/vvc/vvc_configurations/${select_image_to_use}.cfg` (Replace `${select_image_to_use}` with the desired config)<br/>
  Add in the section `"shared_dirs"` the following (replace `<path_in_the_container>` and `<path_in_qnx>`):<br/>

  ``` json
    {
        "container_src": "<path_in_the_container>",
        "remote_dist": "<path_in_qnx>"
    },
  ```

  For the `_build_qnx_x86_64` it looks like:<br/>

  ``` json
    {
        "container_src": "/shared/build",
        "remote_dist": "/shared/host/build"
    },
  ```

- After the next start of the container and QNX the folder will be visible in QNX.

Currently the following folders are already available:

- `${workspaceRoot}/_build_qnx_x86_64` -> `/shared/host/build`
- `${workspaceRoot}/_bin_qnx_x86_64` -> `/shared/host/bin`
- `${workspaceRoot}/tools/vvc_ws/shared_files` -> `/shared/host/shared_files`

#### Copy needed data to QNX ('Bootstrap')

To be able to test the developed software the environment has to be set up correctly.
This process is described in detail in a separate [documentation](tools/vvc_ws/README.md)

### SSH

#### Get rid of "WARNING: REMOTE HOST IDENTIFICATION HAS CHANGED!"

Add the following line to the SSH config (Windows: `%USERPROFILE%\.ssh\config`; Linux: `~/.ssh/config`)

```
NoHostAuthenticationForLocalhost yes
```

## Build infrastructure - no longer valid for CONAN infrastructure! -

### Compile for other release branch

Example for vcup-r21-01.02

``` batch
set VRTE_DEPENDENCY_VERSION=vcup-r21-01.02
set PIPELINETOOLS_BASELINE_BRANCH_NAME=release/vcup-r21-01.02

do_checkout_dependencies.bat
```

### Compile Crosscutting Feature branch

``` batch
set IS_CROSSCUTTING_VIRTUAL_FEATURE=true
set VRTE_DEPENDENCY_VERSION=<branchname>
:: eg: set VRTE_DEPENDENCY_VERSION=F_ARA_PER_AR1911

do_checkout_dependencies.bat
```

### HACK only: Set branch on Jenkins to a certain dependency

Example for vcup-r21-01.02

``` Jenkinsfile
environment {
    [...]
    VRTE_DEPENDENCY_VERSION = 'vcup-r21-01.02'
    PIPELINETOOLS_BASELINE_BRANCH_NAME = 'release/vcup-r21-01.02'
}
```

### How to run QTs on local machine

QTs Automation in Jenkins is building a QEMU image, which contains:
- test binaries 
- configuration files 
- automation script(s) 

With following steps the same image can be run on local machine using the VVC docker image.

1. Download QEMU Image from Jenkins workspace:
`_emulated_test_ws/qnx_emu/qnx_emu_img.zip`

2. Extract (and rename) image to:
`tools\vvc_ws\str_qnx_vm_x86_64-qemu.img`

3. Comment out creation of the QEMU image in `tools\vvc_ws\docker-str-run.bat`
```
:: test_package_preparation.sh
:: make-qnx-image.bat
```

4. Go to the repository root and start
`tools\vvc_ws\docker-str-run.bat`

5. Optionally you can run selected QTs/CTs manually from the shell
```
/tmp/qnx_test.sh str 1 EQU *
/tmp/qnx_test.sh str 1 EQU fs_functionality_QT
/tmp/qnx_test.sh str 2 NEQ fs_functionality_QT
```
