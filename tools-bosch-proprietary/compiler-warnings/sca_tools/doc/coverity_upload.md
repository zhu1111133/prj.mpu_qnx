# Coverity Upload Manual

Click [here](readme.md) to go back to the manual.

- [Coverity Upload Manual](#coverity-upload-manual)
  - [Uploading analysis results to Coverity Connect](#uploading-analysis-results-to-coverity-connect)

<a name="uploading-analysis-results-to-coverity-connect"></a>

## Uploading analysis results to Coverity Connect

*NOTE: Prior to upload analysis data Coverity Project must be analyzed with `coverity analyze` command.*

Coverity upload is done by `coverity upload` command.
SCA Tools uploads analysis report and source data to the Coverity Connect database in a specified stream.

Parameters described in this section:
- `COVERITY_COMMIT_DEFECTS_DESCRIPTION` - Description for the committed snapshot
- `COVERITY_COMMIT_DEFECTS_TARGET` - Target for the committed snapshot
- `COVERITY_COMMIT_DEFECTS_VERSION` - Version for the committed snapshot
- `COVERITY_COMMIT_DEFECTS_EXTRA_OPTIONS` - List of extra options to be passed to cov-commit-defects command

In order to upload any result to Coverity Connect instance, authentication must be configured. Please, refer to [Coverity Connect communication](coverity_connect_communication.md#authentication-configuration) documentation to set authentication parameters and stream name.