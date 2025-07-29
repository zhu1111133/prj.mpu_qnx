.. _SWS_AUTOSAR_Cryptography_Ext:
######################################
Extended Specification of Cryptography
######################################


.. _SW_AUTOSAR_Cryptography_Ext_Intro:

***************************************
1. Introduction and functional overview
***************************************


.. _SW_AUTOSAR_Cryptography_Ext_use_cases:

************
2. Use cases
************


.. _SW_AUTOSAR_Cryptography_Ext_acronyms:

*****************************
3. Acronyms and abbreviations
*****************************


.. _SW_AUTOSAR_Cryptography_Ext_Related_docu:

************************
4. Related documentation
************************


.. _SW_AUTOSAR_Cryptography_Ext_constraints:

******************************
5. Constraints and assumptions
******************************


.. _SW_AUTOSAR_Cryptography_Ext_func_reqs:

**************************
6. Functional requirements
**************************

.. sw_req:: SWS_CRYPT_EXT_00001
   :id: SWS_CRYPT_EXT_00001
   :status: verified
   :satisfied_by: SC_KEYS_KEYSLOTIMPL, SC_CRYPTO_KEYS, PUB_KEYSLOT
   :safety_level: QM
   :securityrelevant: False

   A KeySlot shall ensure, that only a single writeable entity is associated with it.
   This means, when writeable IOInterface exists, no further writeable IOInterface for the same KeySlot shall be created.
   Furthermore, shall no modification of the KeySlot via the KeySlot object (e.g. KeySlot::Clear) be possible, if an writeable IOInterface is associated with this KeySlot.
   Such operations shall return a SecurityErrorDomain::kBusyResource error.

   .. verify:: KeySlot is cleared after KeySlot::Clear
      :id: VC_SWS_CRYPT_EXT_00001

      Operations modifying a KeySlot via the KeySlot object or opening second writeable IOInterface shall fail if a writable IOInterface is already associated with this KeySlot.

