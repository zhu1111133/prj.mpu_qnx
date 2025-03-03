##############
Delivery Notes
##############

*************************************************************
Sec-app-crypto-common 9.4.3 (R24-08) release (AUTOSAR R21-11)
*************************************************************

Minor :
    - #75655 Update release-notes for 9.4.1 and 9.4.2 release

*************************************************************
Sec-app-crypto-common 9.4.2 (R24-08) release (AUTOSAR R21-11)
*************************************************************

Minor :
    - #75704 Adapt location of startup_test.sh to support multiple variants

*************************************************************
Sec-app-crypto-common 9.4.1 (R24-08) release (AUTOSAR R21-11)
*************************************************************

Minor :
    - #75529 Add safety option to support QNX standard and QNX QOS variant
    - #75529 Update googletest version requirement

*************************************************************
Sec-app-crypto-common 9.4.0 (R24-08) release (AUTOSAR R21-11)
*************************************************************

New feature:
    - #68186 Implement SingleShot APIs for StreamCipherCtx, AuthCipherCtx, HashFunctionCtx, MessageAuthnCodeCtx

Minor :
    - #60475 FMEA Verification Review
    - #70015 Establish requirements or design decisions for robustness of crypto-service daemon
    - #70017 Crypto daemon shall start up despite having no configuration files
    - #70162 Improve UML Sequence diagrams

Defect fix:
    - #73291 Fix unmatch between test spec and test code
    - #73353 Fix StreamCipherCtx finish call not distinguishable in the provider
    - #73463 Incorrect IsBytewiseMode setting for CtxAlgId::CBC_AES_128_PKCS7
    - #73464 Start() function in MessageAuthnCodeCtx not reaching the provider for all AlgIds
    - #73485 Add MultiCryptoProvider DynamicLoading QT report (seccfg) in BT test report
    - #73521 Wrong types used for flatbuffers verification for seccfg
    - #72791 Wrong test code in QT AuthnCipher
    - #72086 Improve AuthCipher SingleShot Return type update to size_t
    - #73521 Wrong types used for flatbuffers verification for seccfg
    - #74302 #74206 Fixed SCA warnings

****************************
Sec-app-crypto-common 9.3.2
****************************

Minor :
    - Enabled Tests for Linux Kirstone variant

****************************
Sec-app-crypto-common 9.3.1
****************************

Minor :
    - Removed outdated custom build images

****************************
Sec-app-crypto-common 9.3.0
****************************

Minor :
    - Introduction of "ara-dev" and Migration to pytatoo 4.1
    - Removed keySlotNum attribute from  SDG schema and hidden from end user-defined
    - Added requirements for persistency to keyslot mappings
    - FMEA Analysis Verification
    - Added extension requirements for 5 new cryp namespace APIs and 6 new functional requirements
    - Added design decisions for robustness of crypto_daemon when using the seccfg config
    - Modified to start Crypto daemon despite having no configuration files
    - Updated googletest-vrte package version to 1.12.5

Defect fix:
    - #70364 Added the Description in header file
    - #72383 Fixed crypto build issue with new cmake-toolchain (1.9.0)
    - #72791 Fixed bug in AuthCipher QT
    - #71286 Bytewise Mode set to false for CBC algorithm

****************************
Sec-app-crypto-common 9.2.4
****************************

Minor :
    - Updated swe-app azure-pipeline template Version to 10.2.0

****************************
Sec-app-crypto-common 9.2.3
****************************

Minor:
    - Updated VariantDataPackageVersion to [~2.19.0]

*************************************************************
Sec-app-crypto-common 9.2.2 (R24-06) release (AUTOSAR R21-11)
*************************************************************

Minor:
    - Updated exm-executionclient-lib version to 8.0.0

****************************
Sec-app-crypto-common 9.2.1
****************************

Minor:
    - Fixed error in crypto daemon pipeline

****************************
Sec-app-crypto-common 9.2.0
****************************

New feature:
    - #63695 Implemented ExportPublicly API in Raw, DER and PEM formats
    - #61884 Implemented X509CustomExtensionsParser & validity check

