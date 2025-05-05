\<This is the qualification report template, the comment text is put between the angle brackets (like "**<...>**") to give you an instruction. To use this template, you need to remove the comment text, fill/adapt the appropriate information based on your actual result \>
# **Qualification Report**

This document summarizes the test results of a specific configuration follwing the [Qualification Manual](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_qualification/browse/qualification_documents/qualification_manual.md#Documentation)

## General Information

| Name                         | Description                                                                                                                                                                                                                      |
|------------------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| GoogleTest Baremetal version | \<tagged version of GoogleTest Baremetal. e.g.,**release-1.11.0.gtb.21.02**\>                                                                                                                                                    |
| Configuration Name           | \<unique identifier for the configuration. e.g., **ARMClang6.6.2_A53**\>                                                                                                                                                         |
| Configuration Type           | \<fill the configuration type, see the [Safety Manual](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_package/browse/safety_manual.md) and fill the configuration type e.g., **bare-metal**\> |
| TDP version                  | Link to valid [TDP](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_qualification/browse/qualification_documents/TDP_SW_Test_Tool_GoogleTest.md)                                               |
| Build and execution log      | Link to valid [build_and_execution_log.txt](./build_and_execution_log.txt)                                                                                                                                                       |
| Qualification test result    | Link to valid [qualification_test_result.txt](./qualification_test_result.txt)                                                                                                                                                   |
| Verifier                     | \<fill the author name of this report, multiple names are possible e.g., **Hua Minh Tri (RBVH/EDA1)**\>                                                                                                                          |

## Test Results

Following results are taken from 'Qualification test result' (see chapter [General Information](#general-information)):

| Description                       | Count       |
|-----------------------------------|-------------|
| Total # of test cases             | \<e.g 480\> |
| Total # of test suites            | \<...\>     |
| Total # of **passed** test cases  | \<...\>     |
| Total # of **failed** test cases  | \<...\>     |
| Total # of **skipped** test cases | \<...\>     |
| Total # of **disable** test cases | \<...\>     |

Total # of test cases mentioned in the above table is counted and reported during run time.

Test cases which are excluded by preprocessor macros are not counted and reported in the log. They are considered as "Not executed" test cases. The "Not executed" test cases are evaluated by comparing against the [master-config_testlist.txt](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_qualification/browse/source/test/master-config_testlist.txt). See next chapter for detailed information.

### Evaluation of 'not executed' test cases.

| Test case ID              | Evaluation                                                                  |
|---------------------------|-----------------------------------------------------------------------------|
| MyDeathTest.DeathExit001F | \< Fill the explanation why the test is not executed and your evaluation \> |
| \<...\>                   | \<...\>                                                                     |

\<Provide the evaluation on the 'not executed' test cases, you can take below text as an example:\>
All the above tests are intended to be 'not executed' in this configuration, no unintended 'not executed' test cases found.

### Deviations

The complete check on the deviations is confirmed by following checklist:

| Check item                                                                                                                        | YES/NO        |
|-----------------------------------------------------------------------------------------------------------------------------------|---------------|
| Is Total # of test cases and test suites matched? (listed in qualification_test_result.txt)                                       | \<YES/NO\>    |
| Is Total # of **passed** test cases and all the name of **passed** test cases matched? (listed in qualification_test_result.txt)  | \<YES/NO\>    |
| Is Total # of **failed** test cases and all the name of **failed** test cases matched? (listed in qualification_test_result.txt)  | \<YES/NO\>    |
| Is Total # of **skipped** test cases and all the name of **skipped** test cases matched? (listed in qualification_test_result.txt)| \<YES/NO\>    |
| Is Total # of **disable** test cases and all the name of **disable** test cases matched? (listed in qualification_test_result.txt)| \<YES/NO\>    |
| Is all **not executed** test cases (tests do not appear in the actual report) intended? (listed in master-config_testlist.txt)    | \<YES/NO\>    |
| Is all executed tests of GoogleTest option **passed**? (listed in option_test_result.txt)                                         | \<YES/NO/NA\> |

Conclusion: \<**No deviation found** /  **Deviation found**\>

\<In case one or more check item have "NO" answer in the checklist, identify the testcase ID then explain in detail the reason and provide the safety measurement \>

## Qualification Result

\<Provide summary of the qualification report>

\<You must provide the addition to the safety manual (safety measurement) if there is deviation found\>

\<You can take below text as an example:>

- Total # of test cases, test suites, **passed** test cases, **failed** test cases, **skipped** test cases and **disabled** test cases are evaluated. All these numbers and test name are the same with the [master-config_testlist.txt](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_qualification/browse/source/test/master-config_testlist.txt) and found no deviation.

- All 'Not executed' test cases are evaluated and their test case ID  are complete as expected because they are all excluded in this configuration. Therefore, no deviation on the 'Not executed' test cases.

- Additionally to the [Safety Manual](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_package/browse/safety_manual.md), the following information needs to be considered:

  *No addition to the Safety Manual because no deviation found*

**The Configuration mentioned in [General Information](#general-information) is qualified, with the above restrictions.**
