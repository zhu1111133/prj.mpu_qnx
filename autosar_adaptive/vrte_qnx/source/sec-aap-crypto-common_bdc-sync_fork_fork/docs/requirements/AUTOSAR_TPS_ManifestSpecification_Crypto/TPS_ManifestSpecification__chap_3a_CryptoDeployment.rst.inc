Crypto Deployment
=================

This chapter explains the configuration of the Crypto functional cluster and the interaction of application Software
with the Crypto stack `DOC_SWS_2d_Cryptography`_.

.. sw_req:: Semantics of meta-class CryptoModuleInstantiation
   :id: TPS_MANI_03260
   :status: verified
   :satisfied_by: SC_SVC_CONFIG
   :safety_level: QM
   :securityrelevant: False
   
   The representation of the Crypto functional cluster `DOC_SWS_2d_Cryptography`_ within one specific
   :ref:`Machine<ARMetaClass_Machine>` is defined by the
   :ref:`CryptoModuleInstantiation<ARMetaClass_CryptoModuleInstantiation>`.
   
   (`RS_MANI_00023`_)
   
   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03260
      
      <Verification criteria text>
   

.. _Table__AR_MetaModel_CryptoModuleInstantiation:
   
   +---------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                             | **CryptoModuleInstantiation**\ _`ARMetaClass_CryptoModuleInstantiation`                                                                                                                                     |
   +=======================================================================================+=============================================================================================================================================================================================================+
   | **Package**                                                                           | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::CryptoDeployment                                                                                                                          |
   +---------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                              | This meta-class defines the configuration for the Crypto stack on a specific machine.                                                                                                                       |
   |                                                                                       |                                                                                                                                                                                                             |
   |                                                                                       | **Tags:**\ atp.Status=draft                                                                                                                                                                                 |
   +---------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                              | ARObject, :ref:`AdaptiveModuleInstantiation<ARMetaClass_AdaptiveModuleInstantiation>`,                                                                                                                      |
   |                                                                                       | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                                                                                                     |
   |                                                                                       | :ref:`NonOsModuleInstantiation<ARMetaClass_NonOsModuleInstantiation>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                            |
   |                                                                                       |                                                                                                                                                                                                             |
   |                                                                                       | ARObject, :ref:`AdaptiveModuleInstantiation<ARMetaClass_AdaptiveModuleInstantiation>`,                                                                                                                      |
   |                                                                                       | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                                                                                                     |
   |                                                                                       | :ref:`NonOsModuleInstantiation<ARMetaClass_NonOsModuleInstantiation>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                            |
   +---------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------+
   | **Attribute**                                                                         | **Type**                                                                                            | **Mult.** | **Kind** | **Note**                                                                       |
   +---------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------+
   | certificateToKeySlotMapping\ _`CryptoModuleInstantiation.certificateToKeySlotMapping` | :ref:`CryptoCertificateToCryptoKeySlotMapping<ARMetaClass_CryptoCertificateToCryptoKeySlotMapping>` | \*        | aggr     | List of CryptoCertificateToCryptoKeySlotMappings available in the CryptoStack. |
   |                                                                                       |                                                                                                     |           |          |                                                                                |
   |                                                                                       |                                                                                                     |           |          | **Tags:**\ atp.Status=draft                                                    |
   +---------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------+
   | cryptoCertificate\ _`CryptoModuleInstantiation.cryptoCertificate`                     | :ref:`CryptoCertificate<ARMetaClass_CryptoCertificate>`                                             | \*        | aggr     | List of CryptoCertificates managed in the CryptoStack                          |
   |                                                                                       |                                                                                                     |           |          |                                                                                |
   |                                                                                       |                                                                                                     |           |          | **Tags:**\ atp.Status=draft                                                    |
   +---------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------+
   | cryptoProvider\ _`CryptoModuleInstantiation.cryptoProvider`                           | :ref:`CryptoProvider<ARMetaClass_CryptoProvider>`                                                   | \*        | aggr     | List of CryptoProviders provided by the CryptoStack                            |
   |                                                                                       |                                                                                                     |           |          |                                                                                |
   |                                                                                       |                                                                                                     |           |          | **Tags:**\ atp.Status=draft                                                    |
   +---------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------+

.. _`CryptoModuleInstantiation Overview`:

