[[_TOC_]]

# Changelog

## [3.0.0] - 2022-11-24

### Backwards incompatible change(s)

- Renamed param Pool to agent_pool ([WI #34758](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34758))
  - Adoption hint: Change parameter name
- Removed param doc_build_pool and replaced by agent_pool value ([WI #34758](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34758))
  - Adoption hint: Change parameter value of agent_pool
- Removed param dockerRegistry as registry is computed on-the-fly ([WI #34758](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34758))
  - Adoption hint: Remove old param

### Added

- Added param sphinx_docker_run_opts: Allows to add cli options (e.g. volume mounts) for the docker run call towards the sphinx docker image
- Possibility to resolve and log commit ID and tag(s) of resource azure-pipeline-templates repository, by default enabled: `true` ([WI #32107](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32107)). Ensure resource of azure-pipeline-templates is called "templates"!
- Support to enforce given sem ver and branch type and no more compute the sem ver and branch type based on the Git repository ([WI #34758](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34758))
- Support to disable usage of the vrte-process-bundle Conan package by setting empty value for param vrte_process_bundle_package ([WI #34758](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34758))
- If semver/gitflow based versioning is enabled: For "stable" and "support" branches additionally (to the version specific folder) upload the docs to the "latest" folder on
  the web server. ([WI #35154](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/35154)). Examples:
  - Branch: main (with 1.2.0 tag) -> stable/\<AZDO Project Name\>/\<documentation name\>/1.2.0 AND stable/\<AZDO Project Name\>/\<documentation name\>/latest
  - Branch: support/1.x (with 1.5.2 tag) -> support/\<AZDO Project Name\>/\<documentation name\>/1.5.2 AND support/\<AZDO Project Name\>/\<documentation name\>/1.x/latest

## [2.3.0] - 2022-11-02
### Added

- Publish pipeline artifacts in parallel ([WI #29749](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29749/))

### Removed

n.a.

### Changed

- update vrte-process-bundle from 1.0.0 to `vrte-process-bundle/2.0.0@vrte-ci/stable` ([WI #33965](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33965))
- Update version of used Structurizr CLI to 1.20.1. ([WI #32486](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32486/))

### Internal

n.a.

## [2.2.1] - 2022-09-15
### Added

n.a.

### Removed

n.a.

### Changed

- Fixed execution of GitVersion tool in some rare cases where Azure clones only with depth=1 by unshallow the git repo. ([PWI #31083](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31083/))

### Internal

n.a.

## [2.2.0] - 2022-09-08

### Added

- docs-as-code: Configurable workitem JSON for linking requirements ([WI #27227](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27227/))

### Removed

n.a.

### Changed

- Publish docs with SemVer: remove version for develop/develop-vrte from URL and use process-bundle ([WI #27227](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27227/))

## [2.1.0] - 2022-08-24

### Added

n.a.

### Removed

n.a.

### Changed

n.a

### Internal
- Job Template for Prepare-doc-job and build-doc-job ([WI #18956](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/18956))

## [2.0.1] - 2022-08-15

### Added

n.a.

### Removed

n.a.

### Changed

n.a

### Internal

- Update docker image reference for structurizr_cli ([WI #29744](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29744/))

## [2.0.0] - 2022-08-10

### Added

n.a.

### Removed

n.a.

### Changed

- Pinned conan-config to `4.0.0` to include new conan remote `vrte-rbdn-conan-all-virtual` ([WI #28170](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28170))
- Updated structurizr_cli to 1.19.0. Compared to 1.17.0 some dsl files won't compile any more since some checks are more strict now.

## [1.2.2] - 2022-07-28

### Added

n.a.

### Removed

n.a.

### Changed

- Pinned conan-config to `3.1.0` ([WI #28796](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28796))

## [1.2.1] - 2022-07-20

### Added

n.a.

### Removed

n.a.

### Changed

- Updated sphinx-needs image (sphinx version from 0.7.3 to 0.7.9) to 2.1.0 ([WI #28113](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28113/))
