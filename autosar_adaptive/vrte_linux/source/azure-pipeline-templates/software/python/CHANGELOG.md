[[_TOC_]]

# Changelog

## [2.5.1] - 2022-11-24

### Added

n.a.

### Removed

n.a.

### Changed

n.a.

### Internal

- Fixed modern Python build module parameter syntax.

## [2.5.0] - 2022-11-14

### Added

- Support for modern build using build module of setuptools ([WI #33926](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33926/)

### Removed

n.a.

### Changed

n.a.

### Internal

n.a.

## [2.4.0] - 2022-11-02

### Added

- Publish pipeline artifacts in parallel ([WI #29749](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29749/))


### Removed

n.a.

### Changed

n.a.

### Internal

- Added ids for certain pipeline jobs that are required by the reporting system to identify the pipeline type ([WI #33536](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33536/)

## [2.3.0] - 2022-08-15

### Added

n.a.

### Removed

n.a.

### Changed
- python-exttemplate.yml
  - Run package upload also on PullRequest and BatchedCI builds ([PR #17144](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/azure-pipeline-templates/pullrequest/17144)).

## [2.2.0] - 2022-07-28

### Added

- New `python-module-validation-exttemplate.yml` ([WI #28008](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28008/))

### Removed

n.a.

### Changed

- Pinned conan-config to `3.1.0` ([WI #28796](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28796))

## [2.1.0] - 2022-07-20

### Added

- Configurable agent-pool as parameter ([WI #26284](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/26284/))

### Removed

n.a.

### Changed
- renamed templates according to naming convention ([WI #27660](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27660))
  - replaced "_" with "-"
  - all non-exttemplates end now with "-template.yml": adapt in your pipeline yml file all references to other templates when necessary
