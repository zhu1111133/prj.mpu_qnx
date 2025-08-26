Crypto Interfaces
=================


Interaction with Crypto Software
--------------------------------

.. sw_req:: Interaction with crypto software
   :id: TPS_MANI_03253
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_SVC_CONFIG
   
   Interaction with crypto software on an instance of the application software shall be modeled on the basis of the
   existence of :ref:`RPortPrototype<ARMetaClass_RPortPrototype>`\ s typed by a
   :ref:`PortInterface<ARMetaClass_PortInterface>` that is derived from the abstract meta-class
   :ref:`CryptoInterface<ARMetaClass_CryptoInterface>`.
   
   (`RS_MANI_00031`_)
   
   .. verify:: Modeled KeySlots and Crypto Providers are useable
      :id: VC_TPS_MANI_03253
      
      A KeySlot or Crypto provider modeled via an RPortPrototype is useable during runtime.
   
In contrast to the conventions on the AUTOSAR classic Platform, these
:ref:`CryptoInterface<ARMetaClass_CryptoInterface>`\ s are only used on the application side of this communication
relation.

The Crypto API is described in `DOC_SWS_2d_Cryptography`_. The model-path to an
:ref:`RPortPrototype<ARMetaClass_RPortPrototype>` that is referencing a
:ref:`CryptoInterface<ARMetaClass_CryptoInterface>` is provided by the *ara::core::InstanceSpecifier* that defines the
logical local name used by the application developer in the API call. This local *ara::core::InstanceSpecifier* is
translated at runtime with the information from the deployment model to a specific crypto object, e.g. CryptoKeySlot in
a CryptoKeyStorage.


.. _Table__AR_MetaModel_CryptoInterface:
   
   +----------------+--------------------------------------------------------------------------------------------------------------+
   | **Class**      | **CryptoInterface**\ _`ARMetaClass_CryptoInterface` (abstract)                                               |
   +================+==============================================================================================================+
   | **Package**    | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::CryptoDesign                                      |
   +----------------+--------------------------------------------------------------------------------------------------------------+
   | **Note**       | This meta-class provides the abstract ability to define a PortInterface for the support of crypto use cases. |
   |                |                                                                                                              |
   |                | **Tags:**\ atp.Status=draft                                                                                  |
   +----------------+--------------------------------------------------------------------------------------------------------------+
   | **Base**       | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType,   |
   |                | CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                  |
   |                | :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`PortInterface<ARMetaClass_PortInterface>`,  |
   |                | :ref:`Referrable<ARMetaClass_Referrable>`                                                                    |
   +----------------+--------------------------------------------------------------------------------------------------------------+
   | **Subclasses** |                                                                                                              |
   |                |                                                                                                              |
   |                | :ref:`CryptoCertificateInterface<ARMetaClass_CryptoCertificateInterface>`,                                   |
   |                | :ref:`CryptoKeySlotInterface<ARMetaClass_CryptoKeySlotInterface>`,                                           |
   |                | :ref:`CryptoProviderInterface<ARMetaClass_CryptoProviderInterface>`,                                         |
   |                | :ref:`CryptoTrustMasterInterface<ARMetaClass_CryptoTrustMasterInterface>`                                    |
   +----------------+----------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute**  | **Type**                                                                   | **Mult.** | **Kind** | **Note** |
   +----------------+----------------------------------------------------------------------------+-----------+----------+----------+
   | --             | --                                                                         | --        | --       | --       |
   +----------------+----------------------------------------------------------------------------+-----------+----------+----------+

.. _`CryptoInterfaces for modeling of the interaction of the Application with the Crypto software`:

.. figure:: img/AR_MetaModel_DOC_CryptoDesign.png
   
   :ref:`CryptoInterface<ARMetaClass_CryptoInterface>`\ s for modeling of the interaction of the Application with the Crypto software
   
`CryptoInterfaces for modeling of the interaction of the Application with the Crypto software`_ depicts all
meta-classes that directly inherit from :ref:`CryptoInterface<ARMetaClass_CryptoInterface>`.


Crypto Key Slot Interface
-------------------------

.. sw_req:: Modeling of application that uses and modifies a Crypto Key
   :id: TPS_MANI_03254
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_SVC_CONFIG
   
   Application software that uses and modifies a Crypto Key is modeled as a
   :ref:`AdaptiveApplicationSwComponentType<ARMetaClass_AdaptiveApplicationSwComponentType>` with an
   :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` that is typed by a
   :ref:`CryptoKeySlotInterface<ARMetaClass_CryptoKeySlotInterface>` that has the `CryptoKeySlotInterface.slotType`_ value
   set to `CryptoKeySlotTypeEnum.application`_.
   
   (`RS_MANI_00031`_)
   
   .. verify:: Application KeySlots are detected as such
      :id: VC_TPS_MANI_03254
      
      The SlotType of a loaded KeySlot runtime object reflects the modeled SlotType.
   
.. sw_req:: Modeling of Key Manager application that manages a Crypto Key that is used by Stack Services
   :id: TPS_MANI_03255
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_SVC_CONFIG
   
   An Key Manager Application that manages a Crypto Key that is used by Stack Services like COM, Persistency or Diagnostic
   is modeled as a :ref:`AdaptiveApplicationSwComponentType<ARMetaClass_AdaptiveApplicationSwComponentType>` with an
   :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` that is typed by a
   :ref:`CryptoKeySlotInterface<ARMetaClass_CryptoKeySlotInterface>` that has the `CryptoKeySlotInterface.slotType`_ value
   set to `CryptoKeySlotTypeEnum.machine`_.
   
   (`RS_MANI_00031`_)
   
   .. verify:: Machine KeySlots are detected as such
      :id: VC_TPS_MANI_03255
      
      The SlotType of a loaded KeySlot runtime object reflects the modeled SlotType.
   