Defect fix:
    - #68424 Update object limits details
    - #69720 Rename BT directory and SWS_CORE requirement
    - #69421 Fix coverity and astree warnings
    - #68874 Implement offset parameter for AuthCipherCtx::GetDigest and MessageAuthnCodeCtx::GetDigest
    - #69415 Fix BT test specification documentation
    - #69540 Implement offset parameter for AuthCipherCtx::Compare, MessageAuthnCodeCtx::Compare and HashFunctionCtx::Compare
    - #69379 Fix coverity and astree warnings in keys and x509

Minor:
    - #51729 HADL based configuration of KeySlot Interfaces in Application Design
    - #51029 User Documentation for the Crypto provider added
    - #65666 Migration to Pytatoo 4
    - #64757 Crypto IPC documentation in Architecture section updated
    - #69745 vrteb update with add_custom_target

***************************
Sec-app-crypto-common 9.1.1
***************************

Minor:
    - Updated core-types version to 4.0.0

***************************
Sec-app-crypto-common 9.1.0
***************************

New feature:
    - #65621 Implement ExportPublicly for PublicKey in raw format
    - #65622 Implement ExportPublicly for Signature in raw format
    - #65625 Implement ExportPublicly for PublicKey in Der format

Defect fix:
    - #68212 Fix API handlers which do not propagate the errors from daemon side
    - #66048 libcrypto time out error for IPC communication

***************************
Sec-app-crypto-common 9.0.0
***************************

This a major release for ara::crypto.

The major change is related to the bugfix for GetProviderID interface which also affects SecOc

New feature:
    - #55996 New API introduced to set data and properties together
    - #61414 Limitations for Keys and X509 are documented.
    - #63098 All listed hardcoded key slots and cert slots are removed from code.
    - #65820 Improvements for Multi Crypto Provider identified from FMEA analysis
    - #66322 Implemented safe overloads for HashFunctionCtx::Finish() & GetDigest()

Minor:
    - #49604 User Documentation for the Key Configuration added
    - #65652 Separate implementation for Symmetric, Private and Public Keys

Defect fix:
    - #65408 #65498 Fix sca and astree warnings
    - #66384 GetProviderID interface now returns the size of ID from SHM
    - #66289 IpcConnectionHandler::HandleInit refactored to get rid of SCA warnings
    - #66750 Signature verification using Algorithm ECDSA Secp256r1 is now working when Public Key is from Certificate.
    - #67126 SWS_CRYPT_03910 status changed to verified

***************************
Sec-app-crypto-common 8.1.3
***************************
New Features:
    -

Minor:
	- ECDSA SECP256R1 Signature Verification

Defect fix:
    -

*************************************************************
Sec-app-crypto-common 8.1.2 (R24-04) release (AUTOSAR R21-11)
*************************************************************

New Features:
    - Implemented safe memory allocator for crypto lib

Minor:
	- Activated new SCA SARIF output format with new ara-dev version
	- Adapted new CodeCoverage solution
	- Updated vrte-conan-base package version to 1.8.1

Defect fix:
    - Fixed SCT crash caused by heap corruption
	- Implemented Null check for cryptoProvider instance
	- Updated importformat to support latest metadata version
	- Design Decision documentation update based on latest process work instructions

***************************
Sec-app-crypto-common 8.0.0
***************************

This a major release for ara::crypto.

The major change is related to the format for the InstanceSpecifiers used with ara::crypto.

See the *End User Impact* section for more details.

New feature:
    - Implement correct InstanceSpecifier usage according to SWS_CORE_10200/10203
    - Re-design seccfg keystore structure
    - Remove hardcoded usage of CryptoProvider in various locations
    - Crypto API ara::core initialization/deinitialization
    - Add specification / documentation for SW base Key *bin file format
    - Extend CryptoAPI to support identification of HW-CryptoProviders

End User Impact:
    - See :ref:`RST_ispec_fmt_ara_crypto`.

Minor:
    - [MCP] Directory naming and namespace handling
    - [MCP] Correction in Aliases
    - Migrate to vrte-fs 11.x.y version

Defect fix:
    - Remove the getPublicKeyFromPrivate function from wolfssl KeyWrapper
    - Unmatch between the BT test specification and the test code
    - Fix warnings raised by-pendantic flag
    - Seccfg keystore code for writing files does not call fsync
    - [PCC][SWE3] Fix findings for detailed design
    - Incorrect entry in sca astree correction
    - FMEA report issue pointed out by Safety manager

