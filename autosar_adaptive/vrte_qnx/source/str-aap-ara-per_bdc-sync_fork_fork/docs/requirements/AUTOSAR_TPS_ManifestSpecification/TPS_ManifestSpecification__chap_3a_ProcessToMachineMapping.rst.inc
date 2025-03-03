Process To Machine Mapping
==========================


General Modeling Approach
-------------------------

.. sw_req:: Mapping of a Process to a Machine
   :id: PER_TPS_MANI_03147
   :status: rejected
   :reject_reason: Irrelevant to persistency
   :safety_level: QM

   The meta-class :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>` provides the ability to map a
   :ref:`Process<ARMetaClass_Process>` to a ``Machine<ARMetaClass_Machine>``.

   ( ``RS_MANI_00006``)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03147

      <Verification criteria text>

.. sw_req:: Restriction for ProcessToMachineMapping
   :id: PER_CONSTR_1553
   :status: rejected
   :reject_reason: Irrelevant to persistency
   :safety_level: QM
   :securityrelevant: False

   The following restrictions apply for the usage of :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>`:

   #. Each combination of :ref:`Process<ARMetaClass_Process>` and ``Machine<ARMetaClass_Machine>`` shall only be
      referenced by one :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>` in the role
      `ProcessToMachineMapping.process`_ or `ProcessToMachineMapping.machine`_.
   #. Each :ref:`Process<ARMetaClass_Process>` shall only be referenced by a single
      :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>` in the role `ProcessToMachineMapping.process`_.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1553

      <Verification criteria text>

Please note that [:need:`PER_CONSTR_1553`] does not imply that a given ``Machine<ARMetaClass_Machine>`` shall only be
referenced by a single :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>`. It only says that one
:ref:`Process<ARMetaClass_Process>` shall only be mapped once, to exactly one ``Machine<ARMetaClass_Machine>``.

.. sw_req:: Mapping of a Process to a Machine is mandatory in the Execution Manifest
   :id: PER_CONSTR_5004
   :status: rejected
   :reject_reason: Irrelevant to persistency
   :safety_level: QM
   :securityrelevant: False

   Each :ref:`Process<ARMetaClass_Process>` shall be mapped by a
   :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>` to one ``Machine<ARMetaClass_Machine>``.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_5004

      <Verification criteria text>

