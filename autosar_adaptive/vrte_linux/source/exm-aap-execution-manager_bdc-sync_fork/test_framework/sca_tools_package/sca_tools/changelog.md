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
# Changelog for [SCA TOOLS](https://sourcecode.socialcoding.bosch.com/projects/CDF/repos/sca_tools/browse)

All notable changes to this project will be documented in this file.

For further questions about the project please refer to the [README](readme.md).
For project support information please check [README](readme.md#maintainers).

## [Unreleased - 1.2.0] - 2020-07-25

## [1.1.1] - 2020-07-17

### Added

Nothing

### Changed

- Adapts header and source suppression list to new input parsing mechanism
- Fixes bug with sync json whitelist parameter that would render it unusable
- Fixes optimization flag on PRQA versions

### Removed

Nothing

## [1.1.0] - 2020-07-10

### Added

- ENV variable parsing for all possible FILE Configurations. Comprehensive list in [README](readme.md)
- Integrated [Coverity Helper](https://sourcecode.socialcoding.bosch.com/projects/CDF/repos/coverity_helper/browse) with sca_tools
- Linux Support
- Integration with DACORE

### Changed

- Renamed qac_tools to sca_tools
- Increased unit testing coverage
- Separated subcommands into: qac, coverity and find_includes (prior find_cpps)
- Changed the fix_json to fix_ninja_json as a subcommand from qac
- Moved check_qaview into several subcommands
- Common parameters are given directly to subcommands. E.g. -dp -dt -pr are given to qac subcommands as of now
- Improved manual description and documentations
- Consolidated all scripts into sca_tools root folder
- Added QAC_HELPER_LOGS_PATH to be able to customize where the logs will be generated
- Adds SKIP_EXIT_ON_BUILD_RETURN_CODES to customize the possible return codes from the build
- Makes it possible to either define txt files or a JSON array with the file contents for several parameters
- Fixes a PROJECT_ROOT QAC bug where the variable was given with project_root instead and QAC is case sensitive

### Removed

- fix_json subfolder
- check_qaview

## [1.0.0] - 2020-05-27

### Added

- Unit Tests for core features
- CI Integration 
- Baseline documentation

### Changed

- Created a common folder for a code library
- Renamed prqa_helper to qac_tools

### Removed

- Common code functionality that was extracted
- TCC scripts


