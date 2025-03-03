[[_TOC_]]

# Changelog

## [5.0.0] - 2022-11-24

### Backwards incompatible change(s)

- Renamed azure variable dockerHubAccountName to docHubAccountName AND moved logic to provide the variable out of template
  get-docker-registry-name-template.yml into its own template get-doc-hub-account-name-template.yml. ([WI #34758](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34758))
  - Adoption hint: Use new template get-doc-hub-account-name-template.yml in addition to get-docker-registry-name-template.yml
- publish-docs-template.yml: Upload path for semver/gitflow based documentation for "develop" and "develop-vrte" branch
  changed to no more have "develop" or "develop-vrte" at the end but instead "latest". ([WI #35154](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/35154))
  - Adoption hint: Replace the "develop" or "develop-vrte" at the end of the URL by "latest" when opening the docs in
    the browser.

### Added

- New template `get-azure-pipeline-templates-reference-template.yml` to add the possibility to resolve and log commit ID and tag(s) of resource azure-pipeline-templates repository ([WI #32107](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32107))
- New template `pip-authenticate-template.yml` to authenticate correctly to feeds in different organizations ([Preparation for WI #33664](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33664))
- Added new template get-doc-hub-account-name-template-yml (see above 'Backwards Incompatible change(s)') ([WI #34758](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34758))
- Added support for <https://dev.azure.com/etas-arc> Azure org in various templates that deal with the Azure org URL. ([WI #34758](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34758))
  - get-cloudia-environment-name-template.yml
  - get-docker-registry-name.yml
  - get-conan-install-remote-name-template.yml
  - get-doc-hub-account-name-template-yml
- publish-docs-template.yml: For "stable" and "support" branches additionally upload the docs to the "latest" folder on
  the web server. ([WI #35154](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/35154)). Examples:
  - Branch: main (with 1.2.0 tag) -> stable/\<AZDO Project Name\>/\<documentation name\>/1.2.0 AND stable/\<AZDO Project Name\>/\<documentation name\>/latest
  - Branch: support/1.x (with 1.5.2 tag) -> support/\<AZDO Project Name\>/\<documentation name\>/1.5.2 AND support/\<AZDO Project Name\>/\<documentation name\>/1.x/latest

### Changed

- prepare-doc-job-template.yml ([WI #34758](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34758))
  - Empty value for parameter vrte_process_bundle_package is supported and has the effect that the vrte process specific
    Conan package is not downloaded and installed.
- Support to avoid solution projects need to modify FC repos after forking by setting a suiteable default value for conan_config_repo_project_name and conan_remotes_to_login_regex in `setup-conan-template.yml` for projects starting with "VRTE-Solution-" ([WI #33805](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33805))

### Internal

- Log message improvements ([WI #34758](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34758))

## [4.0.1] - 2022-11-14

### Changed

- Introduce ignore list for conan packages dependency check ([WI #34568](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34568/))

## [4.0.0] - 2022-11-02

### Added

- Only allow certain dependencies based on the branch for Conan packages. Template validate-conan-dependency-template.yml was added.([WI #20208](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/20208)). Optional for `conan-upload-template.yml` ([WI #33723](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33723))
- Only allow certain version ranges based on the branch for Conan packages. ([WI #31156](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31156))

### Changed

- Fixed condition for conan-remotes login for `TEMPLATE_TESTING_MODE` ([WI #32227](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32227))
- Fixed variable for Matrix build for `conan-upload-template.yml` ([WI #32286](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32286))
- Error handling when removing remoteless Conan packages in `conan-setup-template.yml` ([WI #33931](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33931))
- update vrte-process-bundle from 1.0.0 to `vrte-process-bundle/2.0.0@vrte-ci/stable` ([WI #33965](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33965))
- Corrected publishing of linter results in `linting-template.yml` ([WI #33701](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33701))

### Removed

- BREAKING CHANGE: Ensure to rename templates (suffix `-template`) in case they are used standalone. Removed compatibility wrappers `setup-pipeline-matrix.yml` (new: `setup-pipeline-matrix-template.yml`) and `setup-qnx-license-template.yml` (new: `setup-qnx-license-template.yml`) ([WI #28151](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28151))

### Internal

- Adjusted linting template in order to be executed correctly again ([WI #33120](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33120))
- Removed unnecessarry template invocation in `validate-swe-tool-dependency-template.yml` ([WI #33130](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33130)). Moved and renamed (`validate-variant-data-package-version-template.yml` to swe-aap/steps folder ([WI #33723](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33723))
- Corrected usage of `set -e` with return codes ([WI #33936](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33936))

## [3.2.1] - 2022-10-04

### Added

- Re-introduced Non-SemVer deployment for `conan-package-exttemplate.yml`, changeable via parameter, default will be SemVer ([WI #31851])(https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31851)
- Allow main builds when the version is already set as git tag ([WI #31845](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31845/))

### Removed

n.a.

### Changed

- Created template `common/steps/tag-repo-template.yml` (extraction from `common/jobs/tag-stable-release-template.yml`) ([WI #31970](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31970/))

### Internal

- Fixed variable "isMain" ([WI #31333](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31333/))
- Moved `setup-custom-test-dependencies-template.yml` to software/swe-aap/steps  ([WI #31335](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31335/))
- Fixed to pass to get-cloudia-environment-name-template.yml the parameters.stepNameSuffix to allow multiple invocations ([WI #31447](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31447/))
- Ignore git submodules while performing the git unshallow command in `get-semantic-version-template.yml` ([WI #31130](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31130/))
- Introduce `TEMPLATE_TESTING_MODE` job condition (needs to be set to true to suppress the `Publish Static Website` step of `publish-docs-template.yml`). ([WI #31130](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31130/))
- Using new conan test repos when `TEMPLATE_TESTING_MODE` is active. ([WI #31652](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31652/))
- Syntax improvements for `conan-upload-template.yml` ([WI #32098](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32098))
- Template for TEMPLATE_TESTING_MODE ([WI #32227](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32227))

## [3.2.0] - 2022-09-15

### Added

- Added `validate-swe-tool-dependency-template.yml` which verifies the following and aborts the pipeline in case the verification fails.
- azure pipeline template reference is pinned to a tag. This check can be overriden by setting variable `swe_template_reference_check_override` to `true` during pipeline run time.
- VariantDataPackageVersion provided by FC matches the expected regex pattern. This check can be overriden by setting variable `variant_pkg_version_check_override` to `true` during pipeline run time.
([WI #30349](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30349/))
- Create warning in case Conan download cache cannot be enabled because there is not sufficient free disk space available.
([WI #30994](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30994/))


### Removed

n.a.

### Changed

- Fixed execution of GitVersion tool in some rare cases where Azure clones only with depth=1 by unshallow the git repo in `get-semantic-version-template.yml`. ([PWI #31083](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31083/))

### Internal

- Change bash script error handling option to detect undefined variable use and display cause of error on pipeline log ([WI #29338](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29338#13699875))
- Added calling get-conan-install-remote-name-template into setup-conan-template in order to avoid calling it per template when using conan ([WI #29338](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29338#13699875))

## [3.1.1] - 2022-09-08

### Added

n.a.

### Removed

- Removed 'develop-vrte' from PR Title Validation. Only works for 'main' now ([WI #30987](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30987/))

### Changed

n.a.

## [3.1.0] - 2022-09-08

### Added
- Added pull-request-title-validation-template.yml which verifies whether the PR title is in a specific format for SemVer ([WI #27570](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27570/))

n.a.

### Removed

n.a.

### Changed

- Publish docs with SemVer: remove version for develop/develop-vrte from URL ([WI #27227](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27227/))
- Changed the PR title validation comparison into a regex to match both the cases - Merge <dev branch> to <master> and Merge <dev branch> into <master> ([WI #27570](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27570))
- Renamed get-branch-type-from-branch-name.yml to get-branch-type-from-branch-name-template.yml to follow naming convention ([WI #30211](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30211)).

### Internal

- Fix accountName in `publish-docs-template.yml` to variable, remove parameter ([WI 18956#](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/18956))

## [3.0.0] - 2022-08-24

### Added

n.a.

### Removed

 - Possibility to deploy conan packages via Non-SemVer approach in conan-upload-template.yml ([WI #30084](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30084))

### Changed
#### setup-conan-template.yml

The following global variables were replaced by parameters on setup-conan-template.yml ([WI #28803](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28803)):
  - conan_config_repo_name
  - conan_config_repo_project_name
  - conan_config_repo_version_ref
  - conan_config_repo2_enabled
  - conan_config_repo2_name
  - conan_config_repo2_project_name
  - conan_config_repo2_version_ref
  - conan_remotes_to_login_regex

You are only affected if you use any of them in your yml file(s). In this case there are the following consequences:
  - you are fine with the default values of the parameters e.g. conan_config_repo_version_ref: 3.1.0 -> you can just remove these variables from your yml file(s)
  - you want to specify different values compared to the default values of the parameters -> remove the variable(s) and set a/the parameter(s) with the same name(s) on invocation(s) of setup-conan-template.yml

### Internal

- Error handling for publishing docs in case calculated path is empty, setting correct error handling for `conan-upload-template`, add generic template for dochub-account ([WI #18956](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/18956/))

## [2.2.0] - 2022-08-15

### Added
- Possibility to specify custom conan package location via parameter.
  If custom Conan package cache location is not accessible the template defined default package location is used as fallback.
  If the template defined default package location is also not accessible another fallback Conan package cache location is used whose access is guaranteed,
  In any "fallback" case a warning is given that points out the pipeline problem, related ([WI #25388](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/25388))
- Possibility to upload conan package with SemVer ([WI #28592](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28592))
- Possibility to determine the default Conan repository remote name based on organization. It is provided by template `common/steps/get-conan-install-remote-name-template.yml` ([WI #28374](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28374/))
  This can be used to fetch dependencies via conan install.
  For VRTE platform development, the remote is set based on organization as follows:
  Bosch Denson common Org: `vrte-rbdn-conan-all-virtual`
  Bosch Cap Org: `vrte-conan-all-virtual`
  There is also an option to override this default by using variable `conan_install_remote_override`. This is required to support usage of additional remotes other the above two default remotes.
  Refer ([WI #28170](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28170)) for more details.
  Hint: If you have specified a new remote from where to fetch the dependencies make sure you have added it to the conan-configuration, and add the login credentials for this remote to the Azure pipelines secret file that contains the credentials for every repo. For the platform remotes mentioned above this is already taken care by VRTE system team. But for totally new ones it is not.
- Calculates the env var `TARGET_BRANCH_TYPE` for PR pipelines based on `${SYSTEM_PULLREQUEST_TARGETBRANCH}` (using `branch_to_channel.py`) if set, otherwise uses `BRANCH_TYPE` in `get-branch-type-from-branch-name-template.yml` ([WI #27687](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27687/))

### Removed

n.a.

### Changed

- Added error handling when removing remoteless packages in setup-conan-template.yml ([WI #29009](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29009))
- Always installs the latest compatible `gitversion-dotnet` version (by the `--update` flag), otherwise an (older) cached version will be used [#28341](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28341/)
- Fixed in the conan-upload-template.yml the calculation of the variable conan_remotes_to_login_regex is after call of setup-conan-template.yml (where this variable is used) ([WI #28803](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28803))
- Fixed "command not found" errors are not caught when the variable conan_remotes_to_login_regex is not defined in setup-conan-template.yml ([WI #28803](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28803))
- Compatibility measure: When the conan_remotes_to_login_regex is not given as variable or parameter (or is an empty string in case of conan upload/package templates), the regex it set to ".*" and login is done to all configured repos ([WI #28803](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28803))

### Internal

- Fix linting issues ([WI #26438](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/26438/))

## [2.1.0] - 2022-07-28

### Added

- Possibility to wipe out Conan cache with `wipeout_conan_cache` set to `true` ([WI #28422](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28422/))
- Publish documentation according to new SemVer approach ([WI #28373](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28373))
- Possibility to trim SemVer when equal/greater 51 characters, default to `False` ([WI #28338](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28338))

### Removed

- Hardcoded `source activate.sh` and used foreseen parameter instead ([WI 28679#](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28679/))
### Changed

n.a.

## [2.0.0] - 2022-07-20

### Known Issues

- Using the get-semantic-version-template.yml template to get a PEP440 compatible string will lead to a pipeline error.
  This will be fixed as part of [28341]<https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28341>

### Added
- Added template get-branch-type-from-branch-name-template.yml to get the branch type label for a full branch name. Previosly this logic was contained in
  get-semantic-version-template.yml. Variable in new template is no more called CONAN_CHANNEL but BRANCH_TYPE and need to be referenced via this
  reference: ComputeBranchType.BRANCH_TYPE. Related work item: ([#20144](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/20144))

### Removed

- Obsolete template references ([WI #26962](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/26962/))

### Changed
- renamed templates according to naming convention ([WI #27660](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27660))
  - replaced "_" with "-"
  - all non-exttemplates end now with "-template.yml": adapt in your pipeline yml file all references to other templates when necessary
  - example: "common/steps/setup-qnx-license.yml" needs to be changed to "common/steps/setup-qnx-license-template.yml"
- get-semantic-version-template.yml: Moved logic to get called variable CONAN_CHANNEL into dedicated new template get-branch-type-from-branch-name-template.yml.
  Variable in new template is no more called CONAN_CHANNEL but BRANCH_TYPE. Related work item: ([#20144](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/20144))
- Linting ([WI #26436](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/26436/))
- Conditions for QNX License loop to avoid follow-up errors and added variable ([WI #27459](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27459/))
- Support case where mounted share folder already has some mounted subfolders within ([WI #27665](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27665/))