.. figure:: img/AR_Metamodel_DOC_CryptoModuleInstantiation.png
   
   CryptoModuleInstantiation Overview
   

Crypto Provider
---------------

.. sw_req:: Support of CryptoProviders
   :id: TPS_MANI_03261
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_SVC_CONFIG
   
   The Crypto functional cluster is able to support multiple :ref:`CryptoProvider<ARMetaClass_CryptoProvider>`\ s. Each
   :ref:`CryptoProvider<ARMetaClass_CryptoProvider>` implements a software- or a hardware-based cryptographic library.
   
   (`RS_MANI_00023`_)
   
   .. verify:: Crypto Provider Short name matches the configuration
      :id: VC_TPS_MANI_03261
      
      Crypto Provider Short name matches the configuration and mapped instance specifiers of the crypto provider are pasrsed.
   

.. _Table__AR_MetaModel_CryptoProvider:
   
   +----------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                  | **CryptoProvider**\ _`ARMetaClass_CryptoProvider`                                                                                                                     |
   +============================================================================+=======================================================================================================================================================================+
   | **Package**                                                                | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::CryptoDeployment                                                                                    |
   +----------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                   | CryptoProvider implements cryptographic primitives (algorithms) supported by the stack. Implementation of this                                                        |
   |                                                                            | component may be software or hardware based (HSM/TPM).                                                                                                                |
   |                                                                            |                                                                                                                                                                       |
   |                                                                            | **Tags:**\ atp.Status=draft                                                                                                                                           |
   +----------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                   | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                                                     |
   |                                                                            | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                             |
   +----------------------------------------------------------------------------+-------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------+
   | **Attribute**                                                              | **Type**                                        | **Mult.** | **Kind** | **Note**                                                                                     |
   +----------------------------------------------------------------------------+-------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------+
   | cryptoProviderDocumentation\ _`CryptoProvider.cryptoProviderDocumentation` | :ref:`Documentation<ARMetaClass_Documentation>` | 0..1      | ref      | Documentation of the CryptoProvider that describes the implemented cryptographic primitives. |
   |                                                                            |                                                 |           |          |                                                                                              |
   |                                                                            |                                                 |           |          | **Tags:**\ atp.Status=draft                                                                  |
   +----------------------------------------------------------------------------+-------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------+
   | keySlot\ _`CryptoProvider.keySlot`                                         | :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>` | \*        | aggr     | This aggregation represents the key slots that are allocated by the CryptoProvider.          |
   |                                                                            |                                                 |           |          |                                                                                              |
   |                                                                            |                                                 |           |          | **Stereotypes:** atpSplitable                                                                |
   |                                                                            |                                                 |           |          |                                                                                              |
   |                                                                            |                                                 |           |          | \ **Tags:**                                                                                  |
   |                                                                            |                                                 |           |          |                                                                                              |
   |                                                                            |                                                 |           |          | atp.Splitkey=keySlot.shortName                                                               |
   |                                                                            |                                                 |           |          |                                                                                              |
   |                                                                            |                                                 |           |          | atp.Status=draft                                                                             |
   +----------------------------------------------------------------------------+-------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------+

Please note that each :ref:`CryptoProvider<ARMetaClass_CryptoProvider>` can be described in more detail with the
`CryptoProvider.cryptoProviderDocumentation`_ that uses the :ref:`Documentation<ARMetaClass_Documentation>` element to
provide means for a more detailed description.

.. sw_req:: Semantics of CryptoProviderToPortPrototypeMapping
   :id: TPS_MANI_03262
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Meta-class :ref:`CryptoProviderToPortPrototypeMapping<ARMetaClass_CryptoProviderToPortPrototypeMapping>` has the
   ability to map a specific :ref:`PortPrototype<ARMetaClass_PortPrototype>` referenced in the role
   `CryptoProviderToPortPrototypeMapping.portPrototype`_ to a :ref:`CryptoProvider<ARMetaClass_CryptoProvider>` referenced
   in the role `CryptoProviderToPortPrototypeMapping.cryptoProvider`_.
   
   The mapping also comprises a reference to meta-class `CryptoProviderToPortPrototypeMapping.process`_ in order to
   accommodate for the fact that identical combinations of `CryptoProviderToPortPrototypeMapping.cryptoProvider`_ and
   `CryptoProviderToPortPrototypeMapping.portPrototype`_ may or may not apply for a given
   :ref:`Process<ARMetaClass_Process>` that represents the enclosing :ref:`Executable<ARMetaClass_Executable>` at runtime.
   
   (`RS_MANI_00023`_)
   
   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03262
      
      <Verification criteria text>
   
.. sw_req:: Restriction applicable for CryptoProviderToPortPrototypeMapping.CryptoProviderToPortPrototypeMapping.portPrototype
   :id: CONSTR_5240
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The reference :ref:`CryptoProviderToPortPrototypeMapping<ARMetaClass_CryptoProviderToPortPrototypeMapping>`.\
   `CryptoProviderToPortPrototypeMapping.portPrototype`_ shall only be used for an
   :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` typed by a
   :ref:`CryptoProviderInterface<ARMetaClass_CryptoProviderInterface>`.
   
   .. verify:: <VC Head>
      :id: VC_CONSTR_5240
      
      <Verification criteria text>
   
