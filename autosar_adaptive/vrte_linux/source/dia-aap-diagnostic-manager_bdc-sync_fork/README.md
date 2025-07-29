Diagnostic Manager for VRTE
---------------------------

License and Copyright

Copyright (C) 2017-18, Robert Bosch GmbH. All rights reserved.

For detailed information, see the LICENSE file/s distributed with this project.


1. Folder structure
-------------------

TODO

*  Folder `docs` contains the documentation.
*  Folder `libs` contains the sources for the *DiagLib* library.
*  Folder `src` contains source files for the *Diagnostic Manager* Application.
*  Folder `etc` contains config json files for the *Diagnostic Manager* cluster.
*  Folder `tests` contains test applications for *Diagnostic Manager*.

2. Configuration
----------------

DCM & DCM parts of DM are configured using FLATCFG

DoIP part is configured using 'dm_config.bin' which is generated using flatc from the 'dm_config.json'


3. Build & Installation
-----------------------

Prerequisites:
* *CMake*
* *gcc*/*g++*
* *Google Test*
* *ExM Library*
* *str-app-ara-per*

Linux:
------

    source build_env.sh -> pre-condition to build
    do_build_linux.sh	-> builds libstr and persistency_manager for Linux
    do_build_clean_linux.sh -> cleans the build and installations

Generated build folder at : build/ Generated install folder at : install/

QNX:
----
Recommended Host OS is Windows 10.

    do_checkout_dependencies.bat -> download the dependency libraries/headers from rb-artifactory
    do_build_qnx.bat -> builds libstr and persistency_manager for QNX
    do_build_clean.bat -> cleans the build and installations

Generated build folder at : _build_QNX_x86_64 (x86) / _build_QNX_aarch64 (arm) Generated install folder at : _bin_QNX_x86_64 (x86) / _bin_QNX_aarch64 (arm)


4. Implemented features
-----------------------

Will be covered in the Release notes -> https://inside-docupedia.bosch.com/confluence/display/VRTE/Diag+Delivery+Note+R20-02
