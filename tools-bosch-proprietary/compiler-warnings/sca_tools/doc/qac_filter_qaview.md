# QAC Filter Qaview Manual

Click [here](readme.md) to go back to the manual.

- [QAC Filter Qaview Manual](#qac-filter-qaview-manual)
  - [Analysis results verification against quality acceptance criteria](#analysis-results-verification-against-quality-acceptance-criteria)
    - [Setting quality acceptance criteria](#setting-quality-acceptance-criteria)

<a name="analysis-results-verification-against-quality-acceptance-criteria"></a>

## Analysis results verification against quality acceptance criteria

*Prior to verify analysis results, analysis report should be generated using `qac export_analysis --with_analysis` subcommand*

SCA Tools has a capability to verify analysis result against quality acceptance criteria. This functionality is done by using `qac filter_qaview` subcommand.
Filter qaview functionality is mostly used as a Pull Request Gate in CI automation.

*NOTE: `qac filter_qaview` accepts generated analysis results report in `CSV` format. Format options for `qac export_analysis` can be found [here](qac_export_analysis.md#exporting-reports-in-multiple-formats)*

Parameters described in this section:
- `QAVIEW_CSV` - path to qacli-view-analysis CSV report file
- `FILTER_REPORT_OUTPUT_FILE` - path to a filtered report output file. Absolute or relative to project root paths can be used
- `IGNORE_IDS` - list of suppression type bitmask IDs to be ignored
- `JUSTIFICATION_MESSAGE_REGEXP` - regular expression(s) for suppressed Justification messages
- `THRESHOLD_WARNINGS_REPORT` - path to threshold exceeding warnings report in HTML format
- `TO_STDOUT` - a boolean to write results to stdout. Otherwise, the results are written to the file which is specified via `FILTER_REPORT_OUTPUT_FILE` parameter

As result of `qac filter_qaview` execution, following reports to be generated:
1. Report with total and active warnings per severity
2. Threshold exceeded warnings report (only in case of exceeding defined thresholds)

<a name="setting-quality-acceptance-criteria"></a>

### Setting quality acceptance criteria

Parameters described in this section:
- `SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_0` - `SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_9` - threshold number of admissible warnings for specific severity level

To be able to verify analysis results, threshold levels must be defined.