The application developer uses the *ara::core::InstanceSpecifier* as local identifier in the API call that represents
the path to the modeled :ref:`RPortPrototype<ARMetaClass_RPortPrototype>`. The Integrator maps the
:ref:`RPortPrototype<ARMetaClass_RPortPrototype>` in the deployment model with the
:ref:`CryptoProviderToPortPrototypeMapping<ARMetaClass_CryptoProviderToPortPrototypeMapping>` to the concrete
:ref:`CryptoProvider<ARMetaClass_CryptoProvider>`.

.. _`Mapping of CryptoProviders and CryptoKeySlots to RPortPrototypes`:

.. figure:: img/AR_Metamodel_DOC_CryptoKeyDeployment.png
   
   Mapping of CryptoProviders and CryptoKeySlots to RPortPrototypes
   

Crypto Key Slot
---------------

The Key Storage Provider is responsible for the storage of different type of key material. The crypto objects that are
stored by the Key Storage Provider are represented as :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>`\ s in the model.

.. sw_req:: Assignment of CryptoKeySlots to CryptoProviders
   :id: TPS_MANI_03263
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_SVC_CONFIG
   
   Crypto objects that are used by the :ref:`CryptoProvider<ARMetaClass_CryptoProvider>` are described by the
   :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>`\ s that are aggregated by the
   :ref:`CryptoProvider<ARMetaClass_CryptoProvider>` in the role `CryptoProvider.keySlot`_.
   
   (`RS_MANI_00023`_)
   
   .. verify:: Properties of runtime KeySlot objects match modeling
      :id: VC_TPS_MANI_03263
      
      We consider this requirement also covering the below table defining the CryptoKeySlot. The properties of a loaded KeySlot runtime object, match the modeled properties.
   

