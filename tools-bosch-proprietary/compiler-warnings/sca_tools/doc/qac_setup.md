# QAC Setup

Click [here](readme.md) to go back to the manual.

- [QAC Setup](#qac-setup)
  - [Helix QAC project setup](#helix-qac-project-setup)
    - [Naming your project](#naming-your-project)
    - [Setting the root directory of sources](#setting-the-root-directory-of-sources)
    - [Choosing the compulsory Helix QAC configuration files](#choosing-the-compulsory-helix-qac-configuration-files)
      - [Working with multiple configuration files of the same type](#working-with-multiple-configuration-files-of-the-same-type)
      - [Configuration files pre-validation](#configuration-files-pre-validation)
        - [Check if QAC components specified in ACF configuration files are available in QAC installation](#check-if-qac-components-specified-in-acf-configuration-files-are-available-in-qac-installation)
    - [Working with help pages from custom locations](#working-with-help-pages-from-custom-locations)
      - [Setting the file extensions for sources](#setting-the-file-extensions-for-sources)
      - [Filter out individual files or folders from the project synchronization](#filter-out-individual-files-or-folders-from-the-project-synchronization)
      - [Suppress the generation of diagnostic and metrics output for the specified file or files in the specified path](#suppress-the-generation-of-diagnostic-and-metrics-output-for-the-specified-file-or-files-in-the-specified-path)

<a name="helix-qac-project-setup"></a>

## Helix QAC project setup

Helix QAC Project setup is a part of [QAC Project creation](qac_create.md) and can be performed by running `qac setup` command, configurable by command line parameters, environment variables and JSON formatted configuration file.

QAC Project setup in SCA Tools contains the following steps:
- Configuration of QAC software
  - Ensure license servers are configured
  - Setting maximum number of CPUs to be used in analysis
- Directory tree creation
- Components compatibility verification
- Configuration files verification
- (Optional) Linking help pages to warnings
- Generating QAC Project configuration
  - Source code root path
  - C files extension
  - `INCLUDE_PATH` synchronization settings
  - Exclude filter for QAC modules
- (Optional) Running post-create QACLI commands
- (Optional) Configuring suppression

Parameters described in this section:
- `IGNORE_VALIDATION` - bypass project and components configuration validation
- `MAXIMUM_PARALLEL_WORKERS` - sets the number of CPUs to be used in analysis
- `CLEANUP_ON_CREATE` - enables cleaning up of `QAC_PROJECT_PATH` files
- `QACLI_POST_CREATE_COMMANDS` - list of `qacli` commands to be executed after Helix QAC project creation

In some cases, it can be useful to run certain `qacli` commands right after QAC project is created. Provide list of necessary commands without including path to the `qacli` executable, as SCA Tools automatically adds path to an executable according to the Helix QAC version that was used during project creation.

<a name="naming-your-project"></a>

### Naming your project

Parameters described in this section:
- `QAC_PROJECT_PATH` - relative to project root or absolute path, without leading slash. This parameter is also used as a project name

<a name="setting-the-root-directory-of-sources"></a>

### Setting the root directory of sources

Parameters described in this section:
- `PROJECT_ROOT` - Absolute or relative to current working directory path to the root folder where all source files are encountered. It is used as a base path for many relative path configurations. Usually this is a root of an SCM repository

<a name="choosing-the-compulsory-helix-qac-configuration-files"></a>

### Choosing the compulsory Helix QAC configuration files

Parameters described in this section:
- `ACF_FILE` - absolute or relative to project root path to the ACF QAC configuration file(s)
- `VCF_FILE` - absolute or relative to project root path to the VCF QAC configuration file
- `NCF_FILE` - absolute or relative to project root path to the NCF QAC configuration file(s)
- `RCF_FILE` - absolute or relative to project root path to the RCF QAC configuration file(s)
- `COMPILER_LIST` - absolute or relative to project root path to the CCT QAC configuration file(s)
- `USER_MESSAGES` - absolute or relative to project root path to the user messages QAC configuration file(s)

There are certain compulsory configuration parameters that must be chosen when creating a Helix QAC project:
1. COMPILER_LIST
2. ACF_FILE
3. RCF_FILE
In case these files are not specified, SCA Tools execution will be terminated.

<a name="working-with-multiple-configuration-files-of-the-same-type"></a>

#### Working with multiple configuration files of the same type

SCA Tools supports working with multiple configuration files of the same type. SCA merges them into a single file in runtime and uses it as main configuration source. Below is a list of configuration files that support merging and short description on how the merging mechanism works for a particular configuration type:
- `ACF_FILE`
  - XML structured files
  - Merging is done based on `components` and `components_settings` XML elements
  - Merged file is saved at path `QAC_PROJECT_PATH/configuration/merged_analysis_configs.acf`
- `NCF_FILE`
  - Text files
  - Merging is done by addition of file contents
  - Merged file is saved at path `QAC_PROJECT_PATH/configuration/merged_ncf.ncf`
- `RCF_FILE`
  - XML structured files
  - Merging is done based on a set of XML elements:
    - `rulegroup` - this element must be unique in each RCF file. Overlapping of `rulegroup` in merging files will cause failure of SCA Tools execution with appropriate exit code
    - `message` - merging only if `mapped` attribute of `message` element equal to 'yes'
  - Merged file is saved at path `QAC_PROJECT_PATH/configuration/merged_coding_rules.rcf`
- `USER_MESSAGES`
  - XML structured files
  - Merging is done based on `component` attribute of `messages` XML element
  - `id` attribute of `message` elements of merging files must be unique, otherwise SCA Tools will fail with appropriate exit code
  - Merged file is saved at path `QAC_PROJECT_PATH/configuration/merged_coding_rules.rcf`

<a name="configuration-files-pre-validation"></a>

#### Configuration files pre-validation

SCA Tools has a capability of configuration files pre-validation before the actual execution of QAC project creation.
In case of any configuration file (ACF, VCF, NCF, RCF, USER_MESSAGES or CUSTOM_HELP_PATH) is defined and does not exist, SCA Tools execution will be terminated.

<a name="check-if-qac-components-specified-in-acf-configuration-files-are-available-in-qac-installation"></a>

##### Check if QAC components specified in ACF configuration files are available in QAC installation

SCA Tools automatically scans ACF file for any missing QAC components. Currently, SCA Tools checks the version of component installed, compares it with modules from ACF file and with components defined in `QAC_MODULES`. So, each component should have the same version in ACF file, QAC components folder and `QAC_MODULES`. In case of any mismatching of version, SCA Tools execution will be terminated.

Example of SCA Tools behavior based of modules definition:

| QAC_MODULES                 | Modules in ACF                 | Modules in components folder | SCA Tools behavior                                                       |
| --------------------------- | ------------------------------ | ---------------------------- | ------------------------------------------------------------------------ |
| [qac-9.8.0, qacpp-9.8.0]    | [qac-9.8.0, qacpp-9.8.0]       | [qac-9.8.0, qacpp-9.8.0]     | Successful check (component versions matched)                            |
| [qac-9.8.0, qacpp-9.8.0]    | [qac-9.8.0, qacpp-9.7.0]       | [qac-9.8.0, qacpp-9.8.0]     | Failed check (qacpp-9.7.0 is expected, but only qacpp-9.8.0 installed)   |
| [qac-9.8.0, qacpp-9.8.0]    | [qac-9.8.0, qacpp-9.8.0]       | [qac-9.8.0, qacpp-9.7.0]     | Failed check (qacpp-9.8.0 is not installed in QAC)                       |

<a name="working-with-help-pages-from-custom-locations"></a>

### Working with help pages from custom locations

Parameters described in this section:
- `HELP_PAGES_ROOT_DIR` - path to a directory where help pages in HTML format are located. If specified, it creates custom `RCF_FILE` and `USER_MESSAGES` configuration files where paths to help pages are set for all messages accordingly
- `CUSTOM_HELP_PATH` - checks and enables Bosch Custom Help in the `RCF_FILE` and `USER_MESSAGES`, if configuration files support the feature. If specified, this path will be replaced in the mentioned configuration files to provide custom help message.

In case `HELP_PAGES_ROOT_DIR` is specified:
- For each `rule` XML element in `RCF_FILE` configuration file corresponding (based on rule id) link to the custom help page is written to a `help` attribute of the element
- For each `messsage` XML element in `USER_MESSAGES` configuration file corresponding (based on message id) link to the custom help page is written to a `help` attribute of the element

In case `CUSTOM_HELP_PATH` is specified:
- For each `rule` XML element in `RCF_FILE` configuration file, only in case `help` attribute contains "__bosch_help__" keyword, then value of `help` attribute is replaced with `CUSTOM_HELP_PATH`
- For each `messsage` XML element in `USER_MESSAGES` configuration file, only if `help` attribute contains "__bosch_help__" keyword, then value of `help` attribute is replaced with `CUSTOM_HELP_PATH`

In case `USER_MESSAGES` file contains "__qa_help__" or/and "__component_path__" keyword(s), they will be replaced with built-in QAC links from `QAC_BIN_PATH`.

<a name="setting-the-file-extensions-for-sources"></a>

#### Setting the file extensions for sources

Parameters described in this section:
- `C_FILES_ANALYZED_AS_C` - Enable analysis of C files as C instead of C++. By default, the C files are analyzed according to the C++ configs

According to default behavior all source files in project with '.c' extension, that are considered for analysis, will be analyzed as C++. Define `C_FILES_ANALYZED_AS_C` parameter to change analysis target language to C language for these files.

<a name="filter-out-individual-files-or-folders-from-the-project-synchronization"></a>

#### Filter out individual files or folders from the project synchronization

Parameters described in this section:
- `QAC_SYNC_SETTINGS_INCLUDE_PATH` - list of compiler flags to be used. E.g. -isystem in case of gcc/clang/qnx
- `QAC_SYNC_PATH_BLACKLIST` - list of files and folders to be excluded from project synchronization

Currently SCA Tools support `INCLUDE_PATH` and `FILE_FILTER` QAC built-in synchronization settings.
It is possible to pass sync settings values via the following parameters:
- for `INCLUDE_PATH` via `QAC_SYNC_SETTINGS_INCLUDE_PATH`
- for `FILE_FILTER` via `QAC_SYNC_PATH_BLACKLIST`

<a name="suppress-the-generation-of-diagnostic-and-metrics-output-for-the-specified-file-or-files-in-the-specified-path"></a>

#### Suppress the generation of diagnostic and metrics output for the specified file or files in the specified path

Parameters described in this section:
- `HELPER_SUPPRESS_C_HEADER` - if enabled, all C headers `.h` will be ignored in the analysis
- `HELPER_SUPPRESS_FILE_LIST_A` - file filter to apply as an exclusion mechanism. Absolute path or relative (to project repo folder) path of a text file OR an array, which contains list of files to be excluded from the analysis
