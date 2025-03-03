##############
Delivery Notes
##############

**********************************
secoc-lib - 7.7.4 (R24-08)
**********************************

Hotfix :
	- #75704 fix startup.sh scripts for QNX QEMU QOS variant
	
**********************************
secoc-lib - 7.7.3 (R24-08)
**********************************

Hotfix :
	- #75512 add safety option to conan recipe
	- #75512 update version requirements for googletest-vrte and ctc


**********************************
secoc-lib - 7.7.2 (R24-08)
**********************************

Hotfix :
	- #74568 Adapt MessageAuthnCodeCtx mock after latest crypto release

**********************************
secoc-lib - 7.7.1 (R24-08)
**********************************

Hotfix :
	- #74355 Renamed the folder _krikstone to _dunfell, because of the dependecency with SOME/IP

**********************************
secoc-lib - 7.7.0
**********************************

Minor :
	- Updated outdated docker image, which misses system libraries required by astree 23.10
	- Migrated swe-aap-ext template version to 11.x

**********************************
secoc-lib - 7.6.2
**********************************

Minor :
	- Enabled Tests for Linux Kirkstone variant

**********************************
secoc-lib - 7.6.1
**********************************

Minor :
	- Removed outdated custom build images

**********************************
secoc-lib - 7.6.0
**********************************

Minor :
	- SecOC FMEA Analysis Verification
	- Introduction of "ara-dev" and Migration to pytatoo 4.1
	- Renamed secoc binary name in documentation
	- Dead code is removed from SecOCVerify.cpp file
	- Updated googletest-vrte package version to 1.12.5

**********************************
secoc-lib - 7.5.3
**********************************

Minor :
	- Updated swe-app azure-pipeline template Version to 10.2.0

**********************************
secoc-lib - 7.5.2
**********************************

Minor :
	- Updated VariantDataPackageVersion to [~2.19.0]

**********************************
secoc-lib - 7.5.1 (R24-06)
**********************************

Minor :
	- SecOC FMEA Analysis

**********************************
secoc-lib - 7.5.0
**********************************

Minor :
	- Test statistics do not display correctly on Binary Test Report
	- Finalize Bulid Flag Harmonization
	- Migration to Pytatoo 4
	- Adapted to vrte_fs flatc migration

**********************************
secoc-lib - 7.4.2 (AUTOSAR R21-11)
**********************************

Minor :
	- Updated core-types version to 4.0.0
	- Added log-ecucfg-adaptor package as build dependency to retrieve LOG DSL files

**********************************
secoc-lib - 7.4.0 (AUTOSAR R21-11)
**********************************

Minor :
	- Updated for Crypto release 9.0.0

Bug Fixes :
	- #61335 LogLevel no longer hardcoded and will be taken from config

***************************************************
secoc-lib - 7.3.4 (R24-04) release (AUTOSAR R21-11)
***************************************************

Minor :
	- Updated VariantDataPackage Version
	- Updated vrte-conan-base package version
	- Updated code to use correct LoadKeySlot method
	- Migrated to Pytatoo version 3.4
	- Updated PR templates based on process work instructions
	- Activated new SCA SARIF output format with new ara-dev version
	- Adapted new CodeCoverage solution

Bug Fixes :
	- #62021,#63442 Fixed mismatch between BT test specification and test code
	- #60091 Fixed CERT CTR55-CPP warning
	- #65843 Updated Cryptoprovider mock to allign latest gmock of a crypto interface
	- #64995 Fixed SecOC crash issue by wrapping mutex variable in struct.

***************************************************
secoc-lib - 7.2.4 (R24-01) release (AUTOSAR R21-11)
***************************************************

New Features :
	- Removed coverity warnings from Secoc

Minor :
	- Adapted pytatoo setup in test configuration scripts
	- Activated Coverity in SWE Pipeline
	- Usage of Machine KeySlots in SecOC
	- Updated coretypes version to 3.0.0
	- Fixed issues with uncovered files
	- Fixed new errors in Standared reports