.. _Table__AR_MetaModel_CryptoKeySlot:
   
   +-------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                               | **CryptoKeySlot**\ _`ARMetaClass_CryptoKeySlot`                                                                                                                                                                                        |
   +=========================================================================+========================================================================================================================================================================================================================================+
   | **Package**                                                             | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::CryptoDeployment                                                                                                                                                     |
   +-------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                | This meta-class represents the ability to define a concrete key to be used for a crypto operation.                                                                                                                                     |
   |                                                                         |                                                                                                                                                                                                                                        |
   |                                                                         | **Tags:**                                                                                                                                                                                                                              |
   |                                                                         |                                                                                                                                                                                                                                        |
   |                                                                         | atp.ManifestKind=MachineManifest                                                                                                                                                                                                       |
   |                                                                         |                                                                                                                                                                                                                                        |
   |                                                                         | atp.Status=draft                                                                                                                                                                                                                       |
   +-------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                                                                                                                      |
   |                                                                         | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                              |
   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                           | **Type**                                                                              | **Mult.** | **Kind** | **Note**                                                                                                                |
   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | allocateShadowCopy\ _`CryptoKeySlot.allocateShadowCopy`                 | Boolean                                                                               | 0..1      | attr     | This attribute defines whether a shadow copy of this Key Slot shall be allocated to enable rollback of a failed Key     |
   |                                                                         |                                                                                       |           |          | Slot update campaign (see interface BeginTransaction).                                                                  |
   |                                                                         |                                                                                       |           |          |                                                                                                                         |
   |                                                                         |                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | cryptoAlgId\ _`CryptoKeySlot.cryptoAlgId`                               | String                                                                                | 0..1      | attr     | This attribute defines a crypto algorithm restriction (kAlgIdAny means without restriction). The algorithm can be       |
   |                                                                         |                                                                                       |           |          | specified partially: family & length, mode, padding.                                                                    |
   |                                                                         |                                                                                       |           |          |                                                                                                                         |
   |                                                                         |                                                                                       |           |          | Future Crypto Providers can support some crypto algorithms that are not well known/ standardized today, therefore       |
   |                                                                         |                                                                                       |           |          | AUTOSAR doesn't provide a concrete list of crypto algorithms' identifiers and doesn't suppose usage of numerical        |
   |                                                                         |                                                                                       |           |          | identifiers. Instead of this a provider supplier should provide string names of supported algorithms in accompanying    |
   |                                                                         |                                                                                       |           |          | documentation. The name of a crypto algorithm shall follow the rules defined in the specification of cryptography for   |
   |                                                                         |                                                                                       |           |          | Adaptive Platform.                                                                                                      |
   |                                                                         |                                                                                       |           |          |                                                                                                                         |
   |                                                                         |                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | cryptoObjectType\ _`CryptoKeySlot.cryptoObjectType`                     | :ref:`CryptoObjectTypeEnum<ARMetaClass_CryptoObjectTypeEnum>`                         | 0..1      | attr     | Object type that can be stored in the slot. If this field contains "Undefined" then mSlotCapacity must be provided and  |
   |                                                                         |                                                                                       |           |          | larger then 0.                                                                                                          |
   |                                                                         |                                                                                       |           |          |                                                                                                                         |
   |                                                                         |                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | keySlotAllowedModification\ _`CryptoKeySlot.keySlotAllowedModification` | :ref:`CryptoKeySlotAllowedModification<ARMetaClass_CryptoKeySlotAllowedModification>` | 0..1      | aggr     | Restricts how this keySlot may be used                                                                                  |
   |                                                                         |                                                                                       |           |          |                                                                                                                         |
   |                                                                         |                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | keySlotContentAllowedUsage\ _`CryptoKeySlot.keySlotContentAllowedUsage` | :ref:`CryptoKeySlotContentAllowedUsage<ARMetaClass_CryptoKeySlotContentAllowedUsage>` | \*        | aggr     | Restriction of allowed usage of a key stored to the slot.                                                               |
   |                                                                         |                                                                                       |           |          |                                                                                                                         |
   |                                                                         |                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | slotCapacity\ _`CryptoKeySlot.slotCapacity`                             | PositiveInteger                                                                       | 0..1      | attr     | Capacity of the slot in bytes to be reserved by the stack vendor. One use case is to define this value in case that the |
   |                                                                         |                                                                                       |           |          | cryptoObjectType is undefined and the slot size can not be deduced from cryptoObjectType and cryptoAlgId. "0" means     |
   |                                                                         |                                                                                       |           |          | slot size can be deduced from cryptoObjectType and cryptoAlgId.                                                         |
   |                                                                         |                                                                                       |           |          |                                                                                                                         |
   |                                                                         |                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | slotType\ _`CryptoKeySlot.slotType`                                     | :ref:`CryptoKeySlotTypeEnum<ARMetaClass_CryptoKeySlotTypeEnum>`                       | 0..1      | attr     | This attribute defines whether the keySlot is exclusively used by the Application; or whether it is used by Stack       |
   |                                                                         |                                                                                       |           |          | Services and managed by a Key Manager Application.                                                                      |
   |                                                                         |                                                                                       |           |          |                                                                                                                         |
   |                                                                         |                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Semantics of CryptoKeySlotToPortPrototypeMapping
   :id: TPS_MANI_03264
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Meta-class :ref:`CryptoKeySlotToPortPrototypeMapping<ARMetaClass_CryptoKeySlotToPortPrototypeMapping>` has the ability
   to map a specific :ref:`PortPrototype<ARMetaClass_PortPrototype>` referenced in the role
   `CryptoKeySlotToPortPrototypeMapping.portPrototype`_ to a :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>` referenced in
   the role `CryptoKeySlotToPortPrototypeMapping.keySlot`_.
   
   The mapping also comprises a reference to meta-class `CryptoKeySlotToPortPrototypeMapping.process`_ in order to
   accommodate for the fact that identical combinations of `CryptoKeySlotToPortPrototypeMapping.keySlot`_ and
   `CryptoKeySlotToPortPrototypeMapping.portPrototype`_ may or may not apply for a given
   :ref:`Process<ARMetaClass_Process>` that represents the enclosing :ref:`Executable<ARMetaClass_Executable>` at runtime.
   
   (`RS_MANI_00023`_)
   
   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03264
      
      <Verification criteria text>
   
.. sw_req:: Restriction applicable for CryptoKeySlotToPortPrototypeMapping.CryptoKeySlotToPortPrototypeMapping.portPrototype
   :id: CONSTR_5241
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The reference :ref:`CryptoKeySlotToPortPrototypeMapping<ARMetaClass_CryptoKeySlotToPortPrototypeMapping>`.\
   `CryptoKeySlotToPortPrototypeMapping.portPrototype`_ shall only be used for an
   :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` typed by a
   :ref:`CryptoKeySlotInterface<ARMetaClass_CryptoKeySlotInterface>`.
   
   .. verify:: <VC Head>
      :id: VC_CONSTR_5241
      
      <Verification criteria text>
   