[:need:`PER_CONSTR_5004`] means that a formal description of the assignment of a :ref:`Process<ARMetaClass_Process>` to a
``Machine<ARMetaClass_Machine>`` shall be provided in the Execution Manifest, even though the Manifest will be
uploaded to the ``Machine<ARMetaClass_Machine>`` in combination with other artifacts to which the Manifest applies.
The formal :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>` was introduced because it is useful in
the processing of the model in many cases.

Please note that according to the AUTOSAR Methodology the Execution Manifest is created on the basis of an existing
Machine Manifest and therefore the link to the ``Machine<ARMetaClass_Machine>`` can always be created in the
Execution Manifest.

.. _`Mapping of a Process to a Machine`:

.. .. figure:: img/AR_Metamodel_DOC_ProcessToMachineMapping.png

..    Mapping of a :ref:`Process<ARMetaClass_Process>` to a ``Machine<ARMetaClass_Machine>``

.. sw_req:: Existence of ProcessToMachineMapping.ProcessToMachineMapping.persistencyCentralStorageURI
   :id: PER_CONSTR_10090
   :status: accepted
   :safety_level: QM
   :securityrelevant: True
   :satisfied_by: SC_PER_ARA_PER

   Attribute :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>`.\
   `ProcessToMachineMapping.persistencyCentralStorageURI`_ shall exist if the :ref:`Process<ARMetaClass_Process>`
   referenced in the role :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>`.\
   `ProcessToMachineMapping.process`_ is also referenced by at least one
   :ref:`PersistencyPortPrototypeToDeploymentMapping<ARMetaClass_PersistencyPortPrototypeToDeploymentMapping>` in the role
   `PersistencyPortPrototypeToDeploymentMapping.process`_ **at the time when the manifest is complete**.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_10090

      Verify that a valid URI is contained in persistencyCentralStorageURI when the containing processtomachinemapping is referenced.

If, in a later AUTOSAR release, usages of
:ref:`FunctionalClusterInteractsWithFunctionalClusterMapping<ARMetaClass_FunctionalClusterInteractsWithFunctionalClusterMapping>`
were developed with the persistency functional cluster on the provider end, then the [:need:`PER_CONSTR_10090`] would have
to be extended to also cover such cases.


.. _Table__AR_MetaModel_ProcessToMachineMappingSet:

   +--------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                      | **ProcessToMachineMappingSet**\ _`ARMetaClass_ProcessToMachineMappingSet`                                                                                                                            |
   +================================================================================+======================================================================================================================================================================================================+
   | **Package**                                                                    | M2::AUTOSARTemplates::AdaptivePlatform::MachineManifest                                                                                                                                              |
   +--------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                       | This meta-class acts as a bucket for collecting ProcessToMachineMappings.                                                                                                                            |
   |                                                                                |                                                                                                                                                                                                      |
   |                                                                                | **Tags:**                                                                                                                                                                                            |
   |                                                                                |                                                                                                                                                                                                      |
   |                                                                                | atp.Status=draft                                                                                                                                                                                     |
   |                                                                                |                                                                                                                                                                                                      |
   |                                                                                | atp.recommendedPackage=ProcessToMachineMappings                                                                                                                                                      |
   +--------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                       | ``ARElement<ARMetaClass_ARElement>``, ARObject, CollectableElement, ``Identifiable<ARMetaClass_Identifiable>``,                                                                                      |
   |                                                                                | MultilanguageReferrable, ``PackageableElement<ARMetaClass_PackageableElement>``,                                                                                                                     |
   |                                                                                | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                            |
   |                                                                                |                                                                                                                                                                                                      |
   |                                                                                | ``ARElement<ARMetaClass_ARElement>``, ARObject, CollectableElement, ``Identifiable<ARMetaClass_Identifiable>``,                                                                                      |
   |                                                                                | MultilanguageReferrable, ``PackageableElement<ARMetaClass_PackageableElement>``,                                                                                                                     |
   |                                                                                | :ref:`Referrable<ARMetaClass_Referrable>`, ``UploadablePackageElement<ARMetaClass_UploadablePackageElement>``                                                                                        |
   +--------------------------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                  | **Type**                                                            | **Mult.** | **Kind** | **Note**                                                                                                |
   +--------------------------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------+
   | processToMachineMapping\ _`ProcessToMachineMappingSet.processToMachineMapping` | :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>` | \*        | aggr     | This represents the collection of ProcessToMachineMappings of the enclosing ProcessToMachineMappingSet. |
   |                                                                                |                                                                     |           |          |                                                                                                         |
   |                                                                                |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                             |
   +--------------------------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_ProcessToMachineMapping:

   +---------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                             | **ProcessToMachineMapping**\ _`ARMetaClass_ProcessToMachineMapping`                                                                                                                                                                       |
   +=======================================================================================+===========================================================================================================================================================================================================================================+
   | **Package**                                                                           | M2::AUTOSARTemplates::AdaptivePlatform::MachineManifest                                                                                                                                                                                   |
   +---------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                              | This meta-class has the ability to associate a Process with a Machine. This relation involves the definition of further                                                                                                                   |
   |                                                                                       | properties, e.g. timeouts.                                                                                                                                                                                                                |
   |                                                                                       |                                                                                                                                                                                                                                           |
   |                                                                                       | **Tags:**\ atp.Status=draft                                                                                                                                                                                                               |
   +---------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                              | ARObject,     ``Identifiable<ARMetaClass_Identifiable>`` MultilanguageReferrable,                                                                                                                                                         |
   |                                                                                       | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                                 |
   +---------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                         | **Type**                                                                                    | **Mult.** | **Kind** | **Note**                                                                                                             |
   +---------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | design\ _`ProcessToMachineMapping.design`                                             | ``ProcessDesignToMachineDesignMapping<ARMetaClass_ProcessDesignToMachineDesignMapping>``    | 0..1      | ref      | This reference represents the identification of the design-time representation for the ProcessToMachineMapping that  |
   |                                                                                       |                                                                                             |           |          | owns the reference.                                                                                                  |
   |                                                                                       |                                                                                             |           |          |                                                                                                                      |
   |                                                                                       |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                          |
   +---------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | machine\ _`ProcessToMachineMapping.machine`                                           | ``Machine<ARMetaClass_Machine>``                                                            | 0..1      | ref      | This reference identifies the Machine in the context of the ProcessToMachineMapping.                                 |
   |                                                                                       |                                                                                             |           |          |                                                                                                                      |
   |                                                                                       |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                          |
   +---------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | nonOsModuleInstantiation\ _`ProcessToMachineMapping.nonOsModuleInstantiation`         | ``NonOsModuleInstantiation<ARMetaClass_NonOsModuleInstantiation>``                          | 0..1      | ref      | This supports the optional case that the process represents a platform module.                                       |
   |                                                                                       |                                                                                             |           |          |                                                                                                                      |
   |                                                                                       |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                          |
   +---------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | persistencyCentralStorageURI\ _`ProcessToMachineMapping.persistencyCentralStorageURI` | UriString                                                                                   | 0..1      | attr     | This attribute identifies a central place for the mapped Process to store the list of available storages and version |
   |                                                                                       |                                                                                             |           |          | information.                                                                                                         |
   |                                                                                       |                                                                                             |           |          |                                                                                                                      |
   |                                                                                       |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                          |
   +---------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | process\ _`ProcessToMachineMapping.process`                                           | :ref:`Process<ARMetaClass_Process>`                                                         | 1         | ref      | This reference identifies the Process in the context of the ProcessToMachineMapping.                                 |
   |                                                                                       |                                                                                             |           |          |                                                                                                                      |
   |                                                                                       |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                          |
   +---------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | shallNotRunOn\ _`ProcessToMachineMapping.shallNotRunOn`                               | :ref:`ProcessorCore<ARMetaClass_ProcessorCore>`                                             | \*        | ref      | This reference indicates a collection of cores onto which the mapped process shall not be executing.                 |
   |                                                                                       |                                                                                             |           |          |                                                                                                                      |
   |                                                                                       |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                          |
   +---------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | shallRunOn\ _`ProcessToMachineMapping.shallRunOn`                                     | :ref:`ProcessorCore<ARMetaClass_ProcessorCore>`                                             | \*        | ref      | This reference indicates a collection of cores onto which the mapped process shall be executing.                     |
   |                                                                                       |                                                                                             |           |          |                                                                                                                      |
   |                                                                                       |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                          |
   +---------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+