.. _Table__AR_MetaModel_CryptoKeySlotInterface:
   
   +----------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                        | **CryptoKeySlotInterface**\ _`ARMetaClass_CryptoKeySlotInterface`                                                                                                                                                                      |
   +==================================================================================+========================================================================================================================================================================================================================================+
   | **Package**                                                                      | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::CryptoDesign                                                                                                                                                                |
   +----------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                         | This meta-class provides the ability to define a PortInterface for Crypto Key Slots.                                                                                                                                                   |
   |                                                                                  |                                                                                                                                                                                                                                        |
   |                                                                                  | **Tags:**                                                                                                                                                                                                                              |
   |                                                                                  |                                                                                                                                                                                                                                        |
   |                                                                                  | atp.Status=draft                                                                                                                                                                                                                       |
   |                                                                                  |                                                                                                                                                                                                                                        |
   |                                                                                  | atp.recommendedPackage=CryptoInterfaces                                                                                                                                                                                                |
   +----------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                         | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType,                                                                                                                             |
   |                                                                                  | CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                                                                                                            |
   |                                                                                  | :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`PortInterface<ARMetaClass_PortInterface>`,                                                                                                                            |
   |                                                                                  | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                              |
   |                                                                                  |                                                                                                                                                                                                                                        |
   |                                                                                  | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType,                                                                                                                             |
   |                                                                                  | CollectableElement, :ref:`CryptoInterface<ARMetaClass_CryptoInterface>`, :ref:`Identifiable<ARMetaClass_Identifiable>`,                                                                                                                |
   |                                                                                  | MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`,                                                                                                                                                    |
   |                                                                                  | :ref:`PortInterface<ARMetaClass_PortInterface>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                             |
   +----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                    | **Type**                                                                              | **Mult.** | **Kind** | **Note**                                                                                                                |
   +----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | allocateShadowCopy\ _`CryptoKeySlotInterface.allocateShadowCopy`                 | Boolean                                                                               | 0..1      | attr     | This attribute defines whether a shadow copy of this KeySlot shall be allocated to enable rollback of a failed KeySlot  |
   |                                                                                  |                                                                                       |           |          | update campaign (see interface BeginTransaction).                                                                       |
   |                                                                                  |                                                                                       |           |          |                                                                                                                         |
   |                                                                                  |                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | cryptoAlgId\ _`CryptoKeySlotInterface.cryptoAlgId`                               | String                                                                                | 0..1      | attr     | This attribute defines a crypto algorithm restriction (kAlgIdAny means without restriction). The algorithm can be       |
   |                                                                                  |                                                                                       |           |          | specified partially: family & length, mode, padding.                                                                    |
   |                                                                                  |                                                                                       |           |          |                                                                                                                         |
   |                                                                                  |                                                                                       |           |          | Future Crypto Providers can support some crypto algorithms that are not well known/ standardized today, therefore       |
   |                                                                                  |                                                                                       |           |          | AUTOSAR doesn't provide a concrete list of crypto algorithms' identifiers and doesn't suppose usage of numerical        |
   |                                                                                  |                                                                                       |           |          | identifiers. Instead of this a provider supplier should provide string names of supported algorithms in accompanying    |
   |                                                                                  |                                                                                       |           |          | documentation. The name of a crypto algorithm shall follow the rules defined in the specification of cryptography for   |
   |                                                                                  |                                                                                       |           |          | Adaptive Platform.                                                                                                      |
   |                                                                                  |                                                                                       |           |          |                                                                                                                         |
   |                                                                                  |                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | cryptoObjectType\ _`CryptoKeySlotInterface.cryptoObjectType`                     | :ref:`CryptoObjectTypeEnum<ARMetaClass_CryptoObjectTypeEnum>`                         | 0..1      | attr     | Object type that can be stored in the slot. If this field contains "Undefined" then mSlotCapacity must be provided and  |
   |                                                                                  |                                                                                       |           |          | larger then 0                                                                                                           |
   |                                                                                  |                                                                                       |           |          |                                                                                                                         |
   |                                                                                  |                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | keySlotAllowedModification\ _`CryptoKeySlotInterface.keySlotAllowedModification` | :ref:`CryptoKeySlotAllowedModification<ARMetaClass_CryptoKeySlotAllowedModification>` | 0..1      | aggr     | Restricts how this keySlot may be used                                                                                  |
   |                                                                                  |                                                                                       |           |          |                                                                                                                         |
   |                                                                                  |                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | keySlotContentAllowedUsage\ _`CryptoKeySlotInterface.keySlotContentAllowedUsage` | :ref:`CryptoKeySlotContentAllowedUsage<ARMetaClass_CryptoKeySlotContentAllowedUsage>` | \*        | aggr     | Restriction of allowed usage of a key stored to the slot.                                                               |
   |                                                                                  |                                                                                       |           |          |                                                                                                                         |
   |                                                                                  |                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | slotCapacity\ _`CryptoKeySlotInterface.slotCapacity`                             | PositiveInteger                                                                       | 0..1      | attr     | Capacity of the slot in bytes to be reserved by the stack vendor. One use case is to define this value in case that the |
   |                                                                                  |                                                                                       |           |          | cryptoObjectType is undefined and the slot size can not be deduced from cryptoObjectType and cryptoAlgId.               |
   |                                                                                  |                                                                                       |           |          |                                                                                                                         |
   |                                                                                  |                                                                                       |           |          | "0" means slot size can be deduced from cryptoObjectType and cryptoAlgId.                                               |
   |                                                                                  |                                                                                       |           |          |                                                                                                                         |
   |                                                                                  |                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | slotType\ _`CryptoKeySlotInterface.slotType`                                     | :ref:`CryptoKeySlotTypeEnum<ARMetaClass_CryptoKeySlotTypeEnum>`                       | 0..1      | attr     | This attribute defines whether the keySlot is exclusively used by the Application; or whether it is used by Stack       |
   |                                                                                  |                                                                                       |           |          | Services and managed by a Key Manager Application.                                                                      |
   |                                                                                  |                                                                                       |           |          |                                                                                                                         |
   |                                                                                  |                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_CryptoKeySlotTypeEnum:
   
   +---------------------------------------------------+------------------------------------------------------------------------------------------------------------+
   | **Enumeration**                                   | **CryptoKeySlotTypeEnum**\ _`ARMetaClass_CryptoKeySlotTypeEnum`                                            |
   +===================================================+============================================================================================================+
   | **Package**                                       | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::CryptoDesign                                    |
   +---------------------------------------------------+------------------------------------------------------------------------------------------------------------+
   | **Note**                                          | This enumeration defines the options for the usage of a Key Slot in the platform.                          |
   |                                                   |                                                                                                            |
   |                                                   | **Tags:**\ atp.Status=draft                                                                                |
   +---------------------------------------------------+------------------------------------------------------------------------------------------------------------+
   | **Literal**                                       | **Description**                                                                                            |
   +---------------------------------------------------+------------------------------------------------------------------------------------------------------------+
   | application\ _`CryptoKeySlotTypeEnum.application` | KeySlot is used and modified exclusively by the Application.                                               |
   |                                                   |                                                                                                            |
   |                                                   | **Tags:**                                                                                                  |
   |                                                   |                                                                                                            |
   |                                                   | atp.EnumerationLiteralIndex=1                                                                              |
   |                                                   |                                                                                                            |
   |                                                   | atp.Status=draft                                                                                           |
   +---------------------------------------------------+------------------------------------------------------------------------------------------------------------+
   | machine\ _`CryptoKeySlotTypeEnum.machine`         | Key slot is used by platform modules only. The application manages the key but is not able to use the key. |
   |                                                   |                                                                                                            |
   |                                                   | **Tags:**                                                                                                  |
   |                                                   |                                                                                                            |
   |                                                   | atp.EnumerationLiteralIndex=0                                                                              |
   |                                                   |                                                                                                            |
   |                                                   | atp.Status=draft                                                                                           |
   +---------------------------------------------------+------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_CryptoObjectTypeEnum:
   
   +----------------------------------------------------+-----------------------------------------------------------------------------------------------------+
   | **Enumeration**                                    | **CryptoObjectTypeEnum**\ _`ARMetaClass_CryptoObjectTypeEnum`                                       |
   +====================================================+=====================================================================================================+
   | **Package**                                        | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::CryptoDesign                             |
   +----------------------------------------------------+-----------------------------------------------------------------------------------------------------+
   | **Note**                                           | Enumeration of all types of crypto objects, i.e. types of content that can be stored to a key slot. |
   |                                                    |                                                                                                     |
   |                                                    | **Tags:**\ atp.Status=draft                                                                         |
   +----------------------------------------------------+-----------------------------------------------------------------------------------------------------+
   | **Literal**                                        | **Description**                                                                                     |
   +----------------------------------------------------+-----------------------------------------------------------------------------------------------------+
   | PrivateKey\ _`CryptoObjectTypeEnum.PrivateKey`     | cryp::PrivateKey object                                                                             |
   |                                                    |                                                                                                     |
   |                                                    | **Tags:**                                                                                           |
   |                                                    |                                                                                                     |
   |                                                    | atp.EnumerationLiteralIndex=2                                                                       |
   |                                                    |                                                                                                     |
   |                                                    | atp.Status=draft                                                                                    |
   +----------------------------------------------------+-----------------------------------------------------------------------------------------------------+
   | PublicKey\ _`CryptoObjectTypeEnum.PublicKey`       | cryp::PublicKey object                                                                              |
   |                                                    |                                                                                                     |
   |                                                    | **Tags:**                                                                                           |
   |                                                    |                                                                                                     |
   |                                                    | atp.EnumerationLiteralIndex=3                                                                       |
   |                                                    |                                                                                                     |
   |                                                    | atp.Status=draft                                                                                    |
   +----------------------------------------------------+-----------------------------------------------------------------------------------------------------+
   | SecretSeed\ _`CryptoObjectTypeEnum.SecretSeed`     | cryp::SecretSeed object                                                                             |
   |                                                    |                                                                                                     |
   |                                                    | **Tags:**                                                                                           |
   |                                                    |                                                                                                     |
   |                                                    | atp.EnumerationLiteralIndex=5                                                                       |
   |                                                    |                                                                                                     |
   |                                                    | atp.Status=draft                                                                                    |
   +----------------------------------------------------+-----------------------------------------------------------------------------------------------------+
   | Signature\ _`CryptoObjectTypeEnum.Signature`       | cryp::Signature object (asymmetric digital signature or symmetric MAC/HMAC)                         |
   |                                                    |                                                                                                     |
   |                                                    | **Tags:**                                                                                           |
   |                                                    |                                                                                                     |
   |                                                    | atp.EnumerationLiteralIndex=4                                                                       |
   |                                                    |                                                                                                     |
   |                                                    | atp.Status=draft                                                                                    |
   +----------------------------------------------------+-----------------------------------------------------------------------------------------------------+
   | SymmetricKey\ _`CryptoObjectTypeEnum.SymmetricKey` | cryp::SymmetricKey object                                                                           |
   |                                                    |                                                                                                     |
   |                                                    | **Tags:**                                                                                           |
   |                                                    |                                                                                                     |
   |                                                    | atp.EnumerationLiteralIndex=1                                                                       |
   |                                                    |                                                                                                     |
   |                                                    | atp.Status=draft                                                                                    |
   +----------------------------------------------------+-----------------------------------------------------------------------------------------------------+
   | Undefined\ _`CryptoObjectTypeEnum.Undefined`       | Object type unknown                                                                                 |
   |                                                    |                                                                                                     |
   |                                                    | **Tags:**                                                                                           |
   |                                                    |                                                                                                     |
   |                                                    | atp.EnumerationLiteralIndex=0                                                                       |
   |                                                    |                                                                                                     |
   |                                                    | atp.Status=draft                                                                                    |
   +----------------------------------------------------+-----------------------------------------------------------------------------------------------------+

