# **Qualification Manual**

This document describes the steps which needs to be done in order to perform the qualification of GoogleTest Baremetal. 

## Add/change requirements

Check the requirements in the [csv file](requirements_specification/requirements_gtest_validation.csv) if they are still complete and valid.
If you did not change the features/source code of [GoogleTest Baremetal](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse) that is most likely the case.
In case the requirements are still the same, you can skip the requirements review.
Otherwise add the requirements and review according to this checklist:
- Do all requirements have a unique ID?
- Is the status of all requirements set to the correct state (e.g., "in progress", "not applicable", ready to review" or "done")?
- Do all requirements have a reviewer?


## Add/change test specifications / implementations
If you changed the test specifications / implementations you need to perform a review according to the follow checklist tables, otherwise you can skip this part.
- Is every test case linked to its corresponding requirement?
- Is every test case suitable to verify its corresponding requirement?
- Is it clear which part of the requirement is verified with this test case?
- Is every requirement verified by sum of all test cases linked to that requirement?
- Are the assumptions, test pre-condition, test goal, test steps, expected results clearly defined in every test case?
- Are suitable test design techniques (e.g., Equivalence Partitioning, Boundary Value Analysis) used for the test design / test implementation?
- Is bidirectional traceability established between test specification and test implementation?
- Is the test implementation consistent and complete with/to the test case?
- Is the test name and test suite consistent with the requirement?

## Test execution

The qualification tests could be run through a set of bat files stored in [scripts](../scripts) folder.

Follow the steps mentioned in [scripts/readme.md](../scripts/README.md) to run the test.

Each bat file in the scripts folder will call its corresponding cmake to setup the environment according its corresponding configuration and run the qualification test cases.

Build flags are defined in config files, for detailed information, follow the instruction in [cfg/readme.md](../cfg/readme.md).

Note: It must be ensured, that the correct version of GoogleTest Baremetal source code is built and that the compiler flags are identically to the ones which are used in the project. 

Tools which were used during tool qualification process are reported in `build_and_execution_log.txt` inside the `build` folder. It is recommended to use the same for development.

## Qualification Steps

This chapter lists all relevant steps which needs to be performed in order to qualify a configuration. The qualification must be repeated in following cases:
- Adding a new configuration
- Change of an existing configuration
- Change of the compiler version
- Changes in GoogleTest Baremetal sources 
- Changes on validation tests

### Goal
At the end of the process a Qualification Report which approves validity of the configuration must exist.

### Preparation
The following files have to be created:
- Batch script to build and run the validation tests, see [scripts folder](./../scripts).
- cmake files (config, toolchain, definitions), see [cmake folder](./../cmake) and [cfg folder](./../cfg).

Naming of the batch script and its relating cmake files should be unique and distinguishable. The existing naming is distinguished by compiler name, its version, and its processor type (optional) (e.g., ARMClang6.6.2_A53.bat).

In case, you want to inherit the existing configuration, you can clone the existing batch script and its corresponding cmake files and adapt according to your need.

Now the tests and qualification tests can be built with the compiler and the corresponding configuration.

### Validation
To validate the configuration, following files must be created:
- Build log (e.g., use tee) for cmake build use [ARMClang6.6.2_R5.bat as template](./../scripts/ARMClang6.6.2_R5.bat)
- Log of the test results (from simulation or stdout) 
- Store both in the corresponding folder in results_archive (named `build_and_execution_log.txt` and `qualification_test_result.txt`)
- Copy the libraries from build folder to the results folder (`libgtest.a`, `libgmock.a`, `libgmock_main.a`, `libgtest_main.a`)

In case of a new googletest_baremetal version or new/changed validation tests are made, a new [master-config_testlist.txt](./../source/test/master-config_testlist.txt) file must be created as follows:
- List all test cases inside the [test implementation source files](./../source/src) 
- Store the above list of test cases inside [master-config_testlist.txt](./../source/test/master-config_testlist.txt).

The test ID contains the suffix "P" (Passed) or "F" (Failed) or "S"(Skipped) to indicate the expected result of the test (for disabled test cases, see next chapter).

### Documentation
Compare the results (`qualification_test_result.txt`) against the [master-config_testlist.txt](./../source/test/master-config_testlist.txt) to find all deviations.
Document these deviations and test counts as "qualification_report.md" by using this [template file](./template/qualification_report.md).
To identify deviations, the comparing information is extracted from the above files as follows:
#### master-config_testlist.txt

- Total # of test cases: count all the test cases mentioned in the file
- Total # of **passed** test cases: count all the test cases with suffix "P" mentioned in the file (e.g., MockMethodTest.002P)
- Total # of **failed** test cases: count all the test cases with suffix "F" mentioned in the file (e.g., MockMethodTest.003F)
- Total # of **skipped** test cases : count all the test cases with suffix "S" mentioned in the file (e.g, GtestSkipTest.001S)
- Total # of **disable** test cases: count all the test cases contains "DISABLED" in the prefix of test name (e.g. BrokenTest.DISABLED_001)

#### qualification_test_result.txt

- Total # of test cases: count all the test cases mentioned in the file
- Total # of **passed** test cases: find in Global test environment tear-down section (e.g., [  PASSED  ] 335 tests)
- Total # of **failed** test cases: find in Global test environment tear-down section (e.g., [  FAILED  ] 142 tests)
- Total # of **skipped** test cases: find in Global test environment tear-down section (e.g., [  SKIPPED ] 3 tests)
- Total # of **disable** test cases: find in Global test environment tear-down section (e.g., YOU HAVE 1 DISABLED TEST)

#### option_test_result.txt (if available)

*option_test_result.txt* stores result of GoogleTest option tests which is only available in Host platform configuration e.g., MSVC, GCC.

- Total # of **passed** tests: find in the summary result (e.g., xx% tests passed, xx tests failed out of xx)
- Total # of **failed** tests: find in the summary result (e.g., xx% tests passed, xx tests failed out of xx)

### The deviations are identified using this checklist:

- Is Total # of test cases and test suites matched?
- Is Total # of **passed** test cases and all the name of **passed** test cases matched? (listed in qualification_test_result.txt)
- Is Total # of **failed** test cases and all the name of **failed** test cases matched? (listed in qualification_test_result.txt)
- Is Total # of **skipped** test cases and all the name of **skipped** test cases matched? (listed in qualification_test_result.txt)
- Is Total # of **disable** test cases and all the name of **disable** test cases matched? (listed in qualification_test_result.txt)
- Is there any **not executed** test cases (tests do not appear in the actual report)? (listed in master-config_testlist.txt)
- Are GoogleTest option tests available (*option_test_result.txt* exists)? If **YES**:
  - Is all tests of GoogleTest option **passed**? (listed in option_test_result.txt) 
  - Is all **not executed** test cases of GoogleTest option intended? (listed in master-config_testlist.txt) 

Note: The **not executed** test cases are test ID which appeared in 'master-config_testlist.txt' but not appeared in 'qualification_test_result.txt' or 'option_test_result.txt'

### Finalization

- All the change must be reviewed through a pull request, please add all member of this email group 'CC-ADPJ-DoitSoftwareQualityTeam@bcn.bosch.com' as reviewers in the pull request mention in next steps.
- In [GoogleTest Baremetal Repository](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal), commit your configuration (including scripts and its relating cmake files) to your working branch and merge into the `develop` branch by a pull request. After the pull request is reviewed and merged, create a new tag to base line the configuration (see chapter "Tool acceptance, release and archiving" in [TDP_SW_Test_Tool_GoogleTest](./TDP_SW_Test_Tool_GoogleTest.md) for tag naming convention).
- In [GoogleTest Baremetal Repository](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal), if you did modification in the GoogleTest Baremetal source, you need to commit your changes to your working branch and merge into the master branch by a pull request. After the pull request is reviewed and merged, create a new tag to base line the configuration (see chapter "Tool acceptance, release and archiving" in [TDP_SW_Test_Tool_GoogleTest](./TDP_SW_Test_Tool_GoogleTest.md) for tag naming convention).
[Documentation](#Documentation) into your working branch and merge into the master branch by a pull request. If this pull request is reviewed and merge, the qualification is complete.

## Release Checklist
### GoogleTest Baremetal changes
Following list must be completed after changes (e.g., version update, added feature, etc.) in GoogleTest Baremetal:
- Is the correct version of GoogleTest named in [TDP_SW_Test_Tool_GoogleTest](./TDP_SW_Test_Tool_GoogleTest.md)?
- If the version was changed, an update of the [issue list](./gtest_issues/issue_list.csv) is necessary.
- Is the [safety manual](./safety_manual.md) up to date?
- Is the version number of GoogleTest Baremetal corrected?
- Are new features or feature changes in the GoogleTest Baremetal introduced?
	- Yes: Add/change corresponding [requirements](./requirements_specification/Requirements_gtest_validation.csv).
    - Yes: Add/change corresponding [tests](./../source/test/) incl. test specification.
- Is the [GoogleTest Baremetal Repository](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal) tagged for the changes?
- Update the master test list (see above).

### New configuration for existing compiler
- Use an existing build script as template for the new config.
- Re-run the tests (if necessary create new cmake files).
- Are the results equal to the existing?
	- No: Create a new qualification report for this config.
    - Yes: Add the config to the existing qualification report (rename it).
    - Yes/No: Update the safety manual.
### New compiler
- Generate cmake build files first in [cmake_toolchains repository](https://sourcecode.socialcoding.bosch.com/projects/UTAC/repos/cmake_toolchains/browse)
- Was the [TDP_SW_Test_Tool_GoogleTest](./TDP_SW_Test_Tool_GoogleTest.md) updated?
- Is the [safety manual](./safety_manual.md) up to date?
