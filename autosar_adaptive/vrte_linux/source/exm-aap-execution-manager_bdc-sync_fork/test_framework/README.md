# Introduction
Test Framework provides a build and execution environment for software testing.
It defines the guidelines to create tests, test folder heirarchies, result logging and reporting mechanism.
User shall follow this document when create and maintain tests.
# Requirements towards tests / test framework
We all should ask ourselves a question: how to write good a tests? What needs to be done in order to develop a good test? Bellow we have set of rules that should help answering those questions.



## Isolation
Each test should be independent from other tests and should have own ExM configuration.



### What this mean to you:
* ExM configuration needed by test should be provided as a part of the test.
* If your test needs special environment setup then you are responsible for setting it up and cleaning it later.
* You should not rely on that other tests will be run before your test
* If your test needs external input then this should be provided inside test.
### What this mean for framework:



* All tests should be build in a separate folders.
* All test shall have private build of the ExM based on the configuration provided by test.
* All tests shall be run in separation.
  * This include file system (so files produced by one, do not pollute another test).
  * Target machine shall be reset between tests.



## Test should have a clear result
Each test should **PASS** or **FAIL**, there is no other option!!! To support developers and achieve some level of standardization we are providing common test framework.



### What this mean to you:
* Each executable of the test is considered as a separate entity.
  * This mean that each executable shall provide it's own result.
* Use set of provided macros to perform condition testing.
  * Please note that the **if** statement is not connected to the framework and will not provide desired results!
* Test needs to call **TEST_START** and pass the test name, so later **TEST_PASSED** and **TEST_FAILED** can reuse it.
  * Test name shall be less than 250 characters (including NULL character).
* **TEST_PASS** shall be called exactly once per executable.
  * If this doesn't happen, then the test will fail.
  * Note: it may be possible that a test implements several executable instances to be started from the same executable. In this case, it's up to you to make sure `TEST_PASS` will be called exactly once.
* **TEST_FAILED** should be used whenever execution path wander where it should not (i.e. if (this_should_never_happen) {TEST_FAILED("We should never end up here.");})



### What this mean for framework:
* Each executable of the tests shall be considered as a separate entity.
  * Each executable is expected to provide result.
  * If there is no result from an executable **FAIL** shall be assumed.
* Test can only pass if there is no failed ASSERTS and exactly one RESULT=PASS and exactly zero RESULT=FAIL per each executable.
* The following macros shall be provided:
  * **TEST_START** - will take test name as param and save it.
  * The minimum supported test name length shall be 250 characters (including NULL character).
  * **TEST_PASSED** - will check if test really passed and if so then it will print this information alongside test name.
  *  **TEST_FAILED** - will mark test as failed (even if all asserts are OK) and it will print this information alongside test name.
* Set of common assert macros should be provided.



## Automation
All tests shall be easy to run and easy to run in an automated way.



### What this mean to you:
* You should follow the supported test folder structure. Currently it is as follow:
```
test
|-- common (test support folder --> should contain code that is common across tests, e.g. stubs)
|   |-- test_stubs.cpp
|   `-- test_stubs.hpp
|-- test_type_1
|   |-- test_name_1
|   |-- test_name_2
|   `-- test_name_3
`-- test_type_2
    |-- test_name_1
    |-- test_name_2
    `-- test_name_3
```
You should reuse build system configuration
* Currently is boils down to have the following line inside your CMakeLists.txt file for test_type (i.e. when creating new type of tests):
```
# Include test type settup in test/test_type folder
include(${CMAKE_CURRENT_SOURCE_DIR}/../../CMakeLists.txt)
```
* The following line should be inside your CMakelists file for test_name (i.e. when creating new test):
```
# Include test name settup in test/test_type/test_name folder
include(${CMAKE_CURRENT_SOURCE_DIR}/../CMakeLists.txt)
```



### What this mean for framework:
* A common folder for reusable code shall be supported.
* Each test is required to have name.
* Each test is required to have type.
* Default build system (CMake) setup shall be provided.



## Logging
Test output and test results shall be easily collectable.



### What this mean to you:
* You should use test framework provided for you
  * See `test_support.hpp` to check what is supported.



### What this mean for framework:
* Output of the build process shall be logged.
* Output of the run process shall be logged.



## Virtual and HW targets
It should be possible to deploy a test on the multitude of targets (including virtual ones).



### What this mean to you:
* If your test needs to know where it's running, then this should be figured out in a standard way.
  * `not yet supported`, so this feature shall be requested.
* Test should be build in a way that it will pass on all targets!



### What this mean for framework:
* Each target should be build in a separate folder.
* Building the test should be a separate activity.
  * This should simplify cross building.
* Build process should have separate result.
* Running the test should be a separate activity.
  * This should simplify multi target deployment.
* Run process should have separate result.



## Additional requirements on test developer
Test framework will not automagically solve everything for you. Bellow is set of the rules that you need to follow in order to develop a good test:

* It is the coder responsibility to make sure that all threads are joined and main function exited in a clean manner.
* It is the coder responsibility to make sure that **TEST_PASSED** will be called once all threads are joined.
* If the test do not finish / exit till timeout it will be simply killed.
    * Please note that this can be completely valid scenario, but it is then the programmer responsibility to make surer that **TEST_PASSED** will be called before timeout.
    * If not then test will be counted as failed.
