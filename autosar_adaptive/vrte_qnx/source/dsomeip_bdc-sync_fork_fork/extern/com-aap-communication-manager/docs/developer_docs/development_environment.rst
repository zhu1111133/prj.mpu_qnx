Development Environment
***********************

This section serves as guidance to (new) developers to set up the IDE and provide Best Practices for efficient development within COM-MGR.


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

Communication-manager uses conan for its build.
Building with conan works the way it is described in the VRTE documentation (https://inside-docupedia.bosch.com/confluence/display/VRTE/User+Guide+-+Build+with+Conan+and+Cmake+on+developers+machine).


Building with VS Code
---------------------

Building is straightforward via VS Code; a conan toolchain is supported via the GUI out of the box.
Simply select the conan toolchain kit and hit VS Code's build button.
Note that you need to do a conan install and then select the conan toolchain in the GUI (see more info below in *Building with conan*).

VS Code also supports building single targets in the GUI, which is especially helpful if you are developing only a certain test or component.


Building with conan
-------------------

If you like to build Communication-manager via conan (thus also the same way it is built on the VRTE pipeline),
you can follow the instructions in https://inside-docupedia.bosch.com/confluence/display/VRTE/User+Guide+-+Build+with+Conan+and+Cmake+on+developers+machine.

Update COM submodules:
- ``git submodule update --init --recursive``

To configure conan in order to get another version of sys_variant_profile:
``conan config install https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/conan-config --type git --args "-b develop-vrte"``

Install sys variant profile in the com folder:
- ``conan install "system_variant_profiles/[^2.0.0]@vrte-ci/stable" -u``

Call conan install with wanted profile (and testing_mode):

- QNX on x86 and want to test with vvc (default):
  - ``conan install conanfile.py -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality``

- Linux:
  - ``conan install conanfile.py -u -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality``

Trigger the build:
- ``conan build .``

Also, installing the images and building with conan automatically is possible by using the dedicated script, please check *do_build.sh* in the root directory.

Setup vrte_fs cache
-------------------

- Create cache dir: mkdir -p /home/$USER/.vrte_fs_cache
- Set rights to dir: chmod 777 /home/$USER/.vrte_fs_cache
- Set env variable: export VRTE_FS_CACHE_DIR=/home/$USER/.vrte_fs_cache
- Start building. The cache will take effect from the second build.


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
- Setup azure credentials, see https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-Infrastructure/test-automation-tooling/doc/userguide.html. DON'T install pytatoo!
- Install a specific version of pytatoo:
  - ``pip3 install -r requirements.txt``

Also, installing the images and running with pytatoo automatically is possible by using the dedicated script, please check *do_run_tests.sh* in the root directory.

Unit Tests
~~~~~~~~~~

**Running all Unit Tests**

The principle for Unit test execution is the following:

1. A qemu image already containing all UTs (fetching them from "_bin" folder) is generated for the selected sys_variant
2. The qemu image is started using pytatoo 
3. The UTs are started in batches for parallel execution
4. After the UT execution, the test results as well as the code-coverage report is fetched into the "_test_reports" folder

1. Install dependencies for image creation

  - QNX: ``python3 tests/VRTE_UT/scripts/ut_setup.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_UT/scripts/ut_setup.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

2. Create image and fetch tests

  - QNX: ``python3 tests/VRTE_UT/scripts/ut_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_UT/scripts/ut_setup.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

3. Run all Unit Tests (start qemu image, run tests, fetch results)

  ``python3 -u tests/VRTE_UT/scripts/ut_run.py``


**Developer Use Case: Running a single UT**
 
For developers it is more convenient to execute a single UT, instead of all UTs where each time the image would have to be re-generated.
Therefore the principle is slightly different:

1. After the image was started, the single UT gets uploaded to the running image and executed.
2. During the UT execution, the gtest results are visible in the terminal
3. The test report and the code-coverage report for this single UT are downloaded to the "_test_reports" folder
4. This allows rapid re-run of tests without having to re-create the image over and over again.

- Installation of dependencies and the image creation steps itself are the same as for executing all UTs
- Upload test and run test e.g. for Binding_UT:

  ``python3 -u tests/VRTE_UT/scripts/ut_run.py -t Binding``


Component Tests
~~~~~~~~~~~~~~~

1. Install dependencies and tooling for image creation

  - QNX: ``python3 tests/VRTE_CT/scripts/ct_setup.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_CT/scripts/ct_setup.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

2. Create images and assemble tests

  - QNX: ``python3 tests/VRTE_CT/scripts/ct_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_CT/scripts/ct_setup.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

3. Run all Component Tests

  ``python3 -u tests/VRTE_CT/scripts/ct_run.py``


Binary Tests
~~~~~~~~~~~~

1. Install dependencies and tooling for image creation

  - QNX: ``python3 tests/VRTE_BT/scripts/bt_setup.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_BT/scripts/bt_setup.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

2. Create images and assemble tests

  - QNX: ``python3 tests/VRTE_BT/scripts/bt_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
  - Linux: ``python3 tests/VRTE_BT/scripts/bt_setup.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``

3. Install the scapy image, provided by the jspl team
    - ``./dev/bt/build/bt_install_scapy_image.sh`` (only needed once)
4. (Optional) source activate.sh. This is only needed to print core dump information at the end of the test
5. Run all Binary Tests (Integration Tests)

  ``python3 -u tests/VRTE_BT/scripts/bt_run.py``

If only specific tests shall be executed, add the name of the pytest function with ``-t``

  ``python3 -u tests/VRTE_BT/scripts/bt_run.py -t test_run_BT_IPC``


Benchmark Tests
~~~~~~~~~~~~~~~

1. Install dependencies and tooling for image creation
    - **QNX:** ``python3 tests/BMs/scripts/bm_setup.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
    - **Linux:** ``python3 tests/BMs/scripts/bm_setup.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``
2. Create images and assemble tests
    - **QNX:** ``python3 tests/BMs/scripts/bm_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
    - **Linux:** ``python3 tests/BMs/scripts/bm_setup.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86``
3. Run all Benchmarks by triggering pytest to run all tests at the test path, specified in the ini file
    - ``pytest -c pytest_bm.ini``

If only specific tests shall be executed, add the path of the test file
  - ``pytest -c pytest_bm.ini tests/BMs/pytatoo/test_BM_IPC.py`` --- for IPC tests
  - The tests to execute are specified as pytest parameters within the respective test files


Heap Measurement examples
~~~~~~~~~~~~~~~~~~~~~~~~~

To verify that no heap allocations happen after initialization, a couple of "heap free examples" were developed under tests/examples_heap_free.
In order to build them, the cMake variable COM_BUILD_HEAP_FREE_EXAMPLES must be set to ON in the top level CMakeLists.txt.
By default it is set to OFF, as the heap measurement tool requires building without any optimization, which should not be the default case.
**Please note that the heap measurement tool currently only supports QNX.**

To setup and execute the examples and to get the heap measurement results, the usual pytatoo test approach can be taken:

1. Install dependencies and tooling for image creation
    - ``python3 tests/examples_heap_free/scripts/examples_heap_free_setup.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
2. Create images and assemble tests
    - ``python3 tests/examples_heap_free/scripts/examples_heap_free_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86``
3. Run all examples
    - ``python3 -u tests/examples_heap_free/scripts/examples_heap_free_run.py``

You will see the measurement results in ``_test_reports/_examples_heap_free_reports``.
For each application, there will be three log files:

  - ``<application_name>_heap.log`` - The raw logs, straight from the heap measurement tool
  - ``<application_name>_heap_filtered.log`` - Logs filtered for duplicates (same Method call)
  - ``<application_name>_heap_filtered_converted.log`` - Filtered logs which were converted into a more human readable form

Current limitation of the heap trace tool: if there is already a log file with the same name, then there will be a counter added as postfix at the end.
However, that counter is a single digit counter, so just from 0-9. This means that if there are many examples run with the same application/binary name, 
you might run into missing reports. So for example for the arapipcd, there would be the files arapipcd_heap.log, arapipc_heap.log0, ..., arapipcd_heap.log9.
Additional logs for that same application will not be created.

Also for the filtered and converted logs, the file name will look slightly different:
  - ``<application_name>_heap.log<counter>_filtered.log`` - Logs filtered for duplicates (same Method call)
  - ``<application_name>_heap.log<counter>_filtered_converted.log`` - Filtered logs which were converted into a more human readable form


Running tests natively
----------------------

You can use a specifically prepared conan toolchain file to run and debug the COM UTs natively:

- Install your dependencies with conan the same way you would be when working with yocto linux
- Select the cmake toolchain 'conan native (UTs only)'

You can then build, run & debug the UT targets natively on your machine.
Note that this feature is experimental, so you might encounter issues you don't face when using pytatoo.
For example, you might have to install gtest natively on your linux machine.
Also S2SLib_UT doesn't work yet, the test needs more refactoring for proper separation from the E2E component.


Coverage
========

If UT execution was done with Pytatoo, the code-coverage report is automatically provided in _test_reports/codecoverage_reports*


ara-dev
=======

ara-dev is a python package which shall centralize all the common development tasks in the future.
It is a tool that acts as an interface for the CI pipeline and the local user to build binaries, tests and test environment, 
to execute tests and to collect and post-process test results as well as the software builds.


Installation
------------

ara-dev is specified in the requirements.txt file. Therefore it can be installed with ``pip3 install -r requirements.txt``.

Pre-requisite: pip3 is setup to search in the PyPI mirror.
Recommended way: Add the index-url and extra-index-url in a pip.conf file.

.. code-block::
    :caption: ~/.config/pip/pip.conf
    :linenos:

    [global]
    index-url=https://<nt username>:<token>@pkgs.dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_packaging/python/pypi/simple/
    extra-index-url=https://<nt username>:<token>@pkgs.dev.azure.com/bosch-denso-common/_packaging/python-common/pypi/simple/

Usage
-----

How to use ara-dev, see the `ara-dev documentation <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Infrastructure/ara-dev/develop-vrte/index.html>`_

Also, 2 scripts for SCA analysis (that work on both linux and qnx, using only astree, only coverity or both of them) are under SCA-scripts/ (in the root folder of the project),
check the scripts to see their usage. It is recommended to run the SCA_setup_env.sh script before SCA_run_env.sh, to ensure the setup is done correctly on your system. Check 
the script for further details.
