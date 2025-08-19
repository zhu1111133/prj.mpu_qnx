Diagnostic Manager for VRTE
---------------------------

License and Copyright

Copyright (C) 2017-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.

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

TODO

Prerequisites:
* *CMake*
* *gcc*/*g++*
* *Google Test*
* *ExM Library*
* *str-app-ara-per*

Linux:
------

QNX:
----


4. Implemented features
-----------------------

Will be covered in the Release notes -> https://inside-docupedia.bosch.com/confluence/display/VRTE/Diag+Delivery+Note+R20-02