.. sw_req:: SWS_CRYPT_EXT_00005
   :id: SWS_CRYPT_EXT_00005
   :status: accepted
   :satisfied_by: SC_CRYP_MSGAUTHIMPL
   :safety_level: QM
   :securityrelevant: False

   HMAC support - FC Crypto shall provide at least one CryptoProvider with support for SHA-based HMAC according to RFC 6234(https://datatracker.ietf.org/doc/html/rfc6234).

   .. verify:: Verify HMAC implementation
      :id: VC_SWS_CRYPT_EXT_00005

      Create an instance of MessageAuthnCodeCtx using a HMAC algorithm ID and verify its APIs.

.. sw_req:: SWS_CRYPT_EXT_00006
   :id: SWS_CRYPT_EXT_00006
   :status: verified
   :satisfied_by: SC_CRYP_KEYDERIVEIMPL
   :safety_level: QM
   :securityrelevant: False

    HKDF support - FC Crypto shall provide at least one CryptoProvider with support for HKDF according to RFC 5869((https://datatracker.ietf.org/doc/html/rfc5869)) and using SHA-based HMAC.

   .. verify:: Verify HKDF implementation
      :id: VC_SWS_CRYPT_EXT_00006

      Create an instance of KeyDerivationFunctionCtx using a HKDF algorithm ID and verify its APIs.

.. sw_req:: SWS_CRYPT_EXT_00007
   :id: SWS_CRYPT_EXT_00007
   :status: verified
   :satisfied_by: SC_CRYP_KEYDERIVEIMPL, SC_CRYP_MSGAUTHIMPL
   :safety_level: QM
   :securityrelevant: False

    HMAC/HKDF H and K - At least one CryptoProvider of FC Crypto, that implements HMAC and/or HKDF according to SWS_CRYPT_EXT_00005 and SWS_CRYPT_EXT_00006 respectively, shall accept any symmetric key as key-material for HMAC/HKDF and any available SHA variant as a hash-function.

   .. verify:: Verify HMAC/HKDF accepts symmetric keys and SHA hash-functions
      :id: VC_SWS_CRYPT_EXT_00007

      Create an instance of MessageAuthnCodeCtx/KeyDerivationFunctionCtx using a HMAC/HKDF algorithm ID and verify its APIs using symmetric keys and SHA hash-functions.

.. sw_req:: SWS_CRYPT_EXT_00008
   :id: SWS_CRYPT_EXT_00008
   :status: verified
   :satisfied_by: SC_KEYS_KEYSLOTIMPL, SC_CRYPTO_KEYS, PUB_KEYSLOT
   :safety_level: QM
   :securityrelevant: False

   Key Management shall support multiple crypto providers at the same time.
   The provider is selected by the user for some crypto operation and for the key management, the slots can also be associated with different providers.
   The use of slots across provider might be supported depending on the compatibility with the deployment type.
   In general, the user selects the key associated with the same crypto provider

   .. verify:: Multiple crypto providers are supported by KSP
      :id: VC_SWS_CRYPT_EXT_00008

      Verify whether KSP operations are successful with multiple providers

.. sw_req:: SWS_CRYPT_EXT_00009
   :id: SWS_CRYPT_EXT_00009
   :status: verified
   :satisfied_by: SC_KEYS_KEYSLOTIMPL, SC_CRYPTO_KEYS, PUB_KEYSLOT
   :safety_level: QM
   :securityrelevant: False

   Key Management shall support configuration of key slots which supports different deployment types
   This requires that the keyslots in the keymanagement be enabled to be set different deployment types which identifies the static deployments and determines
   the runtime deployment type.

   .. verify:: Configuration of key slots which supports different deployment types are supported
      :id: VC_SWS_CRYPT_EXT_00009

      Verify whether various deployment configurations of key slots are supported by Key management.

.. sw_req:: SWS_CRYPT_EXT_00010
   :id: SWS_CRYPT_EXT_00010
   :status: verified
   :satisfied_by: SC_KEYS_KEYSLOTIMPL, SC_CRYPTO_KEYS, PUB_KEYSLOT
   :safety_level: QM
   :securityrelevant: False

   Key Management shall support persistant key storage as well as ephemeral key storage

   .. verify:: Key Management shall support persistant key storage as well as ephemeral key storage
      :id: VC_SWS_CRYPT_EXT_00010

      Verify whether Key manager supports permanent key storage as well as temporary key storage


.. sw_req:: Exclusive access to an application keyslot
   :id: SWS_CRYPT_EXT_00011
   :status: verified
   :satisfied_by: SC_SVC_KEYS
   :safety_level: QM
   :securityrelevant: False

   The KeySlot that is configured as an application KeySlot  must be accessible by only one process which is configured to have exclusive access to the KeySlot.

   .. verify:: Verify Exclusive access to an application keyslot
      :id: VC_SWS_CRYPT_EXT_00011

      #. Verify whether an application process which is configured to access a keyslot of the type application is able to do so.
      #. Verify that no application other than the configured one is able to access the keyslot.


.. sw_req:: Return error code in case of Access violation during LoadKeyslot call
   :id: SWS_CRYPT_EXT_00012
   :links: SWS_CRYPT_30115
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_SVC_KEYS

   If there is an attempt to access the LoadKeyslot() call by a user other than the configured one, resulting in an access violation,
   then the function should return an ara::core::Result with the error set to CryptoErrorDomain::kAccessViolation


   .. verify:: Verify return error code in case of Access violation during LoadKeyslot call
      :id: VC_SWS_CRYPT_EXT_00012

      #. Configure a keyslot to be used by a user.
      #. Configure an application to use the same keyslot but launch the application process with a different user.
      #. Call to LoadKeyslot must fail with the error code CryptoErrorDomain::kAccessViolation.


.. sw_req:: Valid InstanceSpecifier representations - application interaction
   :id: SWS_CORE_EXT_10200
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO_CRYP, SC_CRYPTO_KEYS, SC_CRYPTO_X509

   In case of application interaction and thus in the presence of PortPrototypes the string representation of a valid ara::core::InstanceSpecifier
   consists of a "/"-separated list of model element shortNames starting from an Executable via the RootSwComponentPrototype and several
   SwComponentPrototypes to the respective PortPrototype to which the ara::core::InstanceSpecifier shall apply.

   Thus, in case of application interaction the content of a valid ara::core::InstanceSpecifier adheres to the following pattern:
   Executable.shortName/RootSwComponentPrototype.shortName/SwComponentPrototype.shortName/.../PortPrototype.shortName

   .. verify:: VC_SWS_CORE_EXT_10200
      :id: VC_SWS_CORE_EXT_10200

      Use an application InstanceSpecifier with the appropriate APIs: ara::crypto::LoadCryptoProvider(), ara::crypto::keys::KeyStorageProvider::LoadKeySlot()


.. sw_req:: Valid InstanceSpecifier representations - functional cluster interaction
   :id: SWS_CORE_10203
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO_KEYS

   In case of functional cluster interaction and thus in the absence of PortPrototypes the string representation of a
   valid ara::core::InstanceSpecifier consists of a "/"-separated list of model element shortNames starting from a
   top-level ARPackage via contained sub-packages to the respective mapping element that is derived from
   FunctionalClusterInteractsWithFunctionalClusterMapping (see TPS_MANI_03268 for further details).

   Thus, in case of functional cluster interaction the content of a valid ara::core::InstanceSpecifier adheres to the following pattern:
   ARPackage.shortName/.../ARPackage.shortName/FunctionalClusterInteractsWithFunctionalClusterMapping.shortName

   .. verify:: VC_SWS_CORE_10203
      :id: VC_SWS_CORE_10203, SC_CRYPTO_X509

      Use an application InstanceSpecifier with the appropriate APIs: ara::crypto::keys::KeyStorageProvider::LoadKeySlot()


.. sw_req:: SWS_CRYPT_EXT_00018
   :id: SWS_CRYPT_EXT_00018
   :status: verified
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   :safety_level: QM
   :securityrelevant: False

     The interface ara::crypto::cryp::CryptoProvider::GetProviderID shall parse the optionally provided input data of parameter in
     and write CryptoProvider specific identification data into the provided parameter out or return kUnsupported,
     if the instantiated CryptoProvider does not support identification.

   .. verify:: Unique hardware ID is returned after CryptoProvider::GetProviderID
      :id: VC_SWS_CRYPT_EXT_00018

      Create an instance of CryptoProviderImpl and retrieve its unique hardware ID.

.. sw_req:: Single shot MAC verify
   :id: SWS_CRYPT_EXT_00027
   :status: verified
   :satisfied_by: SC_CRYP_MSGAUTHIMPL
   :safety_level: QM
   :securityrelevant: False

     The interface ara::crypto::cryp::MessageAuthnCodeCtx::Verify {SWS_CRYPT_XXXX2} shall compute a message authentication code (MAC) on a message
     provided as parameter dataIn according to the MAC algorithm configured for this context using the previously deployed SymmetricKey and optionally
     the provided parameter iv. Verify shall return TRUE, if the first truncationLength bits of the computed MAC match the expected MAC provided with
     parameter expectedMAC, or FALSE otherwise.

   .. verify:: Verify single shot MAC verify
      :id: VC_SWS_CRYPT_EXT_00027

      On validated data execute MAC verification with the single shot sequence (SetKey + Verify) without truncation (full 16-Byte MAC). Repeat with 3-Byte MAC (truncationLength 24). Same as VC_SWS_CRYPT_EXT_00022.

.. sw_req:: Single shot MAC generate
   :id: SWS_CRYPT_EXT_00028
   :status: verified
   :satisfied_by: SC_CRYP_MSGAUTHIMPL
   :safety_level: QM
   :securityrelevant: False

     The interface ara::crypto::cryp::MessageAuthnCodeCtx::Generate {SWS_CRYPT_XXXX4} shall compute a message authentication code (MAC) on a message
     provided as parameter dataIn according to the MAC algorithm configured for this context using the previously deployed SymmetricKey and optionally
     the provided parameter iv. Generate shall write the first truncationLength bits of the computed MAC into the provided output buffer out and return
     the number of Bytes written.

   .. verify:: Verify single shot MAC generate
      :id: VC_SWS_CRYPT_EXT_00028

      On validated data execute MAC generation with the single shot sequence (SetKey + Generate) without truncation (full 16-Byte MAC). Repeat with 3-Byte MAC (truncationLength 24). Same as VC_SWS_CRYPT_EXT_00023.

.. sw_req:: Single shot stream cipher
   :id: SWS_CRYPT_EXT_00029
   :status: verified
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   :safety_level: QM
   :securityrelevant: False

     The interface ara::crypto::cryp::StreamCipherCtx::ProcessSingleShot {SWS_CRYPT_XXXX6} shall process a message provided as parameter dataIn according
     to the symmetric cipher algorithm configured for this context and the transformation direction configured by the last call to StreamCipherCtx::SetKey()
     using the SymmetricKey deployed in that call and the optionally provided initialization vector iv. ProcessSingleShot shall write the processed data into
     the output buffer provided as dataOut and return the number of Bytes written.

   .. verify:: Verify single shot stream cipher
      :id: VC_SWS_CRYPT_EXT_00029

      On validated data execute AES-CBC with the single shot sequence (SetKey + ProcessSingleShot). Verify encrypt and decrypt (each on defined data). Same as VC_SWS_CRYPT_EXT_00024.

.. sw_req:: Single shot hashing
   :id: SWS_CRYPT_EXT_00030
   :status: verified
   :satisfied_by: SC_CRYP_HASHFCNIMPL
   :safety_level: QM
   :securityrelevant: False

     The interface ara::crypto::cryp::HashFunctionCtx::Hash {SWS_CRYPT_XXXX8} shall process a message provided as parameter dataIn according
     to the hash algorithm configured for this context using the optionally provided initialization vector iv. Hash shall write the processed
     data into the output buffer provided as dataOut and return the number of Bytes written.

   .. verify:: Verify single shot hashing
      :id: VC_SWS_CRYPT_EXT_00030

      On validated data execute SHA-256 with the single shot sequence (Hash). Verify expected hash value. Same as VC_SWS_CRYPT_EXT_00025.

.. sw_req:: Single shot authenticated encryption
   :id: SWS_CRYPT_EXT_00031
   :status: verified
   :satisfied_by: SC_CRYP_AUTHCIPHERIMPL
   :safety_level: QM
   :securityrelevant: False

     If the last call of AuthCipherCtx::SetKey set the transformation direction to kEncrypt, the interface AuthCipherCtx::ProcessSingleShot
     shall execute authenticated encryption according to the algorithm configured for this context by
       - initializing this context with the provided parameter @iv, if initialization is required
       - encrypting the message @dataIn and writing the computed cipher text to @c dataOut
       - and computing a message authentication code (MAC) on the provided associated data @associatedData and the message @dataIn, and writing
         the computed MAC to @c macInOut.

   .. verify:: Verify single shot authenticated encryption
      :id: VC_SWS_CRYPT_EXT_00031

      On validated data encrypt using AES-GCM with the single shot sequence (SetKey + ProcessSingleShot). Verify cipher-text and generated MAC.
      First part of VC_SWS_CRYPT_EXT_00026

.. sw_req:: Single shot authenticated decryption
   :id: SWS_CRYPT_EXT_00032
   :status: verified
   :satisfied_by: SC_CRYP_AUTHCIPHERIMPL
   :safety_level: QM
   :securityrelevant: False

     If the last call of AuthCipherCtx::SetKey set the transformation direction to kDecrypt, the interface AuthCipherCtx::ProcessSingleShot
     shall execute authenticated decryption according to the algorithm configured for this context by
       - initializing this context with the provided parameter @iv, if initialization is required
       - decrypting the cipher-text @dataIn
       - comparing the provided message authentication code (MAC) @macInOut with a MAC computed on the provided associated data @associatedData and the message @dataIn
       - and, if provided and computed MAC match, writing the decrypted plain-text message to @c dataOut.
     AuthCipherCtx::ProcessSingleShot shall return the Bytes written to @c dataOut or CryptoErrc::kAuthTagNotValid in case provided and computed MAC do not match.

   .. verify:: Verify single shot authenticated decryption
      :id: VC_SWS_CRYPT_EXT_00032

      On validated data decrypt using AES-GCM with the single shot sequence (SetKey + ProcessSingleShot). Verify no data is returned in case of corrupted data (MAC).
      Second part of VC_SWS_CRYPT_EXT_00026


.. _SW_AUTOSAR_Cryptography_Ext_interface_reqs:

*************************
7. Interface requirements
*************************

.. sw_req:: SWS_CRYPT_EXT_00002
   :id: SWS_CRYPT_EXT_00002
   :links: SWS_CRYPT_30405
   :status: verified
   :satisfied_by: SC_KEYS_KEYSLOTIMPL, SC_CRYPTO_KEYS, PUB_KEYSLOT
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Clear()                                                                                                                                                                                                                                                                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::crypto::keys::KeySlot                                                                                                                                                                                                                                                                                                          |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ara::core::Result<void> Clear () noexcept=0;``                                                                                                                                                                                                                                                                                  |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< void >                                                                                                                                                                                                                                           | --                                                                  |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                                                                                                                                                               |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------+
   | **Errors:**           | SecurityErrorDomain::kBusyResource                                                                                                                                                                                                                                  | if a writeable IOInterface is already associated with this KeySlot. |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------+
   | **Header file:**      | #include "ara/crypto/keys/keyslot.h"                                                                                                                                                                                                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Clear the content of this key-slot. This method must perform a secure cleanup without the ability to restore the object data! This method may be used for atomic update of a key slot scoped to some transaction. In such case the the slot will be updated only after correspondent call of CommitTransaction().                         |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: KeySlot is cleared after KeySlot::Clear
      :id: VC_SWS_CRYPT_EXT_00002

      After loading an non-empty KeySlot and clearing it, the KeySlot shall be empty even after reloading it.

.. sw_req:: SWS_CRYPT_EXT_00003
   :id: SWS_CRYPT_EXT_00003
   :links: SWS_CRYPT_30406
   :status: verified
   :satisfied_by: SC_KEYS_KEYSLOTIMPL, SC_CRYPTO_KEYS, PUB_KEYSLOT
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | SaveCopy(const IOInterface &container)                                                                                                                                                                                                                                                                                                     |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::crypto::keys::KeySlot                                                                                                                                                                                                                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ara::core::Result<void> SaveCopy (const IOInterface &container) noexcept=0;``                                                                                                                                                                                                                                                    |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | container                                                                                                                                                                                                  | the source IOInterface                                                                                                        |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< void >                                                                                                                                                                                  | true if successfully saved                                                                                                    |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                                                                                                                                                                |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**           | CryptoErrorDomain::kIncompatibleObject                                                                                                                                                                     | if the source object has property "session" or if the source IOInterface references a KeySlot from a different CryptoProvider |
   +                       +------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kEmptyContainer                                                                                                                                                                         | if the source IOInterface is empty                                                                                            |
   +                       +------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kContentRestrictions                                                                                                                                                                    | if the source object doesn't satisfy the slot restrictions (including version control)                                        |
   +                       +------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kBusyResource                                                                                                                                                                           | if a writeable IOInterface is already associated with this KeySlot.                                                           |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/crypto/keys/keyslot.h"                                                                                                                                                                                                                                                                                                       |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Save the content of a provided source IOInterface to this key-slot. The source container may represent a volatile trusted container or another KeySlot This method may be used for atomic update of a key slot scoped to some transaction. In such case the the slot will be updated only after correspondent call of CommitTransaction(). |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Saving to KeySlot
      :id: VC_SWS_CRYPT_EXT_00003

      Saving to a KeySlot from an IOInterface is supported. After the successfull operation, the new content can be loaded from the KeySlot and used. The Saving operation restricts saving to the KeySlot as per its constraints.

.. sw_req:: SWS_CRYPT_EXT_00004
   :id: SWS_CRYPT_EXT_00004
   :links: SWS_CRYPT_40111
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO_X509,SC_SVC_X509,SC_X509_CERTIFICATES,SC_X509_CERTIFICATEIMPL,PUB_BASICCERTINFO


   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                            |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | SubjectPubKey(cryp::CryptoProvider::Uptr cryptoProvider=nullptr)\ _`SWS_CRYPT_EXT_00004.ara::crypto::x509::BasicCertInfo::SubjectPubKey`                                                                                                            |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::crypto::x509::BasicCertInfo                                                                                                                                                                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ara::core::Result<std::reference_wrapper<const X509PublicKeyInfo>> SubjectPubKey (cryp::CryptoProvider::Uptr cryptoProvider=nullptr) const noexcept=0;``                                                                                  |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------+
   | **Parameters (in):**  | cryptoProvider\ _`ARCppParam_SWS_CRYPT_EXT_00004.ara::crypto::x509::BasicCertInfo::SubjectPubKey.cryptoProvider`                                                    | unique pointer of a target Crypto Provider, where the public key will be used |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result<std::reference_wrapper<const X509PublicKeyInfo>>                                                                                                  | constant reference of the subject public key interface                        |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                            |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                                                                         |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------+
   | **Errors:**           | CryptoErrorDomain::kRuntimeFault                                                                                                                                    | if memory allocation fail while creating X509PublicKeyInfo                    |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/crypto/x509/basic_cert_info.h"                                                                                                                                                                                                        |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Load the subject public key information object to realm of specified crypto provider. If (cryptoProvider == nullptr) then X509PublicKeyInfo object will be loaded in realm of the Stack-default Crypto Provider.                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: function SubjectPubKey
      :id: VC_SWS_CRYPT_EXT_00004

      Import a well known certificate. Call SubjectPubKey to get the public key. Use the methods in class X509PublicKeyInfo to verify that the object is as expected.


.. sw_req:: SWS_CRYPT_EXT_00013
   :id: SWS_CRYPT_EXT_00013
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO_KEYS,SC_SVC_KEYS,SC_KEYS_KEYSTORAGEPROVIDERIMPL,PUB_KEYSTORAGEPROVIDER

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | LoadKeySlot(ara::core::InstanceSpecifier &iSpecify, ara::crypto::FunctionalCluster fc)\ _`SWS_CRYPT_EXT_00013.ara::crypto::keys::KeyStorageProvider::LoadKeySlot`                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::crypto::keys::KeyStorageProvider                                                                                                                             |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ara::core::Result<ara::crypto::keys::KeySlot::Uptr> LoadKeySlot (ara::core::InstanceSpecifier &iSpecify, ara::crypto::FunctionalCluster fc) noexcept=0;``                                        |
   +-----------------------+-----------------------------------------------------------------------------------------------------+-------------------------------------------------------------------+
   | **Parameters (in):**  | iSpecify\ _`ARCppParam_SWS_CRYPT_EXT_00013.ara::crypto::keys::KeyStorageProvider::LoadKeySlot.iSpecify` | the target key-slot instance specifier                            |
   +-----------------------+-----------------------------------------------------------------------------------------------------+-------------------------------------------------------------------+
   | **Parameters (in):**  | fc\ _`ARCppParam_SWS_CRYPT_EXT_00013.ara::crypto::keys::KeyStorageProvider::LoadKeySlot.fc` | identifier for the calling function cluster                            |
   +-----------------------+-----------------------------------------------------------------------------------------------------+-------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< KeySlot::Uptr >                                                                  | an unique smart pointer to allocated key slot                     |
   +-----------------------+-----------------------------------------------------------------------------------------------------+-------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                             |
   +-----------------------+-----------------------------------------------------------------------------------------------------+-------------------------------------------------------------------+
   | **Errors:**           | CryptoErrorDomain::kUnreservedResource                                                              | if the InstanceSpecifier is incorrect (the slot is not allocated) |
   +-----------------------+-----------------------------------------------------------------------------------------------------+-------------------------------------------------------------------+
   | **Header file:**      | #include "ara/crypto/keys/key_storage_provider.h"                                                                                                                       |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Load a key slot. The functions loads the information associated with a KeySlot into a KeySlot object.                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_CRYPTO_02004`_)

   .. verify:: Existing KeySlots can be loaded
      :id: VC_SWS_CRYPT_EXT_00013

      Loading a KeySlot with a well known InstanceSpecifier, results in a usable KeySlot object. Unknown InstanceSpecifier are rejected.


.. sw_req:: SWS_CRYPT_EXT_00014
   :id: SWS_CRYPT_EXT_00014
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False

   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                                                                   |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | FunctionalCluster\ _`ara::crypto::FunctionalCluster`                                                                                                          |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::crypto                                                                                                                                         |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | std::uint8_t                                                                                                                                                  |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class FunctionalCluster : std::uint8_t {...};``                                                                                                        |
   +----------------------+------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
   | **Values:**          | kAraCom= 0\ _`ara::crypto::FunctionalCluster.kAraCom`            | ara::com FC                                                                                |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/crypto/common/base_id_types.h"                                                                                                                  |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Enumeration used to identify a Functional Cluster.                                                                                                            |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_CRYPTO_02004`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_EXT_00014

      <Verification criteria text>


.. sw_req:: SWS_CRYPT_EXT_00015
   :id: SWS_CRYPT_EXT_00015
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO_X509,SC_SVC_X509,SC_X509_CERTIFICATES,SC_X509_X509PROVIDERIMPL,PUB_X509PROVIDER

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | LoadCertificate(ara::core::InstanceSpecifier &iSpecify, ara::crypto::FunctionalCluster fc)\ _`SWS_CRYPT_EXT_00015.ara::crypto::x509::X509Provider::LoadCertificate`                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::crypto::x509::X509Provider                                                                                                                                                                                                                 |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ara::core::Result<ara::crypto::x509::Certificate::Uptr> LoadCertificate (ara::core::InstanceSpecifier &iSpecify, ara::crypto::FunctionalCluster fc) noexcept=0;``                                                                           |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------+
   | **Parameters (in):**  | iSpecify\ _`ARCppParam_SWS_CRYPT_EXT_00015.ara::crypto::x509::X509Provider::LoadCertificate.iSpecify`                                                                       | the target certificate instance specifier                               |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------+
   | **Parameters (in):**  | fc\ _`ARCppParam_SWS_CRYPT_EXT_00015.ara::crypto::x509::X509Provider::LoadCertificate.fc`                                                                                   | identifier for the calling function cluster                             |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< Certificate::Uptr >                                                                                                                                      | an unique smart pointer to the instantiated certificate                 |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                                                                           |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------+
   | **Errors:**           | CryptoErrorDomain::kUnreservedResource                                                                                                                                      | if the InstanceSpecifier is incorrect (the certificate cannot be found) |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/crypto/x509/x509_provider.h"                                                                                                                                                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Load a certificate from the persistent certificate storage.                                                                                                                                                                                           |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_CRYPTO_02306`_)

   .. verify:: function LoadCertificate
      :id: VC_SWS_CRYPT_EXT_00015

      Call LoadCertificate to load a previously imported certificate, and verify using the methods of class Certificate that the result is the expected.


.. sw_req:: SWS_CRYPT_EXT_00016
   :id: SWS_CRYPT_EXT_00016
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO_X509,SC_SVC_X509,SC_X509_CERTIFICATES,SC_X509_X509PROVIDERIMPL

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Import(const Certificate &cert, ara::core::Optional< ara::core::InstanceSpecifier > iSpecify,  ara::crypto::FunctionalCluster fc)\ _`SWS_CRYPT_EXT_00016.ara::crypto::x509::X509Provider::Import`                                                                                                                                                                                                                                                                                                                                                                                                                                                                       |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::crypto::x509::X509Provider                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ara::core::Result<void> Import (const ara::crypto::x509::Certificate &cert, ara::core::Optional< ara::core::InstanceSpecifier > iSpecify,  ara::crypto::FunctionalCluster fc) noexcept=0;``                                                                                                                                                                                                                                                                                                                                                                                                                                                                   |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | cert\ _`ARCppParam_SWS_CRYPT_EXT_00016.ara::crypto::x509::X509Provider::Import.cert`                                                                                                                      | a valid certificate that should be imported                                                                                                                                                                                                                                                                                                                                                                                                                 |
   +                       +-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | iSpecify\ _`ARCppParam_SWS_CRYPT_EXT_00016.ara::crypto::x509::X509Provider::Import.iSpecify`                                                                                                              | optionally a valid InstanceSpecifier can be provided that points to a CertificateSlot for persistent storage of the certificate, otherwise the certificate shall be stored in volatile (session) storage                                                                                                                                                                                                                                                    |
   +                       +-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | fc\ _`ARCppParam_SWS_CRYPT_EXT_00016.ara::crypto::x509::X509Provider::Import.fc`                                                                                                                          | identifier for the calling function cluster                                                                                                                                                                                                                                                                                                                                                                                                                 |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< void >                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**           | CryptoErrorDomain::kInvalidArgument                                                                                                                                                                       | if the provided certificate is invalid                                                                                                                                                                                                                                                                                                                                                                                                                      |
   +                       +-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kIncompatibleObject                                                                                                                                                                    | if provided certificate has partial collision with a matched CSR in the storage                                                                                                                                                                                                                                                                                                                                                                             |
   +                       +-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kContentDuplication                                                                                                                                                                    | if the provided certificate already exists in the storage                                                                                                                                                                                                                                                                                                                                                                                                   |
   +                       +-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kAccessViolation                                                                                                                                                                       | if the InstanceSpecifier points to a CertificateSlot, which the application may only read                                                                                                                                                                                                                                                                                                                                                                   |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/crypto/x509/x509_provider.h"                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Import the certificate to volatile or persistent storage. Only imported certificate may be found by a search and applied for automatic verifications! A certificate can be imported to only one of storage: volatile or persistent. Therefore if you import a certificate already kept in the persistent storage to the volatile one then nothing changes. But if you import a certificate already kept in the volatile storage to the persistent one then it is "moved" to the persistent realm. If an application successfully imports a certificate that correspond to a CSR existing in the storage then this CSR should be removed.                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_CRYPTO_02306`_)

   .. verify:: function Import
      :id: VC_SWS_CRYPT_EXT_00016

      use the api to import a certificate into memory. use LoadCertificate API to verify that the certificate was properly imported.

.. sw_req:: SWS_CRYPT_EXT_00017
   :id: SWS_CRYPT_EXT_00017
   :status: verified
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | GetProviderID()                                                                                                                                                                                                                                                                                                                           |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::crypto::cryp::CryptoProvider                                                                                                                                                                                                                                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ara::core::Result<std::size_t> GetProviderID ( ara::core::Optional<ReadOnlyMemRegion> in,  ReadWriteMemRegion  idData) noexcept=0;``                                                                                                                                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< std::size_t >                                                                                                                                                                                                                                                                                                                 |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                                                                                                                                                               |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**           | CryptoErrorDomain::kUnsupported                                                                                                                                      |  if this provider does not support identification                                                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/crypto/cryp/crypto_provider.h"                                                                                                                                                                                                                                                                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      |  The interface ara::crypto::cryp::CryptoProvider::GetProviderID shall parse the optionally provided input data of parameter in, write CryptoProvider specific identification data into the provided parameter idData and return how much have write in idData                                                                                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify::  Unique CryptoProvider hardware ID shall be retrieved
      :id: VC_SWS_CRYPT_EXT_00017

      Create an instance of CryptoProviderImpl and retrieve its unique hardware ID.

.. sw_req:: SWS_CRYPT_EXT_00020
   :id: SWS_CRYPT_EXT_00020
   :status: verified
   :satisfied_by: SC_CRYPTO_X509,SC_SVC_X509
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | skipValidityDateCheck(X509CustomExtensionsParser::Oid oid)                                                                                                                                                                                                                                                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::crypto::x509::Certificate                                                                                                                                                                                                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ara::core::Result<void> skipValidityDateCheck(X509CustomExtensionsParser::Oid oid) noexcept = 0;``                                                                                                                                                                                                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | None                                                                                                                                                                                                                                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                                                                                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/crypto/x509/certificate.h"                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Parse the extension fileds of the certificate based on the input OID and get the Bool Tag value and then update into mValidationFlag                                                                                                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify::  function skipValidityDateCheck
      :id: VC_SWS_CRYPT_EXT_00020

      If the certificates contain an embedded Client Certificate Time Source Field which match with input OID, if the value of the Time Source Field is 0x01, the server shall ignore the validity range check against the client certificate in VerifyCert/VerifyCertChain operation.

.. sw_req:: SWS_CRYPT_EXT_00021
   :id: SWS_CRYPT_EXT_00021
   :status: verified
   :satisfied_by: SC_CRYPTO_X509,SC_SVC_X509
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | CertUseTimeValue(time_t CurrentTime)                                                                                                                                                                                                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::crypto::x509::Certificate                                                                                                                                                                                                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual void CertUseTimeValue(time_t CurrentTime) noexcept = 0;``                                                                                                                                                                                                                                                                       |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | None                                                                                                                                                                                                                                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                                                                                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/crypto/x509/certificate.h"                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Update the mCurrentTime of the Certificate                                                                                                                                                                                                                                                                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify::  function CertUseTimeValue
      :id: VC_SWS_CRYPT_EXT_00021

      As part of verify certificate operation, its internally synchronize internal system time to an authenticated time which provided as part of this function. When an authenticated time is not available, it fall back to vehicle global system time.

.. sw_req:: Single shot MAC verify
   :id: SWS_CRYPT_EXT_00022
   :links: SWS_CRYPT_22100
   :status: verified
   :satisfied_by: SC_CRYP_MSGAUTHIMPL
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Verify(ReadOnlyMemRegion dataIn, std::size_t truncationLength, ReadOnlyMemRegion expectedMAC, ara::core::Optional<ReadOnlyMemRegion> iv )                                                                                                                                                                                                                 |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::crypto::cryp::MessageAuthnCodeCtx                                                                                                                                                                                                                                                                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual Result<bool> MessageAuthnCodeCtx::Verify(ReadOnlyMemRegion dataIn, std::size_t truncationLength, ReadOnlyMemRegion expectedMAC, ara::core::Optional<ReadOnlyMemRegion> iv ) noexcept=0;``                                                                                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | dataIn                                                                                   | The message to verify                                                                                                                                                                                                                                          |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | truncationLength                                                                         | Number of left-most bits to compare                                                                                                                                                                                                                            |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | expectedMAC                                                                              | The expected MAC value of length @c truncationLength                                                                                                                                                                                                           |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | iv                                                                                       | Optional initialization vector                                                                                                                                                                                                                                 |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< bool >                                                                | TRUE if MAC verification passed, otherwise FALSE                                                                                                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                                                                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**           | CryptoErrorDomain::kInvalidUsageOrder                                                    | if MessageAuthnCodeCtx::SetKey() has not been successfully called before                                                                                                                                                                                       |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kUsageViolation                                                       | if the key deployed to this context does not have the @c kAllowVerification permission                                                                                                                                                                         |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kUsageViolation                                                       | if the context is configured for CryptoTransform::kMacGenerate                                                                                                                                                                                                 |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kInvalidInputSize                                                     | if the provided @c iv or @c dataIn are not as expected                                                                                                                                                                                                         |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kIncompatibleArguments                                                | if @c exectedMac is not of length @c truncationLength                                                                                                                                                                                                          |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kMissingArgument                                                      | if @c iv is expected but not provided                                                                                                                                                                                                                          |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/crypto/cryp/message_authn_code_ctx.h"                                                                                                                                                                                                                                                                                                       |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Executes one-shot MAC verification: computes a MAC on the provided message (@c dataIn) using the SymmetricKey previously deployed by SetKey() and the optional initialization vector @c iv; then compares the first @c truncationLength bits of the computed MAC with the provided @c expectedTag, and returns TRUE, if they match, and FALSE otherwise.  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: MAC verified in single shot
      :id: VC_SWS_CRYPT_EXT_00022

      On validated data execute MAC verification with the single shot sequence (SetKey + Verify) without truncation (full 16-Byte MAC). Repeat with 3-Byte MAC (truncationLength 24).

.. sw_req:: Single shot MAC generate
   :id: SWS_CRYPT_EXT_00023
   :links: SWS_CRYPT_22100
   :status: verified
   :satisfied_by: SC_CRYP_MSGAUTHIMPL
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Generate(ReadOnlyMemRegion dataIn, std::size_t truncationLength, ReadWriteMemRegion out, ara::core::Optional<ReadOnlyMemRegion> iv )                                                                                                                                                                                                                      |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::crypto::cryp::MessageAuthnCodeCtx                                                                                                                                                                                                                                                                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual Result<std::size_t> MessageAuthnCodeCtx::Generate(ReadOnlyMemRegion dataIn, std::size_t truncationLength, ReadWriteMemRegion out, ara::core::Optional<ReadOnlyMemRegion> iv ) noexcept=0;``                                                                                                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | dataIn                                                                                   | The message to authenticate                                                                                                                                                                                                                                    |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | truncationLength                                                                         | Number of left-most bits to copy                                                                                                                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | out                                                                                      | Output buffer to hold the first truncationLength bits of the computed MAC                                                                                                                                                                                      |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | iv                                                                                       | Optional initialization vector                                                                                                                                                                                                                                 |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< std::size_t >                                                         | the number of Bytes written to the output buffer                                                                                                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                                                                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**           | CryptoErrorDomain::kInvalidUsageOrder                                                    | if MessageAuthnCodeCtx::SetKey() has not been successfully called before                                                                                                                                                                                       |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kUsageViolation                                                       | if the key deployed to this context does not have the @c kAllowSignature permission                                                                                                                                                                            |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kUsageViolation                                                       | if the context is configured for CryptoTransform::kMacVerify                                                                                                                                                                                                   |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kInvalidInputSize                                                     | if the provided @c iv or @c dataIn are not as expected                                                                                                                                                                                                         |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kInsufficientCapacity                                                 | if @c out does not have sufficient capacity to hold @c truncationLength bits                                                                                                                                                                                   |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kMissingArgument                                                      | if @c iv is expected but not provided                                                                                                                                                                                                                          |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/crypto/cryp/message_authn_code_ctx.h"                                                                                                                                                                                                                                                                                                       |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Executes one-shot MAC generation: computes a MAC on the provided message (@c dataIn) using the SymmetricKey previously deployed by SetKey() and the optional initialization vector @c iv; then writes the first @c truncationLength bits of the computed MAC to @c out and returns the number of Bytes written.                                           |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: MAC verified in single shot
      :id: VC_SWS_CRYPT_EXT_00023

      On validated data execute MAC generation with the single shot sequence (SetKey + Generate) without truncation (full 16-Byte MAC). Repeat with 3-Byte MAC (truncationLength 24).

.. sw_req:: Single shot stream cipher
   :id: SWS_CRYPT_EXT_00024
   :links: SWS_CRYPT_23600
   :status: verified
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ProcessSingleShot(ReadOnlyMemRegion dataIn, ReadWriteMemRegion dataOut, Optional<ReadOnlyMemRegion> iv )                                                                                                                                                                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::crypto::cryp::StreamCipherCtx                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual Result<size_t> StreamCipherCtx::ProcessSingleShot(ReadOnlyMemRegion dataIn, ReadWriteMemRegion dataOut, ara::core::Optional<ReadOnlyMemRegion> iv ) noexcept=0;``                                                                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | dataIn                                                                                   | The message to transform                                                                                                                                                                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | dataOut                                                                                  | Output buffer to hold the processed data                                                                                                                                                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | iv                                                                                       | Optional initialization vector                                                                                                                                                                                                                                 |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< std::size_t >                                                         | the number of Bytes written to the output buffer                                                                                                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                                                                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**           | CryptoErrorDomain::kInvalidUsageOrder                                                    | if StreamCipherCtx::SetKey() has not been successfully called before                                                                                                                                                                                           |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kUsageViolation                                                       | if the last call of StreamCipherCtx::SetKey() has configured this context for kEncrypt, but the key deployed does not have the kAllowDataEncryption permission                                                                                                 |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kUsageViolation                                                       | if the last call of StreamCipherCtx::SetKey() has configured this context for kDecrypt, but the key deployed does not have the kAllowDataDecryption permission                                                                                                 |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kInvalidInputSize                                                     | if the provided @c iv or @c dataIn are not as expected                                                                                                                                                                                                         |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kInsufficientCapacity                                                 | if @c dataOut does not have sufficient capacity to hold the processed data                                                                                                                                                                                     |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kMissingArgument                                                      | if @c iv is expected but not provided                                                                                                                                                                                                                          |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/crypto/cryp/stream_cipher_ctx.h"                                                                                                                                                                                                                                                                                                            |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Executes one-shot symmetric message en/decryption on the provided message (@c dataIn) using the SymmetricKey previously deployed by SetKey() and the optional initialization vector @c iv; then writes the processed data into dataOut. Returns the number of Bytes written.                                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Verify single shot stream cipher
      :id: VC_SWS_CRYPT_EXT_00024

      On validated data execute AES-CBC with the single shot sequence (SetKey + ProcessSingleShot). Verify encrypt and decrypt (each on defined data).

.. sw_req:: Single shot hash
   :id: SWS_CRYPT_EXT_00025
   :links: SWS_CRYPT_21100
   :status: verified
   :satisfied_by: SC_CRYP_HASHFCNIMPL
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Hash(ReadOnlyMemRegion dataIn, std::size_t truncationLength, ReadWriteMemRegion dataOut, Optional<ReadOnlyMemRegion> iv)                                                                                                                                                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::crypto::cryp::HashFunctionCtx                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual Result<size_t> HashFunctionCtx::Hash(ReadOnlyMemRegion dataIn, std::size_t truncationLength, ReadWriteMemRegion dataOut, ara::core::Optional<ReadOnlyMemRegion> iv) noexcept=0;``                                                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | dataIn                                                                                   | The message to hash                                                                                                                                                                                                                                            |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | truncationLength                                                                         | Number of left-most bits to copy                                                                                                                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | dataOut                                                                                  | Output buffer to hold the processed data                                                                                                                                                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | iv                                                                                       | Optional initialization vector                                                                                                                                                                                                                                 |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< std::size_t >                                                         | the number of Bytes written to the output buffer                                                                                                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                                                                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**           | CryptoErrorDomain::kInsufficientCapacity                                                 | if @c dataOut does not have sufficient capacity to hold the processed data                                                                                                                                                                                     |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kInvalidInputSize                                                     | if the provided @c iv or @c dataIn are not as expected                                                                                                                                                                                                         |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kMissingArgument                                                      | if @c iv is expected but not provided                                                                                                                                                                                                                          |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/crypto/cryp/hash_function_ctx.h"                                                                                                                                                                                                                                                                                                            |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Executes one-shot hashing on the provided message (@c dataIn) and the optional initialization vector @c iv; then writes the processed data into dataOut. Returns the number of Bytes written.                                                                                                                                                             |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Verify single shot stream cipher
      :id: VC_SWS_CRYPT_EXT_00025

      On validated data execute SHA-256 with the single shot sequence (Hash). Verify expected hash value.


.. sw_req:: Single shot authenticated cipher
   :id: SWS_CRYPT_EXT_00026
   :links: SWS_CRYPT_20100
   :status: verified
   :satisfied_by: SC_CRYP_AUTHCIPHERIMPL
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ProcessSingleShot(ReadOnlyMemRegion dataIn, ReadWriteMemRegion dataOut, ReadWriteMemRegion macInOut, ReadOnlyMemRegion associatedData, ara::core::Optional<ReadOnlyMemRegion> iv)                                                                                                                                                                                                                                                                                                                                                                                         |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::crypto::cryp::AuthCipherCtx                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual Result<size_t> AuthCipherCtx::ProcessSingleShot(ReadOnlyMemRegion dataIn, ReadWriteMemRegion dataOut, ReadWriteMemRegion macInOut, ReadOnlyMemRegion associatedData, ara::core::Optional<ReadOnlyMemRegion> iv) noexcept=0;``                                                                                                                                                                                                                                                                                                                                   |
   +-----------------------+------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | dataIn                                                                                   | The data to process                                                                                                                                                                                                                                                                                                                                                                                                                                                            |
   +-----------------------+------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | dataOut                                                                                  | Output buffer to hold the processed data                                                                                                                                                                                                                                                                                                                                                                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | macInOut                                                                                 | Expected MAC (kDecrypt) or output buffer (kEncrypt) holding the computed MAC                                                                                                                                                                                                                                                                                                                                                                                                   |
   +-----------------------+------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | associatedData                                                                           | Associated data to include in the authentication. Note: may be empty.                                                                                                                                                                                                                                                                                                                                                                                                          |
   +-----------------------+------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | iv                                                                                       | Optional initialization vector                                                                                                                                                                                                                                                                                                                                                                                                                                                 |
   +-----------------------+------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< std::size_t >                                                         | the number of Bytes written to the output buffer                                                                                                                                                                                                                                                                                                                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**           | CryptoErrorDomain::kUsageViolation                                                       | if AuthCipherCtx::SetKey() has not been successfully called before                                                                                                                                                                                                                                                                                                                                                                                                             |
   +                       +------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kInsufficientCapacity                                                 | if @c dataOut does not have sufficient capacity to hold the processed data                                                                                                                                                                                                                                                                                                                                                                                                     |
   +                       +------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kInsufficientCapacity                                                 | if @c kEncrypt is configured and macInOut does not have sufficient capacity to hold the computed MAC                                                                                                                                                                                                                                                                                                                                                                           |
   +                       +------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kInvalidInputSize                                                     | if the provided @c iv, @c macInOut or @c dataIn are not as expected                                                                                                                                                                                                                                                                                                                                                                                                            |
   +                       +------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | CryptoErrorDomain::kMissingArgument                                                      | if @c iv is expected but not provided                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   +-----------------------+------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/crypto/cryp/auth_cipher_ctx.h"                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Executes one-shot authenticated en/decryption of the provided message (@c dataIn) and the optional associated data @associatedData using the last deployed SymmetricKey and the optional initialization vector @c iv. Then writes the encrypted data into dataOut and the computed MAC into macInOut in case the last call to AuthCipherCtx::SetKey configured this context to kEncrypt, otherwise (kDecrypt) writes the decrypted data into dataOut only, if the computed MAC matches the expected MAC provided in macInOut. Always returns the number of Bytes written. |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Verify single shot authenticated cipher
      :id: VC_SWS_CRYPT_EXT_00026

      On validated data execute AES-GCM with the single shot sequence (SetKey + ProcessSingleShot). Verify auth encrypt and decrypt (each on defined data). Verify no data is returned in case of corrupted data (MAC).


.. _SW_AUTOSAR_Cryptography_Ext_Non-func_reqs:

******************************
8. Non-functional requirements
******************************


.. _SW_AUTOSAR_Cryptography_Ext_other_reqs:

*********************
9. Other requirements
*********************

.. sw_req:: RS_SAF_10014
   :id: RS_SAF_10014
   :status: accepted
   :satisfied_by: SC_IPC
   :safety_level: QM
   :securityrelevant: False

   AUTOSAR shall provide an interface to support safe communication for basic software module, software component, application or services.

   .. verify:: QNX-MP available
      :id: VC_RS_SAF_10014_IPC_QNX

      Ensure QNX-MP is available on QNX targets.

.. sw_req:: RS_SAF_00001
   :id: RS_SAF_00001
   :status: accepted
   :satisfied_by: SC_IPC
   :safety_level: QM
   :securityrelevant: False

   Safe Execution - AUTOSAR shall provide supporting mechanisms to monitor the control flow and manage the execution order of multiple applications with mixed safety criticality.

   .. verify:: QNX-MP used
      :id: VC_RS_SAF_00001_IPC_QNX

      Ensure QNX-MP is used on QNX targets for communicating between crypto-service daemon and crypto-clients.

      Ensure that a timeout is used by the communication between crypto-clients and crypto-service daemon to avoid blocking forever the crypto-clients in case of a fault in the crypto-service daemon.
