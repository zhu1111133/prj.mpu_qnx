# QAC Sync

Click [here](readme.md) to go back to the manual.

- [QAC Sync](#qac-sync)
    - [Helix QAC Project population](#helix-qac-project-population)
      - [Suppress build command return codes](#suppress-build-command-return-codes)
      - [Using extracted data from build process - MONITOR sync type](#using-extracted-data-from-build-process---monitor-sync-type)
      - [Using JSON compilation database - JSON sync type](#using-json-compilation-database---json-sync-type)
        - [Generating JSON compilation database using specified shell command automatically](#generating-json-compilation-database-using-specified-shell-command-automatically)
        - [Adaption of JSON compilation database with MSVC specific symbols](#adaption-of-json-compilation-database-with-msvc-specific-symbols)
        - [Filtering JSON compilation database](#filtering-json-compilation-database)
        - [Path validation in JSON compilation database](#path-validation-in-json-compilation-database)
      - [Using extracted data from build log - BUILD\_LOG sync type](#using-extracted-data-from-build-log---build_log-sync-type)
        - [Generating build log using specified shell command automatically](#generating-build-log-using-specified-shell-command-automatically)
        - [Filtering build log](#filtering-build-log)
        - [Removing files from Helix QAC Project](#removing-files-from-helix-qac-project)
      - [Baseline diagnostics suppression](#baseline-diagnostics-suppression)
      - [Setting compiler extra option to specific directories](#setting-compiler-extra-option-to-specific-directories)

<a name="helix-qac-project-population"></a>

### Helix QAC Project population

Helix QAC Project population is a part of [QAC Project creation](qac_create.md) and can be performed by running `qac sync` command. This capability allows synchronization of already configured Helix QAC Project (one that has `prqaproject.xml` created).

Project populating consists of the following parts:
- Configuration of QAC software
  - Ensure license servers are configured
  - Setting maximum CPus to be used in analysis
- Generating project populating input file (for `JSON` or `BUILD_LOG` sync types only)
- (Optional) Filtration of project populating input file
- (Optional) Baseline configuration
- Populating files to QAC project
- (Optional) Removing files from project

Helix QAC supports different ways of adding files to QAC Projects. All of them are supported in SCA Tools and can be configured via `SYNC_TYPE` parameter

Parameters described in this section:
- `SYNC_TYPE` - project synchronization type. Possible synchronization types are `MONITOR`, `JSON` and `BUILD_LOG`
- `SYNC_BUILD_COMMAND` - shell command that either generates a build log file, `compile_commands.json`, or builds project sources
  - `USE_PYTHON_BUILD_SHELL` - defines whether the command is  executed through the `SHELL` or not
- `SYNC_BUILD_LOG_FILE` - path to either `compile_commands.json` or `build log`
- `QAC_DISABLE_OPTIMIZATION` - disables Helix QAC Project optimization during project population

Project optimization (controlled by `QAC_DISABLE_OPTIMIZATION` flag) may significantly reduce the size of `prqaproject.xml` file by deduplicating `Include paths` and `Definitions` dependencies by moving any shared data from individual files to parent folders, what greatly impacts the performance of Helix QAC.

According to the synchronization type specified for adding files to the project additional parameters are used:
- `SYNC_BUILD_COMMAND` - mandatory for `MONITOR` and optional for `JSON` and `BUILD_LOG`
- `SYNC_BUILD_LOG_FILE` - mandatory for `JSON` and `BUILD_LOG`

<a name="suppress-build-command-return-codes"></a>

#### Suppress build command return codes

Parameters described in this section:
- `SKIP_EXIT_ON_BUILD_RETURN_CODES` - list of return codes to be ignored when executing `SYNC_BUILD_COMMAND`

In case `SKIP_EXIT_ON_BUILD_RETURN_CODES` is specified, SCA ignores return codes of `SYNC_BUILD_COMMAND` execution defined in this parameter and continues execution.

<a name="using-extracted-data-from-build-process---monitor-sync-type"></a>

#### Using extracted data from build process - MONITOR sync type

Process MONITORing works by recognizing compiler processes that are spawned by a build process (started from `SYNC_BUILD_COMMAND`), analyzing files as they are added to the project.

<a name="using-json-compilation-database---json-sync-type"></a>

#### Using JSON compilation database - JSON sync type

Synchronization can be carried out using a file that is a JSON compilation database (`compile_commands.json`).

Where compile_commands.json content is:
```
[
{
    "directory": "/home/user/src",
    "command": "g++ -std=c++11 -I . source.cpp",
    "file": "/home/user/src/source.cpp"
},
...
]
```

<a name="generating-json-compilation-database-using-specified-shell-command-automatically"></a>

##### Generating JSON compilation database using specified shell command automatically

When `SYNC_BUILD_COMMAND` is specified, SCA Tools will automatically execute it to generate JSON compilation database (`compile_commands.json`).
In case `SYNC_BUILD_COMMAND` is not specified, SCA Tool try to read `SYNC_BUILD_LOG_FILE`. In case there is no `SYNC_BUILD_LOG_FILE` present, SCA Tools execution will be failed.

<a name="adaption-of-json-compilation-database-with-msvc-specific-symbols"></a>

##### Adaption of JSON compilation database with MSVC specific symbols

Older versions of CMake generate `compile_commands.json` for MSVC CL compiler with specific symbols. Such JSON files have to be modified before using in QAC. There are no additional steps required. SCA Tools do this automatically when the symbols are found in JSON files. It happens prior to any processing of `compile_commands.json` file. SCA Tools store the processed JSON file in the same directory where the original file is located but with suffix `.fixed.json`. For instance, if original file is `compile_commands.json` then resulting one is `compile_commands.json.fixed.json`

<a name="filtering-json-compilation-database"></a>

##### Filtering JSON compilation database

Parameters described in this section:
- `SYNC_TYPE_JSON_PATH_PATTERN_WHITELIST` - File filter to apply as an inclusion mechanism (whitelist)
- `HELPER_SUPPRESS_FILE_LIST_S` - file filter to apply as an exclusion mechanism. Absolute path or relative to `PROJECT_ROOT` path of a text file OR an array, which contains list of files to be filtered out from `compile_commands.json` before populating the project

The parameters listed above allow to make preliminary filtering of `compile_commands.json` before passing it to QAC to populate the project. Any type of the mentioned filtering is enabled only if related parameter is defined. If both parameters are defined, then the filtering is done in the following order:
- Inclusion. Result is in the same directory where the original file is located but with `.tmp` file extension. E.g. `compile_commands.json.tmp`
- Exclusion. Result is in the same directory in the same directory where the original file is located but with `.fil` file extension. E.g. `compile_commands.json.fil` or `compile_commands.json.tmp.fil` (if inclusion was executed before).

Once filtering is done, the resulting file that is used to populate QAC project is stored in `HELPER_LOGS_PATH/build/compile_commands.json` directory.

<a name="path-validation-in-json-compilation-database"></a>

##### Path validation in JSON compilation database

Parameters described in this section:
- `QAC_IGNORE_PATH_VALIDATION` - Ignores file path validation results in project populating

The parameter is available as CLI option and environment variable.
Path validation works with file field of the JSON compilation database. It reads the value, checks if path exists and is readable, and checks if it is under `PROJECT_ROOT`.
If any of these checks is failed, execution is stopped, unless `QAC_IGNORE_PATH_VALIDATION` is set. If the parameter is set, then warning is printed together with list of the paths, which do not satisfy the conditions.

<a name="using-extracted-data-from-build-log---build_log-sync-type"></a>

#### Using extracted data from build log - BUILD_LOG sync type

This synchronization type allows you to add data using a build log. If your build system is able to generate a build log that abides by the following constraints:
- The build log is newline-separated for each source file that was compiled
- The lines that contain a path to a source file also contain include paths and macro Definitions needed to compile the file

<a name="generating-build-log-using-specified-shell-command-automatically"></a>

##### Generating build log using specified shell command automatically

When `SYNC_BUILD_COMMAND` is specified, SCA Tools will automatically execute it to generate build log. In case `SYNC_BUILD_COMMAND` is not specified, SCA Tool try to read `SYNC_BUILD_LOG_FILE`. In case there is no `SYNC_BUILD_LOG_FILE` present, SCA Tools execution will be failed.

<a name="filtering-build-log"></a>

##### Filtering build log

Parameters described in this section:
- `HELPER_SUPPRESS_FILE_LIST_S` - file filter to apply as an exclusion mechanism. Absolute path or relative (to project repository folder) path of a text file OR an array, which contains list of files to be filtered out from build log

Filtering is enabled only if `HELPER_SUPPRESS_FILE_LIST_S` parameter is defined.
Result is created in the same directory in the same directory where the original file is located but with `.fil` file extension. E.g. `build.log.fil`.

Once filtering is done, the resulting file that is used to populate QAC project is stored in `HELPER_LOGS_PATH/build/build.log` directory.

<a name="removing-files-from-helix-qac-project"></a>

##### Removing files from Helix QAC Project

Parameters described in this section:
- `HELPER_REMOVE_FILE_LIST` - list of files to be removed from Helix QAC Project

Creates via file at `HELPER_LOGS_PATH/suppressions/remove_file_list.via` which contains list of files from `HELPER_REMOVE_FILE_LIST` and passes it to `qacli` to remove them from project.

<a name="baseline-diagnostics-suppression"></a>

#### Baseline diagnostics suppression

Baseline diagnostics suppression is used to suppress old diagnostic warnings when the decision has been made to begin a new cycle of development.

Parameters described in this section:
- `LOCAL_BASELINE_PATH` - path relative to project root or absolute. If specified, a baseline file will be used (files.sup).

The flow of setting QAC baseline via SCA Tools consist of the following steps:
- Checks `LOCAL_BASELINE_PATH` parameter if it holds local or network share path
- Validates baseline
    - Checks if baseline file is already created and exist in QAC project
    - In case baseline already created and exist in QAC project:
        - Compares hashsums from metadata files of existing one and one from `LOCAL_BASELINE_PATH`
        - Copies or uses existing baseline file, based on metadata file comparison result
    - In case baseline file does not exist in QAC project:
        - Copies baseline file from `LOCAL_BASELINE_PATH` to the QAC project target directory
- Sets the baseline for the analysis

To configure and use a baseline for QAC analysis (e.g. to suppress already known warnings) the parameter above has to be specified.

*NOTE: `LOCAL_BASELINE_PATH` can hold a value of Network Share path.*

<a name="setting-compiler-extra-option-to-specific-directories"></a>

#### Setting compiler extra option to specific directories

Starting from version 2022.1 QAC supports `qacli project files` command, which allows to set compiler options on specific files and directories
in QAC project. This options are similar to options defined in CCT, except that CCT compiler options are applied to whole project.
Compiler extra options are applied per configured components, therefor, at least one component must be set via `QAC_MODULES` to apply extra
options.

Parameters described in this section:
- `QAC_COMPILER_EXTRA_OPTIONS` - List of directory-specific compiler options, defined in JSON-like format, where key represents directory and value is a list of options.
Parameter can be set in SCA Tools datastore configuration file. Below is example of `QAC_COMPILER_EXTRA_OPTIONS` parameter value:

```json
"QAC_COMPILER_EXTRA_OPTIONS": [
    {
        "src/DriveAnalyzer": [
            "-d \"__int16=short\"",
            "-d \"__int32=int\""
        ]
    }
]
```