Bug Fixes :
	- #58169 Limited the size of ara::log Context ID to 4 bytes

***************************************************
secoc-lib - 7.1.0 (R23-10) release (AUTOSAR R21-11)
***************************************************

New Features :
	- Updated SecOc configuration and Interfaces
	- Adapdted crypto provider configuration changes
	- Adapted the package split changes from Crypto
	- Migrated to Pytatoo version 3.1

Minor :
	- Fixed errors in Standard reports
	- Upgraded swe-aap template version
	- Updated crypto reference in conanfile

***********************************
secoc-lib - 6.2.0 (AUTOSAR R21-11)
***********************************

Minor :
	- #49610 Upgraded swe-aap template version to latest version(7.1.1)

Bug Fixes :
	- #40451 Fixed wrong handling for generated Authenicator Size when less than the expected size and enabled SCT TC's

***********************************
secoc-lib - 6.0.1 (AUTOSAR R21-11)
***********************************

Minor :
	- #48569 Added include guards to support COM code generation use case.

***********************************
secoc-lib - 6.0.0 (AUTOSAR R21-11)
***********************************

Minor :
	- #48198 Semver version updates

***********************************
secoc-lib - 5.2.0 (AUTOSAR R21-11)
***********************************

Minor :
	- #46864 Configure the missing mandatory attributes

Bug Fixes :
	- #47557 Public Interface(s) not linked to Binary TestSpecification(s) - Splunk

********************************
secoc-lib - 5.1.0 (AUTOSAR R21-11)
********************************

Minor:
    - #44584 Updated VariantDataPackageVersion (#44721)

***********************************
secoc-lib - 5.0.0 (AUTOSAR R21-11)
***********************************

New Release :
	- #41975 Remove all Errors in the standard reports (architecture+requirement+test reports) (#41909)
	- #42447 Upgrade flatbuffers to 4.x.x (#40062)

Minor :
	- #25576 Prototype-Code coverage - Listing of uncovered and covered files (#33515)

Supported AR Version :
	| AUTOSAR_PRS_SecOcProtocol : AR21-11
	| AUTOSAR_SWS_CommunicationManagement : AR20-11 (Note: SecOC Supports FVM : AR21-11 API Only)

***********************************
secoc-lib - 4.1.0 (AUTOSAR R21-11)
***********************************

Features :
	- #34640 Component test for SecOC

Bug Fixes :
	- #33619 SECOC lib is polluting users with std:cout
	- #38722 Documentation update for SecOC

Minor :
	- #33313 Conan recipe cleanup for package 'secoc-lib'(#33284)

Supported AR Version :
	| AUTOSAR_PRS_SecOcProtocol : AR21-11
	| AUTOSAR_SWS_CommunicationManagement : AR20-11 (Note: SecOC Supports FVM : AR21-11 API Only)

***********************************
secoc-lib - 4.0.1 (AUTOSAR R21-11)
***********************************

New Release :
	- Updated crypto-udsshm version to 4.0.0
	- Component tests SWE Infrastructure and CT for FVM component
	- Semver update

Supported AR Version :
	| AUTOSAR_PRS_SecOcProtocol : AR21-11
	| AUTOSAR_SWS_CommunicationManagement : AR20-11 (Note: SecOC Supports FVM : AR21-11 API Only)

Risks :
	| No risks identified

***********************************
secoc-lib - 3.0.1 (AUTOSAR R21-11)
***********************************

New Release :
	- Documentation update for components in SecOC (Component and sequence diagram)

Supported AR Version :
	| AUTOSAR_PRS_SecOcProtocol : AR21-11
	| AUTOSAR_SWS_CommunicationManagement : AR20-11 (Note: SecOC Supports FVM : AR21-11 API Only)

Risks :
	| No risks identified

***********************************
secoc-lib - 3.0.0 (AUTOSAR R21-11)
***********************************

New Release :
	- Updated googetest version to 1.12.2
	- Integrated ara::log into secoc
	- Semver update

