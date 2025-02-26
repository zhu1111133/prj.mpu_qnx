.. _RST Detailed Design:

******************
Detailed Design
******************

.. toctree::
    :maxdepth: 1

Crypto Components
=================
Namespace ara::crypto
---------------------------
This chapter defines the detailed design of software components included in the namespace ara::crypto.

LoadKeyStorageProvider
````````````````````````````
.. doxygenfunction:: ara::crypto::LoadKeyStorageProvider
   :project: sec-aap-crypto-common

LoadX509Provider
````````````````````````````
.. doxygenfunction:: ara::crypto::LoadX509Provider
   :project: sec-aap-crypto-common

Namespace ara::crypto::cryp
---------------------------
This chapter defines the detailed design of software components included in the namespace ara::crypto::cryp.


AuthCipherCtxImpl
````````````````````````````
.. doxygenclass:: ara::crypto::cryp::AuthCipherCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::AuthCipherCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./auth/AuthCipherCtx.rst


DecryptorPrivateCtxImpl
````````````````````````````
.. doxygenclass:: ara::crypto::cryp::DecryptorPrivateCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::EncryptorDecryptorCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./decryptor/DecryptorPrivateCtx.rst


EncryptorPublicCtxImpl
````````````````````````````
.. doxygenclass:: ara::crypto::cryp::EncryptorPublicCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::EncryptorDecryptorCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./encryptor/EncryptorPublicCtxImpl.rst


HashFunctionCtxImpl
````````````````````````````
.. doxygenclass:: ara::crypto::cryp::HashFunctionCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::HashFunctionCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./hash/HashFunctionCtxImpl.rst


KeyAgreementPrivateCtxImpl
``````````````````````````
.. doxygenclass:: ara::crypto::cryp::KeyAgreementPrivateCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::KeyAgreementPrivateCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./key_agree/KeyAgreementPrivateCtx.rst


KeyDecapsulatorPrivateCtxImpl
```````````````````````````````
.. doxygenclass:: ara::crypto::cryp::KeyDecapsulatorPrivateCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::KeyDecapsulatorPrivateCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./key_decapsulator/KeyDecapsulatorPrivateCtx.rst


KeyDerivationFunctionCtxImpl
````````````````````````````
.. doxygenclass:: ara::crypto::cryp::KeyDerivationFunctionCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::KeyDerivationFunctionCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./kdf/KeyDerivationFunctionCtxImpl.rst


KeyEncapsulatorPublicCtxImpl
````````````````````````````
.. doxygenclass:: ara::crypto::cryp::KeyEncapsulatorPublicCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::KeyEncapsulatorPublicCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./key_encapsulator/KeyEncapsulatorPublicCtx.rst


MessageAuthnCodeCtxImpl
````````````````````````
.. doxygenclass:: ara::crypto::cryp::MessageAuthnCodeCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::MessageAuthnCodeCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./mac/Mac.rst


MsgRecoveryPublicCtxImpl
````````````````````````
.. doxygenclass:: ara::crypto::cryp::MsgRecoveryPublicCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::MsgRecoveryPublicCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./msg_recovery/MsgRecoveryPublicCtx.rst


RandomGeneratorCtxImpl
```````````````````````
.. doxygenclass:: ara::crypto::cryp::RandomGeneratorCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::RandomGeneratorCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./rng/Rng.rst


SigEncodePrivateCtxImpl
````````````````````````
.. doxygenclass:: ara::crypto::cryp::SigEncodePrivateCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::SigEncodePrivateCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./sig_encode/SigEncodePrivateCtx.rst


SignerPrivateCtxImpl
````````````````````
.. doxygenclass:: ara::crypto::cryp::SignerPrivateCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::SignerPrivateCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./signer/SignerPrivateCtx.rst


StreamCipherCtxImpl
````````````````````
.. doxygenclass:: ara::crypto::cryp::StreamCipherCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::StreamCipherCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./stream_cipher/StreamCipherCtx.rst


SymmetricBlockCipherCtxImpl
````````````````````````````
.. doxygenclass:: ara::crypto::cryp::SymmetricBlockCipherCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::SymmetricBlockCipherCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./block_cipher/SymmetricBlockCipherCtx.rst


