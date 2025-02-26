Development Environment
***********************

This section serves as guidance to (new) developers to set up the IDE and provide Best Practices for efficient development within PIPC.

**Note:** This section applies to PIPC development before introduction of the pipeline integration and might have to be adapted later.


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


**Further templates:**

There are some template files available to make your developer life easier. 
These files are in "vscode_templates" need to be copied to your ".vscode" folder
(create the directory, if it doesn't exist yet).


*cmake-kits.json:*

This file helps for seamless integration of CMake with custom toolchains and the CMake extensions of VSCode.

When running a QNX_* toolchain, make sure you start VSCode with QNX environment variables set, otherwise it won't work.

Example for a "vscode_start_qnx.sh" script:

'bash -c '. /${my_qnx_sdk}/qnxsdp-env.sh; /usr/share/code/code' &'

After having started VS Code with the QNX environment variables and placing cmake-kits.json into your .vscode folder,
you should be able to select the toolkit "QNX_x86_64_7_1" to build PIPC for QNX.


*tasks.json:*

Currently contains an example task for docu generation with a docker image and a task for running tests with CTest.
Shortcut for running tasks: CTRL+SHIFT+P -> "Tasks: Run Task".
Feel free to use it and extend it to your needs.


*settings.json:*

Contains all kinds of useful settings for configuring clangd, cmake, ctest, the most important PIPC build switches etc.


Docu
====

**Via Docker container:**

Get a sphinx docker container and run the docu build. For Linux an example command is given below.

```
mkdir -p _doc/doxygen && docker run --rm -it --user $(id -u) -v $(pwd):/sphinxneeds cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:2.2.0 doxygen Doxyfile && docker run --rm -it --user $(id -u) -v $(pwd):/sphinxneeds cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:2.2.0 sphinx-build -b html . _build_docs
```

**Locally:**

If you prefer to have everything up and running locally, here are the preparation steps you need to apply:

- pip3 install -r docs/requirements.txt
- sudo apt install doxygen
- sudo apt install default-jre-headless graphviz
- download plantuml.jar (https://plantuml.com/de/download) & copy it to /usr/share/plantuml/
- sudo apt install openjdk17-jre-headless (might be required, if you don't have a java runtime yet)

Try to build the documentation then by calling ./do_build.doc.sh. Pay attention to the console output;
there might still be some other component missing in your system, which you will need to install.


Build
=====

PIPC uses CMake for its build. It supports the default GCC compilers installed on your system as well as any custom toolchains.
As usual in CMake, target names are equal their binary names and tests follow certain naming patterns.

For example:

- UTs are suffixed with _UT, meaning the target for "test/VRTE_UT/loan" is called "loan_UT"
- BTs have one target per binary, but also a custom target to build all binaries of a test. The custom target for "tests/VRTE_BT/pub_sub" is "pub_sub_BT"

Note that you need at least CMake 3.20 to be able to build the repo, which you might not have yet when using Ubuntu 18.04::

    wget -O - https://apt.kitware.com/keys/kitware-archive-latest.asc 2>/dev/null | sudo apt-key add -
    sudo apt-add-repository 'deb https://apt.kitware.com/ubuntu/ bionic main'
    sudo apt-get update
    sudo apt install cmake

You also need to have the ACL libs available:

    sudo apt install acl-dev


Building with VS Code
---------------------

Building is straightforward via VS Code; Linux, QNX & a conan toolchain is supported via the GUI out of the box.
Simply select a toolchain kit (either one of those defined in cmake-kits.json or a GCC compiler installed in your system) and hit VS Code's build button.
Note that for conan you need to do a conan install before selecting the conan toolchain (see more info below in *Building with conan*).

VS Code also supports building single targets in the GUI, which is especially helpful if you are developing only a certain test or component.


Building via commandline
------------------------

If you prefer building entirely via command line, you can also do it by selecting the toolchain file
in the build command. Toolchain files are in the cmake folder for linux (e.g. linux.cmake), QNX_aarch64 (e.g. QNX_aarch_64_7_1.cmake) and QNX_x86_64 (e.g. QNX_x86_64_7_1.cmake).

You can build the project via commandline like this::

    mkdir build && cd build
    cmake .. -DCMAKE_TOOLCHAIN_FILE=../cmake/linux.cmake
    make


Building with conan
-------------------

If you like to build PIPC via conan (thus also the same way it is built on the VRTE pipeline),
you can follow the instructions in https://inside-docupedia.bosch.com/confluence/display/VRTE/User+Guide+-+Build+with+Conan+and+Cmake+on+developers+machine.

Note that some links in docupedia are outdated:

conan install . -pr:b=default -pr:h="../variant_config_sets_deploy/SystemVariants/PRP_Class_1_QEMU_QNX/VRTEonQNX/conan/build_tools_profile" -pr:h="../variant_config_sets_deploy/SystemVariants/PRP_Class_1_QEMU_QNX/VRTEonQNX/conan/domain_variant_profile" -u

conan install . -pr:b=default -pr:h="../variant_config_sets_deploy/SystemVariants/PRP_Class_1_QEMU_Linux/VRTEonLinux/conan/build_tools_profile" -pr:h="../variant_config_sets_deploy/SystemVariants/PRP_Class_1_QEMU_Linux/VRTEonLinux/conan/domain_variant_profile" -u

After having done a conan install, you can build the project in your preferred way:

- Using VS Code with the "conan" toolchain from cmake-kits.json
- Building via conan commandline with conan build .
- Building via CMake commandline with source activate.sh and then using CMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake.

Also, installing the images and building with conan automatically is possible by using the dedicated script, please check *do_build.sh* in the root directory.

Building parameters
-------------------

Check out cmake/config.cmake for the available build parameters.


Test
====

Testing with CTest
------------------

PIPC's CMake infrastructure provides an interface towards ctest. To get an overview about which tests are available, you can install
another VS Code extension called "CMake Test Explorer". It is not recommended to execute tests via the GUI though, as you only
see results after a test has finished. A frozen test is hard to identify and cannot be terminated via the GUI.
You can run tests by switching into the build folder and running ctest via the command "ctest -R ^<test_name> -V".
R stands for regex, so you can use common regex syntax to filter for tests. V stands for verbose output, which shows the test output in the console.


**Testing for Linux:**

Testing in Linux is quite straightforward. Tests consisting of single binaries can be executed via ctest or directly in VS Code with the run button,
they also support debugging in VS Code out of the box. Tests consisting of multiple binaries should be started via ctest. The binaries are executed concurrently
via a simple bash command.

Note that there is a caveat with frozen tests: When they are terminated manually, this usually leads to some test artifacts not being cleaned up properly.
This will lead to followup tests consequently failing! After terminating a test manually, make sure you apply the following steps afterward:

- Look for all test-related binaries in the task manager and kill them
- Go into /dev/shm and delete all files you see in there


Testing with Pytatoo (as in pipeline)
-------------------------------------

In order to test using the test-framework (a.k.a. pytatoo) provided by the test-automation-tooling focus team, some pre-requisites have to be met:

- Consistent dependencies for software build are installed.
- Software build is finished. (Either using conan or cmake. In case of cmake, make sure to execute "cmake --install . " too.)
- Python version >= 3.8 installed
- Pytatoo was installed via pip (see ``tests/common/pytatoo/requirements.txt`` and also https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-Infrastructure/test-automation-tooling/doc/userguide.html )

Also, installing the images and running with pytatoo automatically is possible by using the dedicated script, please check *do_run_tests.sh* in the root directory.

Binary Tests
~~~~~~~~~~~~

The principle for Binary test execution is the following:

1. A qemu image already containing all BTs (fetching them from "_bin" folder) is generated for the selected sys_variant
2. The qemu image is started using pytatoo 
3. The BTs are executed consecutively
4. After the BT execution, the test results are fetched into the "_test_reports/bt_results" folder

- Install dependencies for image creation

  - QNX: ``python3 tests/VRTE_BT/scripts/bt_setup.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_BT/scripts/bt_setup.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

- Create image containing all the tests

  - QNX: ``python3 tests/VRTE_BT/scripts/bt_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_BT/scripts/bt_setup.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

- Run all Binary Tests (start qemu image, run tests, fetch results)

  ``python3 -u tests/VRTE_BT/scripts/bt_run.py``


Component Tests
~~~~~~~~~~~~~~~

The principle for Component test execution is the following:

1. A qemu image already containing all CTs (fetching them from "_bin" folder) is generated for the selected sys_variant
2. The qemu image is started using pytatoo 
3. The CTs are executed consecutively
4. After the CT execution, the test results are fetched into the "_test_reports/ct_results" folder

- Install dependencies for image creation

  - QNX: ``python3 tests/VRTE_CT/scripts/ct_setup.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_CT/scripts/ct_setup.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

- Create image containing all the tests

  - QNX: ``python3 tests/VRTE_CT/scripts/ct_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_CT/scripts/ct_setup.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

- Run all Component Tests (start qemu image, run tests, fetch results)

  ``python3 -u tests/VRTE_CT/scripts/ct_run.py``


Unit Tests
~~~~~~~~~~

**Running all UTs**

The principle for Unit test execution is the following:

1. A qemu image already containing all UTs (fetching them from "_bin" folder) is generated for the selected sys_variant
2. The qemu image is started using pytatoo 
3. The UTs are started in batches for parallel execution
4. After the UT execution, the test results as well as the code-coverage report is fetched into the "_test_reports/_ut_reports" folder

- Install dependencies for image creation

  - QNX: ``python3 tests/VRTE_UT/scripts/ut_setup.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_UT/scripts/ut_setup.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

- Create image and fetch tests

  - QNX: ``python3 tests/VRTE_UT/scripts/ut_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_UT/scripts/ut_setup.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

- Run all Unit Tests (start qemu image, run tests, fetch results)

  ``python3 -u tests/VRTE_UT/scripts/ut_run.py``


**Developer Use Case: Running a single UT**
 
For developers it is more convenient to execute a single UT, instead of all UTs where each time the image would have to be re-generated.
Therefore the principle is slightly different:

1. A qemu image already containing all UTs (although not used) is generated for the selected sys_variant
2. The qemu image is started 
3. The single UT gets uploaded to the running image and executed.
4. During the UT execution, the gtest results are visible in the terminal
5. The test report and the code-coverage report for this single UT are downloaded to the "_test_reports" folder
6. This allows rapid re-run of tests without having to re-create the image over and over again.

- Install dependencies for image creation

  - QNX: ``python3 tests/VRTE_UT/scripts/ut_setup.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_UT/scripts/ut_setup.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

- Create image and fetch tests

  - QNX: ``python3 tests/VRTE_UT/scripts/ut_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_UT/scripts/ut_setup.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

- Run image, upload single test, run single test and fetch the result

  ``python3 -u tests/VRTE_UT/scripts/ut_run.py -t daemon``


Coverage
========

If UT execution was done with Pytatoo on QNX, the code-coverage report is automatically provided in _test_reports/codecoverage_reports


Testing with ara-dev
--------------------

Pre-requisites:

- Python requirements were installed with pip (``pip install -r requirements.txt``)
- Repo was built with ara-dev:

  - _ara-dev.cache file was generated with ``ara-dev setup`` (defaulted to QNX) or ``ara-dev setup -v prp_class1_linux_qemu_x86`` for Linux.
  - (PWI #62616) Set PIPC_ENABLE_COVERAGE_CTC to OFF in conanfile_base_pipc.py as a workaround.
  - ``ara-dev build-software-binaries --install`` for fetching conan requirements and build.

- Also, 2 scripts for SCA analysis (that work on both linux and qnx, using only astree, only coverity or both of them) are under SCA-scripts/ (in the root folder of the project),
  check the scripts to see their usage. It is recommended to run the SCA_setup_env.sh script before SCA_run_env.sh, to ensure the setup is done correctly on your system. Check 
  the script for further details.

Ara-dev uses the available pytatoo setup to create the test image and run the tests:

1. ``ara-dev build-test-environment -t unit`` installs the necessary dependencies for the image and creates it.
2. ``ara-dev run-tests -t unit`` runs the tests.

Note that the ``-t`` option is used to provide the type of the test that wants to be run and should be one of the following:

  - unit 
  - component
  - binary