Please note that the assignment of a :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>` to a
:ref:`CryptoProvider<ARMetaClass_CryptoProvider>` is described in the deployment model (Machine Manifest). With this
mapping also the assignment of the :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>` to a *CryptoPrimitive* of a
:ref:`CryptoProvider<ARMetaClass_CryptoProvider>` is established.

But the application developer is able to restrict the usage of the :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>` to a
specific cryptographic algorithm with the attribute `CryptoKeySlotInterface.cryptoAlgId`_.

To support crypto algorithms that are not well known/ standardized today, AUTOSAR doesn't provide a concrete list of
crypto algorithm's identifiers and doesn't suppose usage of numerical identifiers.

Instead of this a provider supplier should provide string names of supported algorithms in accompanying documentation.
The name of a crypto algorithm shall follow the rules defined in the specification of cryptography for Adaptive
Platform.

In addition the application developer is able to define further requirements for the usage of the
:ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>`. With the attribute `CryptoKeySlotInterface.cryptoObjectType`_ the
crypto objects that are allowed to be stored in the key slot can be specified.

The allowed modifications of the key slot can be specified by `CryptoKeySlotInterface.keySlotAllowedModification`_. The
allowed usage of the key slot content can be specified by `CryptoKeySlotInterface.keySlotContentAllowedUsage`_.

