OS Module configuration
=======================

.. sw_req:: Machine-specific configuration settings for the OS module
   :id: TPS_MANI_03098
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   The :ref:`Machine<ARMetaClass_Machine>`-specific configuration settings for the OS module are collected in
   :ref:`OsModuleInstantiation<ARMetaClass_OsModuleInstantiation>`.

   (`RS_MANI_00023`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03098

      <Verification criteria text>


.. _Table__AR_MetaModel_OsModuleInstantiation:

   +-------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                     | **OsModuleInstantiation**\ _`ARMetaClass_OsModuleInstantiation`                                                                                                          |
   +===============================================================================+==========================================================================================================================================================================+
   | **Package**                                                                   | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::AdaptiveModuleImplementation                                                                           |
   +-------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                      | This meta-class defines the attributes for the OS configuration on a specific machine.                                                                                   |
   |                                                                               |                                                                                                                                                                          |
   |                                                                               | **Tags:**\ atp.Status=draft                                                                                                                                              |
   +-------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                      | ARObject, :ref:`AdaptiveModuleInstantiation<ARMetaClass_AdaptiveModuleInstantiation>`,                                                                                   |
   |                                                                               | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                        |
   |                                                                               |                                                                                                                                                                          |
   |                                                                               | ARObject, :ref:`AdaptiveModuleInstantiation<ARMetaClass_AdaptiveModuleInstantiation>`,                                                                                   |
   |                                                                               | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                        |
   +-------------------------------------------------------------------------------+-------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                 | **Type**                                        | **Mult.** | **Kind** | **Note**                                                                                        |
   +-------------------------------------------------------------------------------+-------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------+
   | resourceGroup\ _`OsModuleInstantiation.resourceGroup`                         | :ref:`ResourceGroup<ARMetaClass_ResourceGroup>` | \*        | aggr     | This represents the collection of ResourceGroups owned by the enclosing OsModuleImplementation. |
   |                                                                               |                                                 |           |          |                                                                                                 |
   |                                                                               |                                                 |           |          | **Tags:**\ atp.Status=draft                                                                     |
   +-------------------------------------------------------------------------------+-------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------+
   | supportedTimerGranularity\ _`OsModuleInstantiation.supportedTimerGranularity` | TimeValue                                       | 0..1      | attr     | This attribute describes the supported timer granularity (TimeValue of one tick).               |
   |                                                                               |                                                 |           |          |                                                                                                 |
   |                                                                               |                                                 |           |          | **Tags:**\ atp.Status=draft                                                                     |
   +-------------------------------------------------------------------------------+-------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_NonOsModuleInstantiation:

   +----------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Class**      | **NonOsModuleInstantiation**\ _`ARMetaClass_NonOsModuleInstantiation` (abstract)                                      |
   +================+=======================================================================================================================+
   | **Package**    | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::AdaptiveModuleImplementation                        |
   +----------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Note**       | This meta-class defines the abstract attributes for the configuration of an adaptive autosar module other than the OS |
   |                | module.                                                                                                               |
   |                |                                                                                                                       |
   |                | **Tags:**\ atp.Status=draft                                                                                           |
   +----------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Base**       | ARObject, :ref:`AdaptiveModuleInstantiation<ARMetaClass_AdaptiveModuleInstantiation>`,                                |
   |                | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`     |
   |                |                                                                                                                       |
   |                | ARObject, :ref:`AdaptiveModuleInstantiation<ARMetaClass_AdaptiveModuleInstantiation>`,                                |
   |                | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`     |
   +----------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Subclasses** | :ref:`IdsPlatformInstantiation<ARMetaClass_IdsPlatformInstantiation>`                                                 |
   |                |                                                                                                                       |
   |                | :ref:`CryptoModuleInstantiation<ARMetaClass_CryptoModuleInstantiation>`,                                              |
   |                | :ref:`DoIpInstantiation<ARMetaClass_DoIpInstantiation>`,                                                              |
   |                | :ref:`GenericModuleInstantiation<ARMetaClass_GenericModuleInstantiation>`,                                            |
   |                | :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`,                                                    |
   |                | :ref:`IdsPlatformInstantiation<ARMetaClass_IdsPlatformInstantiation>`,                                                |
   |                | :ref:`LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>`,                                                |
   |                | :ref:`NmInstantiation<ARMetaClass_NmInstantiation>`,                                                                  |
   |                | :ref:`TimeSyncModuleInstantiation<ARMetaClass_TimeSyncModuleInstantiation>`,                                          |
   |                | :ref:`UcmModuleInstantiation<ARMetaClass_UcmModuleInstantiation>`                                                     |
   +----------------+-------------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute**  | **Type**                                                                            | **Mult.** | **Kind** | **Note** |
   +----------------+-------------------------------------------------------------------------------------+-----------+----------+----------+
   | --             | --                                                                                  | --        | --       | --       |
   +----------------+-------------------------------------------------------------------------------------+-----------+----------+----------+

AUTOSAR supports the configuration of :ref:`ResourceGroup<ARMetaClass_ResourceGroup>`\ s in the
:ref:`OsModuleInstantiation<ARMetaClass_OsModuleInstantiation>` of the :ref:`Machine<ARMetaClass_Machine>` that
correspond for example to cgroups (aka control groups) in Linux. :ref:`ResourceGroup<ARMetaClass_ResourceGroup>`\ s
provide a mechanism to manage system resources by partitioning constraints like `ResourceGroup.cpuUsage`_ and
`ResourceGroup.memUsage`_ into groups that limit the resource usage for a collection of processes (see also
[:need:`TPS_MANI_01017`]).

.. sw_req:: Multiplicity of OsModuleInstantiation.OsModuleInstantiation.resourceGroup
   :id: CONSTR_1661
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   Any given :ref:`OsModuleInstantiation<ARMetaClass_OsModuleInstantiation>` shall always define at least one
   `OsModuleInstantiation.resourceGroup`_.

   .. verify:: <VC Head>
      :id: VC_CONSTR_1661

      <Verification criteria text>

The rationale for [:need:`CONSTR_1661`] is that the
:ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` requires a reference to a
:ref:`ResourceGroup<ARMetaClass_ResourceGroup>`.

More information about the semantics of meta-class :ref:`ResourceGroup<ARMetaClass_ResourceGroup>` can be found in
[SWS_OSI_02001].


.. _Table__AR_MetaModel_ResourceGroup:

   +-------------------------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Class**                           | **ResourceGroup**\ _`ARMetaClass_ResourceGroup`                                                                     |
   +=====================================+=====================================================================================================================+
   | **Package**                         | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::AdaptiveModuleImplementation                      |
   +-------------------------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Note**                            | This meta-class represents a resource group that limits the resource usage of a collection of processes.            |
   |                                     |                                                                                                                     |
   |                                     | **Tags:**\ atp.Status=draft                                                                                         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Base**                            | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                   |
   |                                     | :ref:`Referrable<ARMetaClass_Referrable>`                                                                           |
   +-------------------------------------+-----------------+-----------+----------+----------------------------------------------------------------------------+
   | **Attribute**                       | **Type**        | **Mult.** | **Kind** | **Note**                                                                   |
   +-------------------------------------+-----------------+-----------+----------+----------------------------------------------------------------------------+
   | cpuUsage\ _`ResourceGroup.cpuUsage` | PositiveInteger | 0..1      | attr     | CPU resource limit in percentage of the total CPU capacity on the machine. |
   |                                     |                 |           |          |                                                                            |
   |                                     |                 |           |          | **Tags:**\ atp.Status=draft                                                |
   +-------------------------------------+-----------------+-----------+----------+----------------------------------------------------------------------------+
   | memUsage\ _`ResourceGroup.memUsage` | PositiveInteger | 0..1      | attr     | Memory limit in bytes.                                                     |
   |                                     |                 |           |          |                                                                            |
   |                                     |                 |           |          | **Tags:**\ atp.Status=draft                                                |
   +-------------------------------------+-----------------+-----------+----------+----------------------------------------------------------------------------+

