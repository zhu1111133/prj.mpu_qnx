Startup Configuration
=====================

The configuration of startup behavior is an essential part of the execution manifest.

.. sw_req:: Formal modeling of application startup behavior
   :id: TPS_MANI_01012
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   The formal modeling of application startup behavior is implemented by means of the aggregation of meta-class
   :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` in the role
   :ref:`Process<ARMetaClass_Process>`.\ `Process.stateDependentStartupConfig`_.

   (`RS_MANI_00007`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01012

      <Verification criteria text>

.. _`Content of a Process`:

.. figure:: img/AR_MetaModel_DOC_Process.png

   Content of a :ref:`Process<ARMetaClass_Process>`


State-dependent Startup Configuration
-------------------------------------

.. sw_req:: Semantics of meta-class StateDependentStartupConfig
   :id: TPS_MANI_01013
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   The purpose of meta-class :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` is to qualify the
   startup configuration represented by meta-class :ref:`StartupConfig<ARMetaClass_StartupConfig>` for specific
   :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>`\ s.

   In other words, the intention is to express that the :ref:`StartupConfig<ARMetaClass_StartupConfig>` is applicable if
   the state machines that control the startup are in the states represented by the
   :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` referenced in the role
   :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>`.\
   `StateDependentStartupConfig.functionGroupState`_.

   (`RS_MANI_00007`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01013

      <Verification criteria text>

As a consequence of the reference from the :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>`
to :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` the `Execution Manifest`_ is defined for a specific
:ref:`Machine<ARMetaClass_Machine>` to which the binary and the Manifest is deployed.

.. sw_req:: StateDependentStartupConfig of a Process shall reference a StateDependentStartupConfig.functionGroupState
   :id: CONSTR_3423
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   Each :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` of a
   :ref:`Process<ARMetaClass_Process>` shall reference at least one :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` in
   the role `StateDependentStartupConfig.functionGroupState`_.

   .. verify:: <VC Head>
      :id: VC_CONSTR_3423

      <Verification criteria text>

However, the references to function group states within the context of one :ref:`Process<ARMetaClass_Process>` shall
only refer to function group states **of the same function group**. This aspect is formalized by [:need:`CONSTR_1688`].

.. sw_req:: StateDependentStartupConfig shall only refer to function group states of the same function group
   :id: CONSTR_1688
   :status: rejected
   :securityrelevant: False
   :reject_reason: verified on the tooling side

   For all :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>`\ s aggregated in the role
   :ref:`Process<ARMetaClass_Process>`.\ `Process.stateDependentStartupConfig`_, references in the role
   `StateDependentStartupConfig.functionGroupState`_ to :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` shall only
   refer to :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>`\ s aggregated by the same
   :ref:`ModeDeclarationGroup<ARMetaClass_ModeDeclarationGroup>` in the context of the same
   :ref:`ModeDeclarationGroupPrototype<ARMetaClass_ModeDeclarationGroupPrototype>` (that represents the actual function
   group).

   .. verify:: <VC Head>
      :id: VC_CONSTR_1688

      <Verification criteria text>

It is necessary to specify constraint [:need:`CONSTR_3396`] to regulate the number of
:ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>`\ s that refer to the same
:ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` in the context of one :ref:`Process<ARMetaClass_Process>` because
the resulting startup configuration would be ambiguous.

.. sw_req:: Number of Process.Process.stateDependentStartupConfig that refer to the same StateDependentStartupConfig.functionGroupState
   :id: CONSTR_3396
   :status: rejected
   :securityrelevant: False
   :reject_reason: verified on the tooling side

   Within the context of a given :ref:`Process<ARMetaClass_Process>`, no two
   :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>`\ s shall refer to the same
   :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` in the role `StateDependentStartupConfig.functionGroupState`_.

   .. verify:: <VC Head>
      :id: VC_CONSTR_3396

      <Verification criteria text>