SymmetricKeyWrapperCtxImpl
````````````````````````````
.. doxygenclass:: ara::crypto::cryp::SymmetricKeyWrapperCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::SymmetricKeyWrapperCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./keywrapper/SymmetricKeyWrapperCtxImpl.rst


VerifyPublicCtxImpl
````````````````````````````
.. doxygenclass:: ara::crypto::cryp::VerifierPublicCtxImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::cryp::VerifierPublicCtxHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

    ./verifier/VerifierPublicCtxImpl.rst

Namespace ara::crypto::keys
---------------------------
.. sw_comp:: keys

.. doxygennamespace:: ara::crypto::keys
   :project: sec-aap-crypto-common


KeySlotImpl
````````````````````````````
.. doxygenclass:: ara::crypto::keys::KeySlotImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::keys::KeySlotHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
	:maxdepth: 1

	./keyslot/keyslot.rst


KeyStorageProviderImpl
````````````````````````````
.. doxygenclass:: ara::crypto::keys::KeyStorageProviderImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::keys::KeyStorageProviderHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:


Namespace ara::crypto::x509
---------------------------
This chapter defines the detailed design of software components included in the namespace ara::crypto::x509.

.. toctree::
    :maxdepth: 1

    ./x509/x509.rst

.. sw_comp:: x509

.. doxygennamespace:: ara::crypto::x509
   :project: sec-aap-crypto-common


X509ProviderImpl
````````````````````````````
.. uml:: ./x509/x509ProviderLibrary.plantuml

.. doxygenclass:: ara::crypto::x509::X509ProviderImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::x509::X509ProviderHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:


CertificateImpl
````````````````````````````
.. doxygenclass:: ara::crypto::x509::CertificateImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. doxygenclass:: ara::crypto::x509::CertificateHandler
   :project: sec-aap-crypto-common
   :members:
   :private-members:

X509DNImpl
````````````````````````````
.. uml:: ./x509/x509DNImplLibrary.plantuml

.. doxygenclass:: ara::crypto::x509::X509DNImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. .. doxygenclass:: ara::crypto::x509::X509DNHandler
..    :project: sec-aap-crypto-common
..    :members:
..    :private-members:

X509PublicKeyInfoImpl
````````````````````````````
.. uml:: ./x509/x509PublicKeyInfoLibrary.plantuml

.. doxygenclass:: ara::crypto::x509::X509PublicKeyInfoImpl
   :project: sec-aap-crypto-common
   :members:
   :private-members:

.. toctree::
    :maxdepth: 1

ipc
---

.. toctree::
    :maxdepth: 1

    ./ipc/index.rst

.. uml:: ./ipc/OverviewIpc.plantuml
..   :scale: 100 %

.. doxygennamespace:: ara::crypto::ipc
   :project: sec-aap-crypto-common
   :members:

Crypto Functionality
====================

AuthCipherCtxImpl
---------------------------
Add functional description here.


DecryptorPrivateCtxImpl
---------------------------
Add functional description here.


EncryptorPublicCtxImpl
---------------------------
Add functional description here.


HashFunctionCtxImpl
---------------------------
Add functional description here.


KeyAgreementPrivateCtxImpl
--------------------------
Add functional description here.


KeyDecapsulatorPrivateCtxImpl
-----------------------------
Add functional description here.


KeyDerivationFunctionCtxImpl
-----------------------------
Add functional description here.


KeyEncapsulatorPublicCtxImpl
----------------------------
Add functional description here.


MessageAuthnCodeCtxImpl
-----------------------
Add functional description here.

    ../../source/docs/detailed-design-cmac.rst


MsgRecoveryPublicCtxImpl
------------------------
Add functional description here.

PrivateKey
----------------------
.. toctree::
    :maxdepth: 1

**Get Public Key:**

Get the public key correspondent to this private key.

* Pre Conditions:

  * The Key pair (both public and private key) should be already laoded and available in the RAM. (Public key for a particular Private key available in persistent key store but not loaded to RAM will not be fetched)
  * ara::crypto::cryp::CryptoProvider::GeneratePrivateKey() should generate both public and private key values with a common COUID.

RandomGeneratorCtxImpl
----------------------
Add functional description here.


SigEncodePrivateCtxImpl
-----------------------
Add functional description here.


SignerPrivateCtxImpl
--------------------
Add functional description here.


StreamCipherCtxImpl
-------------------
Add functional description here.


