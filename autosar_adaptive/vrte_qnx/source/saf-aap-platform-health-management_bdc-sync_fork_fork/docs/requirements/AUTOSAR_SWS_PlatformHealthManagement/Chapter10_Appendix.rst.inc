********
Appendix
********


Mentioned Manifest Elements
===========================

For the sake of completeness, this chapter contains a set of class tables representing meta-classes mentioned in the
context of this document but which are not contained directly in the scope of describing specific meta-model semantics.
For further details, please refer chapters corresponding to below mentioned tables in
[`DOC_TPS_2d_ManifestSpecification`_].

Chapter is generated.


.. _Table__AR_MetaModel_AliveSupervision:

   +------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                          | **AliveSupervision**\ _`ARMetaClass_AliveSupervision`                                                                                                                                                     |
   +====================================================================================+===========================================================================================================================================================================================================+
   | **Package**                                                                        | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                                                |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                           | Defines an AliveSupervision for one checkpoint.                                                                                                                                                           |
   |                                                                                    |                                                                                                                                                                                                           |
   |                                                                                    | **Tags:**\ atp.Status=draft                                                                                                                                                                               |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                           | ARObject, Identifiable, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                |
   |                                                                                    |                                                                                                                                                                                                           |
   |                                                                                    | ARObject, Identifiable, MultilanguageReferrable, PhmSupervision, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                      | **Type**                                                        | **Mult.** | **Kind** | **Note**                                                                                                         |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------+
   | aliveReferenceCycle\ _`AliveSupervision.aliveReferenceCycle`                       | TimeValue                                                       | 0..1      | attr     | Time period at which the Alive Supervision mechanism compares the amount of received Alive Indications for the   |
   |                                                                                    |                                                                 |           |          | SupervisionCheckpoint against the expectedAliveIndications.                                                      |
   |                                                                                    |                                                                 |           |          |                                                                                                                  |
   |                                                                                    |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                      |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------+
   | checkpoint\ _`AliveSupervision.checkpoint`                                         | :ref:`SupervisionCheckpoint<ARMetaClass_SupervisionCheckpoint>` | 0..1      | ref      | Reference to a checkpoint in the context of AliveSupervision.                                                    |
   |                                                                                    |                                                                 |           |          |                                                                                                                  |
   |                                                                                    |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                      |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------+
   | expectedAliveIndications\ _`AliveSupervision.expectedAliveIndications`             | PositiveInteger                                                 | 0..1      | attr     | Defines the amount of expected Alive Indications of the SupervisionCheckpoint within the aliveReferenceCycle.    |
   |                                                                                    |                                                                 |           |          |                                                                                                                  |
   |                                                                                    |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                      |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------+
   | failedReferenceCyclesTolerance\ _`AliveSupervision.failedReferenceCyclesTolerance` | PositiveInteger                                                 | 0..1      | attr     | This attribute defines the acceptable amount of aliveReferenceCycles with incorrect/failed AliveSupervision.     |
   |                                                                                    |                                                                 |           |          |                                                                                                                  |
   |                                                                                    |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                      |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------+
   | maxMargin\ _`AliveSupervision.maxMargin`                                           | PositiveInteger                                                 | 0..1      | attr     | Defines the amount of Alive Indications of the SupervisionCheckpoint that are acceptable to be additional to the |
   |                                                                                    |                                                                 |           |          | expectedAliveIndications within the aliveReferenceCycle.                                                         |
   |                                                                                    |                                                                 |           |          |                                                                                                                  |
   |                                                                                    |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                      |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------+
   | minMargin\ _`AliveSupervision.minMargin`                                           | PositiveInteger                                                 | 0..1      | attr     | Defines the amount of Alive Indications of the SupervisionCheckpoint that are acceptable to be missing to the    |
   |                                                                                    |                                                                 |           |          | expectedAliveIndications within the aliveReferenceCycle.                                                         |
   |                                                                                    |                                                                 |           |          |                                                                                                                  |
   |                                                                                    |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                      |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_GlobalSupervision:

   +---------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                     | **GlobalSupervision**\ _`ARMetaClass_GlobalSupervision`                                                                                                      |
   +===============================================================+==============================================================================================================================================================+
   | **Package**                                                   | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                   |
   +---------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                      | This element defines a collection of AliveSupervisions, DeadlineSupervisions, and LogicalSupervisions in order to                                            |
   |                                                               | provide an aggregated supervision state.                                                                                                                     |
   |                                                               |                                                                                                                                                              |
   |                                                               | **Tags:**\ atp.Status=draft                                                                                                                                  |
   +---------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                      | ARObject, Identifiable, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                   |
   +---------------------------------------------------------------+-------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------+
   | **Attribute**                                                 | **Type**                                              | **Mult.** | **Kind** | **Note**                                                                      |
   +---------------------------------------------------------------+-------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------+
   | aliveSupervision\ _`GlobalSupervision.aliveSupervision`       | :ref:`AliveSupervision<ARMetaClass_AliveSupervision>` | \*        | aggr     | Collection of AliveSupervisions in the context of this GlobalSupervision.     |
   |                                                               |                                                       |           |          |                                                                               |
   |                                                               |                                                       |           |          | **Tags:**\ atp.Status=draft                                                   |
   +---------------------------------------------------------------+-------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------+
   | deadlineSupervision\ _`GlobalSupervision.deadlineSupervision` | DeadlineSupervision                                   | \*        | aggr     | Collection of DeadlineSupervisions in the context of this GlobalSupervision.  |
   |                                                               |                                                       |           |          |                                                                               |
   |                                                               |                                                       |           |          | **Tags:**\ atp.Status=draft                                                   |
   +---------------------------------------------------------------+-------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------+
   | logicalSupervision\ _`GlobalSupervision.logicalSupervision`   | LogicalSupervision                                    | \*        | aggr     | Collection of LogicalSupervisions in the context of this GlobalSupervision.   |
   |                                                               |                                                       |           |          |                                                                               |
   |                                                               |                                                       |           |          | **Tags:**\ atp.Status=draft                                                   |
   +---------------------------------------------------------------+-------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------+
   | noSupervision\ _`GlobalSupervision.noSupervision`             | :ref:`NoSupervision<ARMetaClass_NoSupervision>`       | \*        | aggr     | Collection of NoSupervisions in the context of this GlobalSupervision.        |
   |                                                               |                                                       |           |          |                                                                               |
   |                                                               |                                                       |           |          | **Tags:**\ atp.Status=draft                                                   |
   +---------------------------------------------------------------+-------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------+
   | supervisionMode\ _`GlobalSupervision.supervisionMode`         | :ref:`SupervisionMode<ARMetaClass_SupervisionMode>`   | \*        | aggr     | Collection of SupervisionModes in the context of this GlobalSupervision.      |
   |                                                               |                                                       |           |          |                                                                               |
   |                                                               |                                                       |           |          | **Stereotypes:** atpSplitable                                                 |
   |                                                               |                                                       |           |          |                                                                               |
   |                                                               |                                                       |           |          | \ **Tags:**                                                                   |
   |                                                               |                                                       |           |          |                                                                               |
   |                                                               |                                                       |           |          | atp.Splitkey=supervisionMode.shortName                                        |
   |                                                               |                                                       |           |          |                                                                               |
   |                                                               |                                                       |           |          | atp.Status=draft                                                              |
   +---------------------------------------------------------------+-------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------+
   | transition\ _`GlobalSupervision.transition`                   | CheckpointTransition                                  | \*        | aggr     | Collection of CheckpointTransitions in the context of this GlobalSupervision. |
   |                                                               |                                                       |           |          |                                                                               |
   |                                                               |                                                       |           |          | **Tags:**\ atp.Status=draft                                                   |
   +---------------------------------------------------------------+-------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_HealthChannel:

   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                   | **HealthChannel**\ _`ARMetaClass_HealthChannel` (abstract)                                                               |
   +=============================================================+==========================================================================================================================+
   | **Package**                                                 | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                               |
   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                    | This element defines the source of a health channel.                                                                     |
   |                                                             |                                                                                                                          |
   |                                                             | **Tags:**\ atp.Status=draft                                                                                              |
   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                    | ARObject, Identifiable, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                               |
   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                              |                                                                                                                          |
   |                                                             |                                                                                                                          |
   |                                                             | :ref:`HealthChannelExternalStatus<ARMetaClass_HealthChannelExternalStatus>`, HealthChannelSupervision                    |
   +-------------------------------------------------------------+---------------------------------------------------------------+-----------+----------+-----------------------------------+
   | **Attribute**                                               | **Type**                                                      | **Mult.** | **Kind** | **Note**                          |
   +-------------------------------------------------------------+---------------------------------------------------------------+-----------+----------+-----------------------------------+
   | recoveryNotification\ _`HealthChannel.recoveryNotification` | :ref:`RecoveryNotification<ARMetaClass_RecoveryNotification>` | 0..1      | aggr     | Defines the RecoveryNotification. |
   |                                                             |                                                               |           |          |                                   |
   |                                                             |                                                               |           |          | **Tags:**\ atp.Status=draft       |
   +-------------------------------------------------------------+---------------------------------------------------------------+-----------+----------+-----------------------------------+