The Integrator needs to take the defined settings in the Application Design model into account if the assignment to the
:ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>` in the Crypto Storage is performed. Please note that the Application
Design model settings are transferred into the deployment model and are therefore are also available at run-time as
described in chapter `Crypto Key Slot`_.


.. _Table__AR_MetaModel_CryptoKeySlotAllowedModification:
   
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                | **CryptoKeySlotAllowedModification**\ _`ARMetaClass_CryptoKeySlotAllowedModification`                                                                           |
   +==========================================================================================+=================================================================================================================================================================+
   | **Package**                                                                              | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::CryptoDesign                                                                                         |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                 | This meta-class restricts the allowed modification of a key stored in the key slot.                                                                             |
   |                                                                                          |                                                                                                                                                                 |
   |                                                                                          | **Tags:**\ atp.Status=draft                                                                                                                                     |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                 | ARObject                                                                                                                                                        |
   +------------------------------------------------------------------------------------------+-----------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                            | **Type**        | **Mult.** | **Kind** | **Note**                                                                                                               |
   +------------------------------------------------------------------------------------------+-----------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | allowContentTypeChange\ _`CryptoKeySlotAllowedModification.allowContentTypeChange`       | Boolean         | 0..1      | attr     | This attribute describes whether the key content type can be changed (true) or not (false), e.g. changing the key from |
   |                                                                                          |                 |           |          | symmetric to RSA.                                                                                                      |
   |                                                                                          |                 |           |          |                                                                                                                        |
   |                                                                                          |                 |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +------------------------------------------------------------------------------------------+-----------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | exportability\ _`CryptoKeySlotAllowedModification.exportability`                         | Boolean         | 0..1      | attr     | This attribute describes whether the key slot content is allowed to be exported or not.                                |
   |                                                                                          |                 |           |          |                                                                                                                        |
   |                                                                                          |                 |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +------------------------------------------------------------------------------------------+-----------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | maxNumberOfAllowedUpdates\ _`CryptoKeySlotAllowedModification.maxNumberOfAllowedUpdates` | PositiveInteger | 0..1      | attr     | This attribute describes the maximum updates that are allowed to the slot.                                             |
   |                                                                                          |                 |           |          |                                                                                                                        |
   |                                                                                          |                 |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +------------------------------------------------------------------------------------------+-----------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | restrictUpdate\ _`CryptoKeySlotAllowedModification.restrictUpdate`                       | Boolean         | 0..1      | attr     | This attribute defines whether restrictions on the number of updates are defined or not.                               |
   |                                                                                          |                 |           |          |                                                                                                                        |
   |                                                                                          |                 |           |          | False: no restriction is placed on the number of updates. True: restrictions are placed on the number of updates with  |
   |                                                                                          |                 |           |          | the attribute maxNumberOfAllowedUpdates.                                                                               |
   |                                                                                          |                 |           |          |                                                                                                                        |
   |                                                                                          |                 |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +------------------------------------------------------------------------------------------+-----------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_CryptoKeySlotContentAllowedUsage:
   
   +------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------+
   | **Class**                                                                    | **CryptoKeySlotContentAllowedUsage**\ _`ARMetaClass_CryptoKeySlotContentAllowedUsage`                  |
   +==============================================================================+========================================================================================================+
   | **Package**                                                                  | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::CryptoDesign                                |
   +------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------+
   | **Note**                                                                     | This meta-class restricts the allowed usage of a key stored in the key slot.                           |
   |                                                                              |                                                                                                        |
   |                                                                              | **Tags:**\ atp.Status=draft                                                                            |
   +------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------+
   | **Base**                                                                     | ARObject                                                                                               |
   +------------------------------------------------------------------------------+----------+-----------+----------+----------------------------------------------------------------------+
   | **Attribute**                                                                | **Type** | **Mult.** | **Kind** | **Note**                                                             |
   +------------------------------------------------------------------------------+----------+-----------+----------+----------------------------------------------------------------------+
   | allowedKeyslotUsage\ _`CryptoKeySlotContentAllowedUsage.allowedKeyslotUsage` | String   | 0..1      | attr     | This attribute defines for which operations the KeySlot may be used. |
   |                                                                              |          |           |          |                                                                      |
   |                                                                              |          |           |          | **Tags:**\ atp.Status=draft                                          |
   +------------------------------------------------------------------------------+----------+-----------+----------+----------------------------------------------------------------------+

.. sw_req:: CryptoKeySlotAllowedModification.CryptoKeySlotAllowedModification.restrictUpdate and the relationship to CryptoKeySlotAllowedModification.maxNumberOfAllowedUpdates
   :id: CONSTR_5238
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If the :ref:`CryptoKeySlotAllowedModification<ARMetaClass_CryptoKeySlotAllowedModification>`.\
   `CryptoKeySlotAllowedModification.restrictUpdate`_ is set to true then
   :ref:`CryptoKeySlotAllowedModification<ARMetaClass_CryptoKeySlotAllowedModification>`.\
   `CryptoKeySlotAllowedModification.maxNumberOfAllowedUpdates`_ shall be set to a value.
   
   .. verify:: <VC Head>
      :id: VC_CONSTR_5238
      
      <Verification criteria text>
   
.. sw_req:: Predefined values for CryptoKeySlotContentAllowedUsage.CryptoKeySlotContentAllowedUsage.allowedKeyslotUsage
   :id: CONSTR_5239
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The following values for :ref:`CryptoKeySlotContentAllowedUsage<ARMetaClass_CryptoKeySlotContentAllowedUsage>`.\
   `CryptoKeySlotContentAllowedUsage.allowedKeyslotUsage`_ are predefined by AUTOSAR:
   
   - *ALLOW-DATA-ENCRYPTION*,
   - *ALLOW-DATA-DECRYPTION*,
   - *ALLOW-SIGNATURE*,
   - *ALLOW-VERIFICATION*,
   - *ALLOW-KEY-AGREEMENT*,
   - *ALLOW-KEY-DIVERSIFY*,
   - *ALLOW-DRNG-INIT*,
   - *ALLOW-KDF-MATERIAL*,
   - *ALLOW-KEY-EXPORTING*,
   - *ALLOW-KEY-IMPORTING*,
   - *ALLOW-EXACT-MODE-ONLY*,
   - *ALLOW-DERIVED-DATA-ENCRYPTION*,
   - *ALLOW-DERIVED-DATA-DECRYPTION*,
   - *ALLOW-DERIVED-SIGNATURE*,
   - *ALLOW-DERIVED-VERIFICATION*,
   - *ALLOW-DERIVED-DIVERSIFY*,
   - *ALLOW-DERIVED-DRNG-INIT*,
   - *ALLOW-DERIVED-KDF-MATERIAL*,
   - *ALLOW-DERIVED-KEY-EXPORTING*,
   - *ALLOW-DERIVED-KEY-IMPORTING*,
   - *ALLOW-DERIVED-EXACT-MODE-ONLY*

   .. verify:: <VC Head>
      :id: VC_CONSTR_5239
      
      <Verification criteria text>
   

Crypto Certificate Interface
----------------------------

.. sw_req:: Modeling of application that accesses a Crypto Certificate
   :id: TPS_MANI_03256
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Application software that accesses a Crypto Certificate is modeled as a
   :ref:`AdaptiveApplicationSwComponentType<ARMetaClass_AdaptiveApplicationSwComponentType>` with an
   :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` that is typed by a
   :ref:`CryptoCertificateInterface<ARMetaClass_CryptoCertificateInterface>`.
   
   (`RS_MANI_00031`_)
   
   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03256
      
      <Verification criteria text>
   

