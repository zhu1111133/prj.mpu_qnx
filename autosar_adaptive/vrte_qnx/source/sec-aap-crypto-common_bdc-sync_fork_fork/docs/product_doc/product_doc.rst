#####################
Product Documentation
#####################

************
Introduction
************

The FC Crypto offers applications and other Adaptive AUTOSAR Functional Cluster a standardized interface, which provides operations for cryptographic and related calculations. These operations include cryptographic operations, key management, and certificate handling.

FC Crypto manages the actual implementations of all operations, the configuration, and the brokering of operations from applications to implementations.
The standardized interface is exposed by the CryptoAPI.
The FC Crypto and its CryptoAPI supports both public-key and symmetric-key cryptography.
It allows applications to use mechanisms such as authentication, encryption, and decryption for automotive services.

***********
Interaction
***********

.. uml:: interactions.puml

********
Features
********

.. _RST SupportedAlgs:

========================
Cryptographic Operations
========================

* The list below defines the supported cryptographic operations.
* The primitives names can be used via the help of the CryptoProvider::ConvertToAlgId function
* They are split into 2 categories:
   - "algorithms_for_keys": these are valid for operations that include keys, e.g. CryptoProvider::GenerateSymmetricKey API
   - "algorithms_for_contexts": these are valid for CryptoProvider::Create<*>Ctx APIs

.. literalinclude:: /source/crypto_api/config/AlgorithmIDs.json
   :caption: Primitive Names for Supported Algorithms
   :language: json
   :linenos:

.. warning::
   - The current ara:crypto platform implementation of ara:Rng uses wolfSLL. WolfSSL based on internal macros defined, may use different sources for Rng seed genertaion. For currently defined  "default value" in VRTE platform, dev/random is used for initial seed for Rng.The dev/random behaviour might change for different deployments. This not recommended for series projects.For series projects, please use a TRNG from HTA or ara:Rng need to support a input Seed value ( no support as of now, will be added later as a new feature).
   - Note: WolfSSL supports external seed as an input for Rng (via Custom Seeding ).
   - Please refer known limitations (ara::crypto::cryp - Incomplete Functionalities ) for more info.
   - :doc:`limitations`

==============================
Key Management Functionalities
==============================

Additionally, key management as per AUTOSAR allows for the following functionality:

* Loading and storing key material from and to persistent KeySlots via the KeyStorageProvider.
* Query meta data of KeySlots and stored content
* Usage of loaded key material for cryptographic operations.
* Importing key material according to the :ref:`RST ImportFormat`

.. note::
   Access control on key material is not yet supported.

================================
X509 Certificate Functionalities
================================

Additionally, X509 as per AUTOSAR allows for the following functionality:

* Complete parsing of X.509 certificates.
* Search of certificates in local storage based on different parameters.
* Storing certificates in volatile and persistent storage and loading.
* Importing certificates to volatile or persistent storage.
* Storages of certificates, certification signing requests (CSRs), and certificate revocation lists (CRLs).

.. note::
   CSR & CRLs are not yet supported.

********
API List
********

Please refer to the :ref:`RST Detailed Design` for a list of the provided crypto APIs.

*****************************
Configuration and Integration
*****************************

Please refer to the following page for :ref:`RST Integration`.


*****************
Known Limitations
*****************

Please refer to the following page for :ref:`RST Limitations`.

******
HowTos
******

*************
Miscellaneous
*************

=======
Logging
=======

**FC Crypto** (**CryptoAPI** and **Crypto Daemon**) uses `ara::log` APIs for logging messages.

The Context ID used is **"CRYP"**.

.. note::
   No logs will be printed if the process which uses `ara::log/log-framework-if`
   (directly or indirectly via some other library, like in case of CryptoAPI)
   doesn't call `ara::core::Initialize`.

********
Glossary
********