.. _Table__AR_MetaModel_HealthChannelExternalStatus:

   +---------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                     | **HealthChannelExternalStatus**\ _`ARMetaClass_HealthChannelExternalStatus`                                                                                                                                   |
   +===============================================================+===============================================================================================================================================================================================================+
   | **Package**                                                   | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                                                    |
   +---------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                      | This element defines a health channel representing the status of an external health channel.                                                                                                                  |
   |                                                               |                                                                                                                                                                                                               |
   |                                                               | **Tags:**\ atp.Status=draft                                                                                                                                                                                   |
   +---------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                      | ARObject, Identifiable, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                    |
   |                                                               |                                                                                                                                                                                                               |
   |                                                               | ARObject, :ref:`HealthChannel<ARMetaClass_HealthChannel>`, Identifiable, MultilanguageReferrable,                                                                                                             |
   |                                                               | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                     |
   +---------------------------------------------------------------+-------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                 | **Type**                                                                | **Mult.** | **Kind** | **Note**                                                                                                     |
   +---------------------------------------------------------------+-------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | healthChannel\ _`HealthChannelExternalStatus.healthChannel`   | :ref:`PhmHealthChannelInterface<ARMetaClass_PhmHealthChannelInterface>` | 0..1      | iref     | Refers to the HealthChannel.                                                                                 |
   |                                                               |                                                                         |           |          |                                                                                                              |
   |                                                               |                                                                         |           |          | **Tags:**\ atp.Status=draft                                                                                  |
   |                                                               |                                                                         |           |          |                                                                                                              |
   |                                                               |                                                                         |           |          | \ **InstanceRef implemented by:**\ PhmHealthChannelInExecutableInstanceRef                                   |
   +---------------------------------------------------------------+-------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | notifiedStatus\ _`HealthChannelExternalStatus.notifiedStatus` | HealthChannelExternalReportedStatus                                     | \*        | aggr     | This is a list of statuses which shall trigger the RecoveryNotification of this HealthChannelExternalStatus. |
   |                                                               |                                                                         |           |          |                                                                                                              |
   |                                                               |                                                                         |           |          | **Tags:**\ atp.Status=draft                                                                                  |
   +---------------------------------------------------------------+-------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | process\ _`HealthChannelExternalStatus.process`               | Process                                                                 | 0..1      | ref      | Defines the Process this Health Channel shall be monitored.                                                  |
   |                                                               |                                                                         |           |          |                                                                                                              |
   |                                                               |                                                                         |           |          | **Tags:**\ atp.Status=draft                                                                                  |
   +---------------------------------------------------------------+-------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_ImplementationProps:

   +---------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                             | **ImplementationProps**\ _`ARMetaClass_ImplementationProps` (abstract)                                                                    |
   +=======================================+===========================================================================================================================================+
   | **Package**                           | M2::AUTOSARTemplates::CommonStructure::Implementation                                                                                     |
   +---------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                              | Defines a symbol to be used as (depending on the concrete case) either a complete replacement or a prefix when                            |
   |                                       | generating code artifacts.                                                                                                                |
   +---------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                              | ARObject, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                       |
   +---------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                        | BswSchedulerNamePrefix, ExecutableEntityActivationReason, SectionNamePrefix,                                                              |
   |                                       | :ref:`SymbolProps<ARMetaClass_SymbolProps>`, SymbolicNameProps                                                                            |
   +---------------------------------------+-------------+-----------+----------+------------------------------------------------------------------------------------------------------+
   | **Attribute**                         | **Type**    | **Mult.** | **Kind** | **Note**                                                                                             |
   +---------------------------------------+-------------+-----------+----------+------------------------------------------------------------------------------------------------------+
   | symbol\ _`ImplementationProps.symbol` | CIdentifier | 0..1      | attr     | The symbol to be used as (depending on the concrete case) either a complete replacement or a prefix. |
   +---------------------------------------+-------------+-----------+----------+------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_NoSupervision:

   +-----------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                             | **NoSupervision**\ _`ARMetaClass_NoSupervision`                                                                                   |
   +=======================================================================+===================================================================================================================================+
   | **Package**                                                           | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                        |
   +-----------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                              | Defines explicitly that NO supervision shall be applied for a specific Supervised Entity instance.                                |
   |                                                                       |                                                                                                                                   |
   |                                                                       | **Tags:**\ atp.Status=draft                                                                                                       |
   +-----------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                              | ARObject, Identifiable, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                        |
   |                                                                       |                                                                                                                                   |
   |                                                                       | ARObject, Identifiable, MultilanguageReferrable, PhmSupervision, :ref:`Referrable<ARMetaClass_Referrable>`                        |
   +-----------------------------------------------------------------------+----------------+-----------+----------+-------------------------------------------------------------------------------------------+
   | **Attribute**                                                         | **Type**       | **Mult.** | **Kind** | **Note**                                                                                  |
   +-----------------------------------------------------------------------+----------------+-----------+----------+-------------------------------------------------------------------------------------------+
   | process\ _`NoSupervision.process`                                     | Process        | 0..1      | ref      | Reference to the Process this NoSupervision applies to.                                   |
   |                                                                       |                |           |          |                                                                                           |
   |                                                                       |                |           |          | **Tags:**\ atp.Status=draft                                                               |
   +-----------------------------------------------------------------------+----------------+-----------+----------+-------------------------------------------------------------------------------------------+
   | targetPhmSupervisedEntity\ _`NoSupervision.targetPhmSupervisedEntity` | RPortPrototype | 0..1      | iref     | Instance reference to the RPortPrototype which represents the Supervised Entity instance. |
   |                                                                       |                |           |          |                                                                                           |
   |                                                                       |                |           |          | **Tags:**\ atp.Status=draft                                                               |
   |                                                                       |                |           |          |                                                                                           |
   |                                                                       |                |           |          | \ **InstanceRef implemented by:**\ RPortPrototypeInExecutableInstanceRef                  |
   +-----------------------------------------------------------------------+----------------+-----------+----------+-------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_PhmCheckpoint:

   +---------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                   | **PhmCheckpoint**\ _`ARMetaClass_PhmCheckpoint`                                                                                           |
   +=============================================+===========================================================================================================================================+
   | **Package**                                 | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                  |
   +---------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                    | This meta-class provides the ability to implement a checkpoint for interaction with the Platform Health Management                        |
   |                                             | Supervised Entity.                                                                                                                        |
   |                                             |                                                                                                                                           |
   |                                             | **Tags:**\ atp.Status=draft                                                                                                               |
   +---------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                    | ARObject, AtpFeature, Identifiable, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                    |
   +---------------------------------------------+-----------------+-----------+----------+--------------------------------------------------------------------------------------------------+
   | **Attribute**                               | **Type**        | **Mult.** | **Kind** | **Note**                                                                                         |
   +---------------------------------------------+-----------------+-----------+----------+--------------------------------------------------------------------------------------------------+
   | checkpointId\ _`PhmCheckpoint.checkpointId` | PositiveInteger | 1         | attr     | Defines the numeric value which is used to indicate the reporting of this Checkpoint to the Phm. |
   |                                             |                 |           |          |                                                                                                  |
   |                                             |                 |           |          | **Tags:**\ atp.Status=draft                                                                      |
   +---------------------------------------------+-----------------+-----------+----------+--------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_PhmHealthChannelInterface:

   +---------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                   | **PhmHealthChannelInterface**\ _`ARMetaClass_PhmHealthChannelInterface`                                                                                                    |
   +=============================================+============================================================================================================================================================================+
   | **Package**                                 | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                   |
   +---------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                    | This meta-class provides the ability to implement a PortInterface for interaction with the Platform Health Management                                                      |
   |                                             | Health Channel.                                                                                                                                                            |
   |                                             |                                                                                                                                                                            |
   |                                             | **Tags:**                                                                                                                                                                  |
   |                                             |                                                                                                                                                                            |
   |                                             | atp.Status=draft                                                                                                                                                           |
   |                                             |                                                                                                                                                                            |
   |                                             | atp.recommendedPackage=PlatformHealthManagementInterfaces                                                                                                                  |
   +---------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                    | ARElement, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType, CollectableElement, Identifiable,                                                             |
   |                                             | MultilanguageReferrable, PackageableElement, :ref:`PortInterface<ARMetaClass_PortInterface>`,                                                                              |
   |                                             | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                  |
   |                                             |                                                                                                                                                                            |
   |                                             | ARElement, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType, CollectableElement, Identifiable,                                                             |
   |                                             | MultilanguageReferrable, PackageableElement, PlatformHealthManagementInterface,                                                                                            |
   |                                             | :ref:`PortInterface<ARMetaClass_PortInterface>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                 |
   +---------------------------------------------+-------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------+
   | **Attribute**                               | **Type**                                                          | **Mult.** | **Kind** | **Note**                                                                        |
   +---------------------------------------------+-------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------+
   | status\ _`PhmHealthChannelInterface.status` | :ref:`PhmHealthChannelStatus<ARMetaClass_PhmHealthChannelStatus>` | \*        | aggr     | Defines the possible set of status information available to the health channel. |
   |                                             |                                                                   |           |          |                                                                                 |
   |                                             |                                                                   |           |          | **Tags:**\ atp.Status=draft                                                     |
   +---------------------------------------------+-------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_PhmHealthChannelStatus:

   +--------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                            | **PhmHealthChannelStatus**\ _`ARMetaClass_PhmHealthChannelStatus`                                                                                                |
   +======================================================================================+==================================================================================================================================================================+
   | **Package**                                                                          | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                         |
   +--------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                             | The PhmHealthChannelStatus specifies one possible status of the health channel.                                                                                  |
   |                                                                                      |                                                                                                                                                                  |
   |                                                                                      | **Tags:**\ atp.Status=draft                                                                                                                                      |
   +--------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                             | ARObject, AtpFeature, Identifiable, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                           |
   +--------------------------------------------------------------------------------------+-----------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                        | **Type**        | **Mult.** | **Kind** | **Note**                                                                                                                |
   +--------------------------------------------------------------------------------------+-----------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | statusId\ _`PhmHealthChannelStatus.statusId`                                         | PositiveInteger | 0..1      | attr     | Defines the numeric value which is used to indicate the indication of this status the Phm.                              |
   |                                                                                      |                 |           |          |                                                                                                                         |
   |                                                                                      |                 |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +--------------------------------------------------------------------------------------+-----------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | triggersRecoveryNotification\ _`PhmHealthChannelStatus.triggersRecoveryNotification` | Boolean         | 0..1      | attr     | Defines whether this PhmHealthChannelStatus shall cause the Phm to trigger the Health Channel recovery notification.    |
   |                                                                                      |                 |           |          |                                                                                                                         |
   |                                                                                      |                 |           |          | True: Indicates unhealthy state. Phm to trigger the Health Channel recovery notification when the Health channel status |
   |                                                                                      |                 |           |          | changes to this state.                                                                                                  |
   |                                                                                      |                 |           |          |                                                                                                                         |
   |                                                                                      |                 |           |          | False: Indicates healthy state. Phm not to trigger the Health Channel recovery notification when the Health channel     |
   |                                                                                      |                 |           |          | status changes to this state.                                                                                           |
   |                                                                                      |                 |           |          |                                                                                                                         |
   |                                                                                      |                 |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +--------------------------------------------------------------------------------------+-----------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_PhmSupervisedEntityInterface:

   +--------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                              | **PhmSupervisedEntityInterface**\ _`ARMetaClass_PhmSupervisedEntityInterface`                                                                            |
   +========================================================+==========================================================================================================================================================+
   | **Package**                                            | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                 |
   +--------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                               | This meta-class provides the ability to implement a PortInterface for interaction with the Platform Health Management                                    |
   |                                                        | Supervised Entity.                                                                                                                                       |
   |                                                        |                                                                                                                                                          |
   |                                                        | **Tags:**                                                                                                                                                |
   |                                                        |                                                                                                                                                          |
   |                                                        | atp.Status=draft                                                                                                                                         |
   |                                                        |                                                                                                                                                          |
   |                                                        | atp.recommendedPackage=PlatformHealthManagementInterfaces                                                                                                |
   +--------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                               | ARElement, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType, CollectableElement, Identifiable,                                           |
   |                                                        | MultilanguageReferrable, PackageableElement, :ref:`PortInterface<ARMetaClass_PortInterface>`,                                                            |
   |                                                        | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                |
   |                                                        |                                                                                                                                                          |
   |                                                        | ARElement, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType, CollectableElement, Identifiable,                                           |
   |                                                        | MultilanguageReferrable, PackageableElement, PlatformHealthManagementInterface,                                                                          |
   |                                                        | :ref:`PortInterface<ARMetaClass_PortInterface>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                               |
   +--------------------------------------------------------+-------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------+
   | **Attribute**                                          | **Type**                                        | **Mult.** | **Kind** | **Note**                                                                        |
   +--------------------------------------------------------+-------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------+
   | checkpoint\ _`PhmSupervisedEntityInterface.checkpoint` | :ref:`PhmCheckpoint<ARMetaClass_PhmCheckpoint>` | \*        | aggr     | Defines the set of checkpoints which can be reported on this supervised entity. |
   |                                                        |                                                 |           |          |                                                                                 |
   |                                                        |                                                 |           |          | **Tags:**\ atp.Status=draft                                                     |
   +--------------------------------------------------------+-------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_PortInterface:

   +-------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                       | **PortInterface**\ _`ARMetaClass_PortInterface` (abstract)                                                                                                                                |
   +=================================================+===========================================================================================================================================================================================+
   | **Package**                                     | M2::AUTOSARTemplates::SWComponentTemplate::PortInterface                                                                                                                                  |
   +-------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                        | Abstract base class for an interface that is either provided or required by a port of a software component.                                                                               |
   +-------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                        | ARElement, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType, CollectableElement, Identifiable,                                                                            |
   |                                                 | MultilanguageReferrable, PackageableElement, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                    |
   +-------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                  | ApplicationInterface, ClientServerInterface, DataInterface, ModeSwitchInterface, TriggerInterface                                                                                         |
   |                                                 |                                                                                                                                                                                           |
   |                                                 | AbstractRawDataStreamInterface, AbstractSynchronizedTimeBaseInterface, ClientServerInterface, CryptoInterface,                                                                            |
   |                                                 | DataInterface, DiagnosticPortInterface, LogAndTraceInterface, ModeSwitchInterface, PersistencyInterface,                                                                                  |
   |                                                 | PlatformHealthManagementInterface, SecurityEventReportInterface, ServiceInterface, TriggerInterface                                                                                       |
   +-------------------------------------------------+---------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                   | **Type**                                    | **Mult.** | **Kind** | **Note**                                                                                                             |
   +-------------------------------------------------+---------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | namespace\ _`PortInterface.namespace` (ordered) | :ref:`SymbolProps<ARMetaClass_SymbolProps>` | \*        | aggr     | This represents the SymbolProps used for the definition of a hierarchical namespace applicable for the generation of |
   |                                                 |                                             |           |          | code artifacts out of the definition of a ServiceInterface.                                                          |
   |                                                 |                                             |           |          |                                                                                                                      |
   |                                                 |                                             |           |          | **Stereotypes:** atpSplitable                                                                                        |
   |                                                 |                                             |           |          |                                                                                                                      |
   |                                                 |                                             |           |          | \ **Tags:**                                                                                                          |
   |                                                 |                                             |           |          |                                                                                                                      |
   |                                                 |                                             |           |          | atp.Splitkey=namespace.shortName                                                                                     |
   |                                                 |                                             |           |          |                                                                                                                      |
   |                                                 |                                             |           |          | atp.Status=draft                                                                                                     |
   +-------------------------------------------------+---------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | --                                              | --                                          | --        | --       | --                                                                                                                   |
   +-------------------------------------------------+---------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_ProcessExecutionError:

   +---------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                               | **ProcessExecutionError**\ _`ARMetaClass_ProcessExecutionError`                                                                                                 |
   +=========================================================+=================================================================================================================================================================+
   | **Package**                                             | M2::AUTOSARTemplates::AdaptivePlatform::ExecutionManifest                                                                                                       |
   +---------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                | This meta-class has the ability to describe the value of a execution error along with a documentation of its semantics.                                         |
   |                                                         |                                                                                                                                                                 |
   |                                                         | **Tags:**                                                                                                                                                       |
   |                                                         |                                                                                                                                                                 |
   |                                                         | atp.Status=draft                                                                                                                                                |
   |                                                         |                                                                                                                                                                 |
   |                                                         | atp.recommendedPackage=ProcessExecutionErrors                                                                                                                   |
   +---------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                | ARElement, ARObject, CollectableElement, Identifiable, MultilanguageReferrable, PackageableElement,                                                             |
   |                                                         | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                       |
   |                                                         |                                                                                                                                                                 |
   |                                                         | ARElement, ARObject, CollectableElement, Identifiable, MultilanguageReferrable, PackageableElement,                                                             |
   |                                                         | :ref:`Referrable<ARMetaClass_Referrable>`, UploadablePackageElement                                                                                             |
   +---------------------------------------------------------+-----------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                           | **Type**        | **Mult.** | **Kind** | **Note**                                                                                                               |
   +---------------------------------------------------------+-----------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | executionError\ _`ProcessExecutionError.executionError` | PositiveInteger | 0..1      | attr     | This attribute defines the numeric value which Execution Management and Platform Health Management reports to State    |
   |                                                         |                 |           |          | Management if the Process terminates unexpectedly or violates its supervision. It shall give further error information |
   |                                                         |                 |           |          | for error recovery.                                                                                                    |
   |                                                         |                 |           |          |                                                                                                                        |
   |                                                         |                 |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +---------------------------------------------------------+-----------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_RecoveryNotification:

   +----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                        | **RecoveryNotification**\ _`ARMetaClass_RecoveryNotification`                                                                                           |
   +==================================================================================+=========================================================================================================================================================+
   | **Package**                                                                      | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                              |
   +----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                         | This meta-class represents a PHM action that can trigger a recovery operation inside a piece of StateManagement                                         |
   |                                                                                  | software.                                                                                                                                               |
   |                                                                                  |                                                                                                                                                         |
   |                                                                                  | **Tags:**\ atp.Status=draft                                                                                                                             |
   +----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                         | ARObject, Identifiable, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +----------------------------------------------------------------------------------+-----------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                    | **Type**  | **Mult.** | **Kind** | **Note**                                                                                                             |
   +----------------------------------------------------------------------------------+-----------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | recoveryNotificationTimeout\ _`RecoveryNotification.recoveryNotificationTimeout` | TimeValue | 0..1      | attr     | The maximum acceptable amount of time (in seconds), Platform Health Management waits for an acknowledgement by State |
   |                                                                                  |           |           |          | Management after sending the notification.                                                                           |
   |                                                                                  |           |           |          |                                                                                                                      |
   |                                                                                  |           |           |          | **Tags:**\ atp.Status=draft                                                                                          |
   +----------------------------------------------------------------------------------+-----------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_RecoveryNotificationToPPortPrototypeMapping:

   +-------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                 | **RecoveryNotificationToPPortPrototypeMapping**\ _`ARMetaClass_RecoveryNotificationToPPortPrototypeMapping`                                                                                                    |
   +===========================================================================================+================================================================================================================================================================================================================+
   | **Package**                                                                               | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                                                     |
   +-------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                  | This meta-class represents the ability to associate a RecoveryNotification to a PPortPrototype while also being able to                                                                                        |
   |                                                                                           | identify the respective Process in which the actual recovery executes.                                                                                                                                         |
   |                                                                                           |                                                                                                                                                                                                                |
   |                                                                                           | **Tags:**                                                                                                                                                                                                      |
   |                                                                                           |                                                                                                                                                                                                                |
   |                                                                                           | atp.Status=draft                                                                                                                                                                                               |
   |                                                                                           |                                                                                                                                                                                                                |
   |                                                                                           | atp.recommendedPackage=RecoveryNotificationMappings                                                                                                                                                            |
   +-------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                  | ARElement, ARObject, CollectableElement, Identifiable, MultilanguageReferrable, PackageableElement,                                                                                                            |
   |                                                                                           | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                      |
   |                                                                                           |                                                                                                                                                                                                                |
   |                                                                                           | ARElement, ARObject, CollectableElement, Identifiable, MultilanguageReferrable, PackageableElement,                                                                                                            |
   |                                                                                           | :ref:`Referrable<ARMetaClass_Referrable>`, UploadablePackageElement                                                                                                                                            |
   +-------------------------------------------------------------------------------------------+---------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                             | **Type**                                                      | **Mult.** | **Kind** | **Note**                                                                                                                |
   +-------------------------------------------------------------------------------------------+---------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | process\ _`RecoveryNotificationToPPortPrototypeMapping.process`                           | Process                                                       | 0..1      | ref      | Reference to the process which represents the State Management instance that the recovery notification shall be applied |
   |                                                                                           |                                                               |           |          | to.                                                                                                                     |
   |                                                                                           |                                                               |           |          |                                                                                                                         |
   |                                                                                           |                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +-------------------------------------------------------------------------------------------+---------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | recoveryAction\ _`RecoveryNotificationToPPortPrototypeMapping.recoveryAction`             | PPortPrototype                                                | 0..1      | iref     | This reference identifies the PortPrototype to be addressed as part of a PHM recovery.                                  |
   |                                                                                           |                                                               |           |          |                                                                                                                         |
   |                                                                                           |                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   |                                                                                           |                                                               |           |          |                                                                                                                         |
   |                                                                                           |                                                               |           |          | \ **InstanceRef implemented by:**\ PPortPrototypeInExecutableInstanceRef                                                |
   +-------------------------------------------------------------------------------------------+---------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | recoveryNotification\ _`RecoveryNotificationToPPortPrototypeMapping.recoveryNotification` | :ref:`RecoveryNotification<ARMetaClass_RecoveryNotification>` | 0..1      | ref      | This reference identifies the applicable RecoveryNotification to be mapped.                                             |
   |                                                                                           |                                                               |           |          |                                                                                                                         |
   |                                                                                           |                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +-------------------------------------------------------------------------------------------+---------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_Referrable:

   +----------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                          | **Referrable**\ _`ARMetaClass_Referrable` (abstract)                                                                                                            |
   +====================================================+=================================================================================================================================================================+
   | **Package**                                        | M2::AUTOSARTemplates::GenericStructure::GeneralTemplateClasses::Identifiable                                                                                    |
   +----------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                           | Instances of this class can be referred to by their identifier (while adhering to namespace borders).                                                           |
   +----------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                           | ARObject                                                                                                                                                        |
   +----------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                     | AtpDefinition, BswDistinguishedPartition, BswModuleCallPoint, BswModuleClientServerEntry, BswVariableAccess,                                                    |
   |                                                    | CouplingPortTrafficClassAssignment, DiagnosticEnvModeElement, EthernetPriorityRegeneration, ExclusiveAreaNestingOrder,                                          |
   |                                                    | HwDescriptionEntity, :ref:`ImplementationProps<ARMetaClass_ImplementationProps>`, ModeTransition,                                                               |
   |                                                    | MultilanguageReferrable, PncMappingIdent, SingleLanguageReferrable, SoConIPduIdentifier, SocketConnectionBundle,                                                |
   |                                                    | TimeSyncServerConfiguration, TpConnectionIdent                                                                                                                  |
   |                                                    |                                                                                                                                                                 |
   |                                                    | AtpDefinition, BswDistinguishedPartition, BswModuleCallPoint, BswModuleClientServerEntry, BswVariableAccess,                                                    |
   |                                                    | CouplingPortTrafficClassAssignment, CppImplementationDataTypeContextTarget, DiagnosticEnvModeElement,                                                           |
   |                                                    | EthernetPriorityRegeneration, ExclusiveAreaNestingOrder, HwDescriptionEntity,                                                                                   |
   |                                                    | :ref:`ImplementationProps<ARMetaClass_ImplementationProps>`, ModeTransition, MultilanguageReferrable, NmNetworkHandle,                                          |
   |                                                    | PncMappingIdent, SingleLanguageReferrable, SoConIPduIdentifier, SocketConnectionBundle, SomeipRequiredEventGroup,                                               |
   |                                                    | TimeSyncServerConfiguration, TpConnectionIdent                                                                                                                  |
   +----------------------------------------------------+-------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                      | **Type**          | **Mult.** | **Kind** | **Note**                                                                                                             |
   +----------------------------------------------------+-------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | shortName\ _`Referrable.shortName`                 | Identifier        | 1         | attr     | This specifies an identifying shortName for the object. It needs to be unique within its context and is intended for |
   |                                                    |                   |           |          | humans but even more for technical reference.                                                                        |
   |                                                    |                   |           |          |                                                                                                                      |
   |                                                    |                   |           |          | **Stereotypes:** atpIdentityContributor                                                                              |
   |                                                    |                   |           |          |                                                                                                                      |
   |                                                    |                   |           |          | \ **Tags:**                                                                                                          |
   |                                                    |                   |           |          |                                                                                                                      |
   |                                                    |                   |           |          | xml.enforceMinMultiplicity=true                                                                                      |
   |                                                    |                   |           |          |                                                                                                                      |
   |                                                    |                   |           |          | xml.sequenceOffset=-100                                                                                              |
   +----------------------------------------------------+-------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | shortNameFragment\ _`Referrable.shortNameFragment` | ShortNameFragment | \*        | aggr     | This specifies how the Referrable.shortName is composed of several shortNameFragments.                               |
   |                                                    |                   |           |          |                                                                                                                      |
   |                                                    |                   |           |          | **Tags:**\ xml.sequenceOffset=-90                                                                                    |
   +----------------------------------------------------+-------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_StartupConfig:

   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                   | **StartupConfig**\ _`ARMetaClass_StartupConfig`                                                                                                                                                              |
   +=============================================================+==============================================================================================================================================================================================================+
   | **Package**                                                 | M2::AUTOSARTemplates::AdaptivePlatform::ExecutionManifest                                                                                                                                                    |
   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                    | This meta-class represents a reusable startup configuration for processes..                                                                                                                                  |
   |                                                             |                                                                                                                                                                                                              |
   |                                                             | **Tags:**                                                                                                                                                                                                    |
   |                                                             |                                                                                                                                                                                                              |
   |                                                             | atp.Status=draft                                                                                                                                                                                             |
   |                                                             |                                                                                                                                                                                                              |
   |                                                             | atp.recommendedPackage=StartupConfigs                                                                                                                                                                        |
   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                    | ARElement, ARObject, CollectableElement, Identifiable, MultilanguageReferrable, PackageableElement,                                                                                                          |
   |                                                             | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                    |
   +-------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                               | **Type**                                                        | **Mult.** | **Kind** | **Note**                                                                                                            |
   +-------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | environmentVariable\ _`StartupConfig.environmentVariable`   | TagWithOptionalValue                                            | \*        | aggr     | This aggregation represents the collection of environment variables that shall be added to the respective Process's |
   |                                                             |                                                                 |           |          | environment prior to launch.                                                                                        |
   |                                                             |                                                                 |           |          |                                                                                                                     |
   |                                                             |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                         |
   +-------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | executionError\ _`StartupConfig.executionError`             | :ref:`ProcessExecutionError<ARMetaClass_ProcessExecutionError>` | 0..1      | ref      | this reference is used to identify the applicable execution error                                                   |
   |                                                             |                                                                 |           |          |                                                                                                                     |
   |                                                             |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                         |
   +-------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | processArgument\ _`StartupConfig.processArgument` (ordered) | ProcessArgument                                                 | \*        | aggr     | This aggregation represents the collection of command-line arguments applicable to the enclosing StartupConfig.     |
   |                                                             |                                                                 |           |          |                                                                                                                     |
   |                                                             |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                         |
   +-------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | schedulingPolicy\ _`StartupConfig.schedulingPolicy`         | String                                                          | 0..1      | attr     | This attribute represents the ability to define the scheduling policy for the initial thread of the application.    |
   |                                                             |                                                                 |           |          |                                                                                                                     |
   |                                                             |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                         |
   +-------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | schedulingPriority\ _`StartupConfig.schedulingPriority`     | Integer                                                         | 0..1      | attr     | This is the scheduling priority requested by the application itself.                                                |
   |                                                             |                                                                 |           |          |                                                                                                                     |
   |                                                             |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                         |
   +-------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | terminationBehavior\ _`StartupConfig.terminationBehavior`   | TerminationBehaviorEnum                                         | 0..1      | attr     | This attribute defines the termination behavior of the Process.                                                     |
   |                                                             |                                                                 |           |          |                                                                                                                     |
   |                                                             |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                         |
   +-------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | timeout\ _`StartupConfig.timeout`                           | EnterExitTimeout                                                | 0..1      | aggr     | This aggregation can be used to specify the timeouts for launching and terminating the process depending on the     |
   |                                                             |                                                                 |           |          | StartupConfig.                                                                                                      |
   |                                                             |                                                                 |           |          |                                                                                                                     |
   |                                                             |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                         |
   +-------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_SupervisionCheckpoint:

   +-------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                             | **SupervisionCheckpoint**\ _`ARMetaClass_SupervisionCheckpoint`                                                                                                                      |
   +=======================================================+======================================================================================================================================================================================+
   | **Package**                                           | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                           |
   +-------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                              | This element contains an instance reference to a RPortPrototype representing a checkpoint for Platform Health                                                                        |
   |                                                       | Management.                                                                                                                                                                          |
   |                                                       |                                                                                                                                                                                      |
   |                                                       | **Tags:**\ atp.Status=draft                                                                                                                                                          |
   +-------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                              | ARObject, Identifiable, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                           |
   +-------------------------------------------------------+-------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                         | **Type**                                        | **Mult.** | **Kind** | **Note**                                                                                                    |
   +-------------------------------------------------------+-------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------+
   | checkpointId\ _`SupervisionCheckpoint.checkpointId`   | PositiveInteger                                 | 0..1      | attr     | Defines the numeric value which is used to identify the reporting of this SupervisionCheckpoint to the Phm. |
   |                                                       |                                                 |           |          |                                                                                                             |
   |                                                       |                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                 |
   +-------------------------------------------------------+-------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------+
   | phmCheckpoint\ _`SupervisionCheckpoint.phmCheckpoint` | :ref:`PhmCheckpoint<ARMetaClass_PhmCheckpoint>` | 0..1      | iref     | Instance reference to the PhmCheckpoint defined in the context of a PortInterface.                          |
   |                                                       |                                                 |           |          |                                                                                                             |
   |                                                       |                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                 |
   |                                                       |                                                 |           |          |                                                                                                             |
   |                                                       |                                                 |           |          | \ **InstanceRef implemented by:**\ PhmCheckpointInExecutableInstanceRef                                     |
   +-------------------------------------------------------+-------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------+
   | process\ _`SupervisionCheckpoint.process`             | Process                                         | 0..1      | ref      | Reference to the Process this checkoint shall be monitored.                                                 |
   |                                                       |                                                 |           |          |                                                                                                             |
   |                                                       |                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                 |
   +-------------------------------------------------------+-------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_SupervisionMode:

   +-----------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                   | **SupervisionMode**\ _`ARMetaClass_SupervisionMode`                                                                                                                     |
   +=============================================================================+=========================================================================================================================================================================+
   | **Package**                                                                 | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                              |
   +-----------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                    | This element defines a SupervisionMode.                                                                                                                                 |
   |                                                                             |                                                                                                                                                                         |
   |                                                                             | **Tags:**\ atp.Status=draft                                                                                                                                             |
   +-----------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                    | ARObject, Identifiable, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                              |
   +-----------------------------------------------------------------------------+--------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                               | **Type**                 | **Mult.** | **Kind** | **Note**                                                                                                              |
   +-----------------------------------------------------------------------------+--------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | activeSupervision\ _`SupervisionMode.activeSupervision`                     | PhmSupervision           | \*        | ref      | The reference defines which PhmSupervisions shall be active in this specific SupervisionMode.                         |
   |                                                                             |                          |           |          |                                                                                                                       |
   |                                                                             |                          |           |          | **Tags:**\ atp.Status=draft                                                                                           |
   +-----------------------------------------------------------------------------+--------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | expiredSupervisionTolerance\ _`SupervisionMode.expiredSupervisionTolerance` | TimeValue                | 0..1      | attr     | Defines in this SupervisionMode the acceptable amount of time with EXPIRED supervision status of the enclosing        |
   |                                                                             |                          |           |          | GlobalSupervision before it is considered STOPPED.                                                                    |
   |                                                                             |                          |           |          |                                                                                                                       |
   |                                                                             |                          |           |          | **Tags:**\ atp.Status=draft                                                                                           |
   +-----------------------------------------------------------------------------+--------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | modeCondition\ _`SupervisionMode.modeCondition`                             | SupervisionModeCondition | 0..1      | ref      | Reference to SupervisionModeCondition (Condition under which the configuration made under this SupervisionMode are to |
   |                                                                             |                          |           |          | be applied).                                                                                                          |
   |                                                                             |                          |           |          |                                                                                                                       |
   |                                                                             |                          |           |          | **Tags:**\ atp.Status=draft                                                                                           |
   +-----------------------------------------------------------------------------+--------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_SwComponentType:

   +-----------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                             | **SwComponentType**\ _`ARMetaClass_SwComponentType` (abstract)                                                                                                        |
   +=======================================================================+=======================================================================================================================================================================+
   | **Package**                                                           | M2::AUTOSARTemplates::SWComponentTemplate::Components                                                                                                                 |
   +-----------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                              | Base class for AUTOSAR software components.                                                                                                                           |
   +-----------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                              | ARElement, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType, CollectableElement, Identifiable,                                                        |
   |                                                                       | MultilanguageReferrable, PackageableElement, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                |
   +-----------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                                        | AtomicSwComponentType, CompositionSwComponentType, ParameterSwComponentType                                                                                           |
   |                                                                       |                                                                                                                                                                       |
   |                                                                       | AdaptiveApplicationSwComponentType, AtomicSwComponentType, CompositionSwComponentType, ParameterSwComponentType                                                       |
   +-----------------------------------------------------------------------+--------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                         | **Type**                 | **Mult.** | **Kind** | **Note**                                                                                                            |
   +-----------------------------------------------------------------------+--------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | port\ _`SwComponentType.port`                                         | PortPrototype            | \*        | aggr     | The PortPrototypes through which this SwComponentType can communicate.                                              |
   |                                                                       |                          |           |          |                                                                                                                     |
   |                                                                       |                          |           |          | The aggregation of PortPrototype is subject to variability with the purpose to support the conditional existence of |
   |                                                                       |                          |           |          | PortPrototypes.                                                                                                     |
   |                                                                       |                          |           |          |                                                                                                                     |
   |                                                                       |                          |           |          | **Stereotypes:** atpSplitable; atpVariation                                                                         |
   |                                                                       |                          |           |          |                                                                                                                     |
   |                                                                       |                          |           |          | \ **Tags:**                                                                                                         |
   |                                                                       |                          |           |          |                                                                                                                     |
   |                                                                       |                          |           |          | atp.Splitkey=port.shortName, port.variationPoint.shortLabel                                                         |
   |                                                                       |                          |           |          |                                                                                                                     |
   |                                                                       |                          |           |          | vh.latestBindingTime=preCompileTime                                                                                 |
   +-----------------------------------------------------------------------+--------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | portGroup\ _`SwComponentType.portGroup`                               | PortGroup                | \*        | aggr     | A port group being part of this component.                                                                          |
   |                                                                       |                          |           |          |                                                                                                                     |
   |                                                                       |                          |           |          | **Stereotypes:** atpVariation                                                                                       |
   |                                                                       |                          |           |          |                                                                                                                     |
   |                                                                       |                          |           |          | \ **Tags:**\ vh.latestBindingTime=preCompileTime                                                                    |
   +-----------------------------------------------------------------------+--------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | swComponentDocumentation\ _`SwComponentType.swComponentDocumentation` | SwComponentDocumentation | 0..1      | aggr     | This adds a documentation to the SwComponentType.                                                                   |
   |                                                                       |                          |           |          |                                                                                                                     |
   |                                                                       |                          |           |          | **Stereotypes:** atpSplitable; atpVariation                                                                         |
   |                                                                       |                          |           |          |                                                                                                                     |
   |                                                                       |                          |           |          | \ **Tags:**                                                                                                         |
   |                                                                       |                          |           |          |                                                                                                                     |
   |                                                                       |                          |           |          | atp.Splitkey=swComponentDocumentation, swComponentDocumentation.variationPoint.shortLabel                           |
   |                                                                       |                          |           |          |                                                                                                                     |
   |                                                                       |                          |           |          | vh.latestBindingTime=preCompileTime                                                                                 |
   |                                                                       |                          |           |          |                                                                                                                     |
   |                                                                       |                          |           |          | xml.sequenceOffset=-10                                                                                              |
   +-----------------------------------------------------------------------+--------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_SymbolProps:

   +---------------+------------------------------------------------------------------------------------------------------------------------+
   | **Class**     | **SymbolProps**\ _`ARMetaClass_SymbolProps`                                                                            |
   +===============+========================================================================================================================+
   | **Package**   | M2::AUTOSARTemplates::SWComponentTemplate::Components                                                                  |
   +---------------+------------------------------------------------------------------------------------------------------------------------+
   | **Note**      | This meta-class represents the ability to contribute a part of a namespace.                                            |
   |               |                                                                                                                        |
   |               | If applied to Classic Platform: This meta-class represents the ability to attach with the symbol attribute a symbolic  |
   |               | name that is conform to C language requirements to another meta-class, e.g. AtomicSwComponentType, that is a potential |
   |               | subject to a name clash on the level of RTE source code.                                                               |
   |               |                                                                                                                        |
   |               | If applied to Adaptive Platform: This meta-class represents the ability to contribute a part of a namespace.           |
   +---------------+------------------------------------------------------------------------------------------------------------------------+
   | **Base**      | ARObject, :ref:`ImplementationProps<ARMetaClass_ImplementationProps>`, :ref:`Referrable<ARMetaClass_Referrable>`       |
   +---------------+--------------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute** | **Type**                                                                             | **Mult.** | **Kind** | **Note** |
   +---------------+--------------------------------------------------------------------------------------+-----------+----------+----------+
   | --            | --                                                                                   | --        | --       | --       |
   +---------------+--------------------------------------------------------------------------------------+-----------+----------+----------+