*************************************************************
Sec-app-crypto-common 7.1.7 (R24-01) release (AUTOSAR R21-11)
*************************************************************

New Features:
    - Remove Coverity Warnings for CryptoDaemon
    - Remove remaining Coverity Warnings for CryptoApi
    - Remove remaining Coverity Warnings for Multi Crypto Provider related files
    - All warnings raised by -pedantic for crypto:cryp are removed
    - Support Machine and Cross FC KeySlots
    - Parsing code Implementation- Certificate Management Configuration
    - Activate Coverity in SWE Pipeline

Minor:
    - Missign detailed design and diagrams are now visible and correctly linked in the crypto process documentation
    - All declarations of “user-defined” types, static and non-static data members, functions and methods are now preceded by documentation.
    - All crypto:cryp files have copyright info added
    - Core-types version updated to 3.1.1
    - Harmonize compiler option - Remove the -Wno-unused-parameter
    - crypto-provider-sdk build is activated
    - Remove dynamic memory allocation wrapper function m_PublicKeyInfoProps->Create()
    - Refactored DeploymentConfig to enhance readability
    - Fixed errors in Standard reports

Bug fixes:
    - #50237: Code coverage tool wrongly reports line as not covered
    - #57851: Default RNG support should be check in crypto daemon
    - #57678: Memory leaks in ACL implementation
    - #57610: Possible issues with wolfssl KeyWrapper implementation in daemon
    - #58553: Remove the default log level from CreateLogger call
    - #54962: Code coverage tool reports a line which does not exist
    - #58335: AES KeyWrap should not add/remove padding
    - #59246: SymmetricKeyWrapperCtx::UnwrapKey/UnwrapSeed must set isExportable=false and isSession=true for the returned CryptoObject
    - #59582: Test result checking method appears to be incorrect in BT/CryptoProviderLoadObjectAPIs
    - #59122: Migrate from vrteb_generate_ecucfg to vrteb_generate_flatcfg
    - #59374: FMEA report missing some analysis
    - #55160: Peer Credentials gathered only during Connection creation and reused for further communication
    - #59966: Unmatch between the BT test specification and the test code
    - #57388: Clear separation is now achieved between manifests for QT and CT
    - #59112: Adapted test framework to pytatoo and code to python style
    - #55763: Fixed errors in standard reports

******************************
Sec-app-crypto-common 7.1.1
******************************

Minor:
    - Updated core-types version to 3.0.0

*************************************************************
Sec-app-crypto-common 7.1.0 (R23-10) release (AUTOSAR R21-11)
*************************************************************

New Features:
    - Implemented Quality artifacts for the Multi Crypto Provider Key Management Feature
    - Removed Coverity Warnings from crypto lib (>60%)
    - Migrated to ara::log from std::couts
    - Implemented HMAC and HKDF
    - Multi Crypto Provider configuration changes
    - Migrated to pytatoo version 3.1
    - wolfssl version migrated to 5.6.3

Minor:
    - Fixed errors in Standard reports (for test links)
    - Disabled ucms-ipc dependency in ara-com
    - Added copyright info for Compile Time Crypto Provider files
    - UT coverage improvement
    - Removed ucms-ipc dependency
    - Fix rulechecker comment in KeySlotHandler

Bug fixes:
    - #52726: Providers should check if ID is valid before calling DecrementRefCount in dtorg
    - #53349: Fix exclude functionality for UT uncovered files
    - #54079: TS_BT_CryptoProviderImportAPIs QT-2 missing updates
    - #55358: KeyDerivationFunctionCtxImpl::DeriveKey does not pass isSession and isExportable to daemon
    - #55571: Fix wrong method called in wolfssl KDF implementation
    - #55032: crypto-daemon package_info method not implemented
    - #54930: Some files have coverage under 100%
    - #54183: Remove the DeferCleanup class
    - #46051: How does TS_BT_MAC test SWS_CRYPT_01213?
    - #45283: StreamCipherCtx QTs need to be updated with test-vector for FinishBytes() and ProcessBytes()
    - #51954: Fix inconsistencies for documentation
    - #52111: Fix decrementation of IPC connection ID counter
    - #47984: Fixed Unhandled nullptr in CertificateImpl::SubjectPubKey
    - #52726: Conflict between IPC handshake and errors returned from connection callback
    - #53058: Providers should check if ID is valid before calling DecrementRefCount in dtor
    - #54079: TS_BT_CryptoProviderImportAPIs QT-2 missing updates

