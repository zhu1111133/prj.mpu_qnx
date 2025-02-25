# Find Includes Manual

Click [here](readme.md) to go back to the manual.

- [Find Includes Manual](#find-includes-manual)
  - [Generating list of compilation units which include specific header files directly or indirectly](#generating-list-of-compilation-units-which-include-specific-header-files-directly-or-indirectly)
    - [Options to specify input value](#options-to-specify-input-value)
      - [Read from standard input stream](#read-from-standard-input-stream)
      - [List of header files as text file](#list-of-header-files-as-text-file)
      - [Use list of changed header files from Version Control System](#use-list-of-changed-header-files-from-version-control-system)
    - [Limiting search paths to provided directories](#limiting-search-paths-to-provided-directories)
    - [Selecting searching strategy](#selecting-searching-strategy)
  - [Filtering found compilation units](#filtering-found-compilation-units)
  - [Generating report with compilation units which include specific header file directly or indirectly](#generating-report-with-compilation-units-which-include-specific-header-file-directly-or-indirectly)

<a name="generating-list-of-compilation-units-which-include-specific-header-files-directly-or-indirectly"></a>

## Generating list of compilation units which include specific header files directly or indirectly

Find Includes allow to find all source files which include given header files.
The command supports 2 use cases:
- find all source files which include given header files
- generate mapping between source files and header files they include

By default, find_includes looks for translation units that directly or indirectly include given source file.

Parameters described in this section:
- `PROJECT_ROOT` - Absolute or relative to current working directory path to the root folder where all source files are encountered. It is used as a base path for many relative path configurations. Usually this is a root of an SCM repository
- `HEADER_EXTENSIONS` - List of header extensions to find includes from. By default, is (".hpp", ".h", ".inl")
- `SOURCE_EXTENSIONS` - List of file extensions, to filter files that are considered for scan on 'include' directive of a header files given in input list

Find includes works with 2 file types: sources and headers.
By default, all files with extensions:
- ".hpp", ".h", ".inl" are considered as headers (can be included). It can be overridden via `HEADER_EXTENSIONS`
- ".cpp", ".c", ".inl" are considered as sources (can include). It can be overridden via `SOURCE_EXTENSIONS`

<a name="options-to-specify-input-value"></a>

### Options to specify input value

Find Includes command supports several ways to obtain list of files to search translation units for (in descending priority).

<a name="read-from-standard-input-stream"></a>

#### Read from standard input stream

Parameters described in this section:
- `FROM_STDIN` - Read file list from stdin. Otherwise, the file list is taken from git diff of the current branch in the repository and its merge-base with origin/develop

If `FROM_STDIN` is specified, then `find_includes` reads the list of files from standard input one by line.

<a name="list-of-header-files-as-text-file"></a>

#### List of header files as text file

Parameters described in this section:
- `FROM_LIST` - Read file list from the specified input file. Can be absolute or relative to `PROJECT_ROOT`.


If `FROM_LIST` is provided, `find_includes` reads the list of files from `FROM_LIST` file. Otherwise, the list of source files is taken from the git diff of the current branch in the repository and its merge-base with `origin/develop`.

<a name="use-list-of-changed-header-files-from-version-control-system"></a>

#### Use list of changed header files from Version Control System

Parameters described in this section:
- `MERGE_BASE` - Branch the diff is made against, default is origin/develop
- `FIND_INCLUDES_GIT_SUBMODULES` - Enables git diff for submodules recursively. False by default
- `FIND_INCLUDES_GIT_DIFF_FILTER` - Git diff filter used to identify changed files. It is 'rd' by default
- `FIND_INCLUDES_GIT_DIFF_LOCAL_CHANGES` - Includes locally changed files into the list of files used as an input data

If neither `FROM_STDIN` nor `FROM_LIST` are provided, then, by default, the command generates list of files using `git` utility by getting diff between `HEAD` and `origin/develop` branch. Branch name can be changed via `MERGE_BASE` parameter.

If `FIND_INCLUDES_GIT_SUBMODULES` is defined, then all git submodules of the repository will be queried for changes recursively as well. The feature is disabled by default.
If `FIND_INCLUDES_GIT_DIFF_LOCAL_CHANGES` is defined, all locally modified and staged for commit files will be included into the generated list of files for the processing. Untracked files are not included into the list.

<a name="limiting-search-paths-to-provided-directories"></a>

### Limiting search paths to provided directories

Parameters described in this section:
- `CODE_DIRS_FILE` - Absolute path to a file that contains a list with folders (relative to the repo root) that should be scanned on includes.

By default, all directories from `PROJECT_ROOT` except the '.git' are used to search source files.
The list of directories can be overridden using `CODE_DIRS_FILE` parameter.

<a name="selecting-searching-strategy"></a>

### Selecting searching strategy

Parameters described in this section:
- `FIND_INCLUDE_STRATEGY` - Specify how many c/cpp files with the given h/hpp/inl files included (directly or indirectly) to return. Possible values ('all', 'minimal')

For 'all' SCA returns a list of ALL c/cpp found. This is recommended when hpp/inl files contain C/C++ template code.

For 'minimal', a MINIMAL set of c/cpp is returned. That means no more than one source file will be found for each given headers (if they are included).

<a name="filtering-found-compilation-units"></a>

## Filtering found compilation units

Find includes command supports several types of filtering files from processing and reporting.

Parameters described in this section:
- `BLACKLIST_PATTERN` - Absolute path to a file that contains only one line with a regex blacklist pattern
- `THIRDPARTY_PREFIXES` - Absolute path to a file that contains a list with 3rdparty prefixes to be excluded from the scan on includes

Find includes command filters out all the files whose names match the patterns from the `BLACKLIST_PATTERN` list.

If a file has a prefix from the list specified via `THIRDPARTY_PREFIXES`, then it is considered as third party's one and not belonging to the source code to be scanned.

<a name="generating-report-with-compilation-units-which-include-specific-header-file-directly-or-indirectly"></a>

## Generating report with compilation units which include specific header file directly or indirectly

Parameters described in this section:
- `WITH_MAPPING_REPORT` - Changes find_includes behavior to generate a mapping headers to compilation units report. It accepts a path to the resulted report file
- `SOURCE_OUTPUT_EXTENSIONS` - List of file extensions, to filter files that are kept in a result output
- `OUTPUT_FILE` - The file path to write result list of source files to. Absolute or relative to repo root paths can be used
- `TO_STDOUT` - Write results to stdout instead of file

If `TO_STDOUT` is specified, then `find_includes` command additionally prints the report to standard output in the comma separated format: one header file and one translation unit per line. Otherwise, the results will be written only to the file specified in `OUTPUT_FILE`.

If `WITH_MAPPING_REPORT` is specified, then `find_includes` command generate a report in Excel spreadsheet format with mapping of all header files found in `CODE_DIRS_FILE` directories to translation units which include them.

Filtering based on `THIRDPARTY_PREFIXES` value is enabled for mapping report generation.