Interfaces to other Functional Clusters (informative)
=====================================================


Overview
--------

AUTOSAR decided not to standardize interfaces which are exclusively used between Functional Clusters (on platform-level
only), to allow efficient implementations, which might depend e.g. on the used Operating System.

This chapter provides informative guidelines how the interaction between Functional Clusters looks like, by clustering
the relevant requirements of this document to describe Inter-Functional Cluster (IFC) interfaces. In addition, the
standardized public interfaces which are accessible by user space applications (see chapters `API specification`_ and
`Service Interfaces`_\ ) can also be used for interaction between Functional Clusters.

The goal is to provide a clear understanding of Functional Cluster boundaries and interaction, without specifying
syntactical details. This ensures compatibility between documents specifying different Functional Clusters and supports
parallel implementation of different Functional Clusters. Details of the interfaces are up to the platform provider.
Additional interfaces, parameters and return values can be added.


Platform Extension API (normative)
==================================

The focus of the APIs in this section are for OEM-specific platform extensions. The abstraction of the interfaces is
lower which could lead to a higher machine dependency.


WatchdogInterface
-----------------

This chapter lists the required APIs for PHM to interact with the hardware watchdog.


WatchdogInterface::AliveNotification
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

_`WatchdogInterface::AliveNotification`


.. _tab_3a_Wation__bfd2e5fc:

   +-------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                                                   |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**       | AliveNotification()                                                                                                        |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``void AliveNotification ();``                                                                                             |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Return value:** | None                                                                                                                       |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Description:**  | Called cyclically by PHM in configurable cycle time. Note: This time might differ from the cycle time of triggering the    |
   |                   | "real" hardware watchdog.                                                                                                  |
   |                   |                                                                                                                            |
   |                   | If PHM does not report aliveness in configured time, WatchdogInterface shall initiate watchdog reaction.                   |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------+


