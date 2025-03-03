.. _chap_3a_executionManifestOverview:

Overview
========

The purpose of the execution manifest is to provide information that is needed for the actual deployment of an
application (formally modeled as an :ref:`SwComponentType<ARMetaClass_SwComponentType>`\ ) onto the AUTOSAR adaptive
platform.

One aspect of the deployment information is the provision of information that could in principle be provided as part of
the application software code but which would make the application software code become very much bound to specific
usage scenarios.

The general idea is to keep the application software code as independent as possible from the deployment scenario in
order to increase the odds that the application software can be reused in different deployment scenarios.

In particular, the usage of :ref:`PortPrototype<ARMetaClass_PortPrototype>`\ s as a means to express communication with
the \`\`outside'' of the application software allows for abstracting away the details (the concrete service instance
identification) of the service configuration. As far as the model is concerned, the *API* between the application and
the middleware is represented by the :ref:`PortPrototype<ARMetaClass_PortPrototype>`.

The application code does not use specific service instances but takes the
:ref:`PortPrototype<ARMetaClass_PortPrototype>` as a symbolic replacement for this information. The specifics of this
modeling aspect are described in section :ref:`Service Instance Manifest<chap_3a_ServiceInstanceManifest>`.

The top-level element of the `Execution Manifest`_ definition is the :ref:`Process<ARMetaClass_Process>`, in reference
to the fact that the unit of deployment on the *AUTOSAR adaptive platform* is a binary that, at runtime, makes a POSIX
process.

.. sw_req:: Process is not designed for re-usability
   :id: TPS_MANI_01308
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   Meta-class :ref:`Process<ARMetaClass_Process>` has **not** been created with the goal of reusing it on different
   :ref:`Machine<ARMetaClass_Machine>`\ s.

   However, there is *some* potential for reusing configuration aspects in the definition of the
   :ref:`Process<ARMetaClass_Process>`.\ `Process.stateDependentStartupConfig`_.\
   `StateDependentStartupConfig.startupConfig`_.

   (`RS_MANI_00006`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01308

      <Verification criteria text>

.. _`Relation of meta-classes Executable and Process`:

.. figure:: img/AR_MetaModel_DOC_ProcessAndExecutable.png

   Relation of meta-classes :ref:`Executable<ARMetaClass_Executable>` and :ref:`Process<ARMetaClass_Process>`

.. sw_req:: Connection between application design and application deployment
   :id: TPS_MANI_01011
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   The connection between the *application design* and the *application deployment* is implemented by means of a reference
   from meta-class :ref:`Process<ARMetaClass_Process>` to meta-class :ref:`Executable<ARMetaClass_Executable>` in the role
   `Process.executable`_.

   By modeling the reference in this direction it is possible to keep the design level independent of the deployment level
   and, at the same time, bind the deployment to a specific design.

   (`RS_MANI_00006`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01011

      <Verification criteria text>


.. _Table__AR_MetaModel_Process:

   +---------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                           | **Process**\ _`ARMetaClass_Process`                                                                                                                                                                                              |
   +=====================================================================+==================================================================================================================================================================================================================================+
   | **Package**                                                         | M2::AUTOSARTemplates::AdaptivePlatform::ExecutionManifest                                                                                                                                                                        |
   +---------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                            | This meta-class provides information required to execute the referenced executable.                                                                                                                                              |
   |                                                                     |                                                                                                                                                                                                                                  |
   |                                                                     | **Tags:**                                                                                                                                                                                                                        |
   |                                                                     |                                                                                                                                                                                                                                  |
   |                                                                     | atp.Status=draft                                                                                                                                                                                                                 |
   |                                                                     |                                                                                                                                                                                                                                  |
   |                                                                     | atp.recommendedPackage=Processes                                                                                                                                                                                                 |
   +---------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                            | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpClassifier, CollectableElement,                                                                                                                                            |
   |                                                                     | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                                                                                                                          |
   |                                                                     | :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                             |
   |                                                                     |                                                                                                                                                                                                                                  |
   |                                                                     | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject,                                                                                                                                                                               |
   |                                                                     | :ref:`AbstractExecutionContext<ARMetaClass_AbstractExecutionContext>`, AtpClassifier, CollectableElement,                                                                                                                        |
   |                                                                     | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                                                                                                                          |
   |                                                                     | :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`Referrable<ARMetaClass_Referrable>`,                                                                                                                            |
   |                                                                     | :ref:`UploadablePackageElement<ARMetaClass_UploadablePackageElement>`                                                                                                                                                            |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                       | **Type**                                                                        | **Mult.** | **Kind** | **Note**                                                                                                                |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | design\ _`Process.design`                                           | :ref:`ProcessDesign<ARMetaClass_ProcessDesign>`                                 | 0..1      | ref      | This reference represents the identification of the design-time representation for the Process that owns the reference. |
   |                                                                     |                                                                                 |           |          |                                                                                                                         |
   |                                                                     |                                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | deterministicClient\ _`Process.deterministicClient`                 | :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`                     | 0..1      | ref      | This reference adds further execution characteristics for deterministic clients.                                        |
   |                                                                     |                                                                                 |           |          |                                                                                                                         |
   |                                                                     |                                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | executable\ _`Process.executable`                                   | :ref:`Executable<ARMetaClass_Executable>`                                       | 0..1      | ref      | Reference to executable that is executed in the process.                                                                |
   |                                                                     |                                                                                 |           |          |                                                                                                                         |
   |                                                                     |                                                                                 |           |          | **Stereotypes:** atpUriDef                                                                                              |
   |                                                                     |                                                                                 |           |          |                                                                                                                         |
   |                                                                     |                                                                                 |           |          | \ **Tags:**\ atp.Status=draft                                                                                           |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | functionClusterAffiliation\ _`Process.functionClusterAffiliation`   | String                                                                          | 0..1      | attr     | This attribute specifies which functional cluster the process is affiliated with.                                       |
   |                                                                     |                                                                                 |           |          |                                                                                                                         |
   |                                                                     |                                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | numberOfRestartAttempts\ _`Process.numberOfRestartAttempts`         | PositiveInteger                                                                 | 0..1      | attr     | This attribute defines how often a process shall be restarted if the start fails.                                       |
   |                                                                     |                                                                                 |           |          |                                                                                                                         |
   |                                                                     |                                                                                 |           |          | numberOfRestartAttempts = "0" OR Attribute not existing, start once                                                     |
   |                                                                     |                                                                                 |           |          |                                                                                                                         |
   |                                                                     |                                                                                 |           |          | numberOfRestartAttempts = "1", start a second time                                                                      |
   |                                                                     |                                                                                 |           |          |                                                                                                                         |
   |                                                                     |                                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | preMapping\ _`Process.preMapping`                                   | Boolean                                                                         | 0..1      | attr     | This attribute describes whether the executable is preloaded into the memory.                                           |
   |                                                                     |                                                                                 |           |          |                                                                                                                         |
   |                                                                     |                                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | processStateMachine\ _`Process.processStateMachine`                 | :ref:`ModeDeclarationGroupPrototype<ARMetaClass_ModeDeclarationGroupPrototype>` | 0..1      | aggr     | Set of Process States that are defined for the process.                                                                 |
   |                                                                     |                                                                                 |           |          |                                                                                                                         |
   |                                                                     |                                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | securityEvent\ _`Process.securityEvent`                             | :ref:`SecurityEventDefinition<ARMetaClass_SecurityEventDefinition>`             | \*        | ref      | The reference identifies the collection of SecurityEvents that can be reported by the enclosing SoftwareCluster.        |
   |                                                                     |                                                                                 |           |          |                                                                                                                         |
   |                                                                     |                                                                                 |           |          | **Stereotypes:** atpSplitable; atpUriDef                                                                                |
   |                                                                     |                                                                                 |           |          |                                                                                                                         |
   |                                                                     |                                                                                 |           |          | \ **Tags:**                                                                                                             |
   |                                                                     |                                                                                 |           |          |                                                                                                                         |
   |                                                                     |                                                                                 |           |          | atp.Splitkey=securityEvent                                                                                              |
   |                                                                     |                                                                                 |           |          |                                                                                                                         |
   |                                                                     |                                                                                 |           |          | atp.Status=draft                                                                                                        |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | stateDependentStartupConfig\ _`Process.stateDependentStartupConfig` | :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>`     | \*        | aggr     | Applicable startup configurations.                                                                                      |
   |                                                                     |                                                                                 |           |          |                                                                                                                         |
   |                                                                     |                                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Standardized values for attribute Process.Process.functionClusterAffiliation
   :id: TPS_MANI_01337
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_STATE_CLIENT

   The following values of attribute :ref:`Process<ARMetaClass_Process>`.\ `Process.functionClusterAffiliation`_ are
   standardized by AUTOSAR:

   - **STATE_MANAGEMENT**
   - **PLATFORM_HEALTH_MANAGEMENT**

   (`RS_MANI_00006`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01337

      <Verification criteria text>

Please note that it is possible to use values other than from the standardized set in attribute
:ref:`Process<ARMetaClass_Process>`.\ `Process.functionClusterAffiliation`_.

However, it is important that proprietary values of this attribute are formulated in a way that a potential clash with
future standardized values can be avoided.

Clash-avoidance could be implemented by using a company-specific or project-specific prefix, infix, or suffix.

The `Process.preMapping`_ approach of a :ref:`Process<ARMetaClass_Process>` is described in more detail in
[SWS_EM_02109] in the SWS Execution Management `DOC_SWS_2d_ExecutionManagement`_.


.. _Table__AR_MetaModel_AbstractExecutionContext:

   +----------------+-------------------------------------------------------------------------------------------------------------------+
   | **Class**      | **AbstractExecutionContext**\ _`ARMetaClass_AbstractExecutionContext` (abstract)                                  |
   +================+===================================================================================================================+
   | **Package**    | M2::AUTOSARTemplates::AdaptivePlatform::ExecutionManifest                                                         |
   +----------------+-------------------------------------------------------------------------------------------------------------------+
   | **Note**       | This meta-class acts as a base class for entities that execute code on different levels, e.g. container, process, |
   |                | thread, fiber.                                                                                                    |
   |                |                                                                                                                   |
   |                | **Tags:**\ atp.Status=draft                                                                                       |
   +----------------+-------------------------------------------------------------------------------------------------------------------+
   | **Base**       | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpClassifier, CollectableElement,                             |
   |                | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                           |
   |                | :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`Referrable<ARMetaClass_Referrable>`              |
   |                |                                                                                                                   |
   |                | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpClassifier, CollectableElement,                             |
   |                | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                           |
   |                | :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`Referrable<ARMetaClass_Referrable>`,             |
   |                | :ref:`UploadablePackageElement<ARMetaClass_UploadablePackageElement>`                                             |
   +----------------+-------------------------------------------------------------------------------------------------------------------+
   | **Subclasses** |                                                                                                                   |
   |                |                                                                                                                   |
   |                | :ref:`Process<ARMetaClass_Process>`                                                                               |
   +----------------+---------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute**  | **Type**                                                                        | **Mult.** | **Kind** | **Note** |
   +----------------+---------------------------------------------------------------------------------+-----------+----------+----------+
   | --             | --                                                                              | --        | --       | --       |
   +----------------+---------------------------------------------------------------------------------+-----------+----------+----------+

Please note that the meta-model, as depicted in Figure `Relation of meta-classes Executable and Process`_ supports the
existence of two or more :ref:`Process<ARMetaClass_Process>`\ es that reference the same
:ref:`Executable<ARMetaClass_Executable>`.

.. _`Example deployment where one Executable is bundled with two ARXML files that each contain the description of one Process`:

.. figure:: img/AR_MetaModel_DOC_ManifestExample_MultipleInstantiation.png

   Example deployment where one :ref:`Executable<ARMetaClass_Executable>` is bundled with two ARXML files that each contain the description of one :ref:`Process<ARMetaClass_Process>`

This is an indication that the specific :ref:`Executable<ARMetaClass_Executable>` is supposed to be executed in several
instances (i.e. in the form of POSIX processes) on the same platform. Such a situation is sketched in Figure `Example
deployment where one Executable is bundled with two ARXML files that each contain the description of one Process`_

It is somehow likely that the startup conditions and startup parameters of different
:ref:`Process<ARMetaClass_Process>`\ es may be different (in order to achieve a variation of the functionality of the
:ref:`Executable<ARMetaClass_Executable>`\ ).

Therefore, it is necessary to allow for the definition of startup configurations on a
per-:ref:`Process<ARMetaClass_Process>`-basis.

This aspect is described in section `Startup Configuration`_.

The supported process states that are defined in the :ref:`Process<ARMetaClass_Process>`.\
`Process.processStateMachine`_ are described in more detail in `DOC_SWS_2d_ExecutionManagement`_.

