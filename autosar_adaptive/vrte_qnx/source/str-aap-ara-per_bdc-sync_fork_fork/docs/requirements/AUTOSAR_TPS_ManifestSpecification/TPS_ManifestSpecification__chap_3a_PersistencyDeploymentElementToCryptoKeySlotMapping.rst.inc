PersistencyDeploymentElementToCryptoKeySlotMapping
==================================================

.. sw_req:: Semantics of PersistencyDeploymentElementToCryptoKeySlotMapping
   :id: PER_TPS_MANI_03273
   :status: in clarification
   :safety_level: QM
   :securityrelevant: True
   :satisfied_by: SC_PER_ARA_PER

   The meta-class
   :ref:`PersistencyDeploymentElementToCryptoKeySlotMapping<ARMetaClass_PersistencyDeploymentElementToCryptoKeySlotMapping>`
   provides an anchor for the specification of interaction between the Persistency FunctionalCluster and the Crypto
   FunctionalCluster and is used to map a :ref:`PersistencyDeploymentElement<ARMetaClass_PersistencyDeploymentElement>`
   defined in Persistency to a :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>` defined in the Crypto Stack.

   (`RS_MANI_00023`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03273

      <Verification criteria text>


.. _Table__AR_MetaModel_PersistencyDeploymentElementToCryptoKeySlotMapping:

   +------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                                        | **PersistencyDeploymentElementToCryptoKeySlotMapping**\                                                                                                                             |
   |                                                                                                                  | _`ARMetaClass_PersistencyDeploymentElementToCryptoKeySlotMapping`                                                                                                                   |
   +==================================================================================================================+=====================================================================================================================================================================================+
   | **Package**                                                                                                      | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::CryptoDeployment                                                                                                  |
   +------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                                         | This meta-class represents the ability to define a mapping between the PersistencyDeploymentElement and a CryptoKeySlot.                                                            |
   |                                                                                                                  |                                                                                                                                                                                     |
   |                                                                                                                  | **Tags:**                                                                                                                                                                           |
   |                                                                                                                  |                                                                                                                                                                                     |
   |                                                                                                                  | atp.Status=draft                                                                                                                                                                    |
   |                                                                                                                  |                                                                                                                                                                                     |
   |                                                                                                                  | atp.recommendedPackage=FCInteractions                                                                                                                                               |
   +------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                                         | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``                                                                  |
   |                                                                                                                  | MultilanguageReferrable,      ``PackageableElement<ARMetaClass_PackageableElement>``                                                                                                |
   |                                                                                                                  | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                           |
   |                                                                                                                  |                                                                                                                                                                                     |
   |                                                                                                                  | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,                                                                                                                  |
   |                                                                                                                  | :ref:`FunctionalClusterInteractsWithFunctionalClusterMapping<ARMetaClass_FunctionalClusterInteractsWithFunctionalClusterMapping>`,                                                  |
   |                                                                                                                  | ``Identifiable<ARMetaClass_Identifiable>`` MultilanguageReferrable,                                                                                                                 |
   |                                                                                                                  | ``PackageableElement<ARMetaClass_PackageableElement>`` :ref:`Referrable<ARMetaClass_Referrable>`,                                                                                   |
   |                                                                                                                  | ``UploadablePackageElement<ARMetaClass_UploadablePackageElement>``                                                                                                                  |
   +------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------+
   | **Attribute**                                                                                                    | **Type**                                                                      | **Mult.** | **Kind** | **Note**                                                                     |
   +------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------+
   | cryptoKeySlot\ _`PersistencyDeploymentElementToCryptoKeySlotMapping.cryptoKeySlot`                               | :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>`                               | 0..1      | ref      | This reference represents the mapped CryptoKeySlot.                          |
   |                                                                                                                  |                                                                               |           |          |                                                                              |
   |                                                                                                                  |                                                                               |           |          | **Tags:**\ atp.Status=draft                                                  |
   +------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------+
   | keySlotUsage\ _`PersistencyDeploymentElementToCryptoKeySlotMapping.keySlotUsage`                                 | :ref:`CryptoKeySlotUsageEnum<ARMetaClass_CryptoKeySlotUsageEnum>`             | 0..1      | attr     | This attribute defines the role of the keySlot assignment.                   |
   |                                                                                                                  |                                                                               |           |          |                                                                              |
   |                                                                                                                  |                                                                               |           |          | **Tags:**\ atp.Status=draft                                                  |
   +------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------+
   | persistencyDeploymentElement\ _`PersistencyDeploymentElementToCryptoKeySlotMapping.persistencyDeploymentElement` | :ref:`PersistencyDeploymentElement<ARMetaClass_PersistencyDeploymentElement>` | 0..1      | ref      | This reference represents the mapped PersistencyDeployment.                  |
   |                                                                                                                  |                                                                               |           |          |                                                                              |
   |                                                                                                                  |                                                                               |           |          | **Tags:**\ atp.Status=draft                                                  |
   +------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------+
   | verificationHash\ _`PersistencyDeploymentElementToCryptoKeySlotMapping.verificationHash`                         | String                                                                        | 0..1      | attr     | This attribute defines the hash of the storage used in case of verification. |
   |                                                                                                                  |                                                                               |           |          |                                                                              |
   |                                                                                                                  |                                                                               |           |          | **Tags:**\ atp.Status=draft                                                  |
   +------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------+

.. .. _`Mapping of PersistencyDeploymentElement to crypto objects in the crypto stack`:

.. .. figure:: img/AR_Metamodel_DOC_Persistency_DeploymentElementToCryptoKeySlotMapping.png

..    Mapping of PersistencyDeploymentElement to crypto objects in the crypto stack