Core Affinity
-------------

.. sw_req:: Description of Core affinity
   :id: PER_TPS_MANI_03148
   :status: rejected
   :reject_reason: Irrelevant to persistency
   :safety_level: QM

   The meta-class :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>` provides the ability to restrict the
   assignment of processes to selected :ref:`ProcessorCore<ARMetaClass_ProcessorCore>`\ s with the two references
   `ProcessToMachineMapping.shallRunOn`_ and `ProcessToMachineMapping.shallNotRunOn`_.

   ( ``RS_MANI_00020``)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03148

      <Verification criteria text>

.. sw_req:: Usage of ProcessToMachineMapping.shallRunOn and ProcessToMachineMapping.shallNotRunOn references
   :id: PER_CONSTR_3393
   :status: rejected
   :reject_reason: Irrelevant to persistency
   :safety_level: QM
   :securityrelevant: False

   The :ref:`ProcessorCore<ARMetaClass_ProcessorCore>` that is referenced by a
   :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>` in the role `ProcessToMachineMapping.shallRunOn`_
   or `ProcessToMachineMapping.shallNotRunOn`_ shall be aggregated by the ``Machine<ARMetaClass_Machine>`` that is
   referenced in the role `ProcessToMachineMapping.machine`_ by the same
   :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>`.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_3393

      <Verification criteria text>

.. sw_req:: Consistency of references ProcessToMachineMapping.shallRunOn and ProcessToMachineMapping.shallNotRunOn
   :id: PER_CONSTR_1676
   :status: rejected
   :reject_reason: Irrelevant to persistency
   :safety_level: QM
   :securityrelevant: False

   Within the context of one :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>`, all
   :ref:`ProcessorCore<ARMetaClass_ProcessorCore>`\ s referenced in the role `ProcessToMachineMapping.shallRunOn`_ or
   `ProcessToMachineMapping.shallNotRunOn`_ shall be aggregated by the same :ref:`Processor<ARMetaClass_Processor>`.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1676

      <Verification criteria text>

If a model defines that a given :ref:`Process<ARMetaClass_Process>` shall run on a select set of
:ref:`ProcessorCore<ARMetaClass_ProcessorCore>`\ s then there is hardly a use case to (in addition) also specify the
opposite, i.e. that the :ref:`Process<ARMetaClass_Process>` shall not run on another set of
:ref:`ProcessorCore<ARMetaClass_ProcessorCore>`\ s, and vice versa.