******************************
6.1.0 release (AUTOSAR R21-11)
******************************

Features:
    - #40231: Coverage Improvement to 100%
    - #42902: API Extended SCA Warning Fix for Complexity metrics
    - #41595: Analysis for SW FMEA
    - #29594: Fix extended SCA Warning Autosar Headers Common
    - #27601: Extended SCA Warning Fix-Crypto_Lib
    - #40677: UT Coverage Improvement to 100% - Crypto_Lib
    - #46864: Configured the missing mandatory attributes
    - #46917: Changed the state of ParseCert to Verified
    - #35811: Analysis of disabled TCs for QT_X509Provider_VerifyCert & QT_X509PublicKeyInfo

Bug fixes:
    - #44143: IPC CT is only minimal and does not test for any errors by the OS
    - #47540: API Service classes should delete Ctor and Operatos
    - #47745: Incorrect error handling for RSA-3072 keys
    - #47960: Wrong path includes in file flatcfg.h
    - #48617: Local crypto provider Baser class is missing member handler
    - #49017: Remove Unsupported Algorthims in the Documentation
    - #46133: Errors in the req and arch reports in Splunk
    - #50460: Fix errors in Standard reports ( Requirement report + Architectural report)
    - #47557: Removed erros in Splunk - Public Interface(s) not linked to Binary TestSpecification(s)
    - #39820: Removed hardcoded dependency of Crypto CMake exported target on libcore-types.so
    - #36511: Corrected the Capacity for IOInterface object returned by KeySlot::Open
    - #39729: Addressed Wrong handling of RamKeyContainer object handle ID overflow

******************************
5.3.0 release (AUTOSAR R21-11)
******************************

Minor:
    - #47110:Fix SCA Rule Violation error

******************************
5.2.0 release (AUTOSAR R21-11)
******************************

Features:
    - #24656:Implement Basic and Verify Cert
    - #41721: Verify implementation for 4096 and ecdsa
    - #41723, #42506: VerifyCert/chain Machine root cert implementation
    - #41724: Quality for the feature

******************************
5.1.0 release (AUTOSAR R21-11)
******************************

Features:
    - #42685: Adaption related to repository rework in UCMS team
    - #42388, #42122, #42383, #42371: Corrections for requirement/architecture report in standard report
    - #41960: Check SHM buffers before copy data
    - #41812: Component diagrams for CRYP
    - #27999: Extended SCA Warning Fix
    - #30731: Add support for checking incompatible CryptoProviders errors
    - #42447: Upgrade flatbuffers to 4.x
    - #41141: Improvements in Component Test
    - #42901: Complete the QNX-MP implementation

Bug fixes:
    - #40126: Traceability issue in Architecture Reports
    - #40127: Public interfaces not clearly defined  for crypto
    - #40700: Architecture Doc Correction
    - #43114: Generate source/crypto_daemon/svc/providers/Entrypoint.hpp based on source/crypto_api/config/CryptoProviders.json
    - #43896: Fix KeyDecapsulator binary test impl/test spec
    - #43405: Unclear handling of config parsing failure
    - #44454: Return kUnsupported error for MsgRecovery and SigEncode
    - #44430: Missing test & specs for req in verified
    - #44088: ParseCertificate() Error not matched as per autosar specification
    - #41085: Import() CryptoErrorDomain::kIncompatibleObject if provided certificate has partial collision with a matched CSR in the storage
    - #39935: CT on Lib Side missing IPC Error codes
    - #45674: IPC component diagram wrong direction
    - #45652: UDS/QNX-MP + SHM usage does not allow different UIDs for crypto-service daemon and client application
    - #45064: Data race in the atomic counter code used for LCP and IPC connection IDs
    - #45060: Non-Extended SCA Warning in Crypto
    - #44301: flatcfg-lib_INCLUDE_DIRS undefined in source/crypto_daemon/svc/CMakeLists.txt
    - #32965: Traceability issue in Requirement Report due to missing Satisfied by link

