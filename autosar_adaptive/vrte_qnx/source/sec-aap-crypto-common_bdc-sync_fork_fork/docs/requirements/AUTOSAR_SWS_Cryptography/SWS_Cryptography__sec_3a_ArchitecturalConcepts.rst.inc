Architectural concepts
======================

The `FC Crypto`_ offers applications and other Adaptive AUTOSAR Functional Clusters a standardized interface, which provides operations for cryptographic and related calculations. These operations include cryptographic operations, key management and certificate handling. `FC Crypto`_ handles the actual implementation of all operations, including all necessary configuration and brokering of operations between requesting-application and `FC Crypto`_-provided implementation. The standardized interface is exposed by the `CryptoAPI`_. 

The `FC Crypto`_ and its `CryptoAPI`_ support both public-key and symmetric-key cryptography. It allows applications to use mechanisms such as authentication, encryption and decryption for automotive services. 

The interfaces defined by `FC Crypto`_ are designed to enable integraton of 3rd party cryptographic libraries and hardware-based elements. This facilitates implementation of a security ''trust anchor'' or acceleration of cryptographic transformations in situations, where the `FC Crypto`_''s default crypto-library will not provide the necessary primitives or hardware acceleration is needed.

`CryptoAPI`_ provides a set of methods, which enable application and system developer to store and transmit information while safeguarding it from intruders. `CryptoAPI`_ provides cryptographic methods to keep critical information in confidential and / or authentic form, and to communicate in a way such that only the intended recipient can read the message. Therefore, `FC Crypto`_ provides mechanisms for building applications that ensure the following security goals:

- Authentication: `FC Crypto`_ provides mechanisms that allow adaptive applications or functional clusters to prove their identity to other applications or functional clusters.
- Non-Repudiation: `FC Crypto`_ supports the concept of non-repudiation, where someone cannot deny the validity of something.
- Confidentiality: `FC Crypto`_ allows to keep information private. Cryptographic systems were originally developed to function in this capacity. Whether it be system or user specific data sent during system debugging or tracing, or storing confidential vehicle / `ECU`_ data, encryption can assure that only users who have access to the appropriate key will get read access to the data plaintext.
- Integrity: `FC Crypto`_ ensures that secured data is not altered during storage or transmission without the receiver detecting this altering. Additionally, `FC Crypto`_ allows applications to build functionality, which guarantees the integrity of elements or services.

The `FC Crypto`_ shall take care not to leak any information about the message it has read from a stream, until the decryption process has finished without error

Additionally, the `FC Crypto`_ integrates a Key Storage provider. The purpose of this element is secure persistent storage of any supported cryptographic objects and programmatic access to them via a unified interface, independently from actual physical storage implementations. A single logical Key Storage can aggregate multiple software or hardware-based physical storage managed by the correspondent `Crypto Provider`_\ s. This is done transparent for the user of the Key Storage interface. Guaranteeing correct access to the keys, `CryptoAPI`_ restricts access to this material.

`CryptoAPI`_ allows to manage `PKI`_ certificates. These interfaces are grouped in a certificate management namespace. Here, all typical certificate handling mechanism, such as issuing, revocation, and replacement, are handled. Additionally, certificate management `API`_ provides a kind of permanent storage where all certificates are stored. All operations on certificates are done by certificate management, which enforces access permissions by implementing the policy enforcement point.

The definition and implementation of `FC Crypto`_ shall be implemented according to its parts as described above. The architectural overview shows all parts, such as `X.509 Provider`_ for certificate handling, `Crypto Provider`_ and `Key Storage Provider`_. Figure `High-level CryptoAPI architecture`_ depicts the high-level architecture of `FC Crypto`_ including the previously described elements.

.. _`High-level CryptoAPI architecture`:

.. figure:: img/CryptoAPI_arch.png
   
   High-level `CryptoAPI`_ architecture
   

Integration with Identity and Access Management
-----------------------------------------------

To enable access control the `FC Crypto`_ shall implement a `Policy Enforcement Point`_ (\ `PEP`_\ ) to enforce the policy decision obtained from the `Policy Decision Point`_ (\ `PDP`_\ ) as specified by `Identity and Access Management`_ (\ `IAM`_\ ). Thus, an interaction is needed between `FC Crypto`_ (\ `PEP`_\ ) and some entity that implements the `PDP`_.

Since only key- and certificate-slots are subject to access control it makes sense to embed the `PEP`_ within the `Key Storage Provider`_ and the `X.509 Provider`_. One possible implementation is illustrated in figure `Interaction with IAM`_: a `PDP`_ interface (\ `IAM`_ unit) obtains policy information and decides whether access is granted; this decision is enforced by a `PEP`_ functional unit. Both units may be implemented as part of the `Key Storage Provider`_.

.. _`Interaction with IAM`:

.. figure:: img/Adaptive_IAM_Crypto_Interaction.png
   
   Interaction with `IAM`_
   
`IAM`_ enables access control to modeled entities or resources. Currently, `FC Crypto`_ considers access control only for two types of resources: `Key Slot`_ (read/write) and `Certificate Slot`_ (write). To simplify IAM configuration `FC Crypto`_ specifies the exclusive-access-model, which states that access to a key-slot can only be granted to a single `Adaptive Application`_ (exclusive).

Clarification: key-slots and certificate-slots are non-volatile in nature, i.e. there is no use case for allocating volatile key-slot or certificate-slot instances.

Note: functional cluster access to a `Key Slot`_ assigned under exlusive-access to an `Adaptive Application`_ is not ruled out by this model (see sub-chapter :ref:`Integration into AUTOSAR<subsec_3a_AUTOSARIntegration>`\ )!

