# SCA Tools Return Codes

- [SCA Tools Return Codes](#sca-tools-return-codes)
  - [Common](#common)
  - [QAC](#qac)
  - [Coverity](#coverity)
  - [Compiler](#compiler)

<a name="common"></a>

## Common

| Return Code | Code Translation | Description |
| - |- | - |
| 0 | RC_SUCCESS | SCA Tools successful execution |
| 1 | RC_INVALID_CMD_PARAMETERS | Invalid argument is provided to the command line interface |
| 2 | RC_CMD_FAILED | External command (e.i. `qac`, etc.) execution returns non-zero exit code |
| 4 | RC_CONFIG_PARSING_ERROR | SCA Tools failed to parse JSON datastore configuration file |
| 9 | RC_INVALID_FILEPATH | SCA Tools checks existence of files specified by user via parameters prior operating with them |
| 10 | RC_MISSING_PARAMETER | One of mandatory parameters is not set |
| 16 | RC_FILE_PARSE_FAILED | SCA Tools failed to parse structured (JSON/XML) file |
| 20 | RC_INVALID_PARAMETER | Invalid parameter is provided to the SCA Tools |
| 28 | RC_GIT_COMMAND_ERROR | Git command finished with non-zero exit code |

<a name="qac"></a>

## QAC

| Return Code | Code Translation | Description |
| - | - | - |
| 3 | RC_CONFIG_NOT_FOUND | One or more QAC configuration files (ACF, RCF, CCT, etc.) not found |
| 5 | RC_ANALYZE_ERROR | QAC analysis failed for some files in a project |
| 6 | RC_SYNC_ERROR | QAC project files populating command returned non-zero exit code |
| 7 | RC_PROJECT_DOES_NOT_EXIST | Return code is used when QAC project does not exist at path provided via `QAC_PROJECT_PATH` parameter |
| 8 | RC_EXPORT_FAILED | Project analysis results export command returned non-zero exit code |
| 12 | RC_FINDINGS_LARGER_THAN_THRESHOLD | Number of active/unsuppressed issues exceeded specified threshold |
| 13 | RC_BUILD_ERROR | Build command finished with non-zero exit code |
| 14 | RC_JUSTIFICATION_FAIL_CRITERIA | Proper justification for suppressed warning(s) not provided |
| 15 | RC_FINDINGS_AND_JUSTIFICATIONS_DO_NOT_MEET_CRITERIA | Proper justification for suppressed warning(s) not provided |
| 17 | RC_MESSAGE_ID_NOT_UNIQUE | Merging of `user messages` configuration files failed due to overlapping message id |
| 18 | RC_RCF_RULE_GROUP_NOT_UNIQUE | Merging of `RCF` configuration files failed due to overlapping rule_group |
| 22 | RC_QAC_MODULES_NOT_DEFINED | QAC modules must be defined to apply `QAC_ANALYSIS_PATH_BLACKLIST` analysis file filter |
| 23 | RC_QAC_CONFIGURATION_INCONSISTENT | One of QAC components is not present in ACF file or component cannot be found in components path |
| 24 | RC_QAC_MODULES_VERSION_MISMATCH | Component version specified in ACF and available in components folder are different |
| 25 | RC_HASHSUM_MISMATCH | Baseline file hashsum validation failed |

<a name="coverity"></a>

## Coverity

| Return Code | Code Translation | Description |
| - | - | - |
| 5 | RC_ANALYZE_ERROR | Coverity analysis failed for some files in a project |
| 11 | RC_WEB_API_CALL_FAILED | Return code indicates that Coverity Connect responded an error to Web API request |
| 19 | RC_TRIAGE_CLASSIFICATION_ISSUE_FOUND|Return code is used in `filter_preview_report` functionality, when unclassified issues are found in provided report |

<a name="compiler"></a>

## Compiler

| Return Code | Code Translation | Description |
| - | - | - |
| 26 | RC_INVALID_OR_CORRUPTED_COMPRESSED_FILE | Return code is used when compiler logs ZIP file is empty or contains more than one file |
| 27 | RC_COMPILER_UNSUPPORTED | Compiler warnings feature is not supported for the compiler yet |
| 29 | RC_NEW_WARNINGS_FOUND | New warnings found while running `compiler diff_reports` and `DIFF_REPORTS_FAIL_IF_NEW` parameter is set |
| 30 | RC_JSON_SCHEMA_VALIDATION_FAILED | JSON schema validation failed for provided warnings report when running `compiler diff_reports` |
