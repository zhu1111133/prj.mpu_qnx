Persistency Deployment
======================


.. _chap_3a_PersistencyDeploymentOverview:

Overview
--------

This chapter explains the part of the support for persistent storage in terms of mapping of concrete storage models to
the corresponding parts of the application software.

.. sw_req:: Semantics of meta-class PersistencyDeployment
   :id: PER_TPS_MANI_01205
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   Abstract meta-class :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>` provides shared attributes to more
   specific specializations.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01205

      Verified implicitly by tests using KVS or FS since this is the parent class of both.


.. _Table__AR_MetaModel_PersistencyDeployment:

   +---------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                           | **PersistencyDeployment**\ _`ARMetaClass_PersistencyDeployment` (abstract)                                                                                                                                                                             |
   +=====================================================================+========================================================================================================================================================================================================================================================+
   | **Package**                                                         | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::Persistency                                                                                                                                                                          |
   +---------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                            | This abstract meta-class serves as a base class for concrete classes representing different aspects of persistency.                                                                                                                                    |
   |                                                                     |                                                                                                                                                                                                                                                        |
   |                                                                     | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                            |
   +---------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                            | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``                                                                                                                                     |
   |                                                                     | MultilanguageReferrable,      ``PackageableElement<ARMetaClass_PackageableElement>``                                                                                                                                                                   |
   |                                                                     | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                                              |
   |                                                                     |                                                                                                                                                                                                                                                        |
   |                                                                     | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``                                                                                                                                     |
   |                                                                     | MultilanguageReferrable,      ``PackageableElement<ARMetaClass_PackageableElement>``                                                                                                                                                                   |
   |                                                                     | :ref:`Referrable<ARMetaClass_Referrable>`,                                                                                                                                                                                                             |
   |                                                                     | ``UploadableExclusivePackageElement<ARMetaClass_UploadableExclusivePackageElement>``,                                                                                                                                                                  |
   |                                                                     | ``UploadablePackageElement<ARMetaClass_UploadablePackageElement>``                                                                                                                                                                                     |
   +---------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                                      |                                                                                                                                                                                                                                                        |
   |                                                                     |                                                                                                                                                                                                                                                        |
   |                                                                     | :ref:`PersistencyFileStorage<ARMetaClass_PersistencyFileStorage>`,                                                                                                                                                                                     |
   |                                                                     | :ref:`PersistencyKeyValueStorage<ARMetaClass_PersistencyKeyValueStorage>`                                                                                                                                                                              |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                       | **Type**                                                                                                      | **Mult.** | **Kind** | **Note**                                                                                                        |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+
   | maximumAllowedSize\ _`PersistencyDeployment.maximumAllowedSize`     | PositiveUnlimitedInteger                                                                                      | 0..1      | attr     | The value of this attribute represents the maximum size allowed at deployment time for the enclosing            |
   |                                                                     |                                                                                                               |           |          | PersistencyDeployment.                                                                                          |
   |                                                                     |                                                                                                               |           |          |                                                                                                                 |
   |                                                                     |                                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                     |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+
   | minimumSustainedSize\ _`PersistencyDeployment.minimumSustainedSize` | PositiveInteger                                                                                               | 0..1      | attr     | The value of this attribute represents the minimum size guaranteed at deployment time for the enclosing         |
   |                                                                     |                                                                                                               |           |          | PersistencyDeployment.                                                                                          |
   |                                                                     |                                                                                                               |           |          |                                                                                                                 |
   |                                                                     |                                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                     |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+
   | redundancyHandling\ _`PersistencyDeployment.redundancyHandling`     | :ref:`PersistencyRedundancyHandling<ARMetaClass_PersistencyRedundancyHandling>`                               | \*        | aggr     | This aggregation represents the chosen approaches to handle redundancy.                                         |
   |                                                                     |                                                                                                               |           |          |                                                                                                                 |
   |                                                                     |                                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                     |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+
   | updateStrategy\ _`PersistencyDeployment.updateStrategy`             | :ref:`PersistencyCollectionLevelUpdateStrategyEnum<ARMetaClass_PersistencyCollectionLevelUpdateStrategyEnum>` | 1         | attr     | This attribute shall be used to specify the update strategy of the respective PersistencyDeployment as a whole. |
   |                                                                     |                                                                                                               |           |          |                                                                                                                 |
   |                                                                     |                                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                     |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+
   | version\ _`PersistencyDeployment.version`                           | :ref:`StrongRevisionLabelString<ARMetaClass_StrongRevisionLabelString>`                                       | 0..1      | attr     | The attribute represents the version of the PersistencyFileStorage or PersistencyKeyValueStorage.               |
   |                                                                     |                                                                                                               |           |          |                                                                                                                 |
   |                                                                     |                                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                     |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+

.. _`Modeling of the abstract base class PersistencyDeployment`:

.. .. figure:: img/AR_MetaModel_DOC_PersistencyDeployment.png

..    Modeling of the abstract base class :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>`

.. sw_req:: Completeness of the PersistencyDeployment.PersistencyDeployment.version
   :id: PER_CONSTR_10035
   :status: rejected
   :reject_reason: Implemented by tooling
   :safety_level: QM
   :securityrelevant: True
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>`.\ `PersistencyDeployment.version`_ shall contain
   all the following parts:

   - Major version
   - Minor version
   - Patch version
   - Additional labels for pre-release version and build metadata

   **at the time when the manifest is complete**.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_10035

      Verified by constraint implementation in vrte_fs - no tests will build without a correct version. Implicitly tested by all
      BTs with KVS or FS.

The `PersistencyDeployment.version`_ is used to determine whether an update or rollback of persistent data is required.
When an application opens the :ref:`PersistencyFileStorage<ARMetaClass_PersistencyFileStorage>` or
:ref:`PersistencyKeyValueStorage<ARMetaClass_PersistencyKeyValueStorage>`, the Persistency module will check the
:ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>`.\ `PersistencyDeployment.version`_ in the manifest
against the stored version information.

If the stored version is lower than the manifest version, the Persistency module will update persistent data after
creating a backup of the data (see [SWS_PER_00386] for more details).

If the stored version is higher than the manifest version, a rollback of the persistent data from the backup is
required (see [SWS_PER_00396] for more details).

.. sw_req:: Semantics of meta-class PersistencyDeploymentElement
   :id: PER_TPS_MANI_01321
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   Meta-class :ref:`PersistencyDeploymentElement<ARMetaClass_PersistencyDeploymentElement>` represents an abstract base
   class for the modeling of different aspects of persistency on element level.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01321

      Implicit verification by all KVS and FS usage in BTs.

.. _`Modeling of the abstract base class PersistencyDeploymentElement`:

.. .. figure:: img/AR_MetaModel_DOC_PersistencyDeploymentElement.png

..    Modeling of the abstract base class :ref:`PersistencyDeploymentElement<ARMetaClass_PersistencyDeploymentElement>`


