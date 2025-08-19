##############
Delivery Notes
##############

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
