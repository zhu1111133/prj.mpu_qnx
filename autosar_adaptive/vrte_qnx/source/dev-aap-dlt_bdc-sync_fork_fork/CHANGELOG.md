# Change Log

All notable changes to this package will be documented in this file.
This package adheres to [Semantic Versioning](http://semver.org/).

## 5.0.20 release

### Patch release

  * Add safety option to the conan recipes
  * Modify pinned version to ranges for the GoogleTest package

## 5.0.19 release

### Patch release

  * Revert the umask value after creation of the LOG Message/App Ctrl FIFOs

## 5.0.18 release

### Patch release

  * Fix CVE-2023-36321
  * Disable shell command by dlt-system
  * Update googletest-vrte to `v1.12.5` for DLT library conan file
  * Pin swe-aap pipeline template reference to `v10.2.0`

## 5.0.17 release

### Patch release

  * Updated VariantDataPackageVersion to [~2.19.0]

## 5.0.16 release

### Patch release

  * Update exm-executionclient-lib package to `v8.0.0`
  * Pin swe-aap pipeline template reference to `v10.1.1`

## 5.0.15 release

### Patch release

  * Fix log level issue with Console and File sinks being overridden by Remote sink log level post context registration

## 5.0.14 release

### Patch release

  * Update core-types package to `v4.0.0`

## 5.0.13 release

### Patch release

  * Update variant data package to `v2.18.0`
  * Fix flatbuffers configuration read in DLT-Daemon by calling the log-cfg-adaptor API just once (AZB 67076)

## 5.0.12 release

### Patch release

  * Update exm-executionclient-lib to `v7.0.0`

## 5.0.11 release

### Patch release

  * Update swe-aap pipeline template to `v10.0.0`
  * Update ara-dev package to `v2.1.0`
  * Update vrte-conan-base package to `v1.8.1`

## 5.0.10 release

### Patch release

  * Update swe-aap pipeline template to `v9.2.1`

## 5.0.9 release

### Patch release

  * Exclude the pedantic option when compiling DLT
  * Use gid of log message FIFO to set gid of control FIFO so that chown ability is not used
  * Fix dlt-system infinite wait issue using valid open fd count for poll syscall

## 5.0.8 release

### Patch release

  * Update swe-aap to version `9.1.0`
  * Introduce SPDX file for OSS handling with SBOM

## 5.0.7 release

### Patch release

  * Update swe-aap to version `8.0.4`

## 5.0.6 release

### Patch release

  * Adapt to the latest changes from log-cfg-adaptor package v4.1.1

## 5.0.5 release

### Patch release

  * Update core-types to version `^3.0.0`.

## 5.0.4 release

### Patch release

  * Update GTest version and fix deprecated log-cfg-adaptor build option

## 5.0.3 release

### Patch release

  * Changes permission of log message and application control FIFO for dlt-system(dlt-qnx-system)

## 5.0.2 release

### Patch release

  * Correct log-dlt-daemon pkg binaries to remove tools under "/utils"
  * Deploy ctx.json file for dlt-qnx-system
  * Apply required group security permissions to log msg FIFO file

## 5.0.1 release

### Patch release

  * Add log-dlt-utils package.
  * Configure permission for message buffer
  * Introduce build switch for control unix socket creation

## 5.0.0 release

### Breaking Changes

  * Update core-types to version `^2.0.0`.
  * Remove sub-directory in DLT_USER_IPC_PATH

## 4.0.5 release

### Patch release

  * Infrastructure-related changes are made in this release.
  * Allow group to access log message FIFO

## 4.0.4 release

### Patch release

  * Infrastructure-related changes are made in this release.
  * There are no updates to the LOG software in this release
  * Dev-aap-dlt's users can skip updating to this release

## 4.0.3 release

### Patch release

  * Infrastructure-related changes are made in this release.
  * There are no updates to the LOG software in this release
  * Dev-aap-dlt's users can skip updating to this release

## 4.0.2 release

### Bug Fixes

  * Fix deployment rule set issue.

## 4.0.1 release

### Bug Fixes

  * Update exm-executionclient-lib to version `^5.0.0`.
  * Fix issue with dlt-viewer showing log messages even with file only mode.

## 4.0.0 release

### Breaking Changes

  * Update flatcfg, flatbuffers packages to version `4.0.0`.
  * Update log-ecucfg-adaptor package to version `3.0.0`.

## 3.0.4 release

### New Features

  * Code quality improvements

## 3.0.3 release

### New Features

  * Merge change from OSS
  * Update TCP connect
  * Change default ipc path outside of read only memory