.. _Table__AR_MetaModel_CryptoCertificateInterface:
   
   +--------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                              | **CryptoCertificateInterface**\ _`ARMetaClass_CryptoCertificateInterface`                                                                                |
   +========================================================+==========================================================================================================================================================+
   | **Package**                                            | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::CryptoDesign                                                                                  |
   +--------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                               | This meta-class provides the ability to define a PortInterface for a CryptoCertificate.                                                                  |
   |                                                        |                                                                                                                                                          |
   |                                                        | **Tags:**                                                                                                                                                |
   |                                                        |                                                                                                                                                          |
   |                                                        | atp.Status=draft                                                                                                                                         |
   |                                                        |                                                                                                                                                          |
   |                                                        | atp.recommendedPackage=CryptoInterfaces                                                                                                                  |
   +--------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                               | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType,                                               |
   |                                                        | CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                              |
   |                                                        | :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`PortInterface<ARMetaClass_PortInterface>`,                                              |
   |                                                        | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                |
   |                                                        |                                                                                                                                                          |
   |                                                        | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType,                                               |
   |                                                        | CollectableElement, :ref:`CryptoInterface<ARMetaClass_CryptoInterface>`, :ref:`Identifiable<ARMetaClass_Identifiable>`,                                  |
   |                                                        | MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`,                                                                      |
   |                                                        | :ref:`PortInterface<ARMetaClass_PortInterface>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                               |
   +--------------------------------------------------------+----------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                          | **Type** | **Mult.** | **Kind** | **Note**                                                                                                               |
   +--------------------------------------------------------+----------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | isPrivate\ _`CryptoCertificateInterface.isPrivate`     | Boolean  | 0..1      | attr     | This attribute controls the possibility to access the content of the CryptoCertificateSlot by Find() interfaces of the |
   |                                                        |          |           |          | X509 Provider.                                                                                                         |
   |                                                        |          |           |          |                                                                                                                        |
   |                                                        |          |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +--------------------------------------------------------+----------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | writeAccess\ _`CryptoCertificateInterface.writeAccess` | Boolean  | 0..1      | attr     | This attribute defines whether the application has write-access to the CryptoCertificate (True) or only read-access    |
   |                                                        |          |           |          | (False).                                                                                                               |
   |                                                        |          |           |          |                                                                                                                        |
   |                                                        |          |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +--------------------------------------------------------+----------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+