To enable and synchronize concurrent update and usage of the same key-slot, the `Key Storage Provider`_ specifies dedicated interfaces and mechanisms, which are subject to access control based on the addressed `Key Slot`_. Figure `Concurrent access to a single Key Slot`_ showcases this scenario: the `Adaptive Application`_ has exclusive-access to a `Key Slot`_, which is used by a library providing cryptographic services to a higher layer (business logic). At the same time another library independently manages `Key Slot`_ content (e.g. crypto-keys).

.. _`Concurrent access to a single Key Slot`:

.. figure:: img/CryptoAPI_ch7_ownerUserUseCase.png
   
   Concurrent access to a single `Key Slot`_
   
The required `Key Slot`_\ s are described in the manifest of the application. This information is stored by `IAM`_, e.g. in a database.


.. _subsec_3a_AUTOSARIntegration:

Integration into AUTOSAR
------------------------

The overall architecture is described in `Architectural concepts`_. The `FC Crypto`_ provides its service to all AUTOSAR elements, such as untrusted `Adaptive Application`_\ s or trusted system services (functional clusters). From cryptographic service point of view both could be treated equally. The integraton of FC Crypto into AUTOSAR is described in Figure :ref:`Integration into AUTOSAR<fig_3a_image005>`.

.. _fig_3a_image005:

.. figure:: img/Adaptive_LayeredArchitecture.png
   
   Integration into AUTOSAR
   
Their differential treatment is due to the underlying trust-model: system services (Functional Clusters) are the trusted foundation while `Adaptive Application`_\ s are untrusted additions. To ensure secure access from application side the trust-model, in the form of IAM, is designed for and applied only to `Adaptive Application`_\ s. Similarly, the exclusive-access-model aims at protecting an application's own resources against access by other applications, but additionally also against access by functional clusters other than `FC Crypto`_. On the other hand some functional clusters specify their own key-slots, which contain key-material to be used when implementing certain system services (e.g. secure data storage, secure diagnostics or secure communication such as SecOC). Because key-management of `Key Slot`_\ s used by functional clusters should be possible from an `Adaptive Application`_ (e.g. OEM key manager), the exclusive-access-model defines two types of `Key Slot`_\ s:

- **application**: the application has exclusive access to this key slot. It is able to import/export, update/delete and use the contained key-material. No other application or functional cluster may access this `Key Slot`_.
- **machine**: this type of `Key Slot`_ is defined by the adaptive machine and may be used by the functional cluster for which it is configured. Additionally, the `Key Slot`_ may be assigned to a single `Adaptive Application`_ that is then able to manage the contained key-material.

Figure `Key Slot types and usages`_ gives an example for the use of machine and application key slots.

.. _`Key Slot types and usages`:

.. figure:: img/CryptoAPI_Key_Slot_types.png
   
   `Key Slot`_ types and usages
   

Application level
-----------------

The `FC Crypto`_ has been primarily designed to enable `Adaptive Application`_\ s to access cryptographic services, for a majority of which cryptographic key-material is needed. Therefore, an application may define the required `Key Slot`_\ s, `Crypto Provider`_\ s and certificates. These information are represented in the design model. The :ref:`CryptoKeySlotInterface<ARMetaClass_CryptoKeySlotInterface>` describes the needed key material for an application. When a specified `Key Slot`_ is of slotType *application*, the application expects **exclusive** access to this key-slot. During `Integration`_ a key-slot resource must be allocated on the machine.

When an `Adaptive Application`_ specifies a `Key Slot`_ of slotType *machine*, it expresses a wish to **manage** a platform `Key Slot`_ with the configured properties. Note: the attribute cryptoKeyName of :ref:`CryptoKeySlotInterface<ARMetaClass_CryptoKeySlotInterface>` is used to match platform `Key Slot`_\ s and application-manifest specified *machine* `Key Slot`_\ s.

An `Adaptive Application`_ that uses a `Crypto Provider`_ without keys (e.g. Hashing, Random Number Generation) or only session keys may use the :ref:`CryptoProviderInterface<ARMetaClass_CryptoProviderInterface>`. Additionally, if the application requires certificates, this can be configured using the :ref:`CryptoCertificateInterface<ARMetaClass_CryptoCertificateInterface>`. Figure `Application interface`_ shows the model elements that are used to configure access from an `Adaptive Application`_ to elements of `FC Crypto`_.

.. _`Application interface`:

.. figure:: img/AR_MetaModel_DOC_CryptoDesign.png
   
   Application interface
   

System service level
--------------------

Some `Adaptive Platform Services`_ such as update and configuration, communication, persistency or diagnostics also require cryptographic services as part of their functionality. If key-material is needed and must be configurable by an `Adaptive Application`_ (e.g. OEM key manager), the platform shall specify a `Key Slot`_ of slotType *machine*. To manage the key material a dedicated `Adaptive Application`_ (key-manager) may specify the same `Key Slot`_ (i.e. same parameters and slotType *machine*\ ). During `Integration`_ this machine type key-slot resource must be linked to the key-manager.


Bridging domains: the IOInterface
---------------------------------

One major design decision of `FC Crypto`_ is to separate to the extent possible the three domains dealing with cryptography (crypto::cryp), key management (crypto::keys) and certificate management (crypto::x509). To simplify interaction between domains and abstract interfaces from the actual object the IOInterface interface has been introduced as an intermediate layer between the persistent resource and the runtime object. The IOInterface represents a smart wrapper providing access to and meta-data on the content it is encapsulating. For example, it can be used by an application to instantiate a runtime crypto-object from its persistent storage location (read-access). Or it can be used by an application to store a runtime crypto-object into a persistent storage location (write-access).

