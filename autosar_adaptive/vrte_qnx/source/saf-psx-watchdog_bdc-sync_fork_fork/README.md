# Introduction 
saf-psx-watchdog contains virtual watchdog driver for QNX.
It provides the device "/dev/watchdog" through which other (guest) applications could interact with the driver.
The virtual watchdog driver only prints messages to the system log and does nothing else.
It is solely used for internal testing purposes.

# Standards

## Development languages used
- C is the language used for development.

# What is provided
This package provides the following:
- rb-watchdog - This executable provides the posix watchdog driver.
- Header files:
  - Watchdog.h is provided to access the watchdog driver through /dev/watchdog . 

Hint: This package can be downloaded independently from the repository server (e.g. Artifactory).

# Folder Structure Details
The following is the folder structure details of Watchdog Git repository:
- Folder "source" contains source files relevant for Watchdog library.
- Folder "include" contains the header files relevant for Watchdog library.

# Software Build Instructions

## Build pre-requisites
- CMake, version >= v3.8.2
- Compiler used for Linux (Line-B): gcc/g++
- Compiler used for QNX (Line-A): qcc/q++

## Build instructions for QNX
1. Fetch the Watchdog sources from the repository.
2. Conan install for desired variant e.g.
   `>conan install system_variant_profiles/[^2.0.0]@vrte-ci/stable -u`
   `>conan install ./conanfile-watchdog.py -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality`

3. `>conan build ./conanfile-watchdog.py`

**Notes**:
- The static header files listed in the above section "Header Files" shall be provided by watchdog. 
  The header file Watchdog.h will be installed in the common system folder "/include/watchdog". 
  This path should be included in the application source code which uses rb-watchdog executable.

# Integration Hints

## Dependencies to other function clusters
# Important Links

- Link to CCM delivery work-item:

watchdog_ReleaseNotes.md
- Link to Line-B release notes:
  - Relative path in Git: /doc/watchdog_ReleaseNotes.md
  - Path in SDK: /share/doc/saf-psx-watchdog/watchdog_ReleaseNotes.md
- Links to customer documentations:
  - Relative path in Git: /doc/SW_CustomerDoc_watchdog.md
  - Path in SDK: /share/doc/saf-psx-watchdog/SW_CustomerDoc_watchdog.md

# Support
  - **Function cluster owner**: Shady Mohamed
  - **E-mail ID of FC owner**: Shady.Mohamed@de.bosch.com
  - **Distribution list for team**: VRTESafetyTeam@bcn.bosch.com