WatchdogInterface::FireWatchdogReaction
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

_`WatchdogInterface::FireWatchdogReaction`


.. _tab_3a_Wation__f453fb85:

   +-------------------+------------------------------------------------------------------+
   | **Kind:**         | function                                                         |
   +-------------------+------------------------------------------------------------------+
   | **Symbol:**       | FireWatchdogReaction()                                           |
   +-------------------+------------------------------------------------------------------+
   | **Syntax:**       | ``void FireWatchdogReaction ();``                                |
   +-------------------+------------------------------------------------------------------+
   | **Return value:** | None                                                             |
   +-------------------+------------------------------------------------------------------+
   | **Description:**  | Interface to fire an error reaction of the hardware watchdog.    |
   +-------------------+------------------------------------------------------------------+


Removed requirements
====================

- [SWS_PHM_01116]{DRAFT}: Definition of an identifier for a `Supervised Entity`_ (\ *RS_PHM_00003, RS_PHM_09240,
  RS_PHM_09241*\ )
- [SWS_PHM_01133]{DRAFT}: Definition of an identifier for a Supervised Entity Prototype (\ *RS_PHM_00003,
  RS_PHM_09240,RS_PHM_09241*\ )
- [SWS_PHM_01120]{DRAFT}: Definition of an identifier for a `Health Channel`_ (\ *RS_PHM_00003,
  RS_PHM_09240,RS_PHM_09241*\ )