Crypto Provider Interface
-------------------------

.. sw_req:: Modeling of application that accesses a Crypto Provider
   :id: TPS_MANI_03257
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_SVC_CONFIG
   
   Application software that accesses a Crypto Provider is modeled as a
   :ref:`AdaptiveApplicationSwComponentType<ARMetaClass_AdaptiveApplicationSwComponentType>` with an
   :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` that is typed by a
   :ref:`CryptoProviderInterface<ARMetaClass_CryptoProviderInterface>`.
   
   (`RS_MANI_00031`_)
   
   .. verify:: Crypto providers which are accessed by Application software are detected as such
      :id: VC_TPS_MANI_03257
      
      The short name of the loaded crypto provider should reflect the short name modeled
   
Please note that the :ref:`CryptoProviderInterface<ARMetaClass_CryptoProviderInterface>` shall be used if the
Application needs to access a Crypto Provider to execute keyless operations, e.g. Hashing, Random Number Generation.
For cryptographic transformations that require keys the
:ref:`CryptoKeySlotInterface<ARMetaClass_CryptoKeySlotInterface>` may be used.


.. _Table__AR_MetaModel_CryptoProviderInterface:
   
   +---------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Class**     | **CryptoProviderInterface**\ _`ARMetaClass_CryptoProviderInterface`                                                     |
   +===============+=========================================================================================================================+
   | **Package**   | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::CryptoDesign                                                 |
   +---------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Note**      | This meta-class provides the ability to define a PortInterface for a CryptoProvider.                                    |
   |               |                                                                                                                         |
   |               | **Tags:**                                                                                                               |
   |               |                                                                                                                         |
   |               | atp.Status=draft                                                                                                        |
   |               |                                                                                                                         |
   |               | atp.recommendedPackage=CryptoInterfaces                                                                                 |
   +---------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Base**      | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType,              |
   |               | CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                             |
   |               | :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`PortInterface<ARMetaClass_PortInterface>`,             |
   |               | :ref:`Referrable<ARMetaClass_Referrable>`                                                                               |
   |               |                                                                                                                         |
   |               | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType,              |
   |               | CollectableElement, :ref:`CryptoInterface<ARMetaClass_CryptoInterface>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, |
   |               | MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`,                                     |
   |               | :ref:`PortInterface<ARMetaClass_PortInterface>`, :ref:`Referrable<ARMetaClass_Referrable>`                              |
   +---------------+---------------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute** | **Type**                                                                              | **Mult.** | **Kind** | **Note** |
   +---------------+---------------------------------------------------------------------------------------+-----------+----------+----------+
   | --            | --                                                                                    | --        | --       | --       |
   +---------------+---------------------------------------------------------------------------------------+-----------+----------+----------+


Crypto TrustMaster Interface
----------------------------

.. sw_req:: Modeling of application designed as trust-master
   :id: TPS_MANI_03258
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Application software designed as trust-master is modeled as a
   :ref:`AdaptiveApplicationSwComponentType<ARMetaClass_AdaptiveApplicationSwComponentType>` with an
   :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` that is typed by a
   :ref:`CryptoTrustMasterInterface<ARMetaClass_CryptoTrustMasterInterface>`.
   
   (`RS_MANI_00031`_)
   
   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03258
      
      <Verification criteria text>
   