The application developer uses the *ara::core::InstanceSpecifier* as local identifier in the API call that represents
the path to the modeled :ref:`RPortPrototype<ARMetaClass_RPortPrototype>`. The Integrator maps the
:ref:`RPortPrototype<ARMetaClass_RPortPrototype>` in the deployment model with the
:ref:`CryptoKeySlotToPortPrototypeMapping<ARMetaClass_CryptoKeySlotToPortPrototypeMapping>` to the concrete
:ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>` that is stored by the Key Storage Provider. The information from the
deployment model is therefore used to replace the local identifier from the Application Design by the concrete
:ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>`.


Crypto Certificate
------------------

.. sw_req:: Support of CryptoCertificates
   :id: TPS_MANI_03265
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Certificates stored by the Certificate Management Provider that is available in the Crypto functional cluster are
   modeled as :ref:`CryptoCertificate<ARMetaClass_CryptoCertificate>`\ s.
   
   (`RS_MANI_00023`_)
   
   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03265
      
      <Verification criteria text>
   

.. _Table__AR_MetaModel_CryptoCertificate:
   
   +-------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                 | **CryptoCertificate**\ _`ARMetaClass_CryptoCertificate`                                                                                                  |
   +===========================================+==========================================================================================================================================================+
   | **Package**                               | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::CryptoDeployment                                                                       |
   +-------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                  | This meta-class represents the ability to model a cryptographic certificate.                                                                             |
   |                                           |                                                                                                                                                          |
   |                                           | **Tags:**\ atp.Status=draft                                                                                                                              |
   +-------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                  | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                                        |
   |                                           | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                |
   +-------------------------------------------+----------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                             | **Type** | **Mult.** | **Kind** | **Note**                                                                                                               |
   +-------------------------------------------+----------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | isPrivate\ _`CryptoCertificate.isPrivate` | Boolean  | 0..1      | attr     | This attribute controls the possibility to access the content of the CryptoCertificateSlot by Find() interfaces of the |
   |                                           |          |           |          | X509 Provider.                                                                                                         |
   |                                           |          |           |          |                                                                                                                        |
   |                                           |          |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +-------------------------------------------+----------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Semantics of CryptoCertificateToCryptoKeySlotMapping
   :id: TPS_MANI_03266
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The :ref:`CryptoCertificateToCryptoKeySlotMapping<ARMetaClass_CryptoCertificateToCryptoKeySlotMapping>` is used to
   assign a private key and optionally a public key to the :ref:`CryptoCertificate<ARMetaClass_CryptoCertificate>`.
   
   (`RS_MANI_00023`_)
   
   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03266
      
      <Verification criteria text>
   

