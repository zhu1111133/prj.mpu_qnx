<!---

Copyright (c) 2009, 2019 Robert Bosch GmbH and its subsidiaries.
This program and the accompanying materials are made available under
the terms of the Bosch Internal Open Source License v4
which accompanies this distribution, and is available at
http://bios.intranet.bosch.com/bioslv4.txt

-->


# SCA Tools

This project comprehends a set of scripts aimed to help out projects to create and maintain their own QAC/Coverity project structures in a flexible and customizable way. This is an alternative to manually configuring the project from commandline.

## Index

  * [About](#about)
  * [Maintainers](#maintainers)
  * [Contributors](#contributors)
  * [License](#license)
  * [How to use it](#use)
  * [How to build and test it](#build)
  * [How to contribute](#contribute)
  * [Used 3rd party Licenses](#licenses)
  * [Used encryption](#encryption)
* [Feedback](#feedback)



## <a name="about">About</a>

  The goal is to have a "standalone" python script that covers all use cases from a project for the QAC/Coverity framework.
  It utilizes a configurable multi-level configuration including the possibility to use a JSON file adapted for the projects needs.
  The helper provides also possibility to find all source files which include given header files, directly or indirectly. This feature is called a delta analysis.

Contents of Interest:

  1. [sca_tools](https://sourcecode.socialcoding.bosch.com/projects/CDF/repos/sca_tools/browse) as submodule of your project or directly add it to your VCS as a tracked file.
  2. [qac.json](#example_json)

  The same script should also be used from Jenkins to have the same reliable configuration and results as a local run.

Check the following link for the [CHANGELOG](changelog.md).

## <a name="maintainers">Maintainers</a>

  * [Ingo Jauch (CC-AD/ESW4)](https://connect.bosch.com/profiles/html/profileView.do?key=fccee294-fb86-40cf-8c78-6917f4a69e13)
  * [André Silva (CC-AD/ESW4)](https://connect.bosch.com/profiles/html/profileView.do?key=da1769d2-3f48-4549-962f-5b711cdc45c9)


## <a name="contributors">Contributors</a>

Get in contact with [the maintainers](#maintainers).


## <a name="license">License</a>

  >	Copyright (c) 2009, 2016 Robert Bosch GmbH and its subsidiaries.
  >	This program and the accompanying materials are made available under
  >	the terms of the Bosch Internal Open Source License v4
  >	which accompanies this distribution, and is available at
  >	http://bios.intranet.bosch.com/bioslv4.txt



## <a name="use">How to use it</a>

### Configuration JSONS and General Variable Handling

Not all attributes need to be given through *commandline*. It is also possible to provide arguments as input through a *configuration json file with common and target level variables*, *environmental variables*. 

Please notice that the following configurations can be changed both in the target levels. So information from the outer scope can actually be reused in the target themselves if they are not available there. The hierarchical lookup works:

  1. A value is looked up in the provided commandline arguments;
  2. If not found, then it is searched at the environment variable level, with the exclusion of usernames and passwords (QAV_PASSWORD, ...)
  3. If not found there, then finally it is looked up in the target configuration level.
  4. If not found, then it is looked up in the general configuration file level.

#### Common Attributes

| Key              | Comment                                                                                                                                  | Example                     |
| ---              | ----                                                                                                                                     | ---                         |
| HELPER_LOGS_PATH | Absolute path or relative to PROJECT_ROOT to where the helper logs will be generated                                                     | build/local_path/logs/      |
| PROJECT_ROOT     | Absolute path to the root folder where all source files are encountered. It is used as a base path for many relative path configurations | C:/Users/jondoe/work/opencv |


During the parse step the comments done with '//' are removed so it is possible to keep a commented .json file. 


#### qac.json


| Key                                   | Command Line Argument                     | Comment                                                                                                                                                             | Example                                           |
| ------------------------------------- | --------------------------------------    | -----------------------------------------------------------------------------------------------------------------------------------------------------------------   | ------------------------------------------------- |
| ACF_FILE                              |                                           | Path relative to project root or absolute to the ACF QAC configuration file                                                                                         | helix/acf/helix_ccda_config_cpp_1.4.acf           |
| ANALYZE_FILE                          | -af / --analyze_file                      | Analyzes the given file                                                                                                                                             |                                                   |
| ANALYZE_LIST                          | -al / --analyse_list                      | Analyzes all files contained in list                                                                                                                                |                                                   |
| ANALYZE_PARAMS                        |                                           | Customizes analysis parameters to QAC's commands                                                                                                                    | --file-based-analysis --force-complete            |
| CLEANUP_ON_CREATE                     | -coc / --cleanup_on_create                | By default defined as true will clean up the QAC_PROJECT_PATH before creating a new project                                                                         | true                                              |
| COMPILER_LIST                         |                                           | List of CCT files corresponding to the individual used targets                                                                                                      | helix/config/cct/GCC_C++11.cct                    |
| CUSTOM_HELP_PATH                      |                                           | If specified this path will be replaced in the rcf file to provide custom help message                                                                              | build/armclang_a53_helix                          |
| EXPORT_FORMAT                         | -ef / --export_format                     | Defines the report export format. Default is xlsx                                                                                                                   |                                                   |
| GENERATE_HTML                         | -html / --generate_html                   | Generate html from reports                                                                                                                                          |                                                   |
| HELPER_CREATE_BASELINE                | -hcb / --helper_create_baseline           | If specified, a baseline will be created after an analysis run                                                                                                      |                                                   |
| HELPER_REMOVE_FILE_LIST               | -hrlf / --helper_remove_file_list         | Give the absolute path or relative path (relative to project repo folder) of a text file OR an array, which contains list of files to be removed from the project   |                                                   |
| HELPER_SUPPRESS_C_HEADER              | -hsc / --helper_suppress_c_header         | If set to a yes value all C headers .h will be ignored in the anaylsis                                                                                              |                                                   |
| HELPER_SUPPRESS_FILE_LIST_A           | -hsfa / helper_suppress_file_list_a       | Give the absolute path or relative path (relative to project repo folder) of a text file OR an array, which contains list of files to be excluded from the analysis |                                                   |
| HELPER_SUPPRESS_FILE_LIST_S           | -hsfs / --helper_suppress_file_list_s     | Give the absolute path or relative path (relative to project repo folder) of a text file OR an array, which contains list of files to be excluded from the sync     |                                                   |
| INPUT_NINJA_JSON                      |                                           | Path to json file to by patched.                                                                                                                                    |                                                   |
| LOCAL_BASELINE_PATH                   | -hsb / --helper_set_baseline              | Relative to project root or absolute. If specified, a baseline file will be used (files.sup), helper arg has priority and will override this: helper_set_baseline   | build/local_path/                                 |
| NCF_FILE                              |                                           | Path relative to project root or absolute to the NCF QAC configuration file                                                                                         | helix/ncf/helix_ccda_config_cpp_naming_1.0.ncf    |
| PROJECT_ROOT                          | -pr / --project_root                      | Path to project, relative from the location of the helper script                                                                                                    |                                                   |
| QAC_BIN_PATH                          | -qac / --qac_bin_path                     | Path to the directory where QAC is installed                                                                                                                        |                                                   |
| QAC_CONFIG_PATH                       | -qaf / --qac_config_path                  | Absolute path or relative to project_root to the QAC preferred configurations search path                                                                           |                                                   |
| QAC_PROJECT_PATH                      | -qap / --qac_project_path                 | Path relative to project root or absolute, without leading slash, this will also be the project name                                                                | build/armclang_a53_helix                          |
| QAC_ANALYSIS_PATH_BLACKLIST           | -quiet                                    | List of Folders to suppress warnings from (-quiet)                                                                                                                  | ["build","dc_apl_test","ip_if","ip_mom","rc_fw"]  |
| QAC_LOGGING_LEVEL                     | -qll / qac_logging_level                  | Set verbosity of the QAC output, can be one of ('NONE', 'ERROR', 'INFO', 'DEBUG', 'TRACE'). Default is 'ERROR'                                                      |                                                   |
| QAC_MODULES                           |                                           | Modules are required to apply analysis filters. Only applies if analysis filters are used                                                                           | ["qacpp-4.4.0"]                                   |
| QAC_SYNC_PATH_BLACKLIST               |                                           | List of Folders which won't appear in the qac project                                                                                                               |                                                   |
| QAC_SYNC_SETTINGS_INCLUDE_PATH        |                                           | List of sync settings used for e.g. -isystem in case of gcc/clang/qnx                                                                                               | ["-isystem"]                                      |
| SKIP_EXIT_ON_ANALYSIS_RETURN_CODES    | -see / skip_exit_on_analysis_return_codes | If set, the script does not exit after an analysis if its one of the specified return codes e.g. -see 3 9                                                           |                                                   |
| SKIP_EXIT_ON_BUILD_RETURN_CODES       | -seb / skip_exit_on_build_return_codes    | If set, the script does not exit after a build when one of the specified return codes is a result e.g. -seb 0 2                                                     |                                                   |
| SYNC_TYPE                             |                                           | One of (JSON, BUILD_LOG, MONITOR)                                                                                                                                   | JSON                                              |
| SYNC_BUILD_COMMAND                    |                                           | Build command that generates a log file, ideally a script, if this field is left empty, no build will be performed                                                  | SET DONTBUILD=true & tools\\jenkins\\build.bat    |
| SYNC_BUILD_LOG_FILE                   | -sjb / --sync_build_log_via_arg           | Either compile_commands.json or the default output of a build log                                                                                                   | build/a_target_dir/compile_commands.json          |
| SYNC_TYPE_JSON_PATH_PATTERN_WHITELIST |                                           | File filter to apply as an inclusion mechanism (whitelist)                                                                                                          | .cpp$                                             |
| RCF_FILE                              |                                           | Path relative to project root or absolute to the RCF QAC configuration file                                                                                         | helix/acf/helix_ccda_config_cpp_1.4.rcf           |
| USE_PYTHON_BUILD_SHELL                | -pbs / --build_shell                      | Uses shell for running a build command                                                                                                                              |                                                   |
| USE_SOURCE_ROOT                       | -sr / -- source_root                      | When set, the SOURCE_ROOT will be defined as a portable one, relative to the root path of the project                                                               |                                                   |
| USE_VSCODE_INTEGRATION                | -vsc / --vscode_integration               | If 'yes', then integrates output into VS-Code                                                                                                                       |                                                   |
| USER_MESSAGES                         |                                           | Path relative to project root or absolute to the user messages config                                                                                               | helix/user_library/user_messages/messages.xml     |
| VCF_FILE                              |                                           | Path relative to project root or absolute to the RCF QAC configuration file                                                                                         | helix/acf/helix_ccda_config_git_1.0.xml           |



#### find_includes.json


| Key                            | COMMAND LINE ARGUMENT                | Comment                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            | Example                                      |
| ------------------------------ | ------------------------------------ | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------- |
| CODE_DIRS_FILE                 | -cdf / --code_dirs_file              | Absolute path or relative path (relative to project repo folder) of a text file OR an array, which contains folders to be searched for find_includes                                                                                                                                                                                                                                                                                                                                                      | C:/path/to/code_dirs.txt                     |
| BLACKLIST_PATTERN              | -bp / --blacklist_pattern            | Absolute path or relative path (relative to project repo folder) of a text file OR an array, which contains blacklist pattern                                                                                                                                                                                                                                                                                                                                                                      | C:/path/to/blacklist_pattern.txt             |
| FIND_INCLUDE_STRATEGY          | -fis / --find_include_strategy       | Defines how many c/cpp files to produce for a given header. Can be one of ('all', 'minimal'). If 'all', a list of all c/cpp which include the given h/hpp/inl files (directly or indirectly) are produced. If 'minimal', then at least one c/cpp file will be produced                                                                                                                                                                                                                             | "all"                                        |
| FROM_LIST                      | -fl / --from_list                    | Absolute path or relative to PROJECT_ROOT to a file OR a list that contains list of source files desired for scan, to determine 'include' directive of a given headers. Every cpp file in the input list is also written to the output list, while for every hpp/inl file in the input list, either _all_ cpp files which (directly or indirectly) include that header file are written to the output list (option "all"), or _one_ such cpp file is written to the output list (option "minimal") | path/to/find_includes_source_files_list.txt  |
| FROM_STDIN                     | -fs / --from_stdin                   | List of source files desired for scan is read in from stdin.                                                                                                                                                                                                                                                                                                                                                                                                                                       |                                              |
| MERGE_BASE                     | -mb / --merge_base                   | Branch the diff is made against                                                                                                                                                                                                                                                                                                                                                                                                                                                                    | origin/develop                               |
| OUTPUT_FILE                    | -of / --output_file                  | Path to a file that contains list of source files desired for scan, to determine 'include' directive of a given headers. In further step this list is used in QAC analysis. If value is not defined, helper will use the value of 'ANALYZE_LIST' parameter.                                                                                                                                                                                                                                        | path/to/sca_tools_file_list.txt             |
| PROJECT_ROOT                   | -pr / --project_root                 | Path to project, relative from the location of the helper script                                                                                                                                                                                                                                                                                                                                                                                                                                   |                                              |
| SOURCE_FILE_EXTENSIONS         |                                      | List of file extensions, to filter files that are considered for scan on 'include' directive of a header files given in input list for 'find_includes' helper target                                                                                                                                                                                                                                                                                                                               | ".cpp", ".c", ".inl"                         |
| SOURCE_FILE_OUTPUT_EXTENSIONS  |                                      | List of file extensions, to filter files that are kept in a 'find_includes' helper target result output                                                                                                                                                                                                                                                                                                                                                                                            | ".cpp", ".c"                                 |
| THIRDPARTY_PREFIXES            | -tp / --thirdparty_prefixes          | Absolute path to a file that contains a list with 3rdparty prefixes that will be excluded from the scan on includes or a list of prefixes                                                                                                                                                                                                                                                                                                                                                          | C:/path/to/exclude_prefixes.txt              |
| TO_STDOUT                      | -ts / --to_stdout                    | List of source files desired for scan plus all files which are dependend on these files, which also will be scanned. This list is written wto stdout.                                                                                                                                                                                                                                                                                                                                              |                                              |

## <a name="example_json"></a>

  _Example qac.json (filepaths are absolute in this case but could be relative to project_root (commandline defined)_
  ```json
{
    "QAC_CONFIG_PATH": "C:/path_to_proj/config",
    "RCF_FILE": "helix_ccda_config_cpp_1.6.rcf",
    "ACF_FILE": "helix_ccda_config_cpp_1.6.acf",
    "VCF_FILE": "helix_ccda_config_git_1.0.xml",

    "test_1_4": {
      "QAC_PROJECT_PATH": "C:/path_to_proj/helix_project",
      "SYNC_BUILD_LOG_FILE": "samples/bin_gcc/compile_commands.json",
      "SYNC_TYPE": "JSON",
      "SYNC_TYPE_JSON_PATH_PATTERN_WHITELIST": "\\.cpp$",
      "SYNC_BUILD_COMMAND": "powershell.exe scripts\\build.ps1 -compiler gcc",
      "ACF_FILE": "C:/path_to_proj/config/acf/helix_ccda_config_cpp_1.4.acf",
      "NCF_FILE": "C:/path_to_proj/config/ncf/helix_ccda_config_cpp_naming_1.0.ncf",
      "USER_MESSAGES": "messages.xml",
      "CUSTOM_HELP_PATH": "",
      "COMPILER_LIST": [
        "GNU_GCC-g++_5.3-x86_64-w64-mingw32-C++-c++11.cct"
      ],
      "ANALYZE_PARAMS": "--file-based-analysis --force-complete -I",
      "QAC_MODULES": ["qacpp-4.5.0"],
      "QAC_SYNC_PATH_BLACKLIST": [],
      "QAC_ANALYSIS_PATH_BLACKLIST": ["build","dc_apl_test","ip_if","ip_vmc","ip_mom","rc_fw"],
      "LOCAL_BASELINE_PATH": "",
      "FROM_LIST": "C:/path_to_proj/find_includes_source_files_list.txt",
      "OUTPUT_FILE": "C:/path_to_proj/sca_tools_file_list.txt",
      "FIND_INCLUDE_STRATEGY": "all",
      "SOURCE_FILE_EXTENSIONS": [".cpp", ".c", ".inl"],
      "SOURCE_FILE_OUTPUT_EXTENSIONS": [".cpp", ".c"],
      "HEADER_EXTENSIONS": [".hpp", ".h", ".inl"],
      "CODE_DIRS_FILE": "",
      "MERGE_BASE": "origin/develop",
      "THIRDPARTY_PREFIXES": "",
      "BLACKLIST_PATTERN": "",
      "UNIT_TEST_FILE_PATTERN": ".*_(test|unittest|cantata)_.*"
    }
}
```

_IF YOU THINK THERE IS A VALUE MISSING PLEASE CONTACT THE MAINTAINERS FIRST BEFORE CHANGING THE SCRIPT_.

### sca_tools.py

Usage is explained in the script help output. Run python sca_tools.py.

It supports the following sub-commands:
* qac - interacts with QAC, supports following sub-commands:
  * create - creates QAC project
  * analyze - analyzes QAC project
  * qaview  - generates QAC analysis qaview report
  * report - generates QAC analysis report
  * gui - opens project in QAC GUI
  * qavupload - uploads QAC project to QAView
  * s101gen - geterates s101 structure
  * state - generates project state report with metrics
  * state_no_metrics - generates project state report without metrics
  * export_state - exports state information
  * fix_ninja_json - removes special characters from a given JSON file
  * filter_qaview - parses the export of QAC for which severity levels are contained in the export and then fail or pass the build on jenkins
* coverity
  * create  - Creates Coverity project
  * analyze - Performs code analysis on a specified project
  * export  - Generates analysis result report
  * upload  - Uploads analysis report and source data to the Coverity Connect database in a specified stream
  * preview_report - Instead of sending files cross-references, and other assets to the Coverity Connect 
	server, this option sends only the defect occurrences. The server returns a commit preview report, 
	which is written in JSON format
  * webapi_export - Exports specified view report from Coverity Connect. If '--include_triage_history' argument 
  is provided, then triage history will be included into view report
  * check_buildlog - Shows project build log
* find_includes - runs find_includes functionality

There are available arguments in the helper below.

### General arguments:

| Argument                              | Comment                                                                                                                                                 | Sources and Type     |
|--------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------|---------------------|
| -d / --debug                          | Enable debug mode.                                                                                                                                      | Arg, Optional        |

### Common arguments for all subcommands

| Argument                 | Comment                                    | Sources and Type |
|-------------------------|-------------------------------------------|-----------------|
| -dp / --datastore_path   | Path to configuration file                 | Arg, Mandatory   |
| -dt / --datastore_target | Target project to pull configurations from | Arg, Mandatory   |
| -pr / --project_root     | Path to project, relative from the location of the helper script | Arg, Optional  |

### SCA helper subcommands that support additional arguments
#### Common arguments for all *qac* subcommands


| Argument                              | Comment                                                                                                                                                 | Sources and Type     |
|--------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------|---------------------|
| -hlp / --helper_logs_path             | Sets the helper logs folder path to an absolute path or relative to PROJECT_ROOT | Arg, Optional        |
| -qac / --qac_bin_path                 | Path to the directory where QAC is installed                                                                                                            | Arg, Optional        |
| -qaf / --qac_config_path                 | Absolute path or relative to project_root to the QAC preferred configurations search path | Arg, Optional        |
| -qap / --qac_project_path             | Path to a QAC project directory                                                                                                                           | Arg, Optional        |
| -qll / --qac_logging_level            | Set verbosity of the QAC output, can be one of ('NONE', 'ERROR', 'INFO', 'DEBUG', 'TRACE'). Default is 'ERROR'                                          | Arg, Optional        |


#### *'create'* subcommand arguments

| Argument                                 | Comment                                                                                                                                                  | Sources and Type      |
| --------------------------------------   | -------------------------------------------------------------------------------------------------------------------------------------------------------- | --------------------- |
| -hsb / --helper_set_baseline             | If specified, it will set an baseline when creating a new project from the baseline path                                                                 | Arg,  Optional        |
| -hsc / --helper_suppress_c_header        | If set to a yes value all C headers .h will be ignored in the anaylsis                                                                                   | Arg,  Optional        |
| -hrlf / --helper_remove_file_list        | Give the absolute path or relative path (relative to project repo folder) of a text file, which contains list of files to be removed from the project    | Arg, File, Optional   |
| -hsfa / --helper_suppress_file_list_a    | Give the absolute path or relative path (relative to project repo folder) of a text file, which contains list of files to be excluded from the analysis  | Arg, File, Optional   |
| -hsfs / --helper_suppress_file_list_s    | Give the absolute path or relative path (relative to project repo folder) of a text file, which contains list of files to be excluded from the sync      | Arg, File, Optional   |
| -pbs / --build_shell                     | Uses shell for running a build command                                                                                                                   | Arg,  Optional        |
| -sjb / --sync_build_log_via_arg          | If specified, it uses the following json build log as input to create a QAC project. It will override the build log settings from the config file        | Arg, Optional         |
| -sr / --source_root                      | When set, the SOURCE_ROOT will be defined as a portable one, relative to the root path of the project                                                    | Arg, Optional         |
| -coc / --cleanup_on_create               | Defines wether the project will be cleansed on creation or not. It is true by default                                                                    | Arg, Optional         |
| -seb / --skip_exit_on_build_return_codes | If set, the script does not exit after a build when one of the specified return codes is a result e.g. -seb 0 2                                          | Arg, Optional         |

#### *'analyze'* subcommand arguments

| Argument                                    | Comment                                                                                                                                                  | Sources and Type      |
| --------------------------------------      | -------------------------------------------------------------------------------------------------------------------------------------------------------- | --------------------- |
| -af / --analyse_file                        | Analyzes the given file                                                                                                                                  | Arg, Optional         |
| -al / --analyse_list                        | Analyzes all files contained in list                                                                                                                     | Arg, Optional         |
| -hcb / --helper_create_baseline             | If specified, a baseline will be created after an analysis run                                                                                           | Arg,  Optional        |
| -see / --skip_exit_on_analysis_return_codes | If set, the script does not exit after an analysis if its one of the specified return codes e.g. -see 3 9                                                | Arg, Optional         |
| -vsc / --vscode_integration                 | If 'yes', then integrates output into VS-Code                                                                                                            | Arg, Optional         |

#### *'qaview'* subcommand arguments

| Argument                              | Comment                                                                                                                                                 | Sources and Type     |
|--------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------|---------------------|
| -ef / --export_format                 | Defines the report export format. Default is xlsx                                                                                                        | Arg, Optional        |
| -sq / --sonarqube                     | Generate output message and MDR report for SonarQube Plugin                                                                                             | Arg, Optional        |
| -html / --generate_html               | Generate html from reports                                                                                                                              | Arg, Optional        |

#### *'qavupload'* subcommand arguments

| Argument                              | Comment                                                                                                                                                 | Sources and Type     |
|--------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------|---------------------|
| -qpn / --qav_project_name             | QAVerify project name                                                                                                                                   | Arg, Optional        |
| -qps / --qav_project_snapshot         | QAVerify project snapshot name                                                                                                                          | Arg, Optional        |
| -qsu / --qav_server_url               | QAVerify server URL                                                                                                                                     | Arg, Optional        |
| -qus / --qav_upload_source            | QAVerify upload source directory                                                                                                                        | Arg, Optional        |

#### *'state'* subcommand arguments

| Argument                              | Comment                                                                                                                                                 | Sources and Type     |
|--------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------|---------------------|
| -ef / --export_format                 | Defines the report export format. Default is xlsx                                                                                                       | Arg, Optional        |
| -html / --generate_html               | Generate html from reports                                                                                                                              | Arg, Optional        |

#### *'state_no_metrics'* subcommand arguments

| Argument                              | Comment                                                                                                                                                 | Sources and Type     |
|--------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------|---------------------|
| -ef / --export_format                 | Defines the report export format. Default is xlsx                                                                                                       | Arg, Optional        |
| -html / --generate_html               | Generate html from reports                                                                                                                              | Arg, Optional        |

#### *'export_state'* subcommand arguments

| Argument                              | Comment                                                                                                                                                 | Sources and Type     |
|--------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------|---------------------|
| -ef / --export_format                 | Defines the report export format. Default is xlsx                                                                                                       | Arg, Optional        |
| -html / --generate_html               | Generate html from reports                                                                                                                              | Arg, Optional        |

#### *'fix_ninja_json'* subcommand arguments

| Argument                              | Comment                                                                                                                                                 | Sources and Type     |
|--------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------|---------------------|
| -inj / --input_ninja_json             | Path to a JSON file that should be modified                                                                                                             | Arg, Mandatory        |

#### *'filter_qaview'* subcommand arguments

| Argument                                      | Comment                                                                          | Sources and Type     |
|-----------------------------------------------|----------------------------------------------------------------------------------|----------------------|
| -qacsv / --qaview_csv                         | Path to qaview CSV export                                                        | Arg, Mandatory       |
| -i / --ignore_ids                             | Error IDs that can be ignored (comma-separated values without whitespaces)       | Arg, Optional        |
| -f{level} / --severity_level_fail_threshold_for_level_{level} | Script will fail if warnings exceed the provided threshold (where {level} in 0..9) | Arg, Optional        |

#### Common arguments for all *coverity* subcommands

| Argument                        | Comment                                                           | Sources and Type |
|---------------------------------|-------------------------------------------------------------------|------------------|
| -cpp / --coverity_project_path  | This value overrides the project path specified in json datastore | Arg, Optional    |
| -cbp / --coverity_bin_path      | Absolute path to the directory where Coverity binaries are        | Arg, Optional    |
| -qll-/--qac_logging_level       | Set verbosity of the Coverity output, can be one of ('NONE', 'ERROR', 'INFO', 'DEBUG', 'TRACE'). Default is 'ERROR'                                                                                    | Arg, Optional    |

#### *'create'* subcommand arguments
| Argument                        | Comment                                                           | Sources and Type |
|---------------------------------|-------------------------------------------------------------------|------------------|
| -pbs / --build_shell            | Use python build shell for running the build command              | Arg, Optional    |
| -see / --skip_exit_on_error     | Ignore errors and continue execution                              | Arg, Optional    |

#### *'export'* subcommand arguments
| Argument                        | Comment                                                           | Sources and Type |
|---------------------------------|-------------------------------------------------------------------|------------------|
| -ef / --export_format           | Defines the baseline export format ('xlsx', 'csv')                | Arg, Optional    |
| -html / --generate_html         | Generate html from reports                                        | Arg, Optional    |

#### *'preview_report'* subcommand arguments
| Argument                        | Comment                                                           | Sources and Type |
|---------------------------------|-------------------------------------------------------------------|------------------|
| -ef / --export_format           | Defines the baseline export format ('xlsx', 'csv')                | Arg, Optional    |
| -html / --generate_html         | Generate html from reports                                        | Arg, Optional    |

#### *'webapi_export'* subcommand arguments
| Argument                        | Comment                                                           | Sources and Type |
|---------------------------------|-------------------------------------------------------------------|------------------|
| -ef / --export_format           | Defines the baseline export format ('xlsx', 'csv')                | Arg, Optional    |
| -html / --generate_html         | Generate html from reports                                        | Arg, Optional    |
| -ith / --include_triage_history | Include triage history into the report from Coverity View.        | Arg, Optional    |


### Find-includes subcommand arguments

| Argument                        | Comment                                                                                                                                                                                                                                                                 | Sources and Type      |
| ------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------                                                                                                                | --------------------- |
| -cdf / --code_dirs_file         | Absolute path to a file that contains a list with folders (relative to the repo root) that should be scanned on includes.                                                                                                                                               | Arg, Optional         |
| -fis / --find_include_strategy  | Specify how many c/cpp files to produce for a given header. Can be one of ('all', 'minimal'). If 'all', a list of all c/cpp which include the given h/hpp/inl files (directly or indirectly) are produced. If 'minimal', then at least one c/cpp file will be produced. | Arg, Optional         |
| -fl / --from_list               | Path to a file that contains list of source files desired for scan, to determine 'include' directive of a given headers.                                                                                                                                                | Arg, Optional         |
| -fs / --from_stdin              | Read list of source files that are desired for scan on includes from stdin.                                                                                                                                                                                             | Arg, Optional         |
| -bp / --blacklist_pattern       | Absolute path to a file that contains only one line with a pattern for the file blacklist pattern.                                                                                                                                                                      | Arg, Optional         |
| -hlp / --helper_logs_path       | Sets the helper logs folder path to an absolute path or relative to PROJECT_ROOT                                                                                                                                                                                        | Arg, Optional         |
| -mb / --merge_base              | Branch the diff is made against, default is 'origin/develop'.                                                                                                                                                                                                           | Arg, Optional         |
| -of / --output_file             | Path to a file, which is appended with list of source files, produced by 'find_includes' helper target.                                                                                                                                                                 | Arg, Optional         |
| -tp / --thirdparty_prefixes     | Absolute path to a file that contains a list with 3rdparty prefixes that will be excluded from the scan on includes.                                                                                                                                                    | Arg, Optional         |
| -ts / --to_stdout               | Write result list of source files produced by 'find_includes' helper tartget to stdout.                                                                                                                                                                                 | Arg, Optional         |

### QAC BASELINE WORKFLOW

To properly use the script adhere to the following steps:
1. Create a prqa project with the helper and run an analysis with the arg to create a baseline.
2. Store/share baseline somewhere. I recommend to check it in with the other prqa script configuration.
3. Reference the location of the baseline in the json or pass it as argument when you create a NEW project that you want to analyse against a base line.
4. Run an analyse against a project configured with a baseline.


## <a name="build">How to build and test it</a>

No need to build. For requirements check the included [requirements.txt](https://sourcecode.socialcoding.bosch.com/projects/CDF/repos/sca_tools/browse/requirements.txt).
To install the python requirements use on the [sca_tools](https://sourcecode.socialcoding.bosch.com/projects/CDF/repos/sca_tools/browse) folder:

  > pip3 install -r requirements.txt

Be sure to check if the pip3 executable points to your python preferred interpreter.

To run the unit tests for this project simply run the following command on the [sca_tools](https://sourcecode.socialcoding.bosch.com/projects/CDF/repos/sca_tools/browse) folder:

  > python -m unittest


To run the integration tests for this project simply run the following command on the [qac_helper](https://sourcecode.socialcoding.bosch.com/projects/CDF/repos/qac_tools/browse/qac_helper) folder:

  > python run_integration_tests.py

In both case be sure to check if the python interpreter version in usage is Python 3.6 or more and if it is the intended version to be used.

To test if the script works you should once verify the created QAC/Coverity project in the GUI and check for the included files. For troubleshooting log at the analysis log files as provided by the script during execution.

## <a name="contribute">How to contribute</a>

If you want to use this setup or contribute, please first contact the [Maintainers](#maintainers).


## <a name="licenses">Used 3rd party Licenses</a>

None


Software | License
------------------
[Apache Felix](http://felix.apache.org/) | [Apache 2.0 License](http://www.apache.org/licenses/LICENSE-2.0.txt)


## <a name="encryption">Used encryption</a>

Declaration of the usage of any encryption (see BIOS Repository Policy §4.a ).



## <a name="feedback">Feedback</a>

Get in contact with the [Maintainers](#maintainers), e.g. via email or via the [coding rules T&R project](https://rb-tracker.bosch.com/tracker/projects/CDF/summary).

<!---

Copyright (c) 2009, 2019 Robert Bosch GmbH and its subsidiaries.
This program and the accompanying materials are made available under
the terms of the Bosch Internal Open Source License v4
which accompanies this distribution, and is available at

http://bios.intranet.bosch.com/bioslv4.txt
-->

