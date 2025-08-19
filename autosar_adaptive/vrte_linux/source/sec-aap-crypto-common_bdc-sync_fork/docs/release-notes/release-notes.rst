##############
Delivery Notes
##############

******************************
5.3.0 release (AUTOSAR R21-11)
******************************

Minor:
    - #47110:Fix SCA Rule Violation error
    - #5702: Project Adaptation to remove UCMS dependency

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