An Application requires TrustMaster privileges to set global (machine-wide) root-of-trust certificates. Note: such a
certificate may not be private.


.. _Table__AR_MetaModel_CryptoTrustMasterInterface:
   
   +---------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Class**     | **CryptoTrustMasterInterface**\ _`ARMetaClass_CryptoTrustMasterInterface`                                               |
   +===============+=========================================================================================================================+
   | **Package**   | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::CryptoDesign                                                 |
   +---------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Note**      | This meta-class provides the ability to define a PortInterface for TrustMaster.                                         |
   |               |                                                                                                                         |
   |               | **Tags:**                                                                                                               |
   |               |                                                                                                                         |
   |               | atp.Status=draft                                                                                                        |
   |               |                                                                                                                         |
   |               | atp.recommendedPackage=CryptoInterfaces                                                                                 |
   +---------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Base**      | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType,              |
   |               | CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                             |
   |               | :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`PortInterface<ARMetaClass_PortInterface>`,             |
   |               | :ref:`Referrable<ARMetaClass_Referrable>`                                                                               |
   |               |                                                                                                                         |
   |               | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType,              |
   |               | CollectableElement, :ref:`CryptoInterface<ARMetaClass_CryptoInterface>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, |
   |               | MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`,                                     |
   |               | :ref:`PortInterface<ARMetaClass_PortInterface>`, :ref:`Referrable<ARMetaClass_Referrable>`                              |
   +---------------+---------------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute** | **Type**                                                                              | **Mult.** | **Kind** | **Note** |
   +---------------+---------------------------------------------------------------------------------------+-----------+----------+----------+
   | --            | --                                                                                    | --        | --       | --       |
   +---------------+---------------------------------------------------------------------------------------+-----------+----------+----------+


Linking of Crypto Certificate to a Crypto Key Slot
--------------------------------------------------