******************************
4.1.3 release (AUTOSAR R21-11)
******************************

Breaking changes:
    - #37690: Compile time Multi Crypto Provider
    - #35603: Make the certstore location configurable

Both breaking changes are related to crypto_daemon configuration.

First one adds a new configuration file with crypto provider information.
This file must be present at daemon startup when `-k` flag is `seccfg`(i.e. seccfg keystore is used).
The path to that file can be set via the `-c` flag of crypto_daemon.

Second one makes the certstore prefix path configurable via the `-c` flag of crypto_daemon.
The `-c` flag must be specified and it must point to the location of the certstore if any X509 feature is used.

Features:
    - #21036: Component Test for KeyStorageProvider
    - #36658: Component Test for Certificate
    - #31746: Component Test for CryptoProvider
    - #28147: Fix Unused Parameter
    - #28797: Key Serialization Tool Support
    - #34355: QTs Test spec and implementation for remaining contexts
    - #35732: FFI Analysis for ASIL-B Qualification
    - #23915: Prepare SW FMEA

Bug fixes:
    - #38345: Req. ID Status not in correct State
    - #38661: Wrong error handling for EncryptorPublicCtxImpl::ProcessBlock()
    - #38761: KeyAlgId to context AlgId mapping wrong for symmetric keys
    - #39272: AuthCipherCtx::ProcessConfidentialData does not check expectedTag when decrypting
    - #39273: Wolfssl SHELoadKey implementation does not check all errors
    - #39275: Wolfssl SHELoadKey does not set keyslot content props
    - #39277: IPC shared memory should return error if created twice
    - #39278: AuthCipherCtx::Start error check for iv size is wrong
    - #41334: Remove SB_LIB_CRYPTO_CLIENT_IPC and SB_LIB_CRYPTO_SERVER_IPC from software binaries
    - #41172: Check #40961 requirements and set correct status
    - #41155: Correct the existing Component links
    - #39134: Clean up and re-factor AuthCipherCtx implementation

******************************
2.1.3 release (AUTOSAR R21-11)
******************************

Features:
    - #20421: QT for X.509 Provider
    - #23983: QT for KeySlot and KeyStorageProvider
    - #24581: Implement QTs for SymmetricKeyWrapperCtx, KeyEncapsulatorPublicCtx and KeyDecapsulatorPrivateCtx
    - #24592: Implement QTs for KeyAgreementPrivateCtx and KeyDerivationFunctionCtx
    - #24595: Implement QTs for AuthCipherCtx and CryptoPrimitiveId
    - #24758: Resolve valgrind issues for BT
    - #27604: UT Coverage Improvement
    - #28688: QT for the Uncovered API Req.
    - #31342: Flatcfg support in Pipeline - Cmake

******************************
2.0.0 release (AUTOSAR R21-11)
******************************

Features:
     - semantic version release

******************************
1.4.0 release (AUTOSAR R21-11)
******************************

