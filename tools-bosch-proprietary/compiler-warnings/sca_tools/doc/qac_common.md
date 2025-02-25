# QAC Common

- [QAC Common](#qac-common)
  - [SCA Tools QAC common initialization procedure](#sca-tools-qac-common-initialization-procedure)

<a name="sca-tools-qac-common-initialization-procedure"></a>

## SCA Tools QAC common initialization procedure

Parameters described in this section:

- Setting QAC project name

    - `QAC_PROJECT_PATH`

        Path to a QAC project directory.

        Parameter definition sources:

        - Datastore configuration - `QAC_PROJECT_PATH`
        - Environment variable - `QAC_PROJECT_PATH`
        - Commandline argument - `-qap` / `--qac_project_path`

        The parameter defines path relative to project root or absolute, without leading slash. Last directory of the path will also be the project name. For example, if `QAC_PROJECT_PATH` is set to 'build/armclang_a53_helix', then project name will be 'armclang_a53_helix'.


- Setting root of project sources

    - `PROJECT_ROOT`

        Absolute or relative to current working directory path to the root folder where all source files are encountered. It is used as a base path for many relative path configurations. Usually this is a root of an SCM repository

- Setting location of SCA Tools logs

    - `HELPER_LOGS_PATH`

        Default value is `QAC_PROJECT_PATH/sca_tools`.

        Detailed description for the parameter can be found [here](sca_tools_common.md#logger-initialization)

- Setting QAC binaries directory path

    - `QAC_BIN_PATH`

        Path to the directory where QAC binaries are installed.

        Parameter definition sources:

        - Datastore configuration - `QAC_BIN_PATH`
        - Environment variable - `QAC_BIN_PATH`
        - Commandline argument - `-qac` / `--qac_bin_path`