.. _Table__AR_MetaModel_PersistencyDeploymentElement:

   +----------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                      | **PersistencyDeploymentElement**\ _`ARMetaClass_PersistencyDeploymentElement` (abstract)                                                                                                                                                   |
   +================================================================+============================================================================================================================================================================================================================================+
   | **Package**                                                    | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::Persistency                                                                                                                                                              |
   +----------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                       | This abstract meta-class serves as a base class for concrete classes representing different aspects of elements of a                                                                                                                       |
   |                                                                | PersistencyDeployment.                                                                                                                                                                                                                     |
   |                                                                |                                                                                                                                                                                                                                            |
   |                                                                | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                |
   +----------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                       | ARObject,      ``Identifiable<ARMetaClass_Identifiable>`` MultilanguageReferrable,                                                                                                                                                         |
   |                                                                | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                                  |
   +----------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                                 |                                                                                                                                                                                                                                            |
   |                                                                |                                                                                                                                                                                                                                            |
   |                                                                | :ref:`PersistencyFile<ARMetaClass_PersistencyFile>`, :ref:`PersistencyKeyValuePair<ARMetaClass_PersistencyKeyValuePair>`                                                                                                                   |
   +----------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                  | **Type**                                                                                                | **Mult.** | **Kind** | **Note**                                                                                                  |
   +----------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------+
   | updateStrategy\ _`PersistencyDeploymentElement.updateStrategy` | :ref:`PersistencyElementLevelUpdateStrategyEnum<ARMetaClass_PersistencyElementLevelUpdateStrategyEnum>` | 0..1      | attr     | This attribute can be used to specify the update strategy of the respective PersistencyDeploymentElement. |
   |                                                                |                                                                                                         |           |          |                                                                                                           |
   |                                                                |                                                                                                         |           |          | **Tags:**\ atp.Status=draft                                                                               |
   +----------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------+

.. _`Modeling of the abstract base class PersistencyPortPrototypeToDeploymentMapping`:

.. .. figure:: img/AR_MetaModel_DOC_PersistencyPortPrototypeToDeploymentMapping.png

..    Modeling of the abstract base class :ref:`PersistencyPortPrototypeToDeploymentMapping<ARMetaClass_PersistencyPortPrototypeToDeploymentMapping>`

.. sw_req:: Semantics of meta-class PersistencyPortPrototypeToDeploymentMapping
   :id: PER_TPS_MANI_01322
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   Meta-class :ref:`PersistencyPortPrototypeToDeploymentMapping<ARMetaClass_PersistencyPortPrototypeToDeploymentMapping>`
   represents an abstract base class for the modeling of the mapping of concrete persistency cases (key-value storage,
   file storage) to a :ref:`PortPrototype<ARMetaClass_PortPrototype>` and a :ref:`Process<ARMetaClass_Process>`.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01322

      Implicitly verified by all BTs containing a PersistencyPortPrototypeToFileStorageMapping or PersistencyPortPrototypeToKeyValueStorageMapping.


.. _Table__AR_MetaModel_PersistencyPortPrototypeToDeploymentMapping:

   +-----------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                   | **PersistencyPortPrototypeToDeploymentMapping**\ _`ARMetaClass_PersistencyPortPrototypeToDeploymentMapping` (abstract)                                                 |
   +=============================================================================+========================================================================================================================================================================+
   | **Package**                                                                 | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::Persistency                                                                                          |
   +-----------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                    | This abstract bas class implements the shared functionality of all mapping between a PortPrototype, a Process, and a                                                   |
   |                                                                             | specific subclass of PersistencyDeployment.                                                                                                                            |
   |                                                                             |                                                                                                                                                                        |
   |                                                                             | **Tags:**\ atp.Status=draft                                                                                                                                            |
   +-----------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                    | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``                                                     |
   |                                                                             | MultilanguageReferrable,      ``PackageableElement<ARMetaClass_PackageableElement>``                                                                                   |
   |                                                                             | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                              |
   |                                                                             |                                                                                                                                                                        |
   |                                                                             | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``                                                     |
   |                                                                             | MultilanguageReferrable,      ``PackageableElement<ARMetaClass_PackageableElement>``                                                                                   |
   |                                                                             | :ref:`Referrable<ARMetaClass_Referrable>`,                                                                                                                             |
   |                                                                             | ``UploadableExclusivePackageElement<ARMetaClass_UploadableExclusivePackageElement>``,                                                                                  |
   |                                                                             | ``UploadablePackageElement<ARMetaClass_UploadablePackageElement>``                                                                                                     |
   +-----------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                                              |                                                                                                                                                                        |
   |                                                                             |                                                                                                                                                                        |
   |                                                                             | :ref:`PersistencyPortPrototypeToFileStorageMapping<ARMetaClass_PersistencyPortPrototypeToFileStorageMapping>`,                                                         |
   |                                                                             | :ref:`PersistencyPortPrototypeToKeyValueStorageMapping<ARMetaClass_PersistencyPortPrototypeToKeyValueStorageMapping>`                                                  |
   +-----------------------------------------------------------------------------+-------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------+
   | **Attribute**                                                               | **Type**                                        | **Mult.** | **Kind** | **Note**                                                                                      |
   +-----------------------------------------------------------------------------+-------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------+
   | portPrototype\ _`PersistencyPortPrototypeToDeploymentMapping.portPrototype` | :ref:`PortPrototype<ARMetaClass_PortPrototype>` | 0..1      | iref     | This reference represents the mapped PortPrototype.                                           |
   |                                                                             |                                                 |           |          |                                                                                               |
   |                                                                             |                                                 |           |          | **Tags:**\ atp.Status=draft                                                                   |
   |                                                                             |                                                 |           |          |                                                                                               |
   |                                                                             |                                                 |           |          | \ **InstanceRef implemented by:**\ \                                                          |
   |                                                                             |                                                 |           |          | ``PortPrototypeInExecutableInstanceRef<ARMetaClass_PortPrototypeInExecutableInstanceRef>``    |
   +-----------------------------------------------------------------------------+-------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------+
   | process\ _`PersistencyPortPrototypeToDeploymentMapping.process`             | :ref:`Process<ARMetaClass_Process>`             | 1         | ref      | This reference represents the process required as context for the mapping.                    |
   |                                                                             |                                                 |           |          |                                                                                               |
   |                                                                             |                                                 |           |          | **Tags:**\ atp.Status=draft                                                                   |
   +-----------------------------------------------------------------------------+-------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------+


.. _chap_3a_PersistencyDeploymentRedundancy:

Redundancy Handling
^^^^^^^^^^^^^^^^^^^

