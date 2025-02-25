# SCA Tools Common Features

- [SCA Tools Common Features](#sca-tools-common-features)
  - [Logger initialization](#logger-initialization)
  - [Configuration validation](#configuration-validation)

<a name="logger-initialization"></a>

## Logger initialization

Parameters described in this section:

- `HELPER_LOGS_PATH`
    Absolute path or relative to PROJECT_ROOT to where the helper logs will be generated.

    Parameter definition sources:

    - Datastore configuration - `HELPER_LOGS_PATH`
    - Environment variable - `HELPER_LOGS_PATH`
    - Commandline argument - `-hlp` / `--helper_logs_path`

    Default value varies on the command being executed:
        - For `sca_tools qac` command refer to [SCA Tools QAC initialization procedure](qac_common.md#sca-tools-qac-common-initialization-procedure)
        - For `sca_tools coverity` command refer to [SCA Tools Coverity initialization procedure](#)
        - In all other cases default value is a path where SCA Tools were started

    Creates `logs` directory within the `HELPER_LOGS_PATH`, where the actual log files are written.

    SCA Tools names the log files according to the command and sub-command (if any) being executed.
    See examples of log file names for some commands below:

    ```bash
    sca_tools qac create ... -> sca_tools_qac_create_20220101_010101.001.log

    sca_tools find_includes ... -> sca_tools_find_includes_20220101_010101.001.log
    ```

<a name="configuration-validation"></a>

## Configuration validation

Before running actual steps SCA Tools validate configuration:

- Check if mandatory variables for executed command are specified and fail if they are not
- Check if specified file and directory paths exist and fail if they do not
