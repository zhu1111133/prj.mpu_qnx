[[_TOC_]]

# Changelog

## [6.0.0] - 2022-11-24

### Backwards Incompatible Change(s)

- Upload path for semver/gitflow based documentation for "develop" and "develop-vrte" branch
  changed to no more have "develop" or "develop-vrte" at the end but instead "latest". ([WI #35154](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/35154))
  - Adoption hint: Replace the "develop" or "develop-vrte" at the end of the URL by "latest" when opening the docs in the browser.

### Added

- Possibility to resolve commit ID and tag(s) of resource azure-pipeline-templates repository, default: `true` ([WI #32107](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32107))
- If semver/gitflow based versioning is enabled: For "stable" and "support" branches additionally (to the version specific folder) upload the docs to the "latest" folder on
  the web server. ([WI #35154](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/35154)). Examples:
  - Branch: main (with 1.2.0 tag) -> stable/\<AZDO Project Name\>/\<documentation name\>/1.2.0 AND stable/\<AZDO Project Name\>/\<documentation name\>/latest
  - Branch: support/1.x (with 1.5.2 tag) -> support/\<AZDO Project Name\>/\<documentation name\>/1.5.2 AND support/\<AZDO Project Name\>/\<documentation name\>/1.x/latest

## [5.0.1] - 2022-11-15

### Changed

- Introduce ignore list for conan packages dependency check ([WI #34568](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34568/))

## [5.0.0] - 2022-11-02

### Added

- Only allow certain dependencies based on the branch for Conan packages. ([WI #20208](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/20208))
- Only allow certain version ranges based on the branch for Conan packages. ([WI #31156](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31156))
- update vrte-process-bundle from 1.0.0 to `vrte-process-bundle/2.0.0@vrte-ci/stable` ([WI #33965](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33965))
- Publish pipeline artifacts in parallel ([WI #29749](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29749/))

### Removed

- Removed the `VariantDataPackageVersion` default value (this parameter is required with this change) ([WI #23666](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/23666/))

### Changed

- Fixed condition for conan-remotes login for `TEMPLATE_TESTING_MODE` ([WI #32227](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32227))
- Fixed variable for Matrix build for `conan-upload-template.yml` ([WI #32286](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32286))
- Only optional Conan dependency validation for `conan-package-exttemplate.yml` and `conan-variant-package-exttemplate.yml` whenever `validate_conan_dependency` is `true` (default `false`) ([WI #33723](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33723))

### Internal

- Corrected usage of `set -e` with return codes ([WI #33936](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33936))
- Added ids for certain pipeline stages that are required by the reporting system to identify the pipeline type ([WI #33536](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33536/)

## [4.1.0] - 2022-10-04

### Added

- Re-introduced Non-SemVer deployment for `conan-package-exttemplate.yml`, changeable via parameter, default will be SemVer ([WI #31851])(https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31851)
- Allow main builds when the version is already set as git tag ([WI #31845](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31845/))

## [4.0.2] - 2022-09-15

### Added

- Create warning in case Conan download cache cannot be enabled because there is not sufficient free disk space available. Refer ([WI #30994](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30994/)).

### Removed

n.a.

### Changed

- Fixed execution of GitVersion tool in some rare cases where Azure clones only with depth=1 by unshallow the git repo. ([PWI #31083](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31083/))

### Internal

- Removed get-conan-install-remote-name-template call from exttemplate but will be called the template from conan-upload-template internally ([WI #29338#](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29338#13699875))
- Added timeout parameter to `conan-multiple-package-mirror-exttemplate.yml` ([WI #31113](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31113))

## [4.0.1] - 2022-09-08

### Added

n.a.

### Removed

- Removed 'develop-vrte' from PR Title Validation. Only works for 'main' now  ([WI #30987](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30987/))

### Changed

n.a.

## [4.0.0] - 2022-09-08

### Added

- Possibility to check for PR title validation at the start of the job for SemVer. Only works for PR trigger. Will abort the pipeline at the start of the job if the title is not specified in the correct format. Refer ([WI #27570](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27570/)) for more details.
- Parameters for `conan-package-exttemplate.yml` (replaced unknown variable with version) ([WI #30580](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30580))
- docs-as-code: Configurable workitem JSON for linking requirements ([WI #27227](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27227/))

### Removed

n.a.

### Changed

- Publish docs with SemVer: remove version for develop/develop-vrte from URL and use process-bundle ([WI #27227](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27227/))

### Internal

- Fix for `conan-package-exttemplate.yml` (replaced unknown variable with actual parameter for `conan_remotes_to_login_regex`) ([WI #30580](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30580))
- Enhance logging and fix template for `conan-multiple-package-mirror-exttemplate.yml` ([WI #30580](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30580))

## [3.0.0] - 2022-08-24

### Added

n.a.

### Removed

- Possibility to deploy conan packages via Non-SemVer approach ([WI #30084](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30084))

### Changed

 n.a.

## [2.1.0] - 2022-08-15

### Added

- Conan-package-exttemplate (incl. variants) does include Tagging stage and supports SemVer upload depending on parameter (default `False`) ([WI #28592](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28592))

### Removed

n.a.

### Changed

- Pinned conan-config to `4.0.0` to include new conan remote `vrte-rbdn-conan-all-virtual` ([WI #28170](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28170))

## [2.0.2] - 2022-07-28

### Added

n.a.

### Removed

n.a.

### Changed

- Pinned conan-config to `3.1.0` ([WI #28796](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28796))


## [2.0.1] - 2022-07-20

### Added

- Conan-package-exttemplate (incl. variants) does include Tagging stage and supports SemVer upload depending on parameter (default `False`) ([WI #28592](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28592))

### Removed

- Obsolete template references ([WI #26962](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/26962/))

### Changed

- renamed templates according to naming convention ([WI #27660](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27660))
  - replaced "_" with "-"
  - all non-exttemplates end now with "-template.yml": adapt in your pipeline yml file all references to other templates when necessary