.. sw_req:: Modeling of redundancy in the context of PersistencyDeployment
   :id: PER_TPS_MANI_01206
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The deployment level provides the ability to provide a more detailed definition of redundant behavior for both
   key-value storage and file storage.

   This modeling is attached to the abstract base class :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>` in
   order to let both aspects of persistency on the *AUTOSAR adaptive platform* benefit from the existence of meta-class
   :ref:`PersistencyRedundancyHandling<ARMetaClass_PersistencyRedundancyHandling>`.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01206

      Implicitly verified by all BTs configuring redundancy.

.. sw_req:: Consistency of values of attributes PersistencyInterface.PersistencyInterface.redundancy and PersistencyRedundancyHandling.PersistencyRedundancyHandling.scope
   :id: PER_CONSTR_1710
   :status: rejected
   :reject_reason: Implemented by tooling
   :safety_level: QM
   :securityrelevant: True
   :satisfied_by: SC_PER_ARA_PER

   If attribute :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`.\ `PersistencyInterface.redundancy`_ is set
   to value :ref:`PersistencyRedundancyEnum<ARMetaClass_PersistencyRedundancyEnum>`.\
   `PersistencyRedundancyEnum.redundantPerElement`_ then attribute
   :ref:`PersistencyRedundancyHandling<ARMetaClass_PersistencyRedundancyHandling>`.\
   `PersistencyRedundancyHandling.scope`_ shall be set to
   :ref:`PersistencyRedundancyHandlingScopeEnum<ARMetaClass_PersistencyRedundancyHandlingScopeEnum>`.\
   `PersistencyRedundancyHandlingScopeEnum.persistencyRedundancyHandlingScopeElement`_ for at least one
   :ref:`PersistencyRedundancyHandling<ARMetaClass_PersistencyRedundancyHandling>` aggregated by the corresponding
   :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>`.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1710

      Verify that vrte_fs reports an error if the above conditions are not met.


.. _chap_3a_PersistencyDeploymentUpdate:

Update Handling
^^^^^^^^^^^^^^^

.. sw_req:: PersistencyDeployment.PersistencyDeployment.updateStrategy overrides PersistencyInterface.PersistencyInterface.updateStrategy
   :id: PER_TPS_MANI_01155
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The value of attribute :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>`.\
   `PersistencyDeployment.updateStrategy`_ shall overrule the value of
   :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`.\ `PersistencyInterface.updateStrategy`_ for any
   combination of :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>` mapped to a
   :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>` by means of a
   :ref:`PersistencyPortPrototypeToDeploymentMapping<ARMetaClass_PersistencyPortPrototypeToDeploymentMapping>`.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01155

      Verified by test declaring UPDATE-STRATEGY on both collection and element level, and demonstrate
      that the element level strategy is applied.

.. sw_req:: Semantics of PersistencyDeployment.PersistencyDeployment.updateStrategy
   :id: PER_TPS_MANI_01147
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The attribute :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>`.\ `PersistencyDeployment.updateStrategy`_
   shall be used to specify the strategy for updating the actual persistent elements.

   This update strategy shall be applied to the :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>` as a whole
   except for the explicitly modeled :ref:`PersistencyDeploymentElement<ARMetaClass_PersistencyDeploymentElement>`\ s that
   define their own `PersistencyDeploymentElement.updateStrategy`_.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01147

      Implicitly verified by tests specifying UPDATE-STRATEGY on either collection- or element-level.

.. sw_req:: Semantics of PersistencyDeployment.updateStrategy on collection level
   :id: PER_TPS_MANI_01157
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The semantics of attribute `PersistencyDeployment.updateStrategy`_ on collection level is specified in
   Table `table_3a_SemanticsOfUpdateStrategyInterface`_.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01157

      Verify that the behaviour in table 3a is observed for the update case when UPDATE-STRATEGY on
      collection-level is set to DELETE/KEEP-EXISTING.

.. _table_3a_SemanticsOfUpdateStrategyInterface:

   +--------------------------------------------------------------+----------------------------+-------------------------------------------------------+
   | **PersistencyDeployment.updateStrategy**                     | **Use Case: Installation** | **Use Case: Update**                                  |
   +==============================================================+============================+=======================================================+
   | `PersistencyCollectionLevelUpdateStrategyEnum.delete`_       | irrelevant                 | delete all elements not contained in current manifest |
   +--------------------------------------------------------------+----------------------------+-------------------------------------------------------+
   | `PersistencyCollectionLevelUpdateStrategyEnum.keepExisting`_ | irrelevant                 | keep all elements not contained in current manifest   |
   +--------------------------------------------------------------+----------------------------+-------------------------------------------------------+

.. sw_req:: Definition of PersistencyDeploymentElement.updateStrategy on element level
   :id: PER_TPS_MANI_01313
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The definition of the update strategy on element level is modeled by means of the abstract base class
   :ref:`PersistencyDeploymentElement<ARMetaClass_PersistencyDeploymentElement>` (and its attribute
   `PersistencyDeploymentElement.updateStrategy`_\ ) from which the concrete sub-classes for persistency elements are
   derived.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01313

      Verified by all tests specifying UPDATE-STRATEGY on an element level

.. sw_req:: Semantics of PersistencyDeployment.updateStrategy on element level
   :id: PER_TPS_MANI_01159
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The semantics of attribute `PersistencyDeployment.updateStrategy`_ on element level is specified in
   Table `table_3a_SemanticsOfUpdateStrategyElement`_.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01159

      Verify that the behaviour in table 3a is observed for the update case when UPDATE-STRATEGY on
      element-level is set to DELETE/KEEP-EXISTING/OVERWRITE.


.. _table_3a_SemanticsOfUpdateStrategyElement:

   +-----------------------------------------------------------+----------------------------+----------------------+
   | **PersistencyDeployment.updateStrategy**                  | **Use Case: Installation** | **Use Case: Update** |
   +===========================================================+============================+======================+
   | `PersistencyElementLevelUpdateStrategyEnum.delete`_       | don't create               | remove               |
   +-----------------------------------------------------------+----------------------------+----------------------+
   | `PersistencyElementLevelUpdateStrategyEnum.keepExisting`_ | create                     | do nothing           |
   +-----------------------------------------------------------+----------------------------+----------------------+
   | `PersistencyElementLevelUpdateStrategyEnum.overwrite`_    | create                     | replace              |
   +-----------------------------------------------------------+----------------------------+----------------------+

.. sw_req:: Semantics of PersistencyDeploymentElement.PersistencyDeploymentElement.updateStrategy
   :id: PER_TPS_MANI_01148
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The attribute :ref:`PersistencyDeploymentElement<ARMetaClass_PersistencyDeploymentElement>`.\
   `PersistencyDeploymentElement.updateStrategy`_ can be used to specify the strategy for updating the actual persistent
   element that corresponds to :ref:`PersistencyDeploymentElement<ARMetaClass_PersistencyDeploymentElement>`.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01148

      Verified by specifying UPDATE-STRATEGY on element-level and confirming expected behaviour.

.. sw_req:: PersistencyDeploymentElement.PersistencyDeploymentElement.updateStrategy overrides PersistencyDeployment.PersistencyDeployment.updateStrategy
   :id: PER_TPS_MANI_01156
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The value specified for :ref:`PersistencyDeploymentElement<ARMetaClass_PersistencyDeploymentElement>`.\
   `PersistencyDeploymentElement.updateStrategy`_ overrides the value of
   :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>`.\ `PersistencyDeployment.updateStrategy`_ for this
   specific :ref:`PersistencyDeploymentElement<ARMetaClass_PersistencyDeploymentElement>`.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01156

      Verified by setting differing UPDATE-STRATEGYs on collection- and element-level and seeing that
      the element-level is applied.

.. sw_req:: Value of PersistencyDeploymentElement.PersistencyDeploymentElement.updateStrategy overrides PersistencyInterfaceElement.PersistencyInterfaceElement.updateStrategy
   :id: PER_TPS_MANI_01182
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The value of attribute :ref:`PersistencyDeploymentElement<ARMetaClass_PersistencyDeploymentElement>`.\
   `PersistencyDeploymentElement.updateStrategy`_ overrides the value of attribute
   :ref:`PersistencyInterfaceElement<ARMetaClass_PersistencyInterfaceElement>`.\
   `PersistencyInterfaceElement.updateStrategy`_

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01182

      Verified by setting differing UPDATE-STRATEGYs on interface- and element-level and seeing that
      the element-level is applied.

This means that the integrator of the software gets the authority to either agree to the designer's point of view or
else overrule the designer's decision based on superior knowledge regarding the integration strategy.


Size Handling
^^^^^^^^^^^^^

.. sw_req:: Semantics of PersistencyDeployment.PersistencyDeployment.minimumSustainedSize
   :id: PER_TPS_MANI_01196
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   Attribute :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>`.\
   `PersistencyDeployment.minimumSustainedSize`_ can be used for the definition of a **minimum amount of storage** that
   the :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>` will need to allocate from an integrator's point of
   view.

   It is the responsibility of the underlying platform to make sure that this minimum amount of storage is available at
   any time.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01196

      Verified by setting the minimum-sustained-size and observing that the correct number of bytes is reserved.