* Forking in test is not supported, i.e. if test fork then it is the coder responsibility to make sure that exactly one **TEST_PASSED** (with correct executable name) invocation will happen.
* `exec` is not supported and if done then it is the coder responsibility that test pass requirements will be fulfilled.
* All test printing will be thread safe, so there will be no broken lines.
    * This may have timing consequences so coder should be aware about this.
* It's a valid test scenario to register and (not to) start several executable instances. If you decide to build your test like this, please consider following things:
    * The framework will take care of the proof of execution for each executable, but not for each executable instance. It is up to you to implement the proof of (non) execution for each executable instance. This can be done e.g. with files created/removed and check of their existence/non-existence after a certain amount of time.
        * *Note*: remember that `TEST_PASS()` must be called exactly once for a given executable. Your implementation must take care about that if you have several instance of an executable started.
    * Each started process will need to know what its starting source (aka instance name) is, in order to differentiate which test case should be executed. This can be done in the following way:
        * Pass argument with different value to each executable instance
        * Pass environment variable with different value to each executable instance
        * Keep the test code common and create several different executable (using Cmake), see example below.
```
add_executable (simple_app_1 simple_app.cpp)
add_executable (simple_app_2 simple_app.cpp)
add_executable (simple_app_3 simple_app.cpp)
```


## Additional requirements on the test framework
In order to make a test developer live easier the test framework should support the following features:

* ASSERTs can appear concurrently inside threads.
* If the test do not finish / exit till timeout it shall be killed.
* All test printing shall be thread safe, so there will be no broken lines
* Test framework shall support the `clean`, `build` and `run` operation.
* Test framework shall support execution of a single operation only.
* By default `build` and `run` shall be executed.
* Test framework shall support test name and test type filtering.
  * Developers shall not be forced to build all the tests that exist if not needed.
* By default test framework shall attempt to build and run all existing tests.
* Collection of results shall be possible.
# Implementation description
We assume that our framework will be used by many different software components, thus we have modular implementation. It's done this way so common parts can be implemented and maintained separately, which means burden on developers can be minimized. For example a roll-out of a new version can be done in a single operation to all components, this should allow to keep all of them on the same version of the test framework. Currently we have following modules:
## Test support library
This is a collection of C files that implements set of the asserts and macros described above. It is conveniently compiled in to a library, so all you need to do (in order to use it) is link to it.
## Common test framework
The common part is implemented by `do_tests.sh` script. This script is part of the framework and is not intended to be run on its own. Please note that this script is not fully complete if the following dependencies are not injected:
1. component_name  --> it is a name of the component for which we will do the testing
    - this should have form of a string
    - used by show_help function
    - e.g. `component_name='ExM'`
2. test_dep_names  --> list of the dependencies that component tests have
    - this should have form of an array
    - used by test_builder function
    - e.g. `test_dep_names=(exmd)`
3. test_dep_build_instr  --> instructions on how to configure build system for dependencies from previous point, so later framework could simply call `make && make install`
    - this should have form of an array
    - please note that the test_dep_names and test_dep_build_instr shall have the same length
    - used by test_builder function
    - e.g. `test_dep_build_instr=('cmake -DTARGET=LINUX $current_folder')`
    - hint: use single quotes here to prevent premature parameter expansion
        - please note that only single level of expansion is provided by default
        - if you need more then this needs to be done by hand e.g. ``test_dep_build_instr=('cmake -DTARGET=LINUX $current_folder')``
        - hint: due to the complicated nature of the script the `$PWD` may change its value during script execution please use `$current_folder` instead
4. test_build_instr  --> instructions on how to configure build system for the test itself, so later framework could simply call `make && make install`
    - this should have form of a string
    - used by test_builder function
    - e.g. `test_build_instr='cmake -DEM_LIB=$bin_dir $current_folder/test/$test_type/$test_name'`
    - hint: hints from previous point apply here too
5. test_run_instr  --> instructions on how to run the test itself
    - this should have form of a string
    - used by target_runner function
    - e.g. `test_run_instr='./exmd'`
6. test_framework_path  --> path to the folder where test framework resides
    - this should have form of a string
    - used by script to call subscripts
    - e.g. `test_framework_path="$PWD/test_framework"`
7. adjust_test_instructions  --> if defined this function should adjust the definition of the following dependencies (based on \$test_type and/or \$test_name): `test_dep_names`, `test_dep_build_instr`, `test_build_instr` and `test_run_instr`
    - this should be a function
    - if defined it will be called by the script before the test_builder and the test_runner functions
    - please note that even when this function is defined script will still expect reasonable default values of the dependencies mentioned above this is done for two reasons:
        1. definition of this function is optional
        2. to allow basic sanity checks
    - hint: use the following instructions to:
        - copy an array --> `test_dep_names=("${std_test_dep_names[@]}")`
        - copy a string --> `test_build_instr=$std_test_build_instr`

This information shall be injected by the component specific test script.
## Component specific part
Each component that wants to use test framework should create it's own script. Here it should populate all the dependencies described above, then source the common part (i.e. `. test_framework/do_tests.sh`, please note the leading dot).
# Reference Code
* Reference code is available here: `exm/test/demo/app_startup`



