# Coverity Connect communication manual

- [Coverity Connect communication manual](#coverity-connect-communication-manual)
  - [Communication with Coverity Connect](#communication-with-coverity-connect)
    - [Authentication configuration](#authentication-configuration)
    - [Working with sensitive data](#working-with-sensitive-data)

<a name="communication-with-coverity-connect"></a>

## Communication with Coverity Connect

SCA has a capability to communicate with Coverity Connect via different Coverity CLIs for different purposes like uploading and download project, desktop analysis, etc.

<a name="authentication-configuration"></a>

### Authentication configuration

Parameters described in this section:
- `COVERITY_USERNAME` - Username provided to access Coverity Connect server. Used in conjunction with the password. Must be provided as an environment variable
- `COVERITY_PASSWORD` - Password provided to access Coverity Connect server. Used in conjunction with the username. Must be provided as an environment variable
- `COVERITY_AUTH_KEY_FILEPATH` - Absolute path or relative to PROJECT_ROOT to an authentication key file, used for connecting to the Coverity Connect server. This key can be generated from Coverity Connect web interface or Coverity CLI
- `COVERITY_COMMIT_URL` - Use this option to specify the information needed to connect to a Coverity Connect server
- `COVERITY_COMMIT_HOST` - Name of the server without protocol. DEPRECATED, keeping for compatibility reasons
- `COVERITY_COMMIT_DATAPORT` - Network TCP Port to be used while transferring data. DEPRECATED, keeping for compatibility reasons
- `COVERITY_COMMIT_STREAM` - Stream name to which to commit the defects

Coverity has a capability to use several methods of authentication:
- Using username and password (`COVERITY_USERNAME` and `COVERITY_PASSWORD`)
- Using authentication key (`COVERITY_AUTH_KEY_FILEPATH`)

List of subcommands that supports Coverity Connect authentication:
- [`coverity upload`](coverity_upload.md)
- [`coverity run_desktop`](coverity_run_desktop.md)
- [`coverity preview_report`](coverity_export.md#generating-report-with-only-defect-occurrences)

*NOTE: as `COVERITY_COMMIT_HOST` and `COVERITY_COMMIT_DATAPORT` parameters are deprecated, it's strictly recommended to use `COVERITY_COMMIT_URL` instead*

<a name="working-with-sensitive-data"></a>

### Working with sensitive data

SCA masks password defined in `COVERITY_PASSWORD` variable using '*' characters.
Although, as `COVERITY_USERNAME` and `COVERITY_PASSWORD` can be set only as environmental variables and Coverity logs them, sensitive data may be exposed. For this reason `COVERITY_NO_LOG_ENVIRONMENT_VARIABLES` environment variable is set to `true`, what prevents from any variables logging.