.. sw_req:: Semantics of StateDependentStartupConfig.StateDependentStartupConfig.functionGroupState
   :id: TPS_MANI_01046
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   The :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>`\ s referenced in the role
   :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>`.\
   `StateDependentStartupConfig.functionGroupState`_ shall be considered in a way such that the
   :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` applies if **any** of the referenced
   :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>`\ s is active.

   In other words, the :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>`\ s are or-ed for the determination of whether a
   :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` is applicable.

   (`RS_MANI_00007`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01046

      <Verification criteria text>

.. sw_req:: StateDependentStartupConfig shall never reference the StateDependentStartupConfig.functionGroupState Off
   :id: CONSTR_3424
   :status: rejected
   :securityrelevant: False
   :reject_reason: verified on the tooling side

   A :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` shall never reference the
   :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` that has the `Referrable.shortName`_ *Off* in the role
   `StateDependentStartupConfig.functionGroupState`_. Please note that the *Off*
   :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` is a special state in a Function Group as defined by
   [:need:`TPS_MANI_03195`].

   .. verify:: <VC Head>
      :id: VC_CONSTR_3424

      <Verification criteria text>

.. sw_req:: Ability to shut down
   :id: CONSTR_1618
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   In the context of one :ref:`Machine<ARMetaClass_Machine>`, at least one :ref:`Process<ARMetaClass_Process>` shall have
   a `Process.stateDependentStartupConfig`_.\ `StateDependentStartupConfig.functionGroupState`_ that has the
   `Referrable.shortName`_ `Shutdown`_.

   .. verify:: <VC Head>
      :id: VC_CONSTR_1618

      <Verification criteria text>

.. sw_req:: Ability to restart
   :id: CONSTR_1619
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   In the context of one :ref:`Machine<ARMetaClass_Machine>`, at least one :ref:`Process<ARMetaClass_Process>` shall have
   a `Process.stateDependentStartupConfig`_.\ `StateDependentStartupConfig.functionGroupState`_ that has the
   `Referrable.shortName`_ `Restart`_.

   .. verify:: <VC Head>
      :id: VC_CONSTR_1619

      <Verification criteria text>

.. sw_req:: Definition of environment variables in process scope
   :id: TPS_MANI_01209
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   It is possible to define environment variables in the scope of any given :ref:`Process<ARMetaClass_Process>`.

   For this purpose the aggregation of :ref:`TagWithOptionalValue<ARMetaClass_TagWithOptionalValue>` in the role
   :ref:`StartupConfig<ARMetaClass_StartupConfig>`.\ `StartupConfig.environmentVariable`_ exists.

   The name of the environment variable shall be specified by means of the attribute
   :ref:`TagWithOptionalValue<ARMetaClass_TagWithOptionalValue>`.\ `TagWithOptionalValue.key`_, the value can be modeled
   by means of :ref:`TagWithOptionalValue<ARMetaClass_TagWithOptionalValue>`.\ `TagWithOptionalValue.value`_.

   This encloses the ability to define environment variables with empty values. For this purpose, the attribute
   :ref:`TagWithOptionalValue<ARMetaClass_TagWithOptionalValue>`.\ `TagWithOptionalValue.value`_ shall simply be omitted.

   (`RS_MANI_00007`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01209

      <Verification criteria text>


.. _Table__AR_MetaModel_StateDependentStartupConfig:

   +-------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                               | **StateDependentStartupConfig**\ _`ARMetaClass_StateDependentStartupConfig`                                                                                                                                 |
   +=========================================================================+=============================================================================================================================================================================================================+
   | **Package**                                                             | M2::AUTOSARTemplates::AdaptivePlatform::ExecutionManifest                                                                                                                                                   |
   +-------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                | This meta-class defines the startup configuration for the process depending on a collection of machine states.                                                                                              |
   |                                                                         |                                                                                                                                                                                                             |
   |                                                                         | **Tags:**\ atp.Status=draft                                                                                                                                                                                 |
   +-------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                | ARObject                                                                                                                                                                                                    |
   +-------------------------------------------------------------------------+-------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                           | **Type**                                                    | **Mult.** | **Kind** | **Note**                                                                                                               |
   +-------------------------------------------------------------------------+-------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | executionDependency\ _`StateDependentStartupConfig.executionDependency` | :ref:`ExecutionDependency<ARMetaClass_ExecutionDependency>` | \*        | aggr     | This attribute defines that all processes that are referenced via the ExecutionDependency shall be launched and shall  |
   |                                                                         |                                                             |           |          | reach a certain ProcessState before the referencing process is started.                                                |
   |                                                                         |                                                             |           |          |                                                                                                                        |
   |                                                                         |                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +-------------------------------------------------------------------------+-------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | functionGroupState\ _`StateDependentStartupConfig.functionGroupState`   | :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>`         | \*        | iref     | This represent the applicable functionGroupMode.                                                                       |
   |                                                                         |                                                             |           |          |                                                                                                                        |
   |                                                                         |                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   |                                                                         |                                                             |           |          |                                                                                                                        |
   |                                                                         |                                                             |           |          | \ **InstanceRef implemented by:**\ \                                                                                   |
   |                                                                         |                                                             |           |          | :ref:`FunctionGroupStateInFunctionGroupSetInstanceRef<ARMetaClass_FunctionGroupStateInFunctionGroupSetInstanceRef>`    |
   +-------------------------------------------------------------------------+-------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | resourceConsumption\ _`StateDependentStartupConfig.resourceConsumption` | :ref:`ResourceConsumption<ARMetaClass_ResourceConsumption>` | 0..1      | aggr     | This aggregation provides the ability to define resource consumption boundaries on a per-process-startup-config basis. |
   |                                                                         |                                                             |           |          |                                                                                                                        |
   |                                                                         |                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +-------------------------------------------------------------------------+-------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | resourceGroup\ _`StateDependentStartupConfig.resourceGroup`             | :ref:`ResourceGroup<ARMetaClass_ResourceGroup>`             | 1         | ref      | Reference to an applicable resource group.                                                                             |
   |                                                                         |                                                             |           |          |                                                                                                                        |
   |                                                                         |                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +-------------------------------------------------------------------------+-------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | startupConfig\ _`StateDependentStartupConfig.startupConfig`             | :ref:`StartupConfig<ARMetaClass_StartupConfig>`             | 1         | ref      | Reference to a reusable startup configuration with startup parameters.                                                 |
   |                                                                         |                                                             |           |          |                                                                                                                        |
   |                                                                         |                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +-------------------------------------------------------------------------+-------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_StartupConfig:

   +-------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                   | **StartupConfig**\ _`ARMetaClass_StartupConfig`                                                                                                                                                                  |
   +=============================================================+==================================================================================================================================================================================================================+
   | **Package**                                                 | M2::AUTOSARTemplates::AdaptivePlatform::ExecutionManifest                                                                                                                                                        |
   +-------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                    | This meta-class represents a reusable startup configuration for processes..                                                                                                                                      |
   |                                                             |                                                                                                                                                                                                                  |
   |                                                             | **Tags:**                                                                                                                                                                                                        |
   |                                                             |                                                                                                                                                                                                                  |
   |                                                             | atp.Status=draft                                                                                                                                                                                                 |
   |                                                             |                                                                                                                                                                                                                  |
   |                                                             | atp.recommendedPackage=StartupConfigs                                                                                                                                                                            |
   +-------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                    | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`,                                                                                            |
   |                                                             | MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`,                                                                                                                              |
   |                                                             | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                        |
   +-------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                               | **Type**                                                            | **Mult.** | **Kind** | **Note**                                                                                                            |
   +-------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | environmentVariable\ _`StartupConfig.environmentVariable`   | :ref:`TagWithOptionalValue<ARMetaClass_TagWithOptionalValue>`       | \*        | aggr     | This aggregation represents the collection of environment variables that shall be added to the respective Process's |
   |                                                             |                                                                     |           |          | environment prior to launch.                                                                                        |
   |                                                             |                                                                     |           |          |                                                                                                                     |
   |                                                             |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                                         |
   +-------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | executionError\ _`StartupConfig.executionError`             | :ref:`ProcessExecutionError<ARMetaClass_ProcessExecutionError>`     | 0..1      | ref      | this reference is used to identify the applicable execution error                                                   |
   |                                                             |                                                                     |           |          |                                                                                                                     |
   |                                                             |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                                         |
   +-------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | processArgument\ _`StartupConfig.processArgument` (ordered) | :ref:`ProcessArgument<ARMetaClass_ProcessArgument>`                 | \*        | aggr     | This aggregation represents the collection of command-line arguments applicable to the enclosing StartupConfig.     |
   |                                                             |                                                                     |           |          |                                                                                                                     |
   |                                                             |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                                         |
   +-------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | schedulingPolicy\ _`StartupConfig.schedulingPolicy`         | String                                                              | 0..1      | attr     | This attribute represents the ability to define the scheduling policy for the initial thread of the application.    |
   |                                                             |                                                                     |           |          |                                                                                                                     |
   |                                                             |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                                         |
   +-------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | schedulingPriority\ _`StartupConfig.schedulingPriority`     | Integer                                                             | 0..1      | attr     | This is the scheduling priority requested by the application itself.                                                |
   |                                                             |                                                                     |           |          |                                                                                                                     |
   |                                                             |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                                         |
   +-------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | terminationBehavior\ _`StartupConfig.terminationBehavior`   | :ref:`TerminationBehaviorEnum<ARMetaClass_TerminationBehaviorEnum>` | 0..1      | attr     | This attribute defines the termination behavior of the Process.                                                     |
   |                                                             |                                                                     |           |          |                                                                                                                     |
   |                                                             |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                                         |
   +-------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | timeout\ _`StartupConfig.timeout`                           | :ref:`EnterExitTimeout<ARMetaClass_EnterExitTimeout>`               | 0..1      | aggr     | This aggregation can be used to specify the timeouts for launching and terminating the process depending on the     |
   |                                                             |                                                                     |           |          | StartupConfig.                                                                                                      |
   |                                                             |                                                                     |           |          |                                                                                                                     |
   |                                                             |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                                         |
   +-------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Definition of a start-up timeout for a StartupConfig of a Process
   :id: TPS_MANI_01277
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   Meta-class :ref:`StartupConfig<ARMetaClass_StartupConfig>` provides the ability to define a start-up timeout for a
   :ref:`Process<ARMetaClass_Process>` by means of the attribute `EnterExitTimeout.enterTimeoutValue`_ that is aggregated
   by meta-class :ref:`EnterExitTimeout<ARMetaClass_EnterExitTimeout>` that is aggregated by the
   :ref:`StartupConfig<ARMetaClass_StartupConfig>` in the role `StartupConfig.timeout`_.

   (`RS_MANI_00007`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01277

      <Verification criteria text>

.. sw_req:: Definition of a termination timeout for a StartupConfig of a Process
   :id: TPS_MANI_01278
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   Meta-class :ref:`StartupConfig<ARMetaClass_StartupConfig>` provides the ability to define a termination timeout for a
   :ref:`Process<ARMetaClass_Process>` by means of the attribute `EnterExitTimeout.exitTimeoutValue`_ that is aggregated
   by meta-class :ref:`EnterExitTimeout<ARMetaClass_EnterExitTimeout>` that is aggregated by the
   :ref:`StartupConfig<ARMetaClass_StartupConfig>` in the role `StartupConfig.timeout`_.

   (`RS_MANI_00007`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01278

      <Verification criteria text>


Scheduling
----------

.. sw_req:: Requirements on scheduling
   :id: TPS_MANI_01061
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   The attributes :ref:`StartupConfig<ARMetaClass_StartupConfig>`.\ `StartupConfig.schedulingPolicy`_ and
   :ref:`StartupConfig<ARMetaClass_StartupConfig>`.\ `StartupConfig.schedulingPriority`_ make requirements on the
   scheduling of the main thread of a process that is created out of launching the corresponding
   :ref:`Executable<ARMetaClass_Executable>`.

   (`RS_MANI_00007`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01061

      <Verification criteria text>

.. sw_req:: Standardized values for attribute StartupConfig.StartupConfig.schedulingPolicy
   :id: TPS_MANI_01328
   :status: rejected
   :securityrelevant: False
   :reject_reason: verified on the tooling side

   The following values are standardized for attribute :ref:`StartupConfig<ARMetaClass_StartupConfig>`.\
   `StartupConfig.schedulingPolicy`_:

   - **SCHED_RR**
   - **SCHED_FIFO**
   - **SCHED_OTHER**

   (`RS_MANI_00007`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01328

      <Verification criteria text>

It is possible to use a custom, non-standardized value for the attribute
:ref:`StartupConfig<ARMetaClass_StartupConfig>`.\ `StartupConfig.schedulingPolicy`_ but this option comes with the
obligation to use a value that is guaranteed to not clash with possible future extensions of the collection of
standardized values.

.. sw_req:: Semantics of attribute StartupConfig.schedulingPriority
   :id: TPS_MANI_01188
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   The value of attribute :ref:`StartupConfig<ARMetaClass_StartupConfig>`.\ `StartupConfig.schedulingPriority`_ shall be
   interpreted such that the higher values represent a higher scheduling priority.

   (`RS_MANI_00007`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01188

      <Verification criteria text>

.. sw_req:: Value of StartupConfig.schedulingPriority
   :id: CONSTR_1692
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   The value of attribute :ref:`StartupConfig<ARMetaClass_StartupConfig>`.\ `StartupConfig.schedulingPriority`_ shall be
   set to a positive integer value.

   .. verify:: <VC Head>
      :id: VC_CONSTR_1692

      <Verification criteria text>


Process Arguments
-----------------

Please find more information about the interpretation of :ref:`ProcessArgument<ARMetaClass_ProcessArgument>` in the SWS
Execution Manifest `DOC_SWS_2d_ExecutionManagement`_.

.. sw_req:: Existence of ProcessArgument.ProcessArgument.argument
   :id: CONSTR_1769
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_CFGLDR

   For each :ref:`ProcessArgument<ARMetaClass_ProcessArgument>`, attribute `ProcessArgument.argument`_ shall exist **at
   the time when manifest creation is finished**.

   .. verify:: <VC Head>
      :id: VC_CONSTR_1769

      <Verification criteria text>


.. _Table__AR_MetaModel_ProcessArgument:

   +---------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Class**                             | **ProcessArgument**\ _`ARMetaClass_ProcessArgument`                                                                     |
   +=======================================+=========================================================================================================================+
   | **Package**                           | M2::AUTOSARTemplates::AdaptivePlatform::ExecutionManifest                                                               |
   +---------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Note**                              | This meta-class has the ability to define command line arguments for processing by the Main function.                   |
   |                                       |                                                                                                                         |
   |                                       | **Tags:**\ atp.Status=draft                                                                                             |
   +---------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Base**                              | ARObject                                                                                                                |
   +---------------------------------------+----------+-----------+----------+---------------------------------------------------------------------------------------+
   | **Attribute**                         | **Type** | **Mult.** | **Kind** | **Note**                                                                              |
   +---------------------------------------+----------+-----------+----------+---------------------------------------------------------------------------------------+
   | argument\ _`ProcessArgument.argument` | String   | 0..1      | attr     | This represents one command-line argument to be processed by the executable software. |
   |                                       |          |           |          |                                                                                       |
   |                                       |          |           |          | **Tags:**\ atp.Status=draft                                                           |
   +---------------------------------------+----------+-----------+----------+---------------------------------------------------------------------------------------+


Association with Resource Group
-------------------------------

Meta-class :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` also supports the specification
of a relation to a resource group.

.. sw_req:: Relation of startup configuration to resource group
   :id: TPS_MANI_01017
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   The modeling of a resource group is possible by means of meta-class :ref:`ResourceGroup<ARMetaClass_ResourceGroup>` in
   the :ref:`OsModuleInstantiation<ARMetaClass_OsModuleInstantiation>` of the :ref:`Machine<ARMetaClass_Machine>` and the
   assignment of a :ref:`Process<ARMetaClass_Process>` to a :ref:`ResourceGroup<ARMetaClass_ResourceGroup>` is supported
   by the association from :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` to
   :ref:`ResourceGroup<ARMetaClass_ResourceGroup>` in the role `StateDependentStartupConfig.resourceGroup`_.

   (`RS_MANI_00007`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01017

      <Verification criteria text>

.. _`Modeling of how Process relates to ResourceGroup`:

.. figure:: img/AR_MetaModel_DOC_ResourceGroup.png

   Modeling of how :ref:`Process<ARMetaClass_Process>` relates to :ref:`ResourceGroup<ARMetaClass_ResourceGroup>`

.. sw_req:: StateDependentStartupConfig of a Process is mapped to exactly one ResourceGroup
   :id: CONSTR_3413
   :status: rejected
   :securityrelevant: False
   :reject_reason: verified on the tooling side

   Each :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` of a
   :ref:`Process<ARMetaClass_Process>` shall be assigned to exactly one :ref:`ResourceGroup<ARMetaClass_ResourceGroup>`
   that is defined in the Machine Manifest.

   .. verify:: <VC Head>
      :id: VC_CONSTR_3413

      <Verification criteria text>


Execution Dependency
--------------------

The modeling of an execution dependency makes two :ref:`Process<ARMetaClass_Process>`\ es become associated to each
other by means of the definition of an :ref:`ExecutionDependency<ARMetaClass_ExecutionDependency>`.

But since the reference that defines the execution dependency is modeled as an «instanceRef», the referenced
:ref:`Process<ARMetaClass_Process>` needs to be extracted from the context references in the «instanceRef».

Once the two :ref:`Process<ARMetaClass_Process>`\ es are identified it is necessary for the validity of the startup
dependency that they refer to the identical function group.

.. sw_req:: Startup configuration supports the definition of a launch sequence dependency
   :id: TPS_MANI_01041
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   The modeling of startup configuration also supports the definition of a launch sequence dependency, formalized by the
   meta-class :ref:`ExecutionDependency<ARMetaClass_ExecutionDependency>` that is aggregated by
   :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` in the role
   `StateDependentStartupConfig.executionDependency`_.

   The :ref:`ExecutionDependency<ARMetaClass_ExecutionDependency>` allows to define a dependency to a process that needs
   to be in a specific process state before the process that aggregates the
   :ref:`ExecutionDependency<ARMetaClass_ExecutionDependency>` via
   :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` is launched.

   (`RS_MANI_00007`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01041

      <Verification criteria text>

.. _`Modeling of how Process relates to ModeDeclaration owned by another Process`:

.. figure:: img/AR_MetaModel_DOC_ApplicationModes.png

   Modeling of how :ref:`Process<ARMetaClass_Process>` relates to :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` owned by another :ref:`Process<ARMetaClass_Process>`

.. sw_req:: Modeling of a startup dependency between different Processes
   :id: CONSTR_1689
   :status: rejected
   :securityrelevant: False
   :reject_reason: verified on the tooling side

   The existence of attribute :ref:`Process<ARMetaClass_Process>`.\ `Process.stateDependentStartupConfig`_.\
   `StateDependentStartupConfig.executionDependency`_ is only valid if the owner of the
   `Process.stateDependentStartupConfig`_.\ `StateDependentStartupConfig.executionDependency`_ (in other words: the
   referencing :ref:`Process<ARMetaClass_Process>`\ ) and the owner of the
   :ref:`ModeDeclarationGroupPrototype<ARMetaClass_ModeDeclarationGroupPrototype>` referenced in the role
   `ModeInProcessInstanceRef.contextModeDeclarationGroupPrototype`_ within the reference
   `Process.stateDependentStartupConfig`_.\ `StateDependentStartupConfig.executionDependency`_.\
   `ExecutionDependency.processState`_ (i.e. the referenced :ref:`Process<ARMetaClass_Process>`\ ) refer to the identical
   function group state formalized as :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>`.

   .. verify:: <VC Head>
      :id: VC_CONSTR_1689

      <Verification criteria text>

Figure `Explanation of dependencies from one Process to another`_ provides an exemplary explanation of
[:need:`CONSTR_1689`]. In this example, :ref:`Process<ARMetaClass_Process>` \`\`B'' (the referencing
:ref:`Process<ARMetaClass_Process>` as of [:need:`CONSTR_1689`]) defines an
`StateDependentStartupConfig.executionDependency`_ to :ref:`Process<ARMetaClass_Process>` \`\`A''.

This `StateDependentStartupConfig.executionDependency`_ is only valid if both :ref:`Process<ARMetaClass_Process>`
\`\`A'' and :ref:`Process<ARMetaClass_Process>` \`\`B'' aggregate a
:ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` that refers to the same function group
state \`\`MD'' within function group \`\`FG''.

:ref:`Process<ARMetaClass_Process>` \`\`A'' can be found by following the
:ref:`ExecutionDependency<ARMetaClass_ExecutionDependency>` (specifically the
`ModeInProcessInstanceRef.contextModeDeclarationGroupPrototype`_\ ) and the «instanceRef» that goes from the
:ref:`ExecutionDependency<ARMetaClass_ExecutionDependency>` to the :ref:`Process<ARMetaClass_Process>` State \`\`PS''.

The **owner** of \`\`PS'' is :ref:`Process<ARMetaClass_Process>` \`\`B'', and if \`\`B'' refers to function group state
\`\`MD'' within function group \`\`FG'' and if \`\`A'' refers to function group state\`\`MD'' within \`\`FG'' then the
constraint [:need:`CONSTR_1689`] is fulfilled.

.. _`Explanation of dependencies from one Process to another`:

.. figure:: img/constr_1689.png

   Explanation of dependencies from one :ref:`Process<ARMetaClass_Process>` to another


.. _Table__AR_MetaModel_ExecutionDependency:

   +---------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                         | **ExecutionDependency**\ _`ARMetaClass_ExecutionDependency`                                                                                                                             |
   +===================================================+=========================================================================================================================================================================================+
   | **Package**                                       | M2::AUTOSARTemplates::AdaptivePlatform::ExecutionManifest                                                                                                                               |
   +---------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                          | This element defines a ProcessState in which a dependent process needs to be before the process that aggregates the                                                                     |
   |                                                   | ExecutionDependency element can be started.                                                                                                                                             |
   |                                                   |                                                                                                                                                                                         |
   |                                                   | **Tags:**\ atp.Status=draft                                                                                                                                                             |
   +---------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                          | ARObject                                                                                                                                                                                |
   +---------------------------------------------------+-----------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                     | **Type**                                            | **Mult.** | **Kind** | **Note**                                                                                                   |
   +---------------------------------------------------+-----------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------+
   | processState\ _`ExecutionDependency.processState` | :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` | 0..1      | iref     | This represent the applicable modeDeclaration that represents an ProcessState.                             |
   |                                                   |                                                     |           |          |                                                                                                            |
   |                                                   |                                                     |           |          | **Tags:**\ atp.Status=draft                                                                                |
   |                                                   |                                                     |           |          |                                                                                                            |
   |                                                   |                                                     |           |          | \ **InstanceRef implemented by:**\ \ :ref:`ModeInProcessInstanceRef<ARMetaClass_ModeInProcessInstanceRef>` |
   +---------------------------------------------------+-----------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------+

.. sw_req:: Processes with mutual ExecutionDependencys
   :id: CONSTR_1606
   :status: rejected
   :securityrelevant: False
   :reject_reason: verified on the tooling side

   A :ref:`Process<ARMetaClass_Process>`.\ `Process.stateDependentStartupConfig`_.\
   `StateDependentStartupConfig.executionDependency`_ shall not refer to any
   :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` owned by a second :ref:`Process<ARMetaClass_Process>` that in turn
   refers via `Process.stateDependentStartupConfig`_.\ `StateDependentStartupConfig.executionDependency`_ to any
   :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` owned by the first :ref:`Process<ARMetaClass_Process>`.

   .. verify:: <VC Head>
      :id: VC_CONSTR_1606

      <Verification criteria text>


Assignment of Processes to Function Group states
------------------------------------------------

There are use cases where starting and terminating of individual groups of processes is necessary. This is supported in
AUTOSAR by function groups that group processes together.

A function group may have a number of function group states, e.g. Running, Idle, Terminating. The
:ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` of a :ref:`Process<ARMetaClass_Process>`
can be assigned to a function group state and the start-up of the :ref:`Process<ARMetaClass_Process>` will then depend
on this assignment.

The modeling of a function group and its function group states is described in `Function Groups`_ in more detail. The
usage of Function Groups is described in more detail in `DOC_SWS_2d_ExecutionManagement`_.

.. sw_req:: Assignment of a StateDependentStartupConfig to a function group state
   :id: TPS_MANI_03152
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   The :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` is assigned to a function group state
   with the `StateDependentStartupConfig.functionGroupState`_ reference.

   (`RS_MANI_00041`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03152

      <Verification criteria text>


Resource Consumption Boundaries
-------------------------------

.. sw_req:: Specification of boundaries for resource consumption
   :id: TPS_MANI_01269
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   It is possible to specify boundaries for resource consumption, specifically in terms of memory consumption for system
   memory and heap, of a given startup configuration of a :ref:`Process<ARMetaClass_Process>`:

   - The formalization of heap usage is represented by meta-class :ref:`HeapUsage<ARMetaClass_HeapUsage>`, aggregated via
     meta-class :ref:`ResourceConsumption<ARMetaClass_ResourceConsumption>` at
     :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>`. The actual value of the heap usage is
     computed out of the sum of all aggregated :ref:`ResourceConsumption<ARMetaClass_ResourceConsumption>`.\
     `ResourceConsumption.heapUsage`_.
   - The formalization of system (i.e. kernel-space) memory usage is represented by meta-class
     :ref:`SystemMemoryUsage<ARMetaClass_SystemMemoryUsage>`, aggregated via meta-class
     :ref:`ResourceConsumption<ARMetaClass_ResourceConsumption>` at
     :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>`. The actual value of the system memory
     usage is computed out of the sum of all aggregated :ref:`ResourceConsumption<ARMetaClass_ResourceConsumption>`.\
     `ResourceConsumption.systemMemoryUsage`_.

   (`RS_MANI_00020`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01269

      <Verification criteria text>

Please note the difference between the ability of defining resource consumption boundaries for a single
:ref:`Process<ARMetaClass_Process>`, as opposed to the ability to associate a :ref:`Process<ARMetaClass_Process>` with
a :ref:`ResourceGroup<ARMetaClass_ResourceGroup>` that has the ability to also define resource consumption boundaries,
albeit on a more coarse-grained level.

In contrast to that, the :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>`.\
`StateDependentStartupConfig.resourceConsumption`_ allows for a fine-grained definition that can even observe the
differences in resource consumption with respect to different startup configurations.

.. _`Modeling of resource consumption boundaries for a given Process`:

.. figure:: img/AR_MetaModel_DOC_ProcessResourceConsumption.png

   Modeling of resource consumption boundaries for a given :ref:`Process<ARMetaClass_Process>`

.. sw_req:: Eligible subclasses of HeapUsage in the context of StateDependentStartupConfig.StateDependentStartupConfig.resourceConsumption
   :id: CONSTR_1707
   :status: rejected
   :securityrelevant: False
   :reject_reason: verified on the tooling side

   The definition of :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>`.\
   `StateDependentStartupConfig.resourceConsumption`_.\ `ResourceConsumption.heapUsage`_ shall only be done by means of
   the concrete sub-class :ref:`WorstCaseHeapUsage<ARMetaClass_WorstCaseHeapUsage>`.

   .. verify:: <VC Head>
      :id: VC_CONSTR_1707

      <Verification criteria text>


.. _Table__AR_MetaModel_ResourceConsumption:

   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                   | **ResourceConsumption**\ _`ARMetaClass_ResourceConsumption`                                                                                            |
   +=============================================================+========================================================================================================================================================+
   | **Package**                                                 | M2::AUTOSARTemplates::CommonStructure::ResourceConsumption                                                                                             |
   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                    | Description of consumed resources by one implementation of a software.                                                                                 |
   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                    | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                                      |
   |                                                             | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                              |
   +-------------------------------------------------------------+---------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------+
   | **Attribute**                                               | **Type**                                                | **Mult.** | **Kind** | **Note**                                                              |
   +-------------------------------------------------------------+---------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------+
   | heapUsage\ _`ResourceConsumption.heapUsage`                 | :ref:`HeapUsage<ARMetaClass_HeapUsage>`                 | \*        | aggr     | Collection of the heap memory allocated by this implementation.       |
   |                                                             |                                                         |           |          |                                                                       |
   |                                                             |                                                         |           |          | **Stereotypes:** atpSplitable; atpVariation                           |
   |                                                             |                                                         |           |          |                                                                       |
   |                                                             |                                                         |           |          | \ **Tags:**                                                           |
   |                                                             |                                                         |           |          |                                                                       |
   |                                                             |                                                         |           |          | atp.Splitkey=heapUsage.shortName, heapUsage.variationPoint.shortLabel |
   |                                                             |                                                         |           |          |                                                                       |
   |                                                             |                                                         |           |          | vh.latestBindingTime=preCompileTime                                   |
   +-------------------------------------------------------------+---------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------+
   | systemMemoryUsage\ _`ResourceConsumption.systemMemoryUsage` | :ref:`SystemMemoryUsage<ARMetaClass_SystemMemoryUsage>` | \*        | aggr     | Collection of the system memory allocated by the owner.               |
   |                                                             |                                                         |           |          |                                                                       |
   |                                                             |                                                         |           |          | **Stereotypes:** atpSplitable                                         |
   |                                                             |                                                         |           |          |                                                                       |
   |                                                             |                                                         |           |          | \ **Tags:**                                                           |
   |                                                             |                                                         |           |          |                                                                       |
   |                                                             |                                                         |           |          | atp.Splitkey=systemMemoryUsage.shortName                              |
   |                                                             |                                                         |           |          |                                                                       |
   |                                                             |                                                         |           |          | atp.Status=draft                                                      |
   +-------------------------------------------------------------+---------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------+


.. _Table__AR_MetaModel_HeapUsage:

   +----------------+------------------------------------------------------------------------------------------------------+
   | **Class**      | **HeapUsage**\ _`ARMetaClass_HeapUsage` (abstract)                                                   |
   +================+======================================================================================================+
   | **Package**    | M2::AUTOSARTemplates::CommonStructure::ResourceConsumption::HeapUsage                                |
   +----------------+------------------------------------------------------------------------------------------------------+
   | **Note**       | Describes the heap memory usage of a SW-Component.                                                   |
   +----------------+------------------------------------------------------------------------------------------------------+
   | **Base**       | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                    |
   |                | :ref:`Referrable<ARMetaClass_Referrable>`                                                            |
   +----------------+------------------------------------------------------------------------------------------------------+
   | **Subclasses** | MeasuredHeapUsage, RoughEstimateHeapUsage, :ref:`WorstCaseHeapUsage<ARMetaClass_WorstCaseHeapUsage>` |
   +----------------+--------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute**  | **Type**                                                           | **Mult.** | **Kind** | **Note** |
   +----------------+--------------------------------------------------------------------+-----------+----------+----------+
   | --             | --                                                                 | --        | --       | --       |
   +----------------+--------------------------------------------------------------------+-----------+----------+----------+


.. _Table__AR_MetaModel_WorstCaseHeapUsage:

   +------------------------------------------------------------+---------------------------------------------------------------------------------------------------+
   | **Class**                                                  | **WorstCaseHeapUsage**\ _`ARMetaClass_WorstCaseHeapUsage`                                         |
   +============================================================+===================================================================================================+
   | **Package**                                                | M2::AUTOSARTemplates::CommonStructure::ResourceConsumption::HeapUsage                             |
   +------------------------------------------------------------+---------------------------------------------------------------------------------------------------+
   | **Note**                                                   | Provides a formal worst case heap usage.                                                          |
   +------------------------------------------------------------+---------------------------------------------------------------------------------------------------+
   | **Base**                                                   | ARObject, :ref:`HeapUsage<ARMetaClass_HeapUsage>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, |
   |                                                            | MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                |
   +------------------------------------------------------------+---------------------------------+-----------+----------+------------------------------------------+
   | **Attribute**                                              | **Type**                        | **Mult.** | **Kind** | **Note**                                 |
   +------------------------------------------------------------+---------------------------------+-----------+----------+------------------------------------------+
   | memoryConsumption\ _`WorstCaseHeapUsage.memoryConsumption` | PositiveInteger                 | 1         | attr     | Worst case heap consumption. Unit: byte. |
   +------------------------------------------------------------+---------------------------------+-----------+----------+------------------------------------------+


.. _Table__AR_MetaModel_SystemMemoryUsage:

   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   | **Class**                                                 | **SystemMemoryUsage**\ _`ARMetaClass_SystemMemoryUsage`                                               |
   +===========================================================+=======================================================================================================+
   | **Package**                                               | M2::AUTOSARTemplates::AdaptivePlatform::ExecutionManifest                                             |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   | **Note**                                                  | Describes the system memory (i.e. kernel space) consumption.                                          |
   |                                                           |                                                                                                       |
   |                                                           | **Tags:**\ atp.Status=draft                                                                           |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   | **Base**                                                  | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                     |
   |                                                           | :ref:`Referrable<ARMetaClass_Referrable>`                                                             |
   +-----------------------------------------------------------+-----------------+-----------+----------+--------------------------------------------------------------+
   | **Attribute**                                             | **Type**        | **Mult.** | **Kind** | **Note**                                                     |
   +-----------------------------------------------------------+-----------------+-----------+----------+--------------------------------------------------------------+
   | memoryConsumption\ _`SystemMemoryUsage.memoryConsumption` | PositiveInteger | 1         | attr     | Provides a formal worst case system usage. The unit is byte. |
   |                                                           |                 |           |          |                                                              |
   |                                                           |                 |           |          | **Tags:**\ atp.Status=draft                                  |
   +-----------------------------------------------------------+-----------------+-----------+----------+--------------------------------------------------------------+


Error and Termination Behavior
------------------------------

.. sw_req:: Semantics of StartupConfig.StartupConfig.terminationBehavior
   :id: TPS_MANI_01334
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_STATE_CLIENT

   The attribute :ref:`StartupConfig<ARMetaClass_StartupConfig>`.\ `StartupConfig.terminationBehavior`_ defines the
   termination behavior of the :ref:`Process<ARMetaClass_Process>` in terms of whether (or not) the
   :ref:`Process<ARMetaClass_Process>` that references the enclosing :ref:`StartupConfig<ARMetaClass_StartupConfig>` in
   the role `Process.stateDependentStartupConfig`_.\ `StateDependentStartupConfig.startupConfig`_ is configured to
   self-terminate.

   (`RS_MANI_00007`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01334

      <Verification criteria text>


.. _Table__AR_MetaModel_TerminationBehaviorEnum:

   +-------------------------------------------------------------------------------------+--------------------------------------------------------------------------------+
   | **Enumeration**                                                                     | **TerminationBehaviorEnum**\ _`ARMetaClass_TerminationBehaviorEnum`            |
   +=====================================================================================+================================================================================+
   | **Package**                                                                         | M2::AUTOSARTemplates::AdaptivePlatform::ExecutionManifest                      |
   +-------------------------------------------------------------------------------------+--------------------------------------------------------------------------------+
   | **Note**                                                                            | This enumeration provides options for controlling of how a Process terminates. |
   |                                                                                     |                                                                                |
   |                                                                                     | **Tags:**\ atp.Status=draft                                                    |
   +-------------------------------------------------------------------------------------+--------------------------------------------------------------------------------+
   | **Literal**                                                                         | **Description**                                                                |
   +-------------------------------------------------------------------------------------+--------------------------------------------------------------------------------+
   | processIsNotSelfTerminating\ _`TerminationBehaviorEnum.processIsNotSelfTerminating` | The Process terminates only on request from Execution Management.              |
   |                                                                                     |                                                                                |
   |                                                                                     | **Tags:**                                                                      |
   |                                                                                     |                                                                                |
   |                                                                                     | atp.EnumerationLiteralIndex=0                                                  |
   |                                                                                     |                                                                                |
   |                                                                                     | atp.Status=draft                                                               |
   +-------------------------------------------------------------------------------------+--------------------------------------------------------------------------------+
   | processIsSelfTerminating\ _`TerminationBehaviorEnum.processIsSelfTerminating`       | The Process is allowed to terminate without request from Execution Management. |
   |                                                                                     |                                                                                |
   |                                                                                     | **Tags:**                                                                      |
   |                                                                                     |                                                                                |
   |                                                                                     | atp.EnumerationLiteralIndex=1                                                  |
   |                                                                                     |                                                                                |
   |                                                                                     | atp.Status=draft                                                               |
   +-------------------------------------------------------------------------------------+--------------------------------------------------------------------------------+

.. sw_req:: Existence of ProcessExecutionError.ProcessExecutionError.executionError
   :id: CONSTR_10007
   :status: rejected
   :securityrelevant: False
   :reject_reason: verified on the tooling side

   For each :ref:`ProcessExecutionError<ARMetaClass_ProcessExecutionError>`, attribute
   `ProcessExecutionError.executionError`_ shall exist **at the time when manifest creation is finished**.

   .. verify:: <VC Head>
      :id: VC_CONSTR_10007

      <Verification criteria text>

.. sw_req:: Value of ProcessExecutionError.ProcessExecutionError.executionError
   :id: CONSTR_10008
   :status: rejected
   :securityrelevant: False
   :reject_reason: verified on the tooling side

   The value of attribute :ref:`ProcessExecutionError<ARMetaClass_ProcessExecutionError>`.\
   `ProcessExecutionError.executionError`_ shall at least be set to 1 (or higher).

   .. verify:: <VC Head>
      :id: VC_CONSTR_10008

      <Verification criteria text>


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
   | **Base**                                                | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`,                                           |
   |                                                         | MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`,                                                                             |
   |                                                         | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                       |
   |                                                         |                                                                                                                                                                 |
   |                                                         | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`,                                           |
   |                                                         | MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`,                                                                             |
   |                                                         | :ref:`Referrable<ARMetaClass_Referrable>`, :ref:`UploadablePackageElement<ARMetaClass_UploadablePackageElement>`                                                |
   +---------------------------------------------------------+-----------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                           | **Type**        | **Mult.** | **Kind** | **Note**                                                                                                               |
   +---------------------------------------------------------+-----------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | executionError\ _`ProcessExecutionError.executionError` | PositiveInteger | 0..1      | attr     | This attribute defines the numeric value which Execution Management and Platform Health Management reports to State    |
   |                                                         |                 |           |          | Management if the Process terminates unexpectedly or violates its supervision. It shall give further error information |
   |                                                         |                 |           |          | for error recovery.                                                                                                    |
   |                                                         |                 |           |          |                                                                                                                        |
   |                                                         |                 |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +---------------------------------------------------------+-----------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+

