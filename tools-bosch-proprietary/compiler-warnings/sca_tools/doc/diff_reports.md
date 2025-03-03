# Diff Reports Manual

Click [here](readme.md) to go back to the manual.

- [Diff Reports Manual](#diff-reports-manual)
  - [Compiler warnings diff reports](#compiler-warnings-diff-reports)
    - [Generating diff report](#generating-diff-report)
    - [Generating diff summary report](#generating-diff-summary-report)
    - [Filtering out warnings out of diff report](#filtering-out-warnings-out-of-diff-report)


<a name="compiler-warnings-diff-reports"></a>

## Compiler warnings diff reports

- `DIFF_REPORTS_NEW` - path to JSON compiler warnings report
- `DIFF_REPORTS_OLD` - path to JSON compiler warnings baseline report
- `DIFF_REPORTS_SOURCE_BRANCH` - git source branch. 'HEAD' by default
- `DIFF_REPORTS_TARGET_BRANCH` - git target branch. 'origin/develop' by default
- `DIFF_REPORTS_COMMIT_ID` - path to a file that contains git commit hash
- `DIFF_REPORTS_FAIL_IF_NEW` - exits with non-zero exit code if new warnings found in diff. Can be used as quality gate in CI automation

Compiler warnings `diff_reports` is used to compare compiler warnings baseline report against target one. In case, there are new warnings found and `DIFF_REPORTS_FAIL_IF_NEW` is set - SCA execution will fail with `RC_NEW_WARNINGS_FOUND` (29) exit code. Otherwise, SCA successfully finishes its execution.

<a name="generating-diff-report"></a>

### Generating diff report

- `DIFF_REPORTS_EXPORT_FORMATS` - sets export formats for diff report only. Possible formats are 'html' or 'json'. By default, reports are generated in all formats
- `DIFF_REPORTS_WITH_WARNINGS` - enables diff report generation

Diff report itself contains the warnings difference between the baseline and target report.

<a name="generating-diff-summary-report"></a>

### Generating diff summary report

- `DIFF_REPORTS_WITH_SUMMARY` - enables summary report generation
- `DIFF_REPORTS_BUILD_NUMBER` - specifies build number to include into summary report
- `DIFF_REPORTS_BUILD_VARIANT` - specifies build variant name to include into summary report
- `DIFF_REPORTS_PULL_REQUEST_ID` - specifies ID of pull request to include into summary report

Summary report contains the total amount of warnings and build information, defined in the parameters section mentioned above.

<a name="filtering-out-warnings-out-of-diff-report"></a>

### Filtering out warnings out of diff report

- `DIFF_REPORTS_THRESHOLDS`- path to a JSON file that contains thresholds for components
- `DIFF_REPORTS_FOR_FILES` - path to a file that contains list of files to perform diff on
- `DIFF_REPORTS_IGNORE_TYPES` - a list of warning types to be ignored during diff
