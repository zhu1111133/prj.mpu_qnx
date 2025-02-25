# Map Teams manual

Click [here](readme.md) to go back to the manual.

- [Map Teams manual](#map-teams-manual)
  - [Extending report with CODEOWNERS information](#extending-report-with-codeowners-information)
    - [Custom field delimiter in input CSV report file](#custom-field-delimiter-in-input-csv-report-file)
    - [Specifying column name with filepaths](#specifying-column-name-with-filepaths)
    - [Reducing owner query result to the latest record only from CODEOWNERS file](#reducing-owner-query-result-to-the-latest-record-only-from-codeowners-file)
    - [Mapping components relatively to CODEOWNERS file](#mapping-components-relatively-to-codeowners-file)

<a name="extending-report-with-codeowners-information"></a>

## Extending report with CODEOWNERS information

`map_teams` extends provided CSV warnings report with two additional columns - `Team` and `Components` and fills them with mapped team/component information using CODEOWNERS file.

Parameters described in this section:
- `CODEOWNERS_FILE` - Absolute or relative to `PROJECT_ROOT` path to the codeowners file
- `INPUT_WARNINGS_REPORT` - Absolute or relative to `PROJECT_ROOT` path to the input report file with warnings in CSV format. Any report we want to fit Team and Component information and map it by mapping column
- `TEAMS_REPORT` - Absolute or relative to `PROJECT_ROOT` path to the output CSV report file

To be able to run `map_teams` following parameters must be specified:
- `CODEOWNERS_FILE`
- `INPUT_WARNINGS_REPORT`
- `TEAMS_REPORT`

In case one or more of them are not specified, sca_tools execution will be failed

The mapping procedure is performed by following steps:
- parses `INPUT_WARNINGS_REPORT`
- parses `CODEOWNERS_FILE`
- maps team and component information
- outputs result to `TEAMS_REPORT`

<a name="custom-field-delimiter-in-input-csv-report-file"></a>

### Custom field delimiter in input CSV report file

Parameters described in this section:
- `FIELD_DELIMITER` - Character used to separate fields. Can be one of (",", ";", ":", "|"). Default is ","

SCA has a capability to parse CSV report files provided in `INPUT_WARNINGS_REPORT` with a custom field delimiter.
In case you are not using ',' as a delimiter, you should redefine `FIELD_DELIMITER` with a proper value.

*NOTE: If the field delimiter, specified in `FIELD_DELIMITER`, is different from one used in `INPUT_WARNINGS_REPORT`, SCA won't be able to parse the report and execution will be terminated*

<a name="specifying-column-name-with-filepaths"></a>

### Specifying column name with filepaths

Parameters described in this section:
- `MAPPING_COLUMN` - Column name for mapping. Usually this is "File", "Filepath", etc. Default is "Filename"

In case column name that contains filepaths is different from its default value ("Filename"), `MAPPING_COLUMN` must be updated with correct value.

*NOTE: The same column name will be used in `TEAMS_REPORT`*

<a name="reducing-owner-query-result-to-the-latest-record-only-from-codeowners-file"></a>

### Reducing owner query result to the latest record only from CODEOWNERS file

Parameters described in this section:
- `ONLY_LAST_TEAM` - Include only the last matched team in the teams report. False by default

SCA can reduce team record to the latest matched team record only. To enable this feature, set `ONLY_LAST_TEAM` parameter to `true`.

Example (`CODEOWNERS` file):

```
src/foo/** @bar @foo
```

In this case, only `@foo` team will be picked in case filepath matched this pattern.

<a name="mapping-components-relatively-to-codeowners-file"></a>

### Mapping components relatively to CODEOWNERS file

Parameters described in this section:
- `RELATIVE_TO_CODEOWNERS` - Use CODEOWNERS file location as root directory for teams/components mapping. False by default

In some cases, when several CODEOWNERS files are used, which are located not in a project root directory (e.i. when using Git submodules in a project), it is necessary to resolve components paths relatively to the CODEOWNERS file, to avoid false positive matches.
SCA Tools provides this functionality by setting `RELATIVE_TO_CODEOWNERS` parameter.