.. sw_req:: Semantics of PersistencyDeployment.PersistencyDeployment.maximumAllowedSize
   :id: PER_TPS_MANI_01197
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   Attribute :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>`.\ `PersistencyDeployment.maximumAllowedSize`_
   can be used for the definition of the **maximum amount of storage** that the
   :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>` may allocate at runtime from an integrator's point of
   view.

   The existence of :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>`.\
   `PersistencyDeployment.maximumAllowedSize`_ does not constitute a binding requirement to the platform that this amount
   of storage shall be available at any time.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01197

      Verified by setting the maximum-sustained-size and observing that it is not possible for a storage
      to exceed it.

For explanation, the amount of storage available shall be at least the sum of the values of
`PersistencyDeployment.minimumSustainedSize`_.

That said, it is consequently plausible that storage might be exceeded if more than the minimum amount of storage (let
alone the maximum amount) is allocated by all the key-value storage at the same time.


Security Handling
^^^^^^^^^^^^^^^^^

The encryption and/or authentication of data stored in a Key-Value Storage or File Storage is described in the manifest
by :ref:`PersistencyDeploymentToCryptoKeySlotMapping<ARMetaClass_PersistencyDeploymentToCryptoKeySlotMapping>` or
:ref:`PersistencyDeploymentElementToCryptoKeySlotMapping<ARMetaClass_PersistencyDeploymentElementToCryptoKeySlotMapping>`
that are described in more detail in chapter `PersistencyDeploymentToCryptoKeySlotMapping`_ and chapter
`PersistencyDeploymentElementToCryptoKeySlotMapping`_.

If the :ref:`PersistencyDeploymentToCryptoKeySlotMapping<ARMetaClass_PersistencyDeploymentToCryptoKeySlotMapping>`.\
`PersistencyDeploymentToCryptoKeySlotMapping.keySlotUsage`_ or
:ref:`PersistencyDeploymentElementToCryptoKeySlotMapping<ARMetaClass_PersistencyDeploymentElementToCryptoKeySlotMapping>`.\
`PersistencyDeploymentElementToCryptoKeySlotMapping.keySlotUsage`_ is set to `CryptoKeySlotUsageEnum.encryption`_, the
Persistency cluster shall encrypt the data before storing it to the persistent memory or shall decrypt the data after
reading it from persistent memory.

If the :ref:`PersistencyDeploymentToCryptoKeySlotMapping<ARMetaClass_PersistencyDeploymentToCryptoKeySlotMapping>`.\
`PersistencyDeploymentToCryptoKeySlotMapping.keySlotUsage`_ or
:ref:`PersistencyDeploymentElementToCryptoKeySlotMapping<ARMetaClass_PersistencyDeploymentElementToCryptoKeySlotMapping>`.\
`PersistencyDeploymentElementToCryptoKeySlotMapping.keySlotUsage`_ is set to `CryptoKeySlotUsageEnum.verification`_,
the Persistency cluster shall sign the data before storing it to the persistent memory or verify the signature of the
data after reading it from persistent memory.

Please note that the
:ref:`PersistencyDeploymentToCryptoKeySlotMapping<ARMetaClass_PersistencyDeploymentToCryptoKeySlotMapping>` is able to
define a `PersistencyDeploymentToCryptoKeySlotMapping.verificationHash`_ that shall by used by the PersistencyCluster
to verify the data. The same is true for the
:ref:`PersistencyDeploymentElementToCryptoKeySlotMapping<ARMetaClass_PersistencyDeploymentElementToCryptoKeySlotMapping>`.\
`PersistencyDeploymentElementToCryptoKeySlotMapping.verificationHash`_.


Deployment of Persistent Key-Value Storage
------------------------------------------

.. sw_req:: Semantics of PersistencyKeyValueStorage
   :id: PER_TPS_MANI_01079
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   Meta-class :ref:`PersistencyKeyValueStorage<ARMetaClass_PersistencyKeyValueStorage>` represents an actual key-value
   storage used for persistently storing data.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01079

      Implicitly verified by tests using KVS


.. _Table__AR_MetaModel_PersistencyKeyValueStorage:

   +----------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                | **PersistencyKeyValueStorage**\ _`ARMetaClass_PersistencyKeyValueStorage`                                                                                                                                |
   +==========================================================+==========================================================================================================================================================================================================+
   | **Package**                                              | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::Persistency                                                                                                                            |
   +----------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                 | This meta-class represents the ability to model a key-value storage on deployment level.                                                                                                                 |
   |                                                          |                                                                                                                                                                                                          |
   |                                                          | **Tags:**                                                                                                                                                                                                |
   |                                                          |                                                                                                                                                                                                          |
   |                                                          | atp.Status=draft                                                                                                                                                                                         |
   |                                                          |                                                                                                                                                                                                          |
   |                                                          | atp.recommendedPackage=PersistencyKeyValueStorages                                                                                                                                                       |
   +----------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                 | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``                                                                                       |
   |                                                          | MultilanguageReferrable,      ``PackageableElement<ARMetaClass_PackageableElement>``                                                                                                                     |
   |                                                          | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                |
   |                                                          |                                                                                                                                                                                                          |
   |                                                          | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``                                                                                       |
   |                                                          | MultilanguageReferrable,      ``PackageableElement<ARMetaClass_PackageableElement>``                                                                                                                     |
   |                                                          | :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>`, :ref:`Referrable<ARMetaClass_Referrable>`,                                                                                              |
   |                                                          | ``UploadableExclusivePackageElement<ARMetaClass_UploadableExclusivePackageElement>``,                                                                                                                    |
   |                                                          | ``UploadablePackageElement<ARMetaClass_UploadablePackageElement>``                                                                                                                                       |
   +----------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                            | **Type**                                                            | **Mult.** | **Kind** | **Note**                                                                                                    |
   +----------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------+
   | keyValuePair\ _`PersistencyKeyValueStorage.keyValuePair` | :ref:`PersistencyKeyValuePair<ARMetaClass_PersistencyKeyValuePair>` | \*        | aggr     | This aggregation represents the key-value-pairs owned by the enclosing PersistencyKeyValueStorage.          |
   |                                                          |                                                                     |           |          |                                                                                                             |
   |                                                          |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                                 |
   +----------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------+
   | uri\ _`PersistencyKeyValueStorage.uri`                   | UriString                                                           | 0..1      | attr     | This attribute holds the storage location for the PersistencyKeyValueStorage, e.g. file on the file system. |
   |                                                          |                                                                     |           |          |                                                                                                             |
   |                                                          |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                                 |
   +----------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------+

.. sw_req:: Semantics of PersistencyKeyValuePair
   :id: PER_TPS_MANI_01144
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   Meta-class :ref:`PersistencyKeyValuePair<ARMetaClass_PersistencyKeyValuePair>` represents an **entry** to a key-value
   storage (formalized by :ref:`PersistencyKeyValueStorage<ARMetaClass_PersistencyKeyValueStorage>`\ ) used for
   persistently storing data.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01144

      Implicitly verified by any test using Key Value Pairs in a KVS