SymmetricBlockCipherCtxImpl
---------------------------
Add functional description here.


SymmetricKeyWrapperCtxImpl
--------------------------

.. toctree::
    :maxdepth: 1

**Key Wrapping Overview:**

In cryptography, key wrapping is the process of encrypting a key (Key Data)
with another key (KEK -Key Encryption Key) in order to securely store or
transmit it via an untrusted communication channel.

Symmetric Key Wrappers are set of symmetric encryption algorithms that are used
to encrypt the indented key material.

**Symmetric Key Wrap:**

The National Institute of Standards and Technology (NIST) specifies a
cryptographic algorithm calledKey Wrap that uses the
Advanced Encryption Standard (AES) as a primitive to securely encrypt
plaintext key(s) with any associated integrity information
and data, such that the combination could be longer than the width of the AES
block size (128-bits).
Each ciphertext bit should be a highly nonlinear
function of each plaintext bit, and (when unwrapping) each
plaintext bit should be a highly non-linear function of each
ciphertext bit.

Refer rfc for more info on AES Key Wrap with/without Padding Algorithm:

* https://datatracker.ietf.org/doc/html/rfc3394
* https://datatracker.ietf.org/doc/html/rfc5649

**Class Diagram:**

Following classes have to be defined or adapted for Key wrap implementation:

* In the Crypto Library:

  * SymmetricKeyWrapperCtxImpl: An implementation of the virtual class MessageAuthnCodeCtx

  * A handler class SymmetricKeyWrapperCtxHandler which calls the corresponding daemon functionality

* In the daemon side:

  * A function which creates and returns a SymmetricKeyWrapperCtx (here in the "wolfssl engine")

  * An implementation of ISymmetricKeyWrapperCtx inherited to WolfsslSymmetricKeyWrapperCtx

  * A SymmetricKeyWrapperCtxStrategy class

.. uml:: ClassKeyWrap.plantuml

..   :scale: 100 %

**Sequence Diagrams:**

For Key wrap implementation, following steps have to applied sequentially:

* Loading the necessary providers for the operation:

      * Load instance of a specified Crypto Provider (e.g. "wolfssl")

      * Load the Key Storage Provider (e.g "aes128/symKey")

* Loading the the KeySlots

      * Load the target KeySlots via instance specifier (e.g. "aes128/symKey") and open it

* Import & load key material

      * Load a symmetric key object from the Crypto Provider (by method LoadSymmetricKey())
      * create  SymmetricKeyWrapperCtx object
        This creates a WolfSSL SymmetricKeyWrapperCtx daemon side
      * Set the symmetric key (KEK -Key Encryption Key) for the Key wrap/unwrap operation
        Key for encryption is set at daemon side

* Wrap / Unwrap Key
      * The function WrapKeyMaterial() for key wrapping
        WolfSSL aes key wrap is done at daemon side using the key set in previous step
      * The function UnwrapKey() for key un wrapping
        WolfSSL aes key unwrap is done at daemon side using the key set in previous step


**User Specific Key Wrap:**

.. uml:: SequenceKeyWrap.plantuml

**Import of a wrapped key:**

.. uml:: ImportSecuredObj.plantuml
..
   :path: ...
   :content-only:
   :outline:
   :members:
   :protected-members:
   :private-members:
   :undoc-members:

..


LocalCryptoProvider
-------------------

.. toctree::
    :maxdepth: 1

    ./local_crypto_provider/LocalCryptoProvider.rst
    ./local_crypto_provider/lcp_with_keys/lcp_with_keys.rst


Configuration Parser
--------------------

.. toctree::
    :maxdepth: 1

    ../../docs/detailed-design/config/ClassConfigFlatCfg.rst


Key Storage Provider
--------------------

.. toctree::
    :maxdepth: 1

    ./key_storage_provider/key_storage_provider.rst


ErrorHandling
=============
.. toctree::
    :maxdepth: 1

    ../../docs/detailed-design/errorHandler/ErrorHandling.rst


Secure Key-Store Detailed Design
================================
.. toctree::
    :maxdepth: 1

  ./Secure_keystore/Secure_keystore.rst

Multi CryptoProvider Design
===========================
.. toctree::
    :maxdepth: 1

  ./MultiCryptoProvider/MultiCryptoProvider.rst
