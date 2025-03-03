# QAC Export Analysis Manual

Click [here](readme.md) to go back to the manual.

- [QAC Export Analysis Manual](#qac-export-analysis-manual)
  - [Exporting Helix QAC analysis results](#exporting-helix-qac-analysis-results)
    - [Generate analysis report with warnings](#generate-analysis-report-with-warnings)
    - [Generate aggregated summary report](#generate-aggregated-summary-report)
    - [Generate software quality metrics report](#generate-software-quality-metrics-report)
    - [Exporting partial analysis results](#exporting-partial-analysis-results)
    - [Exporting reports in multiple formats](#exporting-reports-in-multiple-formats)
    - [Exporting reports in natively supported ANNSRC HTML format](#exporting-reports-in-natively-supported-annsrc-html-format)
    - [Extending report with data from CODEOWNERS file](#extending-report-with-data-from-codeowners-file)
      - [Mapping components relatively to CODEOWNERS file](#mapping-components-relatively-to-codeowners-file)
    - [Working with existing state file](#working-with-existing-state-file)
    - [Ignoring export failures](#ignoring-export-failures)

<a name="exporting-helix-qac-analysis-results"></a>

## Exporting Helix QAC analysis results

*NOTE: Prior to export any analysis results, QAC Project must be analyzed with `qac analyze` command.*

SCA Tools have the following command to generate QAC Analysis Reports:

- `qac export_analysis`

QAC analysis reports generation in general is based on `qacli.exe view export` command (native QAC command). The command exports analysis details in XML files, which are used by SCA Tools to create single state.json (so called "project state" file) with aggregated analysis information. Therefore, `qac export_analysis` command involves two phases under the hood:

1. Generates or reads QAC project state file
2. Runs actual report generation based on state file

*NOTE: If `qac analyze` command was not run prior to exporting reports, or during the analysis hard parse errors occurred, then the `qac export_analysis` fails with an appropriate error message*

<a name="generate-analysis-report-with-warnings"></a>

### Generate analysis report with warnings

Parameters described in this section:

- `QAC_WITH_ANALYSIS` - enables analysis report generation
- `QAC_WITH_SUBDIAGNOSTICS` - extends analysis report with light subdiagnostics data. Default is *False*
- `QAC_WITH_FULL_SUBDIAGNOSTICS` - extends analysis report with full subdiagnostics data. Default is *False*

The analysis report itself contains every single warning that were found during the `analysis` step.
This type of report includes the following sheets:
- info - information about configuration of QAC project (`ACF_FILE`, `RCF_FILE`, etc.), QAC Version, `PROJECT_ROOT`, baseline
- summary - statistic data based on warning severity, suppression type, producer component and message id, rule text
- view - detailed information about all found QAC warnings

Subdiagnostics functionality allows you to see the origin of particular warning. The analysis report will be extended with `SCA Tools Subdiagnostics ID` and `SCA Tools Subdiagnostics Origin`/`SCA Tools Subdiagnostics Depth` columns (depending on type of subdiagnostics enabled).

There are two types of subdiagnostics:
1. Full - includes subfindings into separated rows

When full subdiagnostics is enabled - analysis report is extended with `SCA Tools Subdiagnostics ID` and `SCA Tools Subdiagnostics Depth` columns.
All subfinding for each warning is written to the report as a separate row. It is possible that each warning can have multiple subfindings and subfindings themselves can have nested subfindigs. `SCA Tools Subdiagnostics Depth` column indicates the nesting depth of subfinding and the `SCA Tools Subdiagnostics ID` includes information about parent warning the subfinding belongs too. See `SCA Tools Subdiagnostics ID` value explained in example above:

| SCA Tools Subdiagnostics ID | SCA Tools Subdiagnostics Depth |
|-                            |                               -|
| 1_8_2_1                     | 1                              |

`SCA Tools Subdiagnostics ID`:
- `1` - Index of analyzed file
- `8` - Index of warning in file
- `2` - Index of subdiagnostic in warning `8`
- `1` - Index of nested subdiagnostic in subdiagnostic `2`

2. Light - includes subfindings into the single column

When light subdiagnostics is enabled - analysis report is extended with `SCA Tools Subdiagnostics ID` and `SCA Tools Subdiagnostics Origin` columns.
See `SCA Tools Subdiagnostics ID` and `SCA Tools Subdiagnostics Origin` values explained in example below:

| SCA Tools Subdiagnostics ID | SCA Tools Subdiagnostics Origin                |
|-                            |                                               -|
| 1_8_2_1                     | src\app\variant1_app.cpp:33:5:qacpp-5.0.0:1585 |

`SCA Tools Subdiagnostics Origin`:
- `src\app\variant1_app.cpp` - Source file the warning belongs too
- `33` - Line in source file
- `5` - Column in line
- `qacpp-5.0.0` - Component that produced the warning
- `1585` - Warning ID

*NOTE: If both `QAC_WITH_SUBDIAGNOSTICS` and `QAC_WITH_FULL_SUBDIAGNOSTICS` parameters are set - `QAC_WITH_FULL_SUBDIAGNOSTICS` takes precedence*
*NOTE: `QAC_WITH_ANALYSIS` flag enables generation of state file if it does not exist and when `QAC_WITH_STATE_FILE` and `QAC_FROM_STATE_FILE` parameters are not set*

<a name="generate-aggregated-summary-report"></a>

### Generate aggregated summary report

Parameters described in this section:

- `QAC_WITH_SUMMARY` - enables aggregated summary report generation

The aggregated summary report contains summary information for each analyzed file, including:
1. Total amount of severities
2. Analysis errors count
3. Module errors count
4. Analysis exit status
5. Each severity amount (from 0 to 9)

*NOTE: `QAC_WITH_SUMMARY` flag enables generation of state file if it does not exist and when `QAC_WITH_STATE_FILE` and `QAC_FROM_STATE_FILE` parameters are not set*

<a name="generate-software-quality-metrics-report"></a>

### Generate software quality metrics report

Parameters described in this section:

- `QAC_WITH_METRICS` - enables software quality metrics report generation
- `METRICS_FILTER_LIST` - list of metrics to be included in generated metrics report

The metrics report contains entity metrics and its values that are directly obtained from QAC analysis results. Entity may be `functions`, `class`, etc.
Partial report generation for list of files is supported as described in [Exporting partial analysis results](#exporting-partial-analysis-results), but in this case dependency check is disabled for Helix QAC versions newer or equal than 2019.2. For earlier versions this functionality is unavailable.

*NOTE: `QAC_WITH_METRICS` flag enables generation of state file if it does not exist and when `QAC_WITH_STATE_FILE` and `QAC_FROM_STATE_FILE` parameters are not set*

<a name="exporting-partial-analysis-results"></a>

### Exporting partial analysis results

Parameters described in this section:

- `REUSE_ANALYZE_LIST` - Reuse analyze_list file used for QAC Analysis to generate reports.
- `ANALYZE_LIST` - Absolute path or relative to `PROJECT_ROOT` to a file that contains list of files in project, that were analyzed. List of files can also be provided with absolute path or relative to `PROJECT_ROOT`.
- `ANALYZE_FILE` - Path to a file that was analyzed

*NOTE: `REUSE_ANALYZE_LIST` if set takes precedence over all another parameters described in the section*
*NOTE: In case if both `ANALYZE_LIST` and `ANALYZE_FILE` are specified - `ANALYZE_LIST` takes precedence*
*NOTE: Exporting analysis results for full project may lead to an export failure, when not all files in project were analyzed*

In order to generate reports only for files that were analyzed, use one of the parameters mentioned above in this section.

<a name="exporting-reports-in-multiple-formats"></a>

### Exporting reports in multiple formats

Parameters described in this section:

- `EXPORT_FORMATS` - Defines the report export formats

Reports can be generated in following formats: 'xlsx', 'csv', 'csv_zip' (zipped csv), 'stdout', 'vscode' or 'all', where 'all' is a list of commonly used report formats: 'xlsx' and 'csv'. By default, 'all' formats are used.

<a name="exporting-reports-in-natively-supported-annsrc-html-format"></a>

### Exporting reports in natively supported ANNSRC HTML format

Parameters described in this section:

- `QAC_WITH_NATIVE_HTML_REPORT` - Generate native QAC ANNSRC HTML report

QAC can generate per file reports in HTML format in a similar way it does in XML format. Such reports are exported to the same directory as XML reports.
Partial report generation is supported as described in [Exporting partial analysis results](#exporting-partial-analysis-results)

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


<a name="working-with-existing-state-file"></a>

### Working with existing state file

Parameters described in this section:

- `QAC_CLEANUP_DIAGNOSTICS_OUTPUT` - boolean to remove QACLI diagnostics output XML files. Default value is *False* (Is effective only in combination with `QAC_WITH_STATE_FILE` parameter)
- `QAC_WITH_STATE_FILE` - boolean parameter that enables generation of QAC project state file. Default value is `False`
- `QAC_FROM_STATE_FILE` - path to the state file or a boolean value. By default, this parameter is disabled (`False`)

When `QAC_FROM_STATE_FILE` is set to `True`, SCA reads QAC project state file from export directory specified in configuration.
Otherwise, SCA reads the state file at specified `QAC_FROM_STATE_FILE` path.

Accepted file formats:
- JSON file
- ZIP file with JSON inside

*NOTE: If used in combination with `QAC_WITH_STATE_FILE` - `QAC_FROM_STATE_FILE` parameter takes precedence*

QACLI diagnostics output XML files are natively created by Helix QAC when running `qac export_analysis` and contain analysis result data. These files are used to generate QAC project state file. If set to `True`, all QACLI diagnostics output XML files are removed from 'diagnostics_output' directory

<a name="ignoring-export-failures"></a>

### Ignoring export failures

Parameters described in this section:

- `-if / --ignore_failures` - boolean commandline argument, that enables ignoring non-zero return codes when running `qacli view` export command.

*Warning: It is not recommended to use this option in production environment, as it may result with incomplete analysis result reports*

There are cases, when export command finishes with non-zero exit code, but some reports are still being generated. SCA Tools gives possibility to ignore such failures by using `-if / --ignore_failures` commandline argument.