- [SWS_PHM_01121]{DRAFT}: Definition of an identifier for a Health Channel Prototype (\ *RS_PHM_00003,
  RS_PHM_09240,RS_PHM_09241*\ )
- [SWS_PHM_00321]{DRAFT}: Underlying data types (\ *RS_PHM_00101, RS_PHM_00102, RS_HM_09254, RS_PHM_09257*\ )
- [SWS_PHM_01131]{DRAFT}: _`Identifier` Identifier Class Template (\ *RS_PHM_00101, RS_PHM_00102, RS_HM_09254,
  RS_PHM_09257*\ )
- [SWS_PHM_01010]{DRAFT}: PHM Class (\ *RS_PHM_00101, RS_PHM_00102, RS_HM_09254, RS_PHM_09257*\ )
- [SWS_PHM_00458]{DRAFT}: Creation of PHM service interface (\ *RS_PHM_00101, RS_PHM_00102, RS_HM_09254, RS_PHM_09257*\ )
- [SWS_PHM_01124]{DRAFT}: Copy constructor for the use by SupervisedEntity and by HealthChannel (\ *RS_PHM_00101,
  RS_PHM_00102, RS_HM_09254, RS_PHM_09257*\ )
- [SWS_PHM_01125]{DRAFT}: The Platform Health Management shall provide a protected method ReportCheckpoint, provided by
  PHM (\ *RS_PHM_00101, RS_HM_09254*\ )