.. _Table__AR_MetaModel_PersistencyKeyValuePair:

   +---------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                               | **PersistencyKeyValuePair**\ _`ARMetaClass_PersistencyKeyValuePair`                                                                                                                                                             |
   +=========================================================+=================================================================================================================================================================================================================================+
   | **Package**                                             | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::Persistency                                                                                                                                                   |
   +---------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                | This meta-class represents the ability to formally model a key-value pair in the context of the deployment of                                                                                                                   |
   |                                                         | persistency.                                                                                                                                                                                                                    |
   |                                                         |                                                                                                                                                                                                                                 |
   |                                                         | **Tags:**\ atp.Status=draft                                                                                                                                                                                                     |
   +---------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                | ARObject,      ``Identifiable<ARMetaClass_Identifiable>`` MultilanguageReferrable,                                                                                                                                              |
   |                                                         | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                       |
   |                                                         |                                                                                                                                                                                                                                 |
   |                                                         | ARObject,      ``Identifiable<ARMetaClass_Identifiable>`` MultilanguageReferrable,                                                                                                                                              |
   |                                                         | :ref:`PersistencyDeploymentElement<ARMetaClass_PersistencyDeploymentElement>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                        |
   +---------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                           | **Type**                                                                          | **Mult.** | **Kind** | **Note**                                                                                                             |
   +---------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | initValue\ _`PersistencyKeyValuePair.initValue`         | ``ValueSpecification<ARMetaClass_ValueSpecification>``                            | 0..1      | aggr     | This aggregation represents the ability to define an initial value for the value side of the key-value pair. Please  |
   |                                                         |                                                                                   |           |          | note that it does not make sense to configure an initial value if the PersistencyDeploymentElement.updateStrategy is |
   |                                                         |                                                                                   |           |          | set to the value delete.                                                                                             |
   |                                                         |                                                                                   |           |          |                                                                                                                      |
   |                                                         |                                                                                   |           |          | **Tags:**\ atp.Status=draft                                                                                          |
   +---------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+
   | valueDataType\ _`PersistencyKeyValuePair.valueDataType` | ``AbstractImplementationDataType<ARMetaClass_AbstractImplementationDataType>``    | 1         | ref      | This reference represents the data type applicable for the value of the key-value pair.                              |
   |                                                         |                                                                                   |           |          |                                                                                                                      |
   |                                                         |                                                                                   |           |          | **Tags:**\ atp.Status=draft                                                                                          |
   +---------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Existence of initial values for PersistencyKeyValuePair
   :id: PER_CONSTR_10083
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   For each :ref:`PersistencyKeyValuePair<ARMetaClass_PersistencyKeyValuePair>`, if the value of attribute
   `PersistencyDeploymentElement.updateStrategy`_ is set to the value `PersistencyElementLevelUpdateStrategyEnum.delete`_,
   then attribute :ref:`PersistencyKeyValuePair<ARMetaClass_PersistencyKeyValuePair>`.\
   `PersistencyKeyValuePair.initValue`_ shall not exist.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_10083

      Verify that an error is emitted by the tooling when an update-strategy of DELETE is specified and an
      initial value is defined.

The modeling of :ref:`PersistencyKeyValuePair<ARMetaClass_PersistencyKeyValuePair>` aggregated in the role
:ref:`PersistencyKeyValueStorage<ARMetaClass_PersistencyKeyValueStorage>`.\ `PersistencyKeyValueStorage.keyValuePair`_
is optional. It would be possible to use persistency functionality regardless of the existence of
`PersistencyKeyValueStorage.keyValuePair`_.

However, the presence of `PersistencyKeyValueStorage.keyValuePair`_ gives more freedom and ways for the customization
of behavior.

.. sw_req:: Semantics of PersistencyPortPrototypeToKeyValueStorageMapping
   :id: PER_TPS_MANI_01078
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   Meta-class
   :ref:`PersistencyPortPrototypeToKeyValueStorageMapping<ARMetaClass_PersistencyPortPrototypeToKeyValueStorageMapping>`
   has the ability to map a specific :ref:`PortPrototype<ARMetaClass_PortPrototype>` referenced in the role
   `PersistencyPortPrototypeToDeploymentMapping.portPrototype`_ to a
   :ref:`PersistencyKeyValueStorage<ARMetaClass_PersistencyKeyValueStorage>` referenced in the role
   `PersistencyPortPrototypeToKeyValueStorageMapping.keyValueStorage`_.

   The mapping also comprises a reference to meta-class `PersistencyPortPrototypeToDeploymentMapping.process`_ in order to
   accommodate for the fact that identical combinations of
   `PersistencyPortPrototypeToKeyValueStorageMapping.keyValueStorage`_ and
   `PersistencyPortPrototypeToDeploymentMapping.portPrototype`_ may or may not apply for a given
   :ref:`Process<ARMetaClass_Process>` that represents the enclosing :ref:`Executable<ARMetaClass_Executable>` at runtime.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01078

      TBD what this means and how to verify

.. sw_req:: Restriction applicable for PersistencyPortPrototypeToKeyValueStorageMapping.PersistencyPortPrototypeToDeploymentMapping.portPrototype
   :id: PER_CONSTR_1555
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   The reference
   :ref:`PersistencyPortPrototypeToKeyValueStorageMapping<ARMetaClass_PersistencyPortPrototypeToKeyValueStorageMapping>`.\
   `PersistencyPortPrototypeToDeploymentMapping.portPrototype`_ shall only be used for a
   :ref:`PortPrototype<ARMetaClass_PortPrototype>` typed by a
   :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>`.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1555

      Verified by design: The flatbuffers type ``PersistencyPortPrototypeToKeyValueStorageMapping`` has a member function
      ``const STRFlatBuffer::PersistencyKeyValueStorage* keyValueStorage() const``, and there's no way for this to return a different
      type. We can't create a situation that would result in an error.

.. _`Connect a specific PortPrototype to a PersistencyKeyValueStorage`:

.. .. figure:: img/AR_MetaModel_DOC_KeyValueStorage.png

..    Connect a specific :ref:`PortPrototype<ARMetaClass_PortPrototype>` to a :ref:`PersistencyKeyValueStorage<ARMetaClass_PersistencyKeyValueStorage>`


.. _Table__AR_MetaModel_PersistencyPortPrototypeToKeyValueStorageMapping:

   +--------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                            | **PersistencyPortPrototypeToKeyValueStorageMapping**\ _`ARMetaClass_PersistencyPortPrototypeToKeyValueStorageMapping`                                      |
   +======================================================================================+============================================================================================================================================================+
   | **Package**                                                                          | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::Persistency                                                                              |
   +--------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                             | This meta-class represents the ability to define a mapping between a PortPrototype and a key-value storage.                                                |
   |                                                                                      |                                                                                                                                                            |
   |                                                                                      | **Tags:**                                                                                                                                                  |
   |                                                                                      |                                                                                                                                                            |
   |                                                                                      | atp.Status=draft                                                                                                                                           |
   |                                                                                      |                                                                                                                                                            |
   |                                                                                      | atp.recommendedPackage=PersistencyPortPrototypeToKeyValueStorageMappings                                                                                   |
   +--------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                             | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``                                         |
   |                                                                                      | MultilanguageReferrable,      ``PackageableElement<ARMetaClass_PackageableElement>``                                                                       |
   |                                                                                      | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                  |
   |                                                                                      |                                                                                                                                                            |
   |                                                                                      | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``                                         |
   |                                                                                      | MultilanguageReferrable,      ``PackageableElement<ARMetaClass_PackageableElement>``                                                                       |
   |                                                                                      | :ref:`PersistencyPortPrototypeToDeploymentMapping<ARMetaClass_PersistencyPortPrototypeToDeploymentMapping>`,                                               |
   |                                                                                      | :ref:`Referrable<ARMetaClass_Referrable>`,                                                                                                                 |
   |                                                                                      | ``UploadableExclusivePackageElement<ARMetaClass_UploadableExclusivePackageElement>``,                                                                      |
   |                                                                                      | ``UploadablePackageElement<ARMetaClass_UploadablePackageElement>``                                                                                         |
   +--------------------------------------------------------------------------------------+---------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------+
   | **Attribute**                                                                        | **Type**                                                                  | **Mult.** | **Kind** | **Note**                                                |
   +--------------------------------------------------------------------------------------+---------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------+
   | keyValueStorage\ _`PersistencyPortPrototypeToKeyValueStorageMapping.keyValueStorage` | :ref:`PersistencyKeyValueStorage<ARMetaClass_PersistencyKeyValueStorage>` | 1         | ref      | This reference represents the mapped key-value storage. |
   |                                                                                      |                                                                           |           |          |                                                         |
   |                                                                                      |                                                                           |           |          | **Tags:**\ atp.Status=draft                             |
   +--------------------------------------------------------------------------------------+---------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------+