It is possible to model a link between a Crypto Certificate and a Crypto KeySlot in the Application Design with the
meta-class :ref:`SwcServiceDependency<ARMetaClass_SwcServiceDependency>` that aggregates
:ref:`CryptoCertificateKeySlotNeeds<ARMetaClass_CryptoCertificateKeySlotNeeds>` in the role
`SwcServiceDependency.serviceNeeds`_ and :ref:`RoleBasedPortAssignment<ARMetaClass_RoleBasedPortAssignment>`\ s that
refer to an :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` that is typed by a
:ref:`CryptoCertificateInterface<ARMetaClass_CryptoCertificateInterface>` and an
:ref:`RPortPrototype<ARMetaClass_RPortPrototype>` that is typed by a
:ref:`CryptoKeySlotInterface<ARMetaClass_CryptoKeySlotInterface>`.

.. _`Linking of Crypto Certificate with Crypto Key Slot in Application Design`:

.. figure:: img/AR_MetaModel_DOC_ServiceNeeds.png
   
   Linking of Crypto Certificate with Crypto Key Slot in Application Design
   
.. sw_req:: Linking of Crypto Certificate to a Crypto Key Slot
   :id: TPS_MANI_03259
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   - **ServiceNeeds kind** 
         :ref:`CryptoCertificateKeySlotNeeds<ARMetaClass_CryptoCertificateKeySlotNeeds>`
         
   - **RoleBasedPortAssignment** 
         valid roles:
         
         - :ref:`CryptoKeySlotInterface<ARMetaClass_CryptoKeySlotInterface>` [1]
         - :ref:`CryptoCertificateInterface<ARMetaClass_CryptoCertificateInterface>` [1]

   - **RoleBasedDataAssignment** 
           
         
         N/A
         
   - **RepresentedPortGroups** 
           
         
         N/A
         

   (`RS_MANI_00031`_)
   
   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03259
      
      <Verification criteria text>
   

.. _Table__AR_MetaModel_CryptoNeeds:
   
   +----------------+------------------------------------------------------------------------------------------+
   | **Class**      | **CryptoNeeds**\ _`ARMetaClass_CryptoNeeds` (abstract)                                   |
   +================+==========================================================================================+
   | **Package**    | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::CryptoDesign                  |
   +----------------+------------------------------------------------------------------------------------------+
   | **Note**       | Specifies the abstract needs on the configuration of Crypto.                             |
   |                |                                                                                          |
   |                | **Tags:**\ atp.Status=draft                                                              |
   +----------------+------------------------------------------------------------------------------------------+
   | **Base**       | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,        |
   |                | :ref:`Referrable<ARMetaClass_Referrable>`, :ref:`ServiceNeeds<ARMetaClass_ServiceNeeds>` |
   +----------------+------------------------------------------------------------------------------------------+
   | **Subclasses** |                                                                                          |
   |                |                                                                                          |
   |                | :ref:`CryptoCertificateKeySlotNeeds<ARMetaClass_CryptoCertificateKeySlotNeeds>`          |
   +----------------+--------------------------------------------------------+-----------+----------+----------+
   | **Attribute**  | **Type**                                               | **Mult.** | **Kind** | **Note** |
   +----------------+--------------------------------------------------------+-----------+----------+----------+
   | --             | --                                                     | --        | --       | --       |
   +----------------+--------------------------------------------------------+-----------+----------+----------+


.. _Table__AR_MetaModel_CryptoCertificateKeySlotNeeds:
   
   +---------------+------------------------------------------------------------------------------------------------------------------------+
   | **Class**     | **CryptoCertificateKeySlotNeeds**\ _`ARMetaClass_CryptoCertificateKeySlotNeeds`                                        |
   +===============+========================================================================================================================+
   | **Package**   | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::CryptoDesign                                                |
   +---------------+------------------------------------------------------------------------------------------------------------------------+
   | **Note**      | This meta-class shall be taken to indicate that the SwcServiceDependecy modeled with this kind of ServiceNeeds defines |
   |               | a relationship between a CryptoKeySlot and a CryptoCertificate.                                                        |
   |               |                                                                                                                        |
   |               | **Tags:**\ atp.Status=draft                                                                                            |
   +---------------+------------------------------------------------------------------------------------------------------------------------+
   | **Base**      | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                      |
   |               | :ref:`Referrable<ARMetaClass_Referrable>`, :ref:`ServiceNeeds<ARMetaClass_ServiceNeeds>`                               |
   |               |                                                                                                                        |
   |               | ARObject, :ref:`CryptoNeeds<ARMetaClass_CryptoNeeds>`, :ref:`Identifiable<ARMetaClass_Identifiable>`,                  |
   |               | MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`, :ref:`ServiceNeeds<ARMetaClass_ServiceNeeds>`      |
   +---------------+--------------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute** | **Type**                                                                             | **Mult.** | **Kind** | **Note** |
   +---------------+--------------------------------------------------------------------------------------+-----------+----------+----------+
   | --            | --                                                                                   | --        | --       | --       |
   +---------------+--------------------------------------------------------------------------------------+-----------+----------+----------+

The following figure `Example that shows a link between a Port typed by CryptoKeySlotInterface and a Port typed by
CryptoCertificateInterface`_ shows an example how the :ref:`SwcServiceDependency<ARMetaClass_SwcServiceDependency>` is
used to create a relation between a Crypto Certificate and a Crypto KeySlot.

.. _`Example that shows a link between a Port typed by CryptoKeySlotInterface and a Port typed by CryptoCertificateInterface`:

.. figure:: img/AR_MetaModel_DOC_CryptoCertificateKeySlotNeeds.png
   
   Example that shows a link between a Port typed by :ref:`CryptoKeySlotInterface<ARMetaClass_CryptoKeySlotInterface>` and a Port typed by :ref:`CryptoCertificateInterface<ARMetaClass_CryptoCertificateInterface>`
   
