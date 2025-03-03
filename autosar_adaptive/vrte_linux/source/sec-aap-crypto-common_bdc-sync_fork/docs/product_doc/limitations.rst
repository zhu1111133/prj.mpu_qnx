.. _RST Limitations:

#################
Known Limitations
#################


=================
ara::crypto::cryp
=================

**General**

- CryptoObject version handling is currently not supported (insufficient AUTOSAR specification, version control is mentioned only in SWSCRYPT30406 and SWSCRYPT10102)

.. note::
	- only 1 CryptoProvider is supported (WolfSSL)
	- only one symmetric cipher is supported (AES)

---------------
API limitations
---------------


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
- Fix planned for: 23-08 (tentative)


=================	 
ara::crypto::keys
=================

-------------
Known Defects
-------------

**Inconsistent size management in RamKeyContainer**

- ID: 28145
- Status: New
- Intended Function: RamKeyContainer shall maintian their capacity, independent of the size of the stored element.
- Error Description: When a new element is stored in a container element, and it is smaller than the container capacity, the effective capacity of the container element is reduced.
- Affected Configurations: develop-vrte
- Impact on System: Container elements shrink over time, which limits the option to import data into them.
- Workaround: A new container element of the required size can be allocated.
- Fix planned for: Backlog

**Negative KeySlot::SaveCopy test-case results in RamKeyContainer elements not properly deleted**

- ID: 27388
- Status: New
- Intended Function: RamKeyContainer element shall be deleted and memory freed, once the element is not used anymore.
- Error Description: During a failing KeySlot::SaveCopy call, a new RamKeyContainer element is created. In case, the call fails, due to restrictions on the keyslot / crypto object, the RamKeyContainer element is never deleted.
- Affected Configurations: develop-vrte
- Impact on System: Memory leakage, in case of failing KeySlot::SaveCopy calls.
- Workaround: None.
- Fix planned for: Backlog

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

**Key Storage Provider access control for runtime objecs and via Identity and Access management**

- ID: Concept work in 27029 & 27995
- Status: New
- Detailed Description: Access control on runtime objects and key slots not implemented.
- Problem Context: Missing implementation
- Impact: Access to keyslots and runtime objects not restricted.
- Possible Workarounds: Not available
- Fix planned for: Backlog

**Key Storage Provider KeySlot::MyProvider API not implemented**

- ID: 24179
- Status: New
- Detailed Description: Key Storage Provider KeySlot::MyProvider API (SWS_CRYPT_30403) returns a nullptr instead of an ara::core::Result with an error.
- Problem Context: Missing implementation
- Impact: Key Storage Provider KeySlot::MyProvider API not usable.
- Possible Workarounds: Provider can be loaded via separate API with Instance Specifier of the crypto provider.
- Fix planned for: Backlog

=================
ara::crypto::x509
=================

**General**

- most X.509 namespace functional requirements have been rejected. 
- the current implementation has been derived from the api specification. 