Supported AR Version :
	| AUTOSAR_PRS_SecOcProtocol : AR21-11
	| AUTOSAR_SWS_CommunicationManagement : AR20-11 (Note: SecOC Supports FVM : AR21-11 API Only)

Risks :
	| No risks identified

***********************************
secoc-lib - 2.2.0 (AUTOSAR R21-11)
***********************************

New Release :
	- Updated the document with new styleguide

Supported AR Version :
	| AUTOSAR_PRS_SecOcProtocol : AR21-11
	| AUTOSAR_SWS_CommunicationManagement : AR20-11 (Note: SecOC Supports FVM : AR21-11 API Only)

Risks :
	| No risks identified


*******************************
Release 2.1.0 (AUTOSAR R21-11)
*******************************

New Release :
	- Correction of handling of freshness value length and authenticator length in configuration
		- Configurations need to be adjusted. SecOCFreshnessValueLength, SecOCFreshnessValueTruncLength & SecOCAuthInfoTruncLength are to be defined in bits not in bytes.
		- Only multiples of 8 are supported.
	- Improved tests

Supported AR Version :
	| AUTOSAR_PRS_SecOcProtocol : AR21-11
	| AUTOSAR_SWS_CommunicationManagement : AR20-11 (Note: SecOC Supports FVM : AR21-11 API Only)

Risks :
	| No risks identified

*******************************
Release 2.0.2 (AUTOSAR R21-11) - PI-V_2022
*******************************

New Release :
	- semantic version release due to major version change of other FCs
	- as requested by TESTOPS,for external sources compiler warnings are ignored when building ctc version 9.1.4.1
	- fixed some traceability issues in standard report for PUB_SECOC and SB_LIB_RB_SECOC
	- fixed missing mandatory parameters for some requirements
	- improved UT coverage

Supported AR Version :
	| AUTOSAR_PRS_SecOcProtocol : AR21-11
	| AUTOSAR_SWS_CommunicationManagement : AR20-11 (Note: SecOC Supports FVM : AR21-11 API Only)

Risks :
	| No risks identified

*******************************
Release 1.2.7 (AUTOSAR R21-11)
*******************************

New Release :
	| Updated FVM Interfaces to AR 21_11 and Fixed SCA Warnings
	| Separation of FVM into dedicated library.
	| Implementation of Feature: build and authentication counter for Authentication and verify operations.
	| BT and sequence diagram update and design decisions for all verification override VerificationStatusConfigurationByFreshnessId.
	| UT and SCA level 9 Fixes For build and authentication counter for Authentication and verify operations.
	| Updated Known Limitations.
	| SCA Fixes for SecOCUtils, SecOcAuthenticate and SecOcMac.
	| Removed Deprecated APIs (Was retained earlier for COM compatibility)

Supported AR Version :
	| AUTOSAR_PRS_SecOcProtocol : AR21-11
	| AUTOSAR_SWS_CommunicationManagement : AR20-11

Risks :
	| No risks identified

*******************************
R22.08 release (AUTOSAR R21-11)
*******************************

New Release :
	| No source code changes are done as part of R22.08 release
	| SWE rollout is done and complier warnings are fixed

Risks :
	| No risks identified

Unsupported Features:
	| S2S
	| Verification Counters

*******************************
R22.06 release (AUTOSAR R20-11)
*******************************

New Release :
	| No source code changes are done as part of R22.06 release
	| Quality improvements as per PCC check

Risks :
	| No risks identified

*******************************
R22.04 release (AUTOSAR R20-11)
*******************************

New Release :
	| No changes are done as a part of R22.04 release

Risks :
	| No risks identified

*******************************
R22.01 release (AUTOSAR R20-11)
*******************************

New Release :
	| Supports Authentication and Verification of Messages provided by COM module

Quality Artefacts :
	| UT "> 80%" for complete module
	| Qualification Tests
	| Requirements Traceability for SWS and PRS
	| All SCA Level-9 warnings Fixed
