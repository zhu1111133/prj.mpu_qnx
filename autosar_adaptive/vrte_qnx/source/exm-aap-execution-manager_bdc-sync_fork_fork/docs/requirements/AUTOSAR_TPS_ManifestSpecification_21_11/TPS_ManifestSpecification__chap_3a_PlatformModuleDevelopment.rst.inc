***************************
Platform Module Development
***************************

The model of platform modules and their instantiation has two major use-cases:

- provide dedicated attributes to configure the platform modules
- define the potential start of the module's executable as process.

The two use-cases are combined in one modeling approach: the :ref:`Machine<ARMetaClass_Machine>`.\
`Machine.moduleInstantiation`_, which collects sub-classes of
:ref:`AdaptiveModuleInstantiation<ARMetaClass_AdaptiveModuleInstantiation>`. This modeling approach boils down to the
variety of platform module models found in this chapter.

The :ref:`OsModuleInstantiation<ARMetaClass_OsModuleInstantiation>` defines several attributes to be configured for the
*Os*, however the :ref:`OsModuleInstantiation<ARMetaClass_OsModuleInstantiation>` is the only
:ref:`AdaptiveModuleInstantiation<ARMetaClass_AdaptiveModuleInstantiation>` where it is not possible to map it to a
:ref:`Process<ARMetaClass_Process>` model element.

Of course there will be *processes* running the *Os* on the :ref:`Machine<ARMetaClass_Machine>` anyway, however, these
*processes* are not modeled.

Then there is the scenario where dedicated sub-classes of
:ref:`NonOsModuleInstantiation<ARMetaClass_NonOsModuleInstantiation>` exist. Here the specific attributes are provided
individually per sub-class, e.g. :ref:`NmInstantiation<ARMetaClass_NmInstantiation>` or
:ref:`LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>`.

Those :ref:`NonOsModuleInstantiation<ARMetaClass_NonOsModuleInstantiation>`\ s are independent from the startup
behavior implementation. If a stack implementation decides to implement a specific functional cluster in a dedicated
:ref:`Process<ARMetaClass_Process>`, then the specific
:ref:`NonOsModuleInstantiation<ARMetaClass_NonOsModuleInstantiation>` will also be part of a
:ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>`.

But, if the stack implementation decides to implement a specific functional cluster as a library (or make the
functionality part of another functional cluster), then the specific
:ref:`NonOsModuleInstantiation<ARMetaClass_NonOsModuleInstantiation>` just defines the configuration values for that
functionality and does not explicitly take part in a
:ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>`.

Another scenario is a rather distributed nature of a functional cluster, where there is no need to provide centralized
configuration means. This is applicable for example to :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>`
or :ref:`PlatformHealthManagementContribution<ARMetaClass_PlatformHealthManagementContribution>`.

The functional behavior of the functional cluster is determined by the sum of several contributions. There is no single
configuration entity provided.

Nevertheless, if a stack implementation decides to implement such a distributed functional cluster as a single
:ref:`Executable<ARMetaClass_Executable>`, the
:ref:`GenericModuleInstantiation<ARMetaClass_GenericModuleInstantiation>` can be used to define the startup behavior
for a specific machine.

The configuration settings for individual Adaptive Autosar modules are covered by specializations of the abstract class
:ref:`AdaptiveModuleInstantiation<ARMetaClass_AdaptiveModuleInstantiation>`.

.. _`Adaptive Autosar Module Configuration`:

.. figure:: img/AR_Metamodel_DOC_AdaptiveModuleImplementation.png

   Adaptive Autosar Module Configuration


.. _Table__AR_MetaModel_AdaptiveModuleInstantiation:

   +----------------+-------------------------------------------------------------------------------------------------------------------+
   | **Class**      | **AdaptiveModuleInstantiation**\ _`ARMetaClass_AdaptiveModuleInstantiation` (abstract)                            |
   +================+===================================================================================================================+
   | **Package**    | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::AdaptiveModuleImplementation                    |
   +----------------+-------------------------------------------------------------------------------------------------------------------+
   | **Note**       | This meta-class defines the abstract attributes for the configuration of an adaptive autosar module instance on a |
   |                | specific machine.                                                                                                 |
   |                |                                                                                                                   |
   |                | **Tags:**\ atp.Status=draft                                                                                       |
   +----------------+-------------------------------------------------------------------------------------------------------------------+
   | **Base**       | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                 |
   |                | :ref:`Referrable<ARMetaClass_Referrable>`                                                                         |
   +----------------+-------------------------------------------------------------------------------------------------------------------+
   | **Subclasses** | :ref:`NonOsModuleInstantiation<ARMetaClass_NonOsModuleInstantiation>`                                             |
   |                |                                                                                                                   |
   |                | :ref:`NonOsModuleInstantiation<ARMetaClass_NonOsModuleInstantiation>`,                                            |
   |                | :ref:`OsModuleInstantiation<ARMetaClass_OsModuleInstantiation>`                                                   |
   +----------------+---------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute**  | **Type**                                                                        | **Mult.** | **Kind** | **Note** |
   +----------------+---------------------------------------------------------------------------------+-----------+----------+----------+
   | --             | --                                                                              | --        | --       | --       |
   +----------------+---------------------------------------------------------------------------------+-----------+----------+----------+

Each Adaptive Autosar module other than OS can be assigned to a :ref:`Process<ARMetaClass_Process>` with the
:ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>`.

