# Unify Reports manual

Click [here](readme.md) to go back to the manual.

- [Unify Reports manual](#unify-reports-manual)
  - [Merging multiple QAC reports](#merging-multiple-qac-reports)
  - [Summary report generation out of merged QAC reports](#summary-report-generation-out-of-merged-qac-reports)

<a name="merging-multiple-qac-reports"></a>

## Merging multiple QAC reports

SCA has a capability to merge several QAC analysis reports into single one.

Parameters described in this section:
- `EXPORT_FORMATS` - Defines the report export formats
- `UNIFY_REPORT_VARIANT_INPUT` - Absolute or relative to `PROJECT_ROOT` path to a file that contains list of Helix QAC report paths to be merged
- `UNIFY_REPORT_OUTPUT` - Absolute or relative to `PROJECT_ROOT` path to an output file without extension. Extension is appended according to the `EXPORT_FORMATS` parameter value
- `UNIFY_REPORT_TYPE` - Either 'qac' or 'coverity' defining which kind of reports shall be merged

To run `unify_reports` all parameters from the list above must be specified. In case one or more of them are not specified, SCA execution will be failed.

*NOTE: Columns in reports should be the same, otherwise merging cannot be done*

<a name="summary-report-generation-out-of-merged-qac-reports"></a>

## Summary report generation out of merged QAC reports

SCA has a capability to generate analysis summary report out of unified QAC analysis reports.
This feature is enabled by default when running `unify_reports` when `UNIFY_REPORT_TYPE` is set to 'qac'.
In case if `EXPORT_FORMATS` is 'csv' - three reports are generated in CSV format in the location defined in `UNIFY_REPORT_OUTPUT`. Naming of these reports is following:
- <`UNIFY_REPORT_OUTPUT`>-info.csv
- <`UNIFY_REPORT_OUTPUT`>-analysis.csv
- <`UNIFY_REPORT_OUTPUT`>-summary.csv
In case if `EXPORT_FORMATS` is 'xlsx' - summary report is added as an Excel sheet to the unified report XLSX file.