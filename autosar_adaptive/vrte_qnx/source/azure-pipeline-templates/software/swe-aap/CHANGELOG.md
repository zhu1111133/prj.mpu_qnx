[[_TOC_]]

# Changelog

## [6.0.0] - 2022-11-24

### Backwards Incompatible Change(s)

- Upload path for semver/gitflow based documentation for "develop" and "develop-vrte" branch
  changed to no more have "develop" or "develop-vrte" at the end but instead "latest". ([WI #35154](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/35154))
  - Adoption hint: Replace the "develop" or "develop-vrte" at the end of the URL by "latest" when opening the docs in the browser.

### Added

- Add template in Prepare stage to resolve commit ID and tag(s) of resource azure-pipeline-templates repository ([WI #32107](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32107))
- Not ready for usage: Add basic for `ara-dev` tool usage in `software/swe-aap/steps/ara-dev-template.yml` ([WI #33664](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33664))
- The `Get duplicate code metrics using Lizard (non gen code)` step of the `VRTE_AAP_SRC_CODE_METRICS` job is optional (can be activated by new pipeline parameter via `lizard_code_duplicate_detector_enabled: true`), introduce pipeline parameter `lizard_exclude` (default: `'-x "./dependencies/*" -x "*/boost/*"'`) ([PWI #35003](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/35003/))

### Changed

- Support to avoid solution projects need to modify FC repos after forking by setting a suiteable default value for conan_upload_remote_snapshots, conan_upload_remote_releases and VariantDataPackageUser for projects starting with "VRTE-Solution-" ([WI #33805](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33805))
- Support to avoid solution projects need to modify FC repos after forking by considering a new vartiant-config-set setting "swe_doc" to enable/disable DOC job for a variant ([WI #33805](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33805))

## [5.0.1] - 2022-11-14

### Changed

- Fail immediately if a package is not listed in the system_variant_profiles ([PWI #34250](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34250/))
- `Validate FC VariantDataPackageVersion` regex check corrected (e.g. `[~2.10.20]` or `2.10.20` are valid versions) ([PWI #34534](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34534/)
- Fix for missing `publish_job_status_name` `ut_job_status` ([WI #34854](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34854))

### Added

- Optional parameter `fail_on_docu_build_warnings` will fail build when there are warnings in docs-build as they are treated as error (`sphinx-build -W`) ([WI #34607](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34607/))

### Removed

n.a.

### Internal

n.a.

## [5.0.0] - 2022-11-02

### Changed

- Change path for SCA_Extended reports ([WI #32747](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32747))
- Fixed condition for conan-remotes login for `TEMPLATE_TESTING_MODE` ([WI #32227](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32227))
- Execute SCA jobs only for variants for which this is enabled in the system_variant_profiles ([WI #30667](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30667))
- Fixed wrong execution of SCA jobs on branch types for which the step "Remove variants by TARGET_BRANCH_TYPE of the MatrixFile" removed it from the matrix (e.g. feature branches) by swapping this step with the step "Create individual matrix for test jobs" ([WI #32449](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32449))
- update vrte-process-bundle from 1.0.0 to `vrte-process-bundle/2.0.0@vrte-ci/stable` ([WI #33965](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33965))
- Generated documentation will no more be part of software package and a separate conan package `<packageName>.doc` will be created for storing documentation for applicable variants ([WI #31128](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31128/))

### Added

- Gather src code metrics using the Lizard Python tool. Realized as new job VRTE_AAP_SRC_CODE_METRICS and additional steps (search for "lizard") in job VRTE_AAP_SCA. Both jobs are in test stage. Reports are added to Conan quality package. ([WI #32598](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32598))
- Execute Metric job only when build succeeded ([WI #33231](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33231))
- Only allow certain dependencies based on the branch for Conan packages. ([WI #20208](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/20208))
- Only allow certain version ranges based on the branch for Conan packages. ([WI #31156](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31156))
- Check Conan recipe revisions after upload and give a warning when not uploaded to the latest revision. ([WI #28434](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28434))

### Removed

- Removed the `VariantDataPackageVersion` default value (this parameter is required with this change) ([WI #23666](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/23666/))

### Internal

- Support overwriting `VariantDataPackageName`/`VariantDataPackageVersion`/`VariantDataPackageChannel`/`VariantDataPackageUser` by  `VARIANT_DATA_PACKAGE_NAME_OVERRIDE`/`VARIANT_DATA_PACKAGE_VERSION_OVERRIDE`/`VARIANT_DATA_PACKAGE_CHANNEL_OVERRIDE`/`VARIANT_DATA_PACKAGE_USER_OVERRIDE` ([WI #23666](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/23666/), [PWI #32618](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32618/))
- Added job-status templates to reduce code ([WI #23400](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/23400))
- Moved and renamed (`validate-variant-data-package-version-template.yml` from common/steps (`validate-swe-tool-dependency-template.yml`) to swe-aap/steps folder ([WI #33723](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33723))
- Corrected usage of `set -e` with return codes ([WI #33936](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33936))
- Added ids for certain pipeline stages that are required by the reporting system to identify the pipeline type ([WI #33536](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33536/)

## [4.2.1] - 2022-10-04

### Added

- Allow main builds when the version is already set as git tag ([WI #31845](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31845/))
- Added SCA for linux build ([WI #24728](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/24728/))
- Using new conan test repos when `TEMPLATE_TESTING_MODE` is active. ([WI #31652](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31652/))

### Internal

- Fixed unintended execution of DOC jobs on feature branches by fixing the condition for DOC job regarding pull-requests ([WI #31333](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31333/))
- Improvements for custom-ut/bt-template and `setup-custom-test-dependencies-template.yml` ([WI #31335](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31335/))
- Tech-Debt reduction by replacing hard-coded _build directory with parameters and usage of already existing variable cmake_build_folder ([WI #30676](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30676/))
- Introduce `TEMPLATE_TESTING_MODE` job condition (needs to be set to true to suppress the `VRTE_AAP_DEPLOY` job and `Publish Static Website` step). ([WI #31130](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31130/))
- Template for TEMPLATE_TESTING_MODE ([WI #32227](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32227))

## [4.2.0] - 2022-09-15

### Added

- Possibility to check if azure pipeline template reference is pinned and VariantDataPackageVersion matches a defined regex pattern. Will abort the pipeline at the start of the prepare job if the check fails. Refer ([WI #30349](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30349/)) for more info.
- Generic templates that provide a structure for custom unit-tests whereas custom script steps will be added as parameters ([WI #30321](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30321))
- Create warning in case Conan download cache cannot be enabled because there is not sufficient free disk space available. Refer ([WI #30994](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30994/)).

### Removed

n.a.

### Changed

- Fixed login to all conan remotes by adding missing parameters for setup-conan-template.yml used in setup-pipeline-matrix-template.yml used in setup-pipeline-matrix-swe-template.yml and by changing the default values of the parameters of swe-aap-exttemplate.yml for conan setup to "default" to be able to configure it from the caller or take the default configuration defined in the setup-conan-template.yml ([WI #31117](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31117/))
- Fixed execution of GitVersion tool in some rare cases where Azure clones only with depth=1 by unshallow the git repo. ([PWI #31083](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31083/))

### Internal

- Change bash script error handling option to detect undefined variable use and display cause of error on pipeline log ([WI #29338](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29338#13699875))
- Removed get-conan-install-remote-name-template call from exttemplate but will be called the template from setup-pipeline-matrix-swe-template internally ([WI #29338](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29338#13699875))
- Invalid condition for variants-config-sets removed from docjob to support doc-job without any docs ([WI #31212](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31212))


## [4.1.1] - 2022-09-08

### Added

n.a.

### Removed

- Removed 'develop-vrte' from PR Title Validation. Only works for 'main' now  ([WI #30987](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30987/))

### Changed

n.a.

## [4.1.0] - 2022-09-08

### Added

- Possibility to check for PR title validation at the start of the prepare job for SemVer. Only works for PR trigger. Will abort the pipeline at the start of the prepare job if the title is not specified in the correct format. Refer ([WI #27570](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27570/)) for more details.

### Removed

n.a.

### Changed

- Publish docs with SemVer: remove version for develop/develop-vrte from URL and use process-bundle instead of individual theme and config-packages ([WI #27227](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27227/))
- Renamed get-branch-type-from-branch-name.yml to get-branch-type-from-branch-name-template.yml to follow naming convention ([WI #30211](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30211)).


## [4.0.0] - 2022-08-24

### Added

n.a.

### Removed
 - Possibility to deploy conan packages via Non-SemVer approach ([WI #30084](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30084))

### Changed

- Fixed wrong variable usage when collecting files for code coverage ([WI #29917](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29917))

## [3.3.0] - 2022-08-15

### Added
- Possibility to specify custom conan package location via parameter.
  If custom Conan package cache location is not accessible the template defined default package location is used as fallback.
  If the template defined default package location is also not accessible another fallback Conan package cache location is used whose access is guaranteed,
  In any "fallback" case a warning is given that points out the pipeline problem, related ([WI #25388](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/25388))
- conan install will fetch dependencies from a configured remote that is set via template `common/steps/get-conan-install-remote-name-template.yml` ([WI #28374](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28374/))
  For VRTE platform development, the remote is set based on organization as follows:
  Bosch Denson common Org: `vrte-rbdn-conan-all-virtual`
  Bosch Cap Org: `vrte-conan-all-virtual`
  There is also an option to override this default by using variable `conan_install_remote_override`. This is required to support usage of additional remotes other the above two default remotes.
  Refer ([WI #28170](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28170)) for more details.
- Ignore specific variants completely for defined branch types (by the `build_branch_policy` entry in the `system_variant_profiles`) based on the target branch.
  Behaviour can be overwritten by the pipeline parameter `BuildBranchPolicyOverwrite`. Move execution of `get-semantic-version-template.yml` as well as `get-branch-type-from-branch-name-template.yml` into `setup-pipeline-matrix-swe-template.yml`.
  Additional `Remove variants by TARGET_BRANCH_TYPE of the MatrixFile` python inline script reduces the JSON matrix ([WI #27687](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27687/))

### Removed

- Unnecessary call of `create-org-var-with-credentials-template.yml` in Build, Test, Doc and Deploy Job ([WI #29402](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29402/))

### Changed

- Use Git Tagging Job Template ([WI #28592](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28592))
- Pinned conan-config to `4.0.0` to include new conan remote `vrte-rbdn-conan-all-virtual` ([WI #28170](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28170))

### Internal

- Added succeess-condition in `prepare-quality-folders-template.yml` ([WI #29010](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29010))
- Fix linting issues ([WI #26438](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/26438/))

## [3.2.0] - 2022-07-28

### Added

- Publish documentation according to new SemVer approach ([WI #28373](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28373))
- For each variant run only those test jobs which are enabled in the system_variant_profiles ([WI #28132](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28132))

### Removed

n.a.

### Changed

- Trim SemVer when branchname is too long ([WI #28338](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28338))
- Upgrade sphinx-needs image `2.1.0` ([WI #28415](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28415))
- Pinned conan-config to `3.1.0` and VariantsDataPackageVersion to `[~2.9.0]` supporting only support bugfixes ([WI #28796](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28796))

## [3.1.2] - 2022-07-29

### Added

n.a.

### Removed

n.a.

### Changed

- Pinned conan-config to `3.1.0` and VariantsDataPackageVersion to `[~2.9.0]` supporting only support bugfixes ([WI #28796](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28796))

## [3.1.1] - 2022-07-21

### Added

n.a.

### Removed

n.a.

### Changed

- Downgrade sphinx-needs image to `2.0.0` due to issues caused by `sphinx-test-reports` ([WI #28258]https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28258)
- For cross cutting feature branches (Naming Convention: feature/F_.... (case insensitive)), below packages are not deployed per default: ([WI #27691](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27691)):
  - OSS Scan src
  - Quality pkg


## [3.1.0] - 2022-07-20

### Known Issues

- If a feature branch name is too long (~> 40 chars) a Conan package cannot be created because the maximum size of letters
  for the version string is exceeded (max letters are 51). Mitigation: Keep feature branch names as short as possible.
  This will be fixed as part of [28338](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28338)

### Added

- Enable SCA for all variants. New pipeline parameters `sca_os_variants_regex` (default: `Neutrino|Linux`) / `sca_arch_variants_regex` (default: `armv8|x86_64`) added. See [#21996](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/21996/) / [#25367](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/25367/)

### Removed

- Duplicate call for `create-org-var-with-credentials-template.yml` in Prepare Job (called by `setup-pipeline-matrix-swe.yml`) ([WI #26962](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/26962/))

### Changed

- Renamed templates according to naming convention ([WI #27660](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27660))
  - replaced "_" with "-"
  - all non-exttemplates end now with "-template.yml": adapt in your pipeline yml file all references to other templates when necessary
  - example: "common/steps/setup-qnx-license.yml" needs to be changed to "common/steps/setup-qnx-license-template.yml"
- Creation and publishing of Conan packages according to GitFlow branching model based on the computed semantic version
  and the computed Conan package channel (derived from Git branch name). ([WI #20144](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/20144))
  - Publishing of packages is only done by default on following branches:
    - develop-vrte
    - main
    - release
    - hotfix
    - bugfix
    - support
    - Branches starting with feature/F_...
  - Tagging of the git repo with the semantic version is done on following branches:
    - hotfix
    - main
    - support
- Setting environment variable replaced from duplicated variable definition to bash function ([WI #22907](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/22907/))
  - No behaviour changes for user
  - use bash function "set_variable" instead of duplicated variable definition
- Updated sphinx-needs image (sphinx version from 0.7.3 to 0.7.9) to 2.1.0 ([WI #28113](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28113/))
- Linting ([WI #26436](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/26436/))
- Conditions for QNX License loop to avoid follow-up errors ([WI #27459](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27459/))


## [3.0.1] - 2022-07-28

### Added

- n.a.

### Removed

n.a.

### Changed

- Pinned conan-config to `3.1.0` and VariantsDataPackageVersion to `[~2.9.0]` supporting only support bugfixes ([WI #28796](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28796))

## [3.0.0] - 2022-07-06

### Added

- Add variant specific info for SRC package (settings = "os", "arch", "compiler") ([WI #27001](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27001))

### Removed

- unnecessarry template references ([WI #26962](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/26962))
- duplicate call `create-org-var-with-credentials-template.yml` (WI [#26962](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/26962))

### Changed

n.a.