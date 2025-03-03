<!--- 
# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	changelog.md
# Author(s): 	Andre Silva (CC-AD/ESW4)
# ----------------------------------------------------------------------------

-->
# Changelog for [SCA TOOLS PACKAGE](https://sourcecode.socialcoding.bosch.com/projects/CDF/repos/sca_tools_package/browse)


All notable changes to this project will be documented in this file.

For further questions about the project please refer to the [README](readme.md).
For project support information please check [README](readme.md#maintainers).

## [Unreleased - 1.2.0] - 2020-07-25

## [1.1.1] - 2020-07-17

### Added

Nothing

### Changed

- Fixes Integration Tests

### Removed

Nothing

## [1.1.0] - 2020-07-10

### Added

- Added sample Dockerfile
- Created new orga in DTR with the [prebuilt image](https://rb-dtr.de.bosch.com/repositories/swqa/sca_tools_package/)
- Added integration to [Jenkins CI](sca_tools/Jenkinsfile)
- Added config/project_name branches to track project specific history
- Added config/opencv for the [OpenCV Example](https://sourcecode.socialcoding.bosch.com/projects/CDF/repos/opencv_demo/browse)
- Added template bat and json files examples
- Added project folder on the root to be filled with project specific needs

### Changed

- TCC scripts to automatically append the latest version and to be able to get the installed TCC package
- Renames qac_tools to sca_tools
- Renamed repo to sca_tools_package
- Adapted integration tests and fixed them

### Removed

Nothing

## [1.0.0] - 2020-05-27

### Added

- qac_tools subfolder
- tcc_scripts subfolder to hold the TCC related scripts
- cfg folder inside of qac_tools/cfg


### Changed

Nothing

### Removed

Nothing
