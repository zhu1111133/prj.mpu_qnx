.. _RST Limitations:

#################
Known Limitations
#################


=================
ara::crypto::cryp
=================

**General**

- CryptoObject version handling is currently not supported (insufficient AUTOSAR specification, version control is mentioned only in SWSCRYPT30406 and SWSCRYPT10102)

- The crypto stack limits the number of instances for certain classes.
  These classes are pre-allocated during ara_core_fc_init and it is not possible
  to get another instance after the maximum number of instances has been reached.

  .. doxygenfile:: ObjectLimits.hpp
     :project: sec-aap-crypto-common
     :sections: innernamespace var

- The shared memory used to comunicate with the crypto daemon is limited to

  .. doxygenvariable:: ara::crypto::ipc::MAX_SHM_SIZE
     :project: sec-aap-crypto-common

- VolatileTrustedContainer capacity is limited to

  .. doxygenvariable:: api::utils::kMaxCryptoObjectCapacity
     :project: sec-aap-crypto-common

- On QNX, IPC communication(Send()/Recv() on Crypto API side) is limited by the following timeouts

  .. doxygenvariable:: ara::crypto::ipc::kDefaultTimeout
     :project: sec-aap-crypto-common

  .. doxygenvariable:: ara::crypto::ipc::kCryptoProviderTimeout
     :project: sec-aap-crypto-common

- ara::crypto is yet to  exhaustively test all Binary tests with non-root processes (tracker #63862)


.. note::
	- only 1 CryptoProvider is supported (WolfSSL)
	- only one symmetric cipher is supported (AES)

---------------
API limitations
---------------

**GetProviderID should return the size of ID from SHM**

- ID: 66383
- Status: Resolved
- Intended Function: GetProviderID API paramater update
- Error Description: User application that is using crypto api may crash if the buffer size of output parameter is smaller that the actual value send from crypto daemon.
- Affected Versions: 8.1.0, 8.1.1
- Impact on System: User application may crash
- Workaround: Set the output buffer size at least as the ProviderID expected value.(e.g. 32 bytes)
- Fix planned for: PI_2024_II, version 9.0.0

**libcrypto API time out error for IPC communication**

- ID: 66047
- Status: Active
- Intended Function: Crypto API should have a timeout for communication with Crypto Daemon for QNX-MP
- Error Description: If crypto-daemon is hanging the client application is also hanging and processing is blocked.
- Affected Versions: 5.1.0 - 8.1.1
- Impact on System: Client application is blocked.
- Workaround: No workaround available
- Fix planned for: PWI_66048

--------------------------
Incomplete Functionalities
--------------------------

**ara::crypto::cryp::RandomGeneratorCtx::Generate Randomness of the Generated Random numbers depends on OS for Initial seed**

- ID: 34600
- Status: known
- Detailed Description: ara::crypto::cryp::RandomGeneratorCtx::Generate (SWS_CRYPT_22915), The current platform implementation cannot
  guarantee high entropy for the Random Numbers Generated since it depends on OS for initial seed.
- Problem Context: Currently defined "default value" for seed in VRTE platform depends on dev/random or dev/urandom for initial seed, which in
  turn dependends on the OS. If OS do not supply sufficient Randomness, the Generated Random numbers will be affected.
  Using "default value" for seed is not recommended for series production.
- Impact: End user may get same set of Random numbers or Numbers with insufficient entropy.
- Possible Workarounds: No work arrounds avaialble. User has to ensure that OS supplies initial seed with sufficient entropy. User will be able to
  supply an initial seed once #34600 is implemented.
- Fix planned for: 24-08 (tentative)

**ara::crypto::LoadCryptoProvider Returns intance of WolfCrypto Crypto provider when string "wolfssl" is passed as Instance Specifier**

- ID: 53933
- Status: known
- Detailed Description: ara::crypto::LoadCryptoProvider (SWS_CRYPT_20099), The current platform implementation will return valid instance of Crypto provider for
  wolfssl when called with "wolfssl" as instance specifier.
- Problem Context: For COM-SecOC usecase it is not possible for COM to configure themself as an Adaptive Application since it is a platform component.
  So for COM-SecOC to use crypto provider, the instance specifier string needs to be hard coded in crypto stack.
- Impact: End user may get valid instance when passing "wolfssl" as instance specifier.
- Possible Workarounds: No work arrounds avaialble. This limitation will be removed when MyProvider() is implemented in ara::crypto::KeySlot class.
- Fix planned for: 24179

=================
ara::crypto::keys
=================

**General**

- The number of resource handles RuntimeKeyContainer can manage simultaneously is limited to MAX_ALLOWED_HANDLEID{0x7FFF'FFFFUL}

-------------
Known Defects
-------------

**Negative KeySlot::SaveCopy test-case results in RuntimeKeyContainer elements not properly deleted**

- ID: 27388
- Status: New
- Intended Function: RuntimeKeyContainer element shall be deleted and memory freed, once the element is not used anymore.
- Error Description: During a failing KeySlot::SaveCopy call, a new RuntimeKeyContainer element is created. In case, the call fails, due to restrictions on the keyslot / crypto object, the RuntimeKeyContainer element is never deleted.
- Affected Configurations: develop-vrte
- Impact on System: Memory leakage, in case of failing KeySlot::SaveCopy calls.
- Workaround: None.
- Fix planned for: 52305

--------------------------
Incomplete Functionalities
--------------------------

**Key Storage Provider Update Observer not implemented**

- ID: 17287
- Status: New
- Detailed Description: Key Storage Provider Update Observer not implemented. SubscribeForUpdates parameter in KeySlot::Open API (SWS_CRYPT_30409) is not used.
  KeyStorageProvider::GetRegisteredObserver (SWS_CRYPT_30131) always returns a nullptr.
  KeyStorageProvider::RegisterObserver (SWS_CRYPT_30130) returns the passed in pointer without any further actions.
  KeyStorageProvider::UnsubscribeObserver (SWS_CRYPT_30126) always returns a positive ara::core::Result without any further actions, instead of a negative one.
- Problem Context: Missing implementation
- Impact: Update observer functionality not usable
- Possible Workarounds: Not available
- Fix planned for: Backlog

**Key Storage Provider Transactions not implemented**

- ID: 17288
- Status: New
- Detailed Description: Key Storage Provider Transactions not implemented.
  The following APIs: KeySlot::Clear (SWS_CRYPT_30405), KeySlot::Open (SWS_CRYPT_30409) & KeySlot::SaveCopy (SWS_CRYPT_30406) do not obey any transaction scope.
  Transaction related APIS, KeyStorageProvider::BeginTransaction (SWS_CRYPT_30123), KeyStorageProvider::CommitTransaction(SWS_CRYPT_30124) & KeyStorageProvider::RollbackTransaction (SWS_CRYPT_30125) always return a positive ara::core::Result without any further actions, instead of a negative one.
- Problem Context: Missing implementation
- Impact: Key material cannot be update based on transactions.
- Possible Workarounds: Not available
- Fix planned for: Backlog

=================
ara::crypto::x509
=================

**General**

- most X.509 namespace functional requirements have been rejected.
- the current implementation has been derived from the api specification.

- The number of allowed custom extension  is limited to NUM_CUSTOM_EXT 16 in WolfSSL
- The Max DER length of OID  is limited to MAX_OID_SZ 32 in WolfSSL
- The Max string length representation of OID  is limited to MAX_OID_STRING_SZ 64 in WolfSSL
