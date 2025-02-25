# Compiler Warnings Manual

Click [here](readme.md) to go back to the manual.

- [Compiler Warnings Manual](#compiler-warnings-manual)
  - [Generating compiler warnings report](#generating-compiler-warnings-report)
    - [Supported compilers](#supported-compilers)
    - [Records filtering](#records-filtering)
    - [Relative paths in resulting reports](#relative-paths-in-resulting-reports)
  - [Assigning severities to warnings](#assigning-severities-to-warnings)
  - [Extending report with data from CODEOWNERS file](#extending-report-with-data-from-codeowners-file)
      - [Mapping components relatively to CODEOWNERS file](#mapping-components-relatively-to-codeowners-file)
  - [Report verification against quality acceptance criteria](#report-verification-against-quality-acceptance-criteria)

<a name="generating-compiler-warnings-report"></a>

## Generating compiler warnings report

Parameters described in this section:

- `COMPILER_WARNINGS_REPORT_BASENAME` - Base name of compiler warnings report. Default is `compiler_warnings_{compiler}`
- `COMPILER_WARNINGS_REPORT_DIR` - Absolute or relative to `PROJECT_ROOT` path where compiler warning reports are generated
- `EXPORT_FORMATS` - Set export formats. Possible formats are 'xlsx', 'csv' or 'json'. By default, reports are generated in all formats
- `COMPILER` - Compiler name. Possible values are 'clang', 'msvc', 'greenhills', 'qcc' (also supports gcc), 'ti' or 'metaware'
- `COMPILER_LOG` - Path to compiler log file to parse the warnings from (supports globbing)
- `JOBS` - Number of threads to read `COMPILER_LOG` with

To be able to run `compiler_warnings`, following parameters must be specified:
- `COMPILER`
- `COMPILER_LOG`

In case one or more of them are not specified, sca_tools execution will be failed.

Warnings parsing behavior depending on configuration parameters:
- in case `JOBS` is specified, `COMPILER_LOG` will be split into equal chunks and read in multiple threads

*NOTE: for some compilers (like greenhills) it's not possible to extract all kind of information of a warning from one line and therefore it is quite hard to divide the file into chunks and put them into threads. Instead, the whole file-content needs to be searched, which can take some time depending on the size of the compiler log. In those cases `JOBS` parameter has no effect*

*NOTE: some compiler options may change format of final log. In this case SCA cannot guarantee that log file is correctly parsed*

Right after parsing of compilation logs is succeeded, SCA will generate a report located at `COMPILER_WARNINGS_REPORT_DIR/COMPILER_WARNINGS_REPORT_BASENAME` in formats listed in `EXPORT_FORMATS`.

<a name="supported-compilers"></a>

### Supported compilers

Currently SCA supports following compilers:
- CLang
- GreenHills
    - Short diagnostics format (--brief_diagnostics, --no_wrap_diagnostics)
    - Long diagnostics format
- MSVC
- QCC (also supports GCC)
- TI
- Metaware

<a name="records-filtering"></a>

### Records filtering

Parameters described in this section:

- `CHANGED_FILES` - File containing a list of changed files
- `BLACK_LIST` - List of files for which warnings are not be considered
- `COMPILER_WARNINGS_IGNORE_TYPES` - List of warning types to ignore
- `OUTPUT` - Path to output file to log the warnings existing on the changed files

Example of `CHANGED_FILES` content is below. Pattern is following - `filepath,row1,row2,...` :
```
src/app1.cpp,2,3
src/app2.cpp
```

Example of `BLACK_LIST` content:
```
src/app1.cpp
src/app2.cpp
```

Filtering behavior based on configuration:
- in case `CHANGED_FILES` parameter is specified, only matched by file path and line number (if provided) warnings are included in final report
- in case `BLACK_LIST` parameter is specified, every file path that is included in this list are excluded from final report
- in case `COMPILER_WARNINGS_IGNORE_TYPES` parameter is specified, warnings matched by type are excluded from final report
- in case `OUTPUT` parameter is specified, a corresponding file with extracted raw warnings data will be created

<a name="relative-paths-in-resulting-reports"></a>

### Relative paths in resulting reports

Parameters described in this section:

- `USE_RELATIVE_PATHS` - Generate reports with relative to PROJECT_ROOT file paths

By default `compiler_warnings` and `compiler parse_log` commands generate resulting reports using paths obtained by parsing compiler output without modification, and these paths are absolute.
When `USE_RELATIVE_PATHS` is set to `true`, the commands compute resulting paths relative to `PROJECT_ROOT`. If file path is outside of `PROJECT_ROOT` it is left unchanged.
The same behavior applies for linker warnings, even if no file paths were resolved for object files and resulting path is just a filename, it won't be changed.

<a name="assigning-severities-to-warnings"></a>

## Assigning severities to warnings

Parameters described in this section:
- `TYPES_DB` - Path to compiler warning types database file (JSON)

SCA has a possibility to assign warnings to severities. This feature can be enabled by specifying `TYPES_DB` filepath.

Example of `TYPES_DB` content:
```
[
    {
        "name": "#1-D",
        "severity_name": 9
    },
    {
        "name": "#1818-D",
        "severity_name": 5
    },
    ...
]
```

In case `TYPES_DB` is specified, final report severities will be updated accordingly.


<a name="extending-report-with-data-from-codeowners-file"></a>

## Extending report with data from CODEOWNERS file

Parameters described in this section:
- `CODEOWNERS_FILE` - Absolute or relative to current working directory path to the codeowners file(s)
- `COMPILER_WARNINGS_MAPPING_COLUMN` - Column name for mapping. Usually this is "File", "FilePath", etc. Default is "Filename"
- `ONLY_LAST_TEAM` - Include only the last matched team in the teams report

See [map_teams](map_teams.md#extending-report-with-codeowners-information) documentation for additional information.

<a name="mapping-components-relatively-to-codeowners-file"></a>

#### Mapping components relatively to CODEOWNERS file

Parameters described in this section:
- `RELATIVE_TO_CODEOWNERS` - Use CODEOWNERS file location as root directory for teams/components mapping. False by default

In some cases, when several CODEOWNERS files are used, which are located not in a project root directory (e.i. when using Git submodules in a project), it is necessary to resolve components paths relatively to the CODEOWNERS file, to avoid false positive matches.
SCA Tools provides this functionality by setting `RELATIVE_TO_CODEOWNERS` parameter.

<a name="report-verification-against-quality-acceptance-criteria"></a>

## Report verification against quality acceptance criteria

Parameters described in this section:
- `THRESHOLD` - Overall number of allowed warnings
- `THRESHOLD_FILE` - Path to a JSON threshold file

Example of `THRESHOLD_FILE` content:
```
[
    {
        'warning_name': '#1818-D',
        'threshold': 1
    },
    {
        'warning_name': '#1-D',
        'threshold': 1
    },
    ...
]
```

*NOTE: warning names can be found in official compiler references*
