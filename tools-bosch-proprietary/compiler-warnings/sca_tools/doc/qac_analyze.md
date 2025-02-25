# QAC Analyze Manual

Click [here](readme.md) to go back to the manual.

- [QAC Analyze Manual](#qac-analyze-manual)
  - [Analyzing Helix QAC Project](#analyzing-helix-qac-project)
    - [Analyze only one file](#analyze-only-one-file)
    - [Analyze list of files](#analyze-list-of-files)
      - [Analyze only files populated to Helix QAC project from provided list](#analyze-only-files-populated-to-helix-qac-project-from-provided-list)
    - [Analyze all files from Helix QAC Project](#analyze-all-files-from-helix-qac-project)
    - [Ignore analysis exit codes](#ignore-analysis-exit-codes)
    - [Create baseline diagnostics suppression file](#create-baseline-diagnostics-suppression-file)

<a name="analyzing-helix-qac-project"></a>

## Analyzing Helix QAC Project

*Prior to run analysis QAC Project must be created with `qac create` command*

QAC analysis is performed by `qac analyze` command.

The following ways to run QAC analysis are supported:
- only one file
- list of files (specified in a file)
- all files populated to Helix QAC project

There are few extra features available for `qac analyze` command:
- ignoring failures in QAC analysis
- baseline creation

Parameters described in this section:
- `USE_VSCODE_INTEGRATION` - enables printing of Visual Studio Code parsable analysis results

The pattern of printing analysis result, in case of `USE_VSCODE_INTEGRATION` is enabled, is following: `<File name>:<Line number>:<Column number>: <Producer and component>-<Message number>-<Rule text> <Message text>`.
For report generation in VSCode integration mode filtered analyze list is used. Filtering is described in [Analyze only files populated to Helix QAC project from provided list](#analyze-only-files-populated-to-helix-qac-project-from-provided-list)

The example of Visual Studio Code parsable output is listed below:

```
C:\Project\src\module\inc\main.inl:12:15: qacpp-5.1.0-3143-rb7,rbSupNever,rbSev1,rbCriticality-1 This constant expression is implicitly converted between essentially signed and unsigned integer types.
```

To be able to use this warnings in Visual Studio Code report, problem matcher must be defined. Here is an example of it:
```
"problemMatcher": {
    "owner": "qacpp",
    "fileLocation": [
        "absolute"
    ],
    "severity": "warning",
    "pattern": {
        "regexp": "^(.*):(\\d+):(\\d+):\\s+(.*)$",
        "file": 1,
        "line": 2,
        "column": 3,
        "message": 4
    }
}
```

For additional information about Visual Studio Code problem matcher, refer to [official documentation](https://code.visualstudio.com/docs/editor/tasks).

<a name="analyze-only-one-file"></a>

### Analyze only one file

Parameters described in this section:
- `ANALYZE_FILE` - path to a file to be analyzed

To run analysis only for one file, the `ANALYZE_FILE` parameter has to be defined with the path to the file for analysis. SCA Tools pass the value directly to QAC.

<a name="analyze-list-of-files"></a>

### Analyze list of files

Parameters described in this section:
- `ANALYZE_LIST` - Absolute path or relative to `PROJECT_ROOT` to a file that contains list of files to be analyzed. List of files can also be provided with absolute path or relative to `PROJECT_ROOT`.

To run analysis on a list of files the following steps are to be performed:
- put file paths to analyze one per line to the file
- provide path to the file as `ANALYZE_LIST`

If `ANALYZE_LIST` is specified and target file exists SCA Tools run analysis for all files mentioned in the list. If the file does not exist, then SCA Tools fail with the appropriate error message.

<a name="analyze-only-files-populated-to-helix-qac-project-from-provided-list"></a>

#### Analyze only files populated to Helix QAC project from provided list

QAC fails when a file to be analyzed does not exist in QAC project.
To prevent such situations SCA Tools filter list of files to be analyzed and excludes non-existing files from the list before passing it to QAC.

This functionality works only with `JSON SYNC_TYPE`.

<a name="analyze-all-files-from-helix-qac-project"></a>

### Analyze all files from Helix QAC Project

SCA Tools trigger QAC analysis for all files from QAC project if neither `ANALYZE_LIST` nor `ANALYZE_FILE` are defined.

<a name="ignore-analysis-exit-codes"></a>

### Ignore analysis exit codes

Parameters described in this section:
- `SKIP_EXIT_ON_ANALYSIS_RETURN_CODES` - list of exit codes to be ignored in QAC Analysis

If the parameter is defined, SCA Tools ignore failures in QAC Analysis. Otherwise, in case of analysis failure, SCA Tools terminate its execution after seeing non-zero analysis exit code.

<a name="create-baseline-diagnostics-suppression-file"></a>

### Create baseline diagnostics suppression file

Parameters described in this section:
- `HELPER_CREATE_BASELINE` - parameter enables baseline creation after analysis

If the parameter is specified, then SCA Tools triggers baseline creation once QAC analysis is finished.
