# Validation Requirements

## Description

This document describes the requirements which are used for validation measure.

## Requirements

Requirements used for GoogleTest validation are mentioned in [requirements_gtest_validation.csv](./requirements_gtest_validation.csv).

The above csv files contains following columns:

| Column name    | Column description                                                                                                                                                                                                                                                                                             |
| -------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Requirement ID | Contains the unique ID of the requirements for GoogleTest validation, prefix of the ID is SysRS_                                                                                                                                                                                                               |
| Description    | Description of the requirements                                                                                                                                                                                                                                                                                |
| Status         | Status of the requirement, can be "in progress", "not applicable", ready to review" or "done". See also [TDP_SW_Test_Tool_GoogleTest.md](./../TDP_SW_Test_Tool_GoogleTest.md) chapter "Requirements validation" |
| Reviewer       | Bosch NT-User ID of the reviewer                                                                                                                                                                                                                                                                               |

## Requirements - TestSuites Mapping

The mapping between requirements and testSuites are mentioned in [requirements_testsuite_mapping.csv](./requirements_testsuite_mapping.csv).

The above csv files contains following columns:

| Column name | Column description                                                                        |
| ----------- | ----------------------------------------------------------------------------------------- |
| Requirement | Contains the ID of the requirements for GoogleTest validation, prefix of the ID is SysRS_ |
| Test suite  | Contains the ID of the test suite corresponding to given requirement ID                   |

See [qualification_results readme.md](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_package/browse/qualification_results/readme.md) to get more information about the requirements - testSuites in details.