Please note that typically the existence of :ref:`PersistencyKeyValueStorage<ARMetaClass_PersistencyKeyValueStorage>`.\
`PersistencyKeyValueStorage.keyValuePair`_ depends on the existence of
:ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>`.\
`PersistencyKeyValueStorageInterface.dataElement`_.

On the other hand, if a :ref:`PersistencyKeyValueStorage<ARMetaClass_PersistencyKeyValueStorage>` contains
:ref:`PersistencyKeyValuePair<ARMetaClass_PersistencyKeyValuePair>`\ s that do not correspond to any
`PersistencyKeyValueStorageInterface.dataElement`_\ s of the
:ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>` that is mapped (indirectly)
via
:ref:`PersistencyPortPrototypeToKeyValueStorageMapping<ARMetaClass_PersistencyPortPrototypeToKeyValueStorageMapping>`
then those `PersistencyKeyValueStorage.keyValuePair`_\ s are created within the
:ref:`PersistencyKeyValueStorage<ARMetaClass_PersistencyKeyValueStorage>`.

.. sw_req:: Initial value for PersistencyKeyValuePair
   :id: PER_TPS_MANI_01146
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   It is possible to define an initial value for a given
   :ref:`PersistencyKeyValuePair<ARMetaClass_PersistencyKeyValuePair>` by means of the aggregation of
   ``ValueSpecification<ARMetaClass_ValueSpecification>`` in the role `PersistencyKeyValuePair.initValue`_.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01146

      Explicitly tested by any test supplying initial values to KV pairs.

.. sw_req:: Restriction regarding PersistencyKeyValuePair.PersistencyKeyValuePair.initValue
   :id: PER_CONSTR_1554
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   The concrete sub-class of ``ValueSpecification<ARMetaClass_ValueSpecification>`` aggregated in the role
   :ref:`PersistencyKeyValuePair<ARMetaClass_PersistencyKeyValuePair>`.\ `PersistencyKeyValuePair.initValue`_ shall not
   (after resolving a possible redirection by means of ``ConstantReference<ARMetaClass_ConstantReference>``\ ) be one
   of the following:

   - ``ApplicationValueSpecification<ARMetaClass_ApplicationValueSpecification>``
   - ``ApplicationRuleBasedValueSpecification<ARMetaClass_ApplicationRuleBasedValueSpecification>``
   - ``ReferenceValueSpecification<ARMetaClass_ReferenceValueSpecification>``

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1554

      Ensure that the ValueSpecification referenced by the KV pair is of a valid type. The test shall show that an
      error is reported when any of the above specifications are referenced.