.. _Table__AR_MetaModel_CryptoCertificateToCryptoKeySlotMapping:
   
   +---------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                       | **CryptoCertificateToCryptoKeySlotMapping**\ _`ARMetaClass_CryptoCertificateToCryptoKeySlotMapping`                                      |
   +=================================================================================+==========================================================================================================================================+
   | **Package**                                                                     | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::CryptoDeployment                                                       |
   +---------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                        | This meta-class represents the ability to define a mapping between a CryptoKeySlot and a CryptoCertificate.                              |
   |                                                                                 |                                                                                                                                          |
   |                                                                                 | **Tags:**\ atp.Status=draft                                                                                                              |
   +---------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                        | ARObject                                                                                                                                 |
   +---------------------------------------------------------------------------------+---------------------------------------------------------+-----------+----------+---------------------------------------------------------+
   | **Attribute**                                                                   | **Type**                                                | **Mult.** | **Kind** | **Note**                                                |
   +---------------------------------------------------------------------------------+---------------------------------------------------------+-----------+----------+---------------------------------------------------------+
   | cryptoCertificate\ _`CryptoCertificateToCryptoKeySlotMapping.cryptoCertificate` | :ref:`CryptoCertificate<ARMetaClass_CryptoCertificate>` | 1         | ref      | This reference represents the mapped cryptoCertificate. |
   |                                                                                 |                                                         |           |          |                                                         |
   |                                                                                 |                                                         |           |          | **Tags:**\ atp.Status=draft                             |
   +---------------------------------------------------------------------------------+---------------------------------------------------------+-----------+----------+---------------------------------------------------------+
   | cryptoKeySlot\ _`CryptoCertificateToCryptoKeySlotMapping.cryptoKeySlot`         | :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>`         | 0..2      | ref      | This reference represents the mapped cryptoKeySlot.     |
   |                                                                                 |                                                         |           |          |                                                         |
   |                                                                                 |                                                         |           |          | **Tags:**\ atp.Status=draft                             |
   +---------------------------------------------------------------------------------+---------------------------------------------------------+-----------+----------+---------------------------------------------------------+

.. _`Mapping of CryptoCertificates to RPortPrototypes`:

.. figure:: img/AR_Metamodel_DOC_CryptoCertificateDeployment.png
   
   Mapping of CryptoCertificates to RPortPrototypes
   
.. sw_req:: Semantics of CryptoCertificateToPortPrototypeMapping
   :id: TPS_MANI_03267
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Meta-class :ref:`CryptoCertificateToPortPrototypeMapping<ARMetaClass_CryptoCertificateToPortPrototypeMapping>` has the
   ability to map a specific :ref:`PortPrototype<ARMetaClass_PortPrototype>` referenced in the role
   `CryptoCertificateToPortPrototypeMapping.portPrototype`_ to a :ref:`CryptoCertificate<ARMetaClass_CryptoCertificate>`
   referenced in the role `CryptoCertificateToPortPrototypeMapping.cryptoCertificate`_.
   
   The mapping also comprises a reference to meta-class `CryptoCertificateToPortPrototypeMapping.process`_ in order to
   accommodate for the fact that identical combinations of `CryptoCertificateToPortPrototypeMapping.cryptoCertificate`_
   and `CryptoCertificateToPortPrototypeMapping.portPrototype`_ may or may not apply for a given
   :ref:`Process<ARMetaClass_Process>` that represents the enclosing :ref:`Executable<ARMetaClass_Executable>` at runtime.
   
   (`RS_MANI_00023`_)
   
   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03267
      
      <Verification criteria text>
   
.. sw_req:: Restriction applicable for CryptoCertificateToPortPrototypeMapping.CryptoCertificateToPortPrototypeMapping.portPrototype
   :id: CONSTR_5242
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The reference :ref:`CryptoCertificateToPortPrototypeMapping<ARMetaClass_CryptoCertificateToPortPrototypeMapping>`.\
   `CryptoCertificateToPortPrototypeMapping.portPrototype`_ shall only be used for an
   :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` typed by a
   :ref:`CryptoCertificateInterface<ARMetaClass_CryptoCertificateInterface>`.
   
   .. verify:: <VC Head>
      :id: VC_CONSTR_5242
      
      <Verification criteria text>
   
The application developer uses the *ara::core::InstanceSpecifier* as local identifier in the API call that represents
the path to the modeled :ref:`RPortPrototype<ARMetaClass_RPortPrototype>`. The Integrator maps the
:ref:`RPortPrototype<ARMetaClass_RPortPrototype>` in the deployment model with the
:ref:`CryptoCertificateToPortPrototypeMapping<ARMetaClass_CryptoCertificateToPortPrototypeMapping>` to the concrete
:ref:`CryptoCertificate<ARMetaClass_CryptoCertificate>` that is stored by the Certificate Management Provider. The
information from the deployment model is therefore used to replace the local identifier from the Application Design by
the concrete :ref:`CryptoCertificate<ARMetaClass_CryptoCertificate>`.
