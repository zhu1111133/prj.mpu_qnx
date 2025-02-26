PersistencyDeploymentToCryptoKeySlotMapping
===========================================

.. sw_req:: Semantics of PersistencyDeploymentToCryptoKeySlotMapping
   :id: PER_TPS_MANI_03272
   :status: in clarification
   :safety_level: QM
   :securityrelevant: True
   :satisfied_by: SC_PER_ARA_PER

   The meta-class
   :ref:`PersistencyDeploymentToCryptoKeySlotMapping<ARMetaClass_PersistencyDeploymentToCryptoKeySlotMapping>` provides an
   anchor for the specification of interaction between the Persistency FunctionalCluster and the Crypto FunctionalCluster
   and is used to map a :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>` defined in Persistency to a
   :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>` defined in the Crypto Stack.

   (`RS_MANI_00023`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03272

      <Verification criteria text>


.. _Table__AR_MetaModel_PersistencyDeploymentToCryptoKeySlotMapping:

   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                   | **PersistencyDeploymentToCryptoKeySlotMapping**\ _`ARMetaClass_PersistencyDeploymentToCryptoKeySlotMapping`                                                             |
   +=============================================================================================+=========================================================================================================================================================================+
   | **Package**                                                                                 | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::CryptoDeployment                                                                                      |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                    | This meta-class represents the ability to define a mapping between the PersistencyDeployment and a CryptoKeySlot.                                                       |
   |                                                                                             |                                                                                                                                                                         |
   |                                                                                             | **Tags:**                                                                                                                                                               |
   |                                                                                             |                                                                                                                                                                         |
   |                                                                                             | atp.Status=draft                                                                                                                                                        |
   |                                                                                             |                                                                                                                                                                         |
   |                                                                                             | atp.recommendedPackage=FCInteractions                                                                                                                                   |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                    | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``                                                      |
   |                                                                                             | MultilanguageReferrable,      ``PackageableElement<ARMetaClass_PackageableElement>``                                                                                    |
   |                                                                                             | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                               |
   |                                                                                             |                                                                                                                                                                         |
   |                                                                                             | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,                                                                                                      |
   |                                                                                             | :ref:`FunctionalClusterInteractsWithFunctionalClusterMapping<ARMetaClass_FunctionalClusterInteractsWithFunctionalClusterMapping>`,                                      |
   |                                                                                             | ``Identifiable<ARMetaClass_Identifiable>`` MultilanguageReferrable,                                                                                                     |
   |                                                                                             | ``PackageableElement<ARMetaClass_PackageableElement>`` :ref:`Referrable<ARMetaClass_Referrable>`,                                                                       |
   |                                                                                             | ``UploadablePackageElement<ARMetaClass_UploadablePackageElement>``                                                                                                      |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------+
   | **Attribute**                                                                               | **Type**                                                          | **Mult.** | **Kind** | **Note**                                                                     |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------+
   | cryptoKeySlot\ _`PersistencyDeploymentToCryptoKeySlotMapping.cryptoKeySlot`                 | :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>`                   | 0..1      | ref      | This reference represents the mapped CryptoKeySlot.                          |
   |                                                                                             |                                                                   |           |          |                                                                              |
   |                                                                                             |                                                                   |           |          | **Tags:**\ atp.Status=draft                                                  |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------+
   | keySlotUsage\ _`PersistencyDeploymentToCryptoKeySlotMapping.keySlotUsage`                   | :ref:`CryptoKeySlotUsageEnum<ARMetaClass_CryptoKeySlotUsageEnum>` | 0..1      | attr     | This attribute defines the role of the keySlot assignment.                   |
   |                                                                                             |                                                                   |           |          |                                                                              |
   |                                                                                             |                                                                   |           |          | **Tags:**\ atp.Status=draft                                                  |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------+
   | persistencyDeployment\ _`PersistencyDeploymentToCryptoKeySlotMapping.persistencyDeployment` | :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>`   | 1         | ref      | This reference represents the mapped PersistencyDeployment.                  |
   |                                                                                             |                                                                   |           |          |                                                                              |
   |                                                                                             |                                                                   |           |          | **Tags:**\ atp.Status=draft                                                  |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------+
   | verificationHash\ _`PersistencyDeploymentToCryptoKeySlotMapping.verificationHash`           | String                                                            | 0..1      | attr     | This attribute defines the hash of the storage used in case of verification. |
   |                                                                                             |                                                                   |           |          |                                                                              |
   |                                                                                             |                                                                   |           |          | **Tags:**\ atp.Status=draft                                                  |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_CryptoKeySlotUsageEnum:

   +------------------------------------------------------+------------------------------------------------------------------------------------+
   | **Enumeration**                                      | **CryptoKeySlotUsageEnum**\ _`ARMetaClass_CryptoKeySlotUsageEnum`                  |
   +======================================================+====================================================================================+
   | **Package**                                          | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::CryptoDeployment |
   +------------------------------------------------------+------------------------------------------------------------------------------------+
   | **Note**                                             | This enum defines the possible roles of the keySlotUsage.                          |
   |                                                      |                                                                                    |
   |                                                      | **Tags:**\ atp.Status=draft                                                        |
   +------------------------------------------------------+------------------------------------------------------------------------------------+
   | **Literal**                                          | **Description**                                                                    |
   +------------------------------------------------------+------------------------------------------------------------------------------------+
   | encryption\ _`CryptoKeySlotUsageEnum.encryption`     | Key slot usage for encryption                                                      |
   |                                                      |                                                                                    |
   |                                                      | **Tags:**                                                                          |
   |                                                      |                                                                                    |
   |                                                      | atp.EnumerationLiteralIndex=1                                                      |
   |                                                      |                                                                                    |
   |                                                      | atp.Status=draft                                                                   |
   +------------------------------------------------------+------------------------------------------------------------------------------------+
   | verification\ _`CryptoKeySlotUsageEnum.verification` | Key slot usage for verification                                                    |
   |                                                      |                                                                                    |
   |                                                      | **Tags:**                                                                          |
   |                                                      |                                                                                    |
   |                                                      | atp.EnumerationLiteralIndex=0                                                      |
   |                                                      |                                                                                    |
   |                                                      | atp.Status=draft                                                                   |
   +------------------------------------------------------+------------------------------------------------------------------------------------+

.. .. _`Mapping of PersistencyDeployment to crypto objects in the crypto stack`:

.. .. figure:: img/AR_Metamodel_DOC_PersistencyDeploymentToCryptoKeySlotMapping.png

..    Mapping of PersistencyDeployment to crypto objects in the crypto stack

