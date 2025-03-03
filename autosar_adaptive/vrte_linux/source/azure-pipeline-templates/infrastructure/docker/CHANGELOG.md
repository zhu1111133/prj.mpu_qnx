[[_TOC_]]

# Changelog

## [4.2.0] - 2022-11-02

### Added

- Publish pipeline artifacts in parallel ([WI #29749](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29749/))


## [4.1.1] - 2022-10-04

### Added

n.a

### Removed

n.a

### Changed

- Interrupt docker build whenever packagename exceeds max. characters (51) for Conan packages ([WI #31541](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31541/))
- Fix Whitesource Tool description ([WI #31961](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31961/))
- Don't publish scan results as Conan packages when it's not a main branch ([WI #32145](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32145/))

## [4.1.0] - 2022-09-08

### Added

n.a
### Removed

n.a

### Changed

- Variables printed empty in docker template ([WI #28403](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29477/))

## [4.0.2] - 2022-08-15

### Added

### Removed

### Changed
- Setting Proxy variables to avoid hardcoded proxy value ([WI #28403](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28403))

## [4.0.1] - 2022-07-28

### Added

### Removed

### Changed
- Fixed "ApplicationInsightsTelemetrySender failed to TrackEvent(PipelineArtifact.UploadAsync) System.Net.Http.HttpRequestException: Name or service not known" on publishing docker image scan on bcn agents by setting environment variables for proxy ([WI #27792](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27792))
- Pinned conan-config to `3.1.0` ([WI #28796](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28796))

## [4.0.0] - 2022-07-20

### Added

### Removed

- Obsolete template references ([WI #26962](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/26962/))

### Changed
- renamed templates according to naming convention ([WI #27660](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27660))
  - replaced "_" with "-"
  - all non-exttemplates end now with "-template.yml": adapt in your pipeline yml file all references to other templates when necessary
- moved docker directory into the new top-level directory: intrastructure/docker ([WI #27660](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27660))