Features:
    - QT implementation and test specification: KeyDecapsulatorPrivateCtx(#29138), AuthCipherCtx(#29143)
    - Increase UT coverage to 90%(#32859)
    - Fix QT findings(#33509)

Bugfixes:
    - #30245: Fix memory problems in CtrIV class
    - #33402: SWS_CRYPT_20098 should be set to accepted as secure counter is not functionally implemented
    - #33743: Fix problems found in Verifier QTs
    - #33749: VerifierPublicCtx::VerifyPreHashed() hashes the input again
    - #33750: SignerPrivateCtx::SignPreHashed() hashes the input again
    - #34012: UpdateAssociatedData() from AuthCipherCtx cannot be called multiple times
    - #34317: Use proper wolfssl for ECDSA_SECP256 sign/verify
    - #34319: kdf parameter should be optional for KeyAgreementPrivateCtx::AgreeKey()

******************************
1.3.5 release (AUTOSAR R21-11)
******************************

Features:
    - Add support for error handling on daemon-side(#9285, #9290, #29264)
    - Implement and correct error handling for all crypto contexts(#24496, #24497, #24499, #24500, #24503, #24504)
    - Implement and correct error handling for key management APIs(#22288, #22290)
    - Implement new AlgId grouping(#29654)
    - Fix extended SCA warnings for certificates code(#29185, #29186, #29187, #29188, #29189)
    - Fix extended SCA warnings for daemon/config/flatcfg code(#29190, #29191, #29192)
    - Test Specification Preparation for X.509 ASN.1 Parsing(#30087) and Key Decapsulator(#30731)
    - Qualification tests for: flatcfg config(#22095), CryptoProvider(#25230), RandomNumberGeneratorCtx(#25231), SymmetricBlockCipherCtx(#29131), StreamCipherCtx(#29133), SymmetricKeyWrapperCtx(#29134), KeyEncapsulatorPublicCtx(#29137),

Bugfixes:
    - #29254: Remove seccfg keystore from main package(crypto-udsshm)
    - #30105: Fix use-after-free in StreamCipher implementation(CtrIv class)
    - #29272: Move verified requirements to verified state
    - #22564: ara::crypto::kAllowPrototypedOnly flag is not considered while importing crypto object
    - #31580: crypto daemon crashes on certificate parse
    - #30710: Crypto segmentation fault when flatbuffer contain no keyslots
    - #31079: Fix missing nullptr checks in cypto_ipc
    - #32130: Bugs in KeyEncapsulatorPublicCtxImpl::GetEncapsulatedSize
    - #32106: Wrong defines used for bit/byte conversion Iin KeyWrapper and KeyEncapsulator

*******************************
R22.08 release (AUTOSAR R21-11)
*******************************

Features:
	- SWE test framework rollout(crypto-udsshm)
	- Compiler warning Fix
	- Improvement in UT coverage i.e more than 80%
	- Improvement in Qualification test
	- X509 certificate Parsing

*******************************
R22.06 release (AUTOSAR R21-11)
*******************************

Features:
	- Qualification test Guidelines and test specification preparations are done(#12257,#21452)
	- Unit tests for Crypto Service, Crypto API and Key Storage Provider with a coverage of (>=60%)(#18477,#9050,#20704)
	- Support to certificate verification and extracting Public Key Information for X.509(#21595).
	- Implementation of random number generator is available(#1559)
	- Finalised the common crypto daemon for RB and DN(#21522)
	- Support to secure key-store(#9045)
	- Analysis of AR 21-11 crypto error handling is completed(#12796)
	- Implementation of Key storage Provider Error Handler and Configuration for Key Management is available(#17293,#8395)

*******************************
R22.04 release (AUTOSAR R21-11)
*******************************

Features:
	- Support to AR 21-11 Crypto APIs(#15927)
	- Unit tests for Crypto Service Providers with a coverage of (>=60%) (#17000,#17001,#17002,#17009)
	  wolfssl KeyAgreeImpl, KeyDecapsulatorImpl,
	  KeyDerivFuncImpl, KeyEncapsulatorImpl,
	  AuthCipherImpl, MacImpl, MsgRecoveryImpl,
	  RngImpl,SigEncodeImpl, StreamCipherImpl,
	  BlockCipherImpl, KeyWrapperImpl,CryptoProvider
	- Detailed design is available for crypto service, DN-key store and key storage provider(#9052).
	- SWS traceability updated for crypto(#9052)
	- Support to Autosar Certificate Handling x.509(#1556)
	- Support to Common Dameon code base(#16527)

*******************************
R22.01 release (AUTOSAR R20-11)
*******************************

Features:
	- Supports ara::com build for rb-cryptod
	- Supports Cmake config files for CryptoLib


*******************************
R21.10 release (AUTOSAR R20-11)
*******************************

Features:
	- Roll out of Conan(#9437)
	- Implementation of Multi Crypto Dameon Support(#8391)
	- Implementation of Key Wrapping (#1558)

Defect Fixes
	- Service connection closed during GetDigest(#11872)
	- ReadOnlyMemRegion not compatible with ara::core::Byte(#11851)
	- Error handling ara::crypto::keys::KeySlot::Open, ara::crypto::cryp::CryptoProvider::LoadSymmetricKey(#8472)
	- To fix the Code review comment in Hash and Sign(#8149)