.. sw_req:: PersistencyKeyValuePair.PersistencyKeyValuePair.initValue overrides PersistencyDataRequiredComSpec.PersistencyDataRequiredComSpec.initValue
   :id: PER_TPS_MANI_01315
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   The value of attribute :ref:`PersistencyKeyValuePair<ARMetaClass_PersistencyKeyValuePair>`.\
   `PersistencyKeyValuePair.initValue`_ shall overrule the value of
   :ref:`PersistencyDataRequiredComSpec<ARMetaClass_PersistencyDataRequiredComSpec>`.\
   `PersistencyDataRequiredComSpec.initValue`_ for any combination of
   :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>` mapped to a
   :ref:`PersistencyKeyValueStorage<ARMetaClass_PersistencyKeyValueStorage>` by means of a
   :ref:`PersistencyPortPrototypeToKeyValueStorageMapping<ARMetaClass_PersistencyPortPrototypeToKeyValueStorageMapping>`.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01315

      Verify that initial values specifed at element level override those set at interface/comspec level.

This means that the integrator of the software gets the authority to either agree to the designer's point of view or
else overrule the designer's decision based on superior knowledge regarding the integration strategy.

.. sw_req:: PersistencyKeyValuePair.PersistencyKeyValuePair.valueDataType shall match to AbstractImplementationDataType for the corresponding PersistencyDataElement
   :id: PER_CONSTR_1582
   :status: rejected
   :reject_reason: Implemented by tooling
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   Each :ref:`PersistencyKeyValuePair<ARMetaClass_PersistencyKeyValuePair>`.\ `PersistencyKeyValuePair.valueDataType`_
   shall match the ``AbstractImplementationDataType<ARMetaClass_AbstractImplementationDataType>`` that either directly
   or indirectly (via the applicable      ``DataTypeMap<ARMetaClass_DataTypeMap>`` ) types the corresponding (based on
   identical values of the respective ``Referrable.shortName``\ )
   :ref:`PersistencyDataElement<ARMetaClass_PersistencyDataElement>`.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1582

      Verify that the type associated with a KVP Value matches that of the PersistencyDataElement, both directly and
      with a data-type-mapping.

.. sw_req:: References from PersistencyPortPrototypeToKeyValueStorageMapping to PersistencyKeyValueStorage
   :id: PER_CONSTR_1666
   :status: rejected
   :reject_reason: Implemented by tooling
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   Each :ref:`PersistencyKeyValueStorage<ARMetaClass_PersistencyKeyValueStorage>` shall only be referenced by at most one
   :ref:`PersistencyPortPrototypeToKeyValueStorageMapping<ARMetaClass_PersistencyPortPrototypeToKeyValueStorageMapping>`.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1666

      Ensure that an error is raised in the case that a PersistencyKeyValueStorage is referenced by more that one
      PersistencyPortPrototypeToKeyValueStorageMapping.

.. sw_req:: Matching pairs of PersistencyDataElement and PersistencyKeyValuePair
   :id: PER_TPS_MANI_01323
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   Matching pairs of :ref:`PersistencyDataElement<ARMetaClass_PersistencyDataElement>` and
   :ref:`PersistencyKeyValuePair<ARMetaClass_PersistencyKeyValuePair>` shall be identified by having the identical value
   of attribute ``Referrable.shortName`` within the scope of a
   :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>` (or a
   :ref:`PortPrototype<ARMetaClass_PortPrototype>` typed by the
   :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>`\ ) mapped to a
   :ref:`PersistencyKeyValueStorage<ARMetaClass_PersistencyKeyValueStorage>` by means of a
   :ref:`PersistencyPortPrototypeToKeyValueStorageMapping<ARMetaClass_PersistencyPortPrototypeToKeyValueStorageMapping>`.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01323

      <Verification criteria text>


Deployment of File Storage
--------------------------

.. sw_req:: Semantics of PersistencyFileStorage
   :id: PER_TPS_MANI_01150
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   A :ref:`PortPrototype<ARMetaClass_PortPrototype>` typed by a
   :ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>` actually builds an abstraction for
   an entire directory of files.

   This abstraction is also visible in the deployment by means of the existence of the companion meta-class
   :ref:`PersistencyFileStorage<ARMetaClass_PersistencyFileStorage>`.

   This approach allows for the dynamic creation and/or deletion of files during runtime while still keeping the
   structural model of the file interaction static.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01150

      Implicitly verified by all tests using FileStorage


.. _Table__AR_MetaModel_PersistencyFileStorage:

   +--------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                            | **PersistencyFileStorage**\ _`ARMetaClass_PersistencyFileStorage`                                                                                                                           |
   +======================================+=============================================================================================================================================================================================+
   | **Package**                          | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::Persistency                                                                                                               |
   +--------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                             | This meta-class comes with the ability to define a collection of single files (directory) that creates the                                                                                  |
   |                                      | deployment-side counterpart to a PortPrototype typed by a PersistencyFileStorageInterface.                                                                                                  |
   |                                      |                                                                                                                                                                                             |
   |                                      | **Tags:**                                                                                                                                                                                   |
   |                                      |                                                                                                                                                                                             |
   |                                      | atp.Status=draft                                                                                                                                                                            |
   |                                      |                                                                                                                                                                                             |
   |                                      | atp.recommendedPackage=PersistencyFileStorages                                                                                                                                              |
   +--------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                             | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``                                                                          |
   |                                      | MultilanguageReferrable,      ``PackageableElement<ARMetaClass_PackageableElement>``                                                                                                        |
   |                                      | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                   |
   |                                      |                                                                                                                                                                                             |
   |                                      | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``                                                                          |
   |                                      | MultilanguageReferrable,      ``PackageableElement<ARMetaClass_PackageableElement>``                                                                                                        |
   |                                      | :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>`, :ref:`Referrable<ARMetaClass_Referrable>`,                                                                                 |
   |                                      | ``UploadableExclusivePackageElement<ARMetaClass_UploadableExclusivePackageElement>``,                                                                                                       |
   |                                      | ``UploadablePackageElement<ARMetaClass_UploadablePackageElement>``                                                                                                                          |
   +--------------------------------------+-----------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------+
   | **Attribute**                        | **Type**                                            | **Mult.** | **Kind** | **Note**                                                                                                       |
   +--------------------------------------+-----------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------+
   | file\ _`PersistencyFileStorage.file` | :ref:`PersistencyFile<ARMetaClass_PersistencyFile>` | \*        | aggr     | This aggregation represents the collection of files aggregated by the PersistencyFileStorage.                  |
   |                                      |                                                     |           |          |                                                                                                                |
   |                                      |                                                     |           |          | **Tags:**\ atp.Status=draft                                                                                    |
   +--------------------------------------+-----------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------+
   | uri\ _`PersistencyFileStorage.uri`   | UriString                                           | 1         | attr     | This attribute holds the storage location for the PersistencyFileStorage, e.g. a directory on the file system. |
   |                                      |                                                     |           |          |                                                                                                                |
   |                                      |                                                     |           |          | **Tags:**\ atp.Status=draft                                                                                    |
   +--------------------------------------+-----------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------+

At one point, however, it is necessary to boil down the relation of such a
:ref:`PortPrototype<ARMetaClass_PortPrototype>` typed by a
:ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>` to individual files and how these
individual files are represented on the file system themselves.

This aspect is covered by the modeling of meta-class
:ref:`PersistencyPortPrototypeToFileStorageMapping<ARMetaClass_PersistencyPortPrototypeToFileStorageMapping>`, as
depicted in Figure `Connect a specific PortPrototype to a PersistencyFile`_.

.. sw_req:: Semantics of meta-class PersistencyPortPrototypeToFileStorageMapping
   :id: PER_TPS_MANI_01080
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   Meta-class
   :ref:`PersistencyPortPrototypeToFileStorageMapping<ARMetaClass_PersistencyPortPrototypeToFileStorageMapping>` creates a
   mapping between a :ref:`PortPrototype<ARMetaClass_PortPrototype>` referenced in the role
   `PersistencyPortPrototypeToDeploymentMapping.portPrototype`_ to a
   :ref:`PersistencyFileStorage<ARMetaClass_PersistencyFileStorage>` referenced in the role
   `PersistencyPortPrototypeToFileStorageMapping.fileStorage`_ under consideration of a
   :ref:`Process<ARMetaClass_Process>` referenced in the role `PersistencyPortPrototypeToDeploymentMapping.process`_.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01080

      TBD what his means and how to verify.


.. _Table__AR_MetaModel_PersistencyPortPrototypeToFileStorageMapping:

   +--------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                | **PersistencyPortPrototypeToFileStorageMapping**\ _`ARMetaClass_PersistencyPortPrototypeToFileStorageMapping`                                 |
   +==========================================================================+===============================================================================================================================================+
   | **Package**                                                              | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::Persistency                                                                 |
   +--------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                 | This meta-class represents the ability to define a mapping between a collection of files on deployment level to a given                       |
   |                                                                          | PortPrototype.                                                                                                                                |
   |                                                                          |                                                                                                                                               |
   |                                                                          | **Tags:**                                                                                                                                     |
   |                                                                          |                                                                                                                                               |
   |                                                                          | atp.Status=draft                                                                                                                              |
   |                                                                          |                                                                                                                                               |
   |                                                                          | atp.recommendedPackage=PersistencyPortPrototypeToFileStorageMappings                                                                          |
   +--------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                 | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``                            |
   |                                                                          | MultilanguageReferrable,      ``PackageableElement<ARMetaClass_PackageableElement>``                                                          |
   |                                                                          | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                     |
   |                                                                          |                                                                                                                                               |
   |                                                                          | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``                            |
   |                                                                          | MultilanguageReferrable,      ``PackageableElement<ARMetaClass_PackageableElement>``                                                          |
   |                                                                          | :ref:`PersistencyPortPrototypeToDeploymentMapping<ARMetaClass_PersistencyPortPrototypeToDeploymentMapping>`,                                  |
   |                                                                          | :ref:`Referrable<ARMetaClass_Referrable>`,                                                                                                    |
   |                                                                          | ``UploadableExclusivePackageElement<ARMetaClass_UploadableExclusivePackageElement>``,                                                         |
   |                                                                          | ``UploadablePackageElement<ARMetaClass_UploadablePackageElement>``                                                                            |
   +--------------------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+----------------------------------------------------+
   | **Attribute**                                                            | **Type**                                                          | **Mult.** | **Kind** | **Note**                                           |
   +--------------------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+----------------------------------------------------+
   | fileStorage\ _`PersistencyPortPrototypeToFileStorageMapping.fileStorage` | :ref:`PersistencyFileStorage<ARMetaClass_PersistencyFileStorage>` | 1         | ref      | This reference represents the mapped file storage. |
   |                                                                          |                                                                   |           |          |                                                    |
   |                                                                          |                                                                   |           |          | **Tags:**\ atp.Status=draft                        |
   +--------------------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+----------------------------------------------------+

.. _`Connect a specific PortPrototype to a PersistencyFile`:

.. .. figure:: img/AR_MetaModel_DOC_FileStorage.png

..    Connect a specific :ref:`PortPrototype<ARMetaClass_PortPrototype>` to a :ref:`PersistencyFile<ARMetaClass_PersistencyFile>`

.. sw_req:: Semantics of PersistencyFileStorage.PersistencyFileStorage.file
   :id: PER_TPS_MANI_01149
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   The usage of :ref:`PersistencyFileStorage<ARMetaClass_PersistencyFileStorage>`.\ `PersistencyFileStorage.file`_ allows
   for the explicit modeling of elements of the :ref:`PersistencyFileStorage<ARMetaClass_PersistencyFileStorage>`.

   The creation of this aggregation is optional. It can be used to define the update strategy and/or initial content of
   selected files.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01149

      Explicitly verified by tests specifying PERSISTENCY-FILE within a FILE_STORAGE.

.. sw_req:: Restriction applicable for PersistencyPortPrototypeToFileStorageMapping.PersistencyPortPrototypeToDeploymentMapping.portPrototype
   :id: PER_CONSTR_1556
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   The reference
   :ref:`PersistencyPortPrototypeToFileStorageMapping<ARMetaClass_PersistencyPortPrototypeToFileStorageMapping>`.\
   `PersistencyPortPrototypeToDeploymentMapping.portPrototype`_ shall only be used for a
   :ref:`PortPrototype<ARMetaClass_PortPrototype>` typed by a
   :ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>`.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1556

      Verified by design: flatbuffers strong typing means we can't get an error here.


.. _Table__AR_MetaModel_PersistencyFile:

   +-------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                 | **PersistencyFile**\ _`ARMetaClass_PersistencyFile`                                                                                                  |
   +===========================================+======================================================================================================================================================+
   | **Package**                               | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::Persistency                                                                        |
   +-------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                  | This meta-class represents the model of a file as part of the persistency on deployment level.                                                       |
   |                                           |                                                                                                                                                      |
   |                                           | **Tags:**                                                                                                                                            |
   |                                           |                                                                                                                                                      |
   |                                           | atp.Status=draft                                                                                                                                     |
   |                                           |                                                                                                                                                      |
   |                                           | atp.recommendedPackage=PersistencyFiles                                                                                                              |
   +-------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                  | ARObject,      ``Identifiable<ARMetaClass_Identifiable>`` MultilanguageReferrable,                                                                   |
   |                                           | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                            |
   |                                           |                                                                                                                                                      |
   |                                           | ARObject,      ``Identifiable<ARMetaClass_Identifiable>`` MultilanguageReferrable,                                                                   |
   |                                           | :ref:`PersistencyDeploymentElement<ARMetaClass_PersistencyDeploymentElement>`, :ref:`Referrable<ARMetaClass_Referrable>`                             |
   +-------------------------------------------+-----------+-----------+----------+-------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                             | **Type**  | **Mult.** | **Kind** | **Note**                                                                                                          |
   +-------------------------------------------+-----------+-----------+----------+-------------------------------------------------------------------------------------------------------------------+
   | contentUri\ _`PersistencyFile.contentUri` | UriString | 0..1      | attr     | This attribute represents the URI that identifies the initial content of the PersistencyFile.                     |
   |                                           |           |           |          |                                                                                                                   |
   |                                           |           |           |          | **Tags:**\ atp.Status=draft                                                                                       |
   +-------------------------------------------+-----------+-----------+----------+-------------------------------------------------------------------------------------------------------------------+
   | fileName\ _`PersistencyFile.fileName`     | String    | 1         | attr     | This attribute holds filename part of the storage location for the PersistencyFile, e.g. file on the file system. |
   |                                           |           |           |          |                                                                                                                   |
   |                                           |           |           |          | **Tags:**\ atp.Status=draft                                                                                       |
   +-------------------------------------------+-----------+-----------+----------+-------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Existence of initial values for PersistencyFile
   :id: PER_CONSTR_10082
   :status: rejected
   :reject_reason: Implemented by tooling
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   For each :ref:`PersistencyFile<ARMetaClass_PersistencyFile>`, if the value of attribute
   `PersistencyDeploymentElement.updateStrategy`_ is set to the value `PersistencyElementLevelUpdateStrategyEnum.delete`_,
   then attribute :ref:`PersistencyFile<ARMetaClass_PersistencyFile>`.\ `PersistencyFile.contentUri`_ shall not exist.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_10082

      Verify that an error is shown at configuration time when file-element update-strategy is set to delete and contentUri is present.

.. sw_req:: Semantics of PersistencyFileElement.PersistencyFileElement.contentUri/PersistencyFile.PersistencyFile.contentUri vs. PersistencyFileStorage.PersistencyFileStorage.uri and PersistencyFileElement.PersistencyFileElement.fileName/PersistencyFile.PersistencyFile.fileName
   :id: PER_TPS_MANI_01179
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   Attributes :ref:`PersistencyFileElement<ARMetaClass_PersistencyFileElement>`.\ `PersistencyFileElement.contentUri`_ and
   (after deployment) :ref:`PersistencyFile<ARMetaClass_PersistencyFile>`.\ `PersistencyFile.contentUri`_ describe the URI
   of the file storage that is used to initialize the :ref:`PersistencyFile<ARMetaClass_PersistencyFile>` (used during
   install or update).

   On the other hand, the combination of :ref:`PersistencyFileStorage<ARMetaClass_PersistencyFileStorage>`.\
   `PersistencyFileStorage.uri`_ and the :ref:`PersistencyFileElement<ARMetaClass_PersistencyFileElement>`.\
   `PersistencyFileElement.fileName`_ or (after deployment) :ref:`PersistencyFile<ARMetaClass_PersistencyFile>`.\
   `PersistencyFile.fileName`_ denote the position of the :ref:`PersistencyFile<ARMetaClass_PersistencyFile>` in the ECU
   (used at run-time).

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01179

      Verify that the specified URIs are used correctly at deployment- vs. run-time.

.. sw_req:: Value of PersistencyFileStorage.file.PersistencyFile.fileName
   :id: PER_CONSTR_1589
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   Within the scope of any given :ref:`PersistencyFileStorage<ARMetaClass_PersistencyFileStorage>`, the value of all
   `PersistencyFileStorage.file`_.\ `PersistencyFile.fileName`_ shall be unique.

   A `PersistencyFile.fileName`_ is considered unique if there are no other `PersistencyFile.fileName`_\ s with
   **exactly** the same sequence of characters\ [#d1e165002]_.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1589

      Ensure that an error is thrown at configuration time in the case that two file names within a given file-storage
      are identical. In addition, ensure that the same file name can be used in distinct file-storages.

.. sw_req:: Matching pairs of PersistencyFileElement and PersistencyFile
   :id: PER_TPS_MANI_01187
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   Matching pairs of :ref:`PersistencyFileElement<ARMetaClass_PersistencyFileElement>` and
   :ref:`PersistencyFile<ARMetaClass_PersistencyFile>` shall be identified by having the identical value of attribute
   ``Referrable.shortName`` within the scope of a
   :ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>` (or a
   :ref:`PortPrototype<ARMetaClass_PortPrototype>` typed by the
   :ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>`\ ) mapped to a
   :ref:`PersistencyFileStorage<ARMetaClass_PersistencyFileStorage>` by means of a
   :ref:`PersistencyPortPrototypeToFileStorageMapping<ARMetaClass_PersistencyPortPrototypeToFileStorageMapping>`.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01187

      <Verification criteria text>

.. sw_req:: File name of matching pairs of PersistencyFileElement and PersistencyFile
   :id: PER_CONSTR_1613
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   The value of attributes :ref:`PersistencyFileElement<ARMetaClass_PersistencyFileElement>`.\
   `PersistencyFileElement.fileName`_ and :ref:`PersistencyFile<ARMetaClass_PersistencyFile>`.\
   `PersistencyFile.fileName`_ shall be identical for matching pairs (as identified by the application of
   [:need:`PER_TPS_MANI_01187`]) of :ref:`PersistencyFileStorage<ARMetaClass_PersistencyFileStorage>` and
   :ref:`PersistencyFile<ARMetaClass_PersistencyFile>`.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1613

      Ensure that a configuration-time error is raised in the case that the filenames do not match
      between file-element and file containers.

.. sw_req:: References from PersistencyPortPrototypeToFileStorageMapping to PersistencyFileStorage
   :id: PER_CONSTR_1667
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   Each :ref:`PersistencyFileStorage<ARMetaClass_PersistencyFileStorage>` shall only be referenced by at most one
   :ref:`PersistencyPortPrototypeToFileStorageMapping<ARMetaClass_PersistencyPortPrototypeToFileStorageMapping>`.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1667

      Ensure that an error is raised in the case that a PersistencyFileStorage is referenced by more that one
      PersistencyPortPrototypeToFileStorageMapping.

