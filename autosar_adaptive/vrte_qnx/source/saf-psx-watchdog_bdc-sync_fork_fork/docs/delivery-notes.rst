###############
Delivery Notes 
###############

**************
0.3.7 Release
**************

- Minor: introduction of Conan option "safety" for safety builds

**************
0.3.6 Release
**************

- Minor: update of swe-aap/11.1.1 and added ara-meta 1.2.*

**************
0.3.5 Release
**************

- Minor: update of VariantDataPackageVersion/~2.19.0

**************
0.3.4 Release
**************

- Minor: update of swe-aap/10.1.1, VariantDataPackageVersion/~2.18.0 and ara-dev 2.2.*

**************
0.3.3 Release
**************

- Minor: update of swe-aap/10.0.0, VariantDataPackageVersion/~2.17.0 and vrte-conan-base/1.8.1

**************
0.3.2 Release
**************

- Minor: update of swe-aap, variant data and cscanner package
- Bugfix: Add support for ara-dev as required by the new pipeline version

**************
0.3.1 Release
**************

- Minor: update of swe-aap and variant data package

**************
0.3.0 Release
**************

- Minor: Watchdog device file is now created with permission 0660
- Bugfix: A bug in the keepalive functionality was fixed.
Previously, the internal watchdog timer was not correctly reset.

**************
0.2.6 Release
**************

- Minor: Variant configuration version update

**************
0.2.5 Release
**************

- Minor: Integrate wdtkick code into PHM resource manager
- Minor: azure pipeline template version update

**************
0.2.4 Release
**************

- Minor: variant configuration version update

**************
0.2.3 Release
**************

- Improvement: Pipeline template tag update in yml

**************
0.2.2 Release
**************

- Improvement: Pipeline template tag and parameters update in yml

**************
0.2.1 Release
**************

- Improvement: conan recipe cleanup

**************
0.2.0 Release
**************

- Minor: Adds possibility to add a suffix to the devivce file name of the watchdog using an environment variable.
This allows to spawn multiple watchdogs and test servicing of multiple watchdogs. See customer-doc.rst for details.

**************
0.1.0 Release
**************

- Minor: Initial version of dummy driver: always exposes /dev/watchdog, can handle one client, using a 
5 ms thread in background for hardware simulation, supports open, close, settimeout and 
gettimeout ioctl commands, uses QNX slog logging facility to inform about internals.
This dummy driver is only used for testing purposes of Platform Health Manager.