In other words, either there is a motivation to identify the :ref:`ProcessorCore<ARMetaClass_ProcessorCore>`\ s on
which a :ref:`Process<ARMetaClass_Process>` is supposed to run or there is a motivation to do the exact opposite and
specify the :ref:`ProcessorCore<ARMetaClass_ProcessorCore>`\ s where the :ref:`Process<ARMetaClass_Process>` is not
supposed to run.

This conclusion provides the motivation for the existence of [:need:`PER_CONSTR_1677`].

.. sw_req:: Mutual exclusive existence of references ProcessToMachineMapping.shallRunOn and ProcessToMachineMapping.shallNotRunOn
   :id: PER_CONSTR_1677
   :status: rejected
   :reject_reason: Irrelevant to persistency
   :safety_level: QM
   :securityrelevant: False

   For any given :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>`, either the reference in the role
   `ProcessToMachineMapping.shallRunOn`_ or the reference in the role `ProcessToMachineMapping.shallNotRunOn`_ may exist.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1677

      <Verification criteria text>


Default Start-up and Termination Timeout
----------------------------------------

.. sw_req:: Default value for termination timeout
   :id: PER_TPS_MANI_03151
   :status: rejected
   :reject_reason: Irrelevant to persistency
   :safety_level: QM

   The meta-class ``Machine<ARMetaClass_Machine>`` provides the ability to define a default value for termination
   timeout of applications in the context of the ``Machine<ARMetaClass_Machine>`` with the attribute
   `EnterExitTimeout.exitTimeoutValue`_ that is available in the :ref:`EnterExitTimeout<ARMetaClass_EnterExitTimeout>`
   meta-class that is aggregated by the ``Machine<ARMetaClass_Machine>`` in the role
   ``Machine.defaultApplicationTimeout``.

   ( ``RS_MANI_00007``)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03151

      <Verification criteria text>

.. sw_req:: Default value for start-up timeout on the Machine is not configurable
   :id: PER_CONSTR_3394
   :status: rejected
   :reject_reason: Irrelevant to persistency
   :safety_level: QM
   :securityrelevant: False

   The attribute `EnterExitTimeout.enterTimeoutValue`_ that is available in the
   :ref:`EnterExitTimeout<ARMetaClass_EnterExitTimeout>` is not allowed to be used if the
   :ref:`EnterExitTimeout<ARMetaClass_EnterExitTimeout>` is aggregated by the ``Machine<ARMetaClass_Machine>`` in the
   role ``Machine.defaultApplicationTimeout``.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_3394

      <Verification criteria text>


.. _Table__AR_MetaModel_EnterExitTimeout:

   +----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------+
   | **Class**                                                | **EnterExitTimeout**\ _`ARMetaClass_EnterExitTimeout`                                                        |
   +==========================================================+==============================================================================================================+
   | **Package**                                              | M2::AUTOSARTemplates::AdaptivePlatform::MachineManifest                                                      |
   +----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------+
   | **Note**                                                 | This meta-class represents the ability to specify a pair of timeouts, one for entering, and one for exiting. |
   |                                                          |                                                                                                              |
   |                                                          | **Tags:**\ atp.Status=draft                                                                                  |
   +----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------+
   | **Base**                                                 | ARObject                                                                                                     |
   +----------------------------------------------------------+----------------+-----------+----------+----------------------------------------------------------------------+
   | **Attribute**                                            | **Type**       | **Mult.** | **Kind** | **Note**                                                             |
   +----------------------------------------------------------+----------------+-----------+----------+----------------------------------------------------------------------+
   | enterTimeoutValue\ _`EnterExitTimeout.enterTimeoutValue` | TimeValue      | 0..1      | attr     | This attribute represents the value of the enter timeout in seconds. |
   |                                                          |                |           |          |                                                                      |
   |                                                          |                |           |          | **Tags:**\ atp.Status=draft                                          |
   +----------------------------------------------------------+----------------+-----------+----------+----------------------------------------------------------------------+
   | exitTimeoutValue\ _`EnterExitTimeout.exitTimeoutValue`   | TimeValue      | 0..1      | attr     | This attribute represents the value of the exit timeout in seconds.  |
   |                                                          |                |           |          |                                                                      |
   |                                                          |                |           |          | **Tags:**\ atp.Status=draft                                          |
   +----------------------------------------------------------+----------------+-----------+----------+----------------------------------------------------------------------+