- [SWS_PHM_01126]{DRAFT}: The Platform Health Management shall provide a protected method ReportHealthStatus, provided by
  PHM (\ *RS_PHM_00102, RS_HM_09254*\ )
- [SWS_PHM_01101]{DRAFT}: Folder structure for header files (\ *RS_PHM_00001*\ )
- [SWS_PHM_01018]{DRAFT}: Header file namespace (\ *RS_PHM_00002*\ )
- [SWS_PHM_01013]{DRAFT}: Header file existence (\ *RS_PHM_00001*\ )
- [SWS_PHM_01134]{DRAFT} (\ *RS_PHM_00101, RS_HM_09237, RS_PHM_00001, RS_PHM_00002*\ )
- [SWS_PHM_01160]{DRAFT}: Restricted access on GetLocalSupervisionsStatus (\ *RS_HM_09237*\ )
- [SWS_PHM_01135]{DRAFT} (\ *RS_PHM_00101, RS_HM_09237, RS_PHM_00001, RS_PHM_00002*\ )
- [SWS_PHM_01161]{DRAFT}: Restricted access on GetGlobalSupervisionStatus (\ *RS_HM_09237*\ )
- [SWS_PHM_00103]{DRAFT}: Timeout Monitoring for notification to State Management (\ *RS_HM_09159, RS_HM_09249*\ )



Not applicable requirements
===========================

   +-------------------+-------------------------------------------------------------------------------------------+
   | SWS_PHM_NA        | These requirements are not applicable as they are not within the scope of this release.   |
   +-------------------+-------------------------------------------------------------------------------------------+