.. sw_req:: Allowed value for Executable.Identifiable.category if ProcessToMachineMapping references a NonOsModuleInstantiation
   :id: CONSTR_1490
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   If a :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>` references a
   :ref:`NonOsModuleInstantiation<ARMetaClass_NonOsModuleInstantiation>`, then the :ref:`Process<ARMetaClass_Process>`
   referenced in the role :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>`.\
   `ProcessToMachineMapping.process`_ shall only refer (in the role :ref:`Process<ARMetaClass_Process>`.\
   `Process.executable`_\ ) to an :ref:`Executable<ARMetaClass_Executable>` where attribute
   :ref:`Executable<ARMetaClass_Executable>`.\ `Identifiable.category`_ is set to `PLATFORM_LEVEL`_ (see
   [:need:`CONSTR_1605`]).

   .. verify:: <VC Head>
      :id: VC_CONSTR_1490

      <Verification criteria text>

Please note that the model relation described in [:need:`CONSTR_1490`] is sketched in Figure `Adaptive Autosar Module
Configuration`_.

The meta-class :ref:`GenericModuleInstantiation<ARMetaClass_GenericModuleInstantiation>` can be used to define
configuration settings of generic modules and modules that are not standardized by AUTOSAR. Different modules are
distinguishable by the `Identifiable.category`_ attribute.

Please note that both elements are :ref:`Identifiable<ARMetaClass_Identifiable>` and therefore are able to describe
special data (\ `AdminData.sdg`_\ ), by which means it is possible to define generic custom settings that are not
represented by the standard model. For more information, please refer to the AUTOSAR Generic Structure
Template `DOC_TPS_2d_GenericStructureTemplate`_.

.. sw_req:: Machine-specific configuration settings for a generic module
   :id: TPS_MANI_03096
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :reject_reason: out of scope for the Execution Manager configuration

   The :ref:`Machine<ARMetaClass_Machine>`-specific configuration settings for a generic module are collected in
   :ref:`GenericModuleInstantiation<ARMetaClass_GenericModuleInstantiation>` where the value of attribute
   `Identifiable.category`_ value denotes the module.

   (`RS_MANI_00023`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03096

      <Verification criteria text>


.. _Table__AR_MetaModel_GenericModuleInstantiation:

   +---------------+----------------------------------------------------------------------------------------------------------------------+
   | **Class**     | **GenericModuleInstantiation**\ _`ARMetaClass_GenericModuleInstantiation`                                            |
   +===============+======================================================================================================================+
   | **Package**   | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::AdaptiveModuleImplementation                       |
   +---------------+----------------------------------------------------------------------------------------------------------------------+
   | **Note**      | This meta-class defines the attributes for the generic module configuration on a specific machine. Different modules |
   |               | are distinguishable by the category attribute. This element can also be used to describe modules that are not        |
   |               | standardized by AUTOSAR.                                                                                             |
   |               |                                                                                                                      |
   |               | **Tags:**\ atp.Status=draft                                                                                          |
   +---------------+----------------------------------------------------------------------------------------------------------------------+
   | **Base**      | ARObject, :ref:`AdaptiveModuleInstantiation<ARMetaClass_AdaptiveModuleInstantiation>`,                               |
   |               | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                              |
   |               | :ref:`NonOsModuleInstantiation<ARMetaClass_NonOsModuleInstantiation>`, :ref:`Referrable<ARMetaClass_Referrable>`     |
   |               |                                                                                                                      |
   |               | ARObject, :ref:`AdaptiveModuleInstantiation<ARMetaClass_AdaptiveModuleInstantiation>`,                               |
   |               | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                              |
   |               | :ref:`NonOsModuleInstantiation<ARMetaClass_NonOsModuleInstantiation>`, :ref:`Referrable<ARMetaClass_Referrable>`     |
   +---------------+------------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute** | **Type**                                                                           | **Mult.** | **Kind** | **Note** |
   +---------------+------------------------------------------------------------------------------------+-----------+----------+----------+
   | --            | --                                                                                 | --        | --       | --       |
   +---------------+------------------------------------------------------------------------------------+-----------+----------+----------+


.. include:: TPS_ManifestSpecification__chap_3a_OsModuleConfig.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_PersistencyDeployment.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_PhmDeployment.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_TimeSyncDeployment.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_DoIPModuleConfig.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_LogAndTraceModuleConfig.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_NmModuleConfig.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_UcmDeployment.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_IAMModuleConfig.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_CryptoDeployment.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_IdsmDeployment.rst.inc

