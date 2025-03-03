# Coverity Export Manual

Click [here](readme.md) to go back to the manual.

- [Coverity Export Manual](#coverity-export-manual)
  - [Exporting Coverity analysis results](#exporting-coverity-analysis-results)
  - [Generating analysis report](#generating-analysis-report)
  - [Generating report with only defect occurrences](#generating-report-with-only-defect-occurrences)
    - [Filtering analysis report](#filtering-analysis-report)
    - [Extending report with data from CODEOWNERS file](#extending-report-with-data-from-codeowners-file)
      - [Mapping components relatively to CODEOWNERS file](#mapping-components-relatively-to-codeowners-file)
    - [Exporting reports in multiple formats](#exporting-reports-in-multiple-formats)

<a name="exporting-coverity-analysis-results"></a>

## Exporting Coverity analysis results

*NOTE: Prior to generate any type of report, Coverity Project must be analyzed with `coverity analyze` command.*

<a name="generating-analysis-report"></a>

## Generating analysis report

*Generating analysis report is done by `coverity export` command.*

Parameters described in this section:

- `COVERITY_WITH_NATIVE_HTML_REPORT` - Enables native Coverity html report generation

SCA Tools exports analysis report to `COVERITY_PROJECT_PATH/sca_tools/export/cov-format-errors/json-output.xlsx` and filtered one to `COVERITY_PROJECT_PATH/sca_tools/cov-format-errors/json-output-filtered.xlsx`.

Native Coverity report is a collection of HTML files, where the analyzed files are linked to corresponding HTML files with the highlighted warnings.
`COVERITY_WITH_NATIVE_HTML_REPORT` parameter is used to enable native HTML report generation. This HTML report is saved to `COVERITY_PROJECT_PATH/sca_tools/export/html/` directory.

<a name="generating-report-with-only-defect-occurrences"></a>

## Generating report with only defect occurrences

*Generating report with only defect occurrences is done by `coverity preview_report` command.*

Parameters described in this section:

- `PREVIEW_REPORT_CSV` - Path to preview-report CSV export
- `COVERITY_OUTPUT_TAG` - Specifies a non-default location within the intermediate directory for the analysis results
- `COVERITY_COMMIT_DEFECTS_DESCRIPTION` - Description for the committed snapshot
- `COVERITY_COMMIT_DEFECTS_TARGET` - Target for the committed snapshot
- `COVERITY_COMMIT_DEFECTS_VERSION` - Version for the committed snapshot
- `COVERITY_COMMIT_DEFECTS_EXTRA_OPTIONS` - List of extra options to be passed to cov-commit-defects command

Instead of sending files cross-references, and other assets to the Coverity Connect server, this option sends only the defect occurrences. The server returns a commit preview report.
This report is saved to `COVERITY_PROJECT_PATH/sca_tools/export/preview_report.xlsx` and, in case of filtration by `TRANSLATION_UNITS_BLACKLIST`, additional one to be created at `COVERITY_PROJECT_PATH/sca_tools/export/filtered_preview_report.xlsx`

*NOTE: in order to generate this type of report, [authentication](coverity_connect_communication.md#authentication-configuration) to Coverity Connect must be configured*
*NOTE: preview_report support only filtering by patterns that are provided in `TRANSLATION_UNITS_BLACKLIST` parameter*

<a name="filtering-analysis-report"></a>

### Filtering analysis report

Parameters described in this section:

- `COV_EXPORT_BLACKLIST` - Blacklist regexes that filters out files from the analysis
- `COV_EXPORT_WHITELIST` - Whitelist regexes that includes files to the analysis
- `TRANSLATION_UNITS_BLACKLIST` - List of translation units that will be excluded from Coverity Project

In case `TRANSLATION_UNITS_BLACKLIST` is specified, SCA Tools will generate both full and filtered analysis reports.
Filtered report excludes warnings on files that are matching expressions in `TRANSLATION_UNITS_BLACKLIST`.

*NOTE: `COV_EXPORT_BLACKLIST` takes precedence over `COV_EXPORT_WHITELIST`*

<a name="extending-report-with-data-from-codeowners-file"></a>

### Extending report with data from CODEOWNERS file

Parameters described in this section:

- `CODEOWNERS_FILE` - Absolute or relative to `PROJECT_ROOT` path to the codeowners file(s)
- `COMPILER_WARNINGS_MAPPING_COLUMN` - Column name for mapping. Usually this is "File", "FilePath", etc. Default is "Filename"
- `ONLY_LAST_TEAM` - Include only the last matched team in the teams report

See [map_teams](map_teams.md#extending-report-with-codeowners-information) documentation for additional information.

<a name="mapping-components-relatively-to-codeowners-file"></a>

#### Mapping components relatively to CODEOWNERS file

Parameters described in this section:
- `RELATIVE_TO_CODEOWNERS` - Use CODEOWNERS file location as root directory for teams/components mapping. False by default

In some cases, when several CODEOWNERS files are used, which are located not in a project root directory (e.i. when using Git submodules in a project), it is necessary to resolve components paths relatively to the CODEOWNERS file, to avoid false positive matches.
SCA Tools provides this functionality by setting `RELATIVE_TO_CODEOWNERS` parameter.


<a name="exporting-reports-in-multiple-formats"></a>

### Exporting reports in multiple formats

Parameters described in this section:

- `EXPORT_FORMATS` - Defines the report export formats

Reports can be generated in following formats: 'xlsx', 'csv', 'csv_zip' (zipped csv), 'stdout', 'stdout', 'vscode' or 'all', where 'all' is a list of commonly used report formats: 'xlsx' and 'csv'. By default, 'all' formats are used.
