##############
Delivery Notes
##############

**********************************************
sec-vrte-wolfsslscripts 2.3.1
**********************************************

Minor :
	- add safety option to conan recipe

**********************************************
sec-vrte-wolfsslscripts 2.3.0
**********************************************

Minor :
	- Upgraded WolfSSL Commercial sources from version 5.7.0 to 5.7.2
	- Enabled Tests for Linux Kirkstone variant

Bug Fixes :
	- #72851 Corrected the configuration parameter for arm linux build

**********************************************
sec-vrte-wolfsslscripts 2.2.2
**********************************************

Minor :
	- Updated swe-app azure-pipeline template Version to 10.2.0

**********************************************
sec-vrte-wolfsslscripts 2.2.1
**********************************************

Minor :
	- Updated VariantDataPackageVersion to [~2.19.0]

**********************************************
sec-vrte-wolfsslscripts 2.2.0
**********************************************

Minor :
	- Upgraded WolfSSL Commercial sources from version 5.6.6 to 5.7.0
	- Enabled Custom OID X.509 extension for aarch64-linux

**********************************************
sec-vrte-wolfsslscripts 2.1.0
**********************************************

Minor :
	- Upgraded WolfSSL Commercial sources from version 5.6.3 to 5.6.6
	- Enabled Custom OID X.509 extension

**********************************************
sec-vrte-wolfsslscripts 2.0.7
**********************************************

Minor :
	- Updated swe-app azure-pipeline template Version

**********************************************
sec-vrte-wolfsslscripts 2.0.6
**********************************************

Bug Fixes :
	- #62569 Addressed missing information about underlying OSS/commercial wolfssl package in VRTE wolfssl conan package

**********************************************
sec-vrte-wolfsslscripts 2.0.5
**********************************************

Minor :
	- Updated azure-pipeline template and VariantDataPackage Version
	- Updated license information to support automatic SBOM generation

**********************************************
sec-vrte-wolfsslscripts 2.0.4
**********************************************

Minor :
	- Updated azure-pipeline template version

**********************************************
sec-vrte-wolfsslscripts 2.0.3 (R23-10) release
**********************************************

New Feature:
	- Upgraded WolfSSL Commercial sources from version 4.3.0 to 5.6.3
	- Enabled sp_* api build for wolfSSL lib as part of the upgrade

Minor :
	- Release Documentaion update based on new template
	- Removed unused features from WolfSSL lib build (#28690)
	- Removed patch options.h file for Linux  

Bug Fixes :
	- Corrected the method of implementing wolfssl conan package for .so libs

********************************
sec-vrte-wolfsslscripts - 1.4.0
********************************

Minor:
	- #49610 Upgrade to new swe pipeline version

Bug Fixes :
	- #50484 hardcoded cpu name in Wolfssl compile flags

********************************
sec-vrte-wolfsslscripts - 1.3.0
********************************

Minor:
	- #44620 Updated VariantDataPackageVersion (#44721)

********************************
sec-vrte-wolfsslscripts - 1.2.0
********************************

Bug Fixes :
	- #40945 wrong override of "package_info" method in FCs conan recipes

Minor:
	- #33348 Conan recipe cleanup for package 'wolfssl'(#33284)

********************************
sec-vrte-wolfsslscripts - 1.1.0
********************************

Features:
	- Updated Product Documentation 

********************************
sec-vrte-wolfsslscripts - 1.0.7
********************************

Features:
	- WolfSSL v4.3.0
	- CMake files to allow usage of find_package(wolfssl)
	- Added WolfSSL version information to documentation
