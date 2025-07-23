Function Groups
===============


Semantics of Function Group
---------------------------

Function groups with function group states individually control groups of functionally coherent Application processes.
The :ref:`Process<ARMetaClass_Process>` state may depend on a mode that is defined in the function group in case that
the :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` refers to the function group state with
the `StateDependentStartupConfig.functionGroupState`_ reference.

The usage of Function Groups is described in more detail in `DOC_SWS_2d_ExecutionManagement`_.

.. sw_req:: Description of a function group
   :id: TPS_MANI_03145
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   By defining a :ref:`ModeDeclarationGroupPrototype<ARMetaClass_ModeDeclarationGroupPrototype>` aggregated in the role
   :ref:`FunctionGroupSet<ARMetaClass_FunctionGroupSet>`.\ `FunctionGroupSet.functionGroup`_ it is possible to define a
   function group that has a `Referrable.shortName`_ and a set of Modes (States).

   The :ref:`ModeDeclarationGroupPrototype<ARMetaClass_ModeDeclarationGroupPrototype>` points to a reusable
   :ref:`ModeDeclarationGroup<ARMetaClass_ModeDeclarationGroup>` in the role `ModeDeclarationGroupPrototype.type`_ that
   contains the different modes as :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>`\ s and a designated
   `ModeDeclarationGroup.initialMode`_.

   (`RS_MANI_00041`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03145

      <Verification criteria text>

.. sw_req:: Function Group State
   :id: TPS_MANI_03194
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   A function group state is described by a :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` within a
   :ref:`ModeDeclarationGroup<ARMetaClass_ModeDeclarationGroup>` that is referenced in the role
   `ModeDeclarationGroupPrototype.type`_ by a
   :ref:`ModeDeclarationGroupPrototype<ARMetaClass_ModeDeclarationGroupPrototype>` aggregated as
   `FunctionGroupSet.functionGroup`_ by a :ref:`FunctionGroupSet<ARMetaClass_FunctionGroupSet>`. The function group state
   is identified by its `Referrable.shortName`_.

   (`RS_MANI_00041`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03194

      <Verification criteria text>

The modeling described in [:need:`TPS_MANI_03145`] and [:need:`TPS_MANI_03194`] is depicted in Figure `Configuration of
Function Groups`_.

.. sw_req:: Off state in Function Group
   :id: TPS_MANI_03195
   :status: rejected
   :securityrelevant: False
   :reject_reason: verified on the tooling side

   Each `FunctionGroupSet.functionGroup`_ shall define a :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` with the
   `Referrable.shortName`_ *Off*. This :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` shall also be referenced in the
   role `ModeDeclarationGroup.initialMode`_ by :ref:`ModeDeclarationGroup<ARMetaClass_ModeDeclarationGroup>` that types
   the respective `FunctionGroupSet.functionGroup`_.

   (`RS_MANI_00041`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03195

      <Verification criteria text>

.. sw_req:: Restriction to use FunctionGroupSet.functionGroup in terms of SoftwareCluster
   :id: CONSTR_1786
   :status: rejected
   :reject_reason: verified on the tooling side

   Each `FunctionGroupSet.functionGroup`_ shall only be referenced in the role `SoftwareCluster.claimedFunctionGroup`_ by
   **at most one** :ref:`SoftwareCluster<ARMetaClass_SoftwareCluster>`.

   .. verify:: <VC Head>
      :id: VC_CONSTR_1786

      <Verification criteria text>

.. _`Configuration of Function Groups`:

.. figure:: img/AR_Metamodel_DOC_FunctionGroup.png

   Configuration of Function Groups

.. sw_req:: Restricted use of function groups in the context of a SoftwareCluster
   :id: CONSTR_1787
   :status: rejected
   :securityrelevant: False
   :reject_reason: verified on the tooling side

   All :ref:`Process<ARMetaClass_Process>`\ es referenced by a :ref:`SoftwareCluster<ARMetaClass_SoftwareCluster>` in the
   role `SoftwareCluster.containedProcess`_ shall only aggregate
   :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>`\ s where the reference
   `StateDependentStartupConfig.functionGroupState`_ refers to a
   :ref:`ModeDeclarationGroupPrototype<ARMetaClass_ModeDeclarationGroupPrototype>` (as context) that is also referenced by
   the same :ref:`SoftwareCluster<ARMetaClass_SoftwareCluster>` in the role `SoftwareCluster.claimedFunctionGroup`_.

   .. verify:: <VC Head>
      :id: VC_CONSTR_1787

      <Verification criteria text>

The description of :ref:`SoftwareCluster<ARMetaClass_SoftwareCluster>` can be found in section :ref:`Software
Distribution<chap_3a_SoftwareDistribution>`.

.. sw_req:: Mandatory content of any FunctionGroupSet.functionGroup
   :id: CONSTR_10023
   :status: rejected
   :securityrelevant: False
   :reject_reason: verified on the tooling side

   All :ref:`ModeDeclarationGroupPrototype<ARMetaClass_ModeDeclarationGroupPrototype>`\ s aggregated by a
   :ref:`FunctionGroupSet<ARMetaClass_FunctionGroupSet>` in the role `FunctionGroupSet.functionGroup`_ shall refer to a
   :ref:`ModeDeclarationGroup<ARMetaClass_ModeDeclarationGroup>` that contains one
   :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` with the `Referrable.shortName`_ **Verify**.

   .. verify:: <VC Head>
      :id: VC_CONSTR_10023

      <Verification criteria text>


.. _Table__AR_MetaModel_FunctionGroupSet:

   +--------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                        | **FunctionGroupSet**\ _`ARMetaClass_FunctionGroupSet`                                                                                                                   |
   +==================================================+=========================================================================================================================================================================+
   | **Package**                                      | M2::AUTOSARTemplates::AdaptivePlatform::General                                                                                                                         |
   +--------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                         | This meta-class provides the ability to create arbitrary collections of function groups.                                                                                |
   |                                                  |                                                                                                                                                                         |
   |                                                  | **Tags:**                                                                                                                                                               |
   |                                                  |                                                                                                                                                                         |
   |                                                  | atp.Status=draft                                                                                                                                                        |
   |                                                  |                                                                                                                                                                         |
   |                                                  | atp.recommendedPackage=FunctionGroupSets                                                                                                                                |
   +--------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                         | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpClassifier, CollectableElement,                                                                                   |
   |                                                  | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                                                                 |
   |                                                  | :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                                    |
   +--------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------+
   | **Attribute**                                    | **Type**                                                                        | **Mult.** | **Kind** | **Note**                                                       |
   +--------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------+
   | functionGroup\ _`FunctionGroupSet.functionGroup` | :ref:`ModeDeclarationGroupPrototype<ARMetaClass_ModeDeclarationGroupPrototype>` | \*        | aggr     | This aggregation represents the collection of function groups. |
   |                                                  |                                                                                 |           |          |                                                                |
   |                                                  |                                                                                 |           |          | **Tags:**\ atp.Status=draft                                    |
   +--------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------+
   | --                                               | --                                                                              | --        | --       | --                                                             |
   +--------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------+


.. _Table__AR_MetaModel_ModeDeclarationGroupPrototype:

   +---------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                 | **ModeDeclarationGroupPrototype**\ _`ARMetaClass_ModeDeclarationGroupPrototype`                                                                                                                           |
   +===========================================================================+===========================================================================================================================================================================================================+
   | **Package**                                                               | M2::AUTOSARTemplates::CommonStructure::ModeDeclaration                                                                                                                                                    |
   +---------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                  | The ModeDeclarationGroupPrototype specifies a set of Modes (ModeDeclarationGroup) which is provided or required in the                                                                                    |
   |                                                                           | given context.                                                                                                                                                                                            |
   +---------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                  | ARObject, AtpFeature, AtpPrototype, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                                                               |
   |                                                                           | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                 |
   +---------------------------------------------------------------------------+---------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                             | **Type**                                                      | **Mult.** | **Kind** | **Note**                                                                                                           |
   +---------------------------------------------------------------------------+---------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+
   | swCalibrationAccess\ _`ModeDeclarationGroupPrototype.swCalibrationAccess` | SwCalibrationAccessEnum                                       | 0..1      | attr     | This allows for specifying whether or not the enclosing ModeDeclarationGroupPrototype can be measured at run-time. |
   +---------------------------------------------------------------------------+---------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+
   | type\ _`ModeDeclarationGroupPrototype.type`                               | :ref:`ModeDeclarationGroup<ARMetaClass_ModeDeclarationGroup>` | 0..1      | tref     | The "collection of ModeDeclarations" ( = ModeDeclarationGroup) supported by a component                            |
   |                                                                           |                                                               |           |          |                                                                                                                    |
   |                                                                           |                                                               |           |          | **Stereotypes:** isOfType                                                                                          |
   +---------------------------------------------------------------------------+---------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_ModeDeclarationGroup:

   +----------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                | **ModeDeclarationGroup**\ _`ARMetaClass_ModeDeclarationGroup`                                                                                                                     |
   +==========================================================+===================================================================================================================================================================================+
   | **Package**                                              | M2::AUTOSARTemplates::CommonStructure::ModeDeclaration                                                                                                                            |
   +----------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                 | A collection of Mode Declarations. Also, the initial mode is explicitly identified.                                                                                               |
   |                                                          |                                                                                                                                                                                   |
   |                                                          | **Tags:**\ atp.recommendedPackage=ModeDeclarationGroups                                                                                                                           |
   +----------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                 | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType,                                                                        |
   |                                                          | CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                                                       |
   |                                                          | :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                                              |
   +----------------------------------------------------------+-----------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------+
   | **Attribute**                                            | **Type**                                            | **Mult.** | **Kind** | **Note**                                                                                             |
   +----------------------------------------------------------+-----------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------+
   | initialMode\ _`ModeDeclarationGroup.initialMode`         | :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` | 0..1      | ref      | The initial mode of the ModeDeclarationGroup. This mode is active before any mode switches occurred. |
   +----------------------------------------------------------+-----------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------+
   | modeDeclaration\ _`ModeDeclarationGroup.modeDeclaration` | :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` | \*        | aggr     | The ModeDeclarations collected in this ModeDeclarationGroup.                                         |
   |                                                          |                                                     |           |          |                                                                                                      |
   |                                                          |                                                     |           |          | **Stereotypes:** atpVariation                                                                        |
   |                                                          |                                                     |           |          |                                                                                                      |
   |                                                          |                                                     |           |          | \ **Tags:**\ vh.latestBindingTime=blueprintDerivationTime                                            |
   +----------------------------------------------------------+-----------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------+
   | modeTransition\ _`ModeDeclarationGroup.modeTransition`   | ModeTransition                                      | \*        | aggr     | This represents the avaliable ModeTransitions of the ModeDeclarationGroup                            |
   +----------------------------------------------------------+-----------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_ModeDeclaration:

   +---------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                       | **ModeDeclaration**\ _`ARMetaClass_ModeDeclaration`                                                                                                            |
   +=================================+================================================================================================================================================================+
   | **Package**                     | M2::AUTOSARTemplates::CommonStructure::ModeDeclaration                                                                                                         |
   +---------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                        | Declaration of one Mode. The name and semantics of a specific mode is not defined in the meta-model.                                                           |
   +---------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                        | ARObject, AtpClassifier, AtpFeature, AtpStructureElement, :ref:`Identifiable<ARMetaClass_Identifiable>`,                                                       |
   |                                 | MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                             |
   +---------------------------------+-----------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                   | **Type**        | **Mult.** | **Kind** | **Note**                                                                                                              |
   +---------------------------------+-----------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | value\ _`ModeDeclaration.value` | PositiveInteger | 0..1      | attr     | The RTE shall take the value of this attribute for generating the source code representation of this ModeDeclaration. |
   +---------------------------------+-----------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | --                              | --              | --        | --       | --                                                                                                                    |
   +---------------------------------+-----------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+


Machine Function Group
----------------------

Please note that one `FunctionGroupSet.functionGroup`_ claimed by one
:ref:`SoftwareCluster<ARMetaClass_SoftwareCluster>` of `Identifiable.category`_ `PLATFORM_CORE`_ takes the role of a
"machine function group".

This `FunctionGroupSet.functionGroup`_ is required to have a dedicated `Referrable.shortName`_ and it also is required
to define a certain minimal, but extensible set of :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>`\ s that also
have standardized `Referrable.shortName`_\ s.

.. sw_req:: Definition of machine function group
   :id: TPS_MANI_01330
   :status: rejected
   :securityrelevant: False
   :reject_reason: verified on the tooling side

   Exactly one `FunctionGroupSet.functionGroup`_ shall exist that has the `Referrable.shortName`_ "MachineFG" and that is
   typed by a :ref:`ModeDeclarationGroup<ARMetaClass_ModeDeclarationGroup>` that defines at least the following list of
   :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>`\ s with the `Referrable.shortName`_\ s

   - **Off**\ _`Off`,
   - **Verify**\ _`Verify`,
   - **Startup**\ _`Startup`,
   - **Shutdown**\ _`Shutdown`, and
   - **Restart**\ _`Restart`.

   (`RS_MANI_00041`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01330

      <Verification criteria text>

Please note that the startup of a :ref:`Process<ARMetaClass_Process>` may depend on Modes that are defined in the
context of a :ref:`SoftwareCluster<ARMetaClass_SoftwareCluster>` of `Identifiable.category`_ `PLATFORM_CORE`_. The
:ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` is described in chapter `Startup
Configuration`_.

.. sw_req:: Scope of machine function group
   :id: CONSTR_1789
   :status: rejected
   :securityrelevant: False
   :reject_reason: verified on the tooling side

   The `FunctionGroupSet.functionGroup`_ that represents the machine function group (see [:need:`TPS_MANI_01330`]) shall
   only be referenced in the role `SoftwareCluster.claimedFunctionGroup`_ by a
   :ref:`SoftwareCluster<ARMetaClass_SoftwareCluster>` of `Identifiable.category`_ `PLATFORM_CORE`_.

   .. verify:: <VC Head>
      :id: VC_CONSTR_1789

      <Verification criteria text>

