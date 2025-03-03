Persistency Interface
=====================


.. _chap_3a_PersistencyInterfaceOverview:

Overview
--------


The big Picture
^^^^^^^^^^^^^^^

The *AUTOSAR adaptive platform* foresees a support for access to persistent data by e.g. application software.

.. _`General approach for the modeling of persistency`:

.. figure:: img/PersistencyModelingBigPicture.png

   General approach for the modeling of persistency

There are some similarities to the communication model in terms of the usage of
:ref:`PortPrototype<ARMetaClass_PortPrototype>`\ s.

In contrast to the configuration of communication, however, the modeling approach is much less detailed (i.e. instead
of providing access to individual elements of a key-value storage an entire key-value storage is accessible on the
level of :ref:`PortPrototype<ARMetaClass_PortPrototype>`\ ).

The aspect of deployment for the configuration of persistent data is explained in Figure `General approach for the
modeling of persistency`_.

Please note that the AUTOSAR meta-model actually defines two separate meta-classes (for more details, please refer to
Figure `Specification of PortInterfaces for persistency use cases`_\ ) for the different use cases of access to
persistent data (i.e. :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>`\ )
and access to files on the file system, or maybe an emulation of one (by means of
:ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>`\ ).


Modeling of Persistency Interface
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Abstract meta-class :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>` has been created as a means of
categorization, i.e. it allows for easily referring to ``PortInterface<ARMetaClass_PortInterface>``\ s dedicated to
persistency in general.

As a counterpart to the abstract base class :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>` on interface
level, meta-class :ref:`PersistencyInterfaceElement<ARMetaClass_PersistencyInterfaceElement>` has been defined as an
abstract base class for elements of a :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`.

.. _`Specification of PortInterfaces for persistency use cases`:

.. .. figure:: img/AR_MetaModel_DOC_PersistencyInterface.png

..    Specification of ``PortInterface<ARMetaClass_PortInterface>``\ s for persistency use cases


.. _Table__AR_MetaModel_PersistencyInterfaceElement:

   +---------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                     | **PersistencyInterfaceElement**\ _`ARMetaClass_PersistencyInterfaceElement` (abstract)                                                                                                                                                    |
   +===============================================================+===========================================================================================================================================================================================================================================+
   | **Package**                                                   | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                                                                                  |
   +---------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                      | This meta-class provides the abstract ability to define an element of a PortInterface for the support of persistency                                                                                                                      |
   |                                                               | use cases.                                                                                                                                                                                                                                |
   |                                                               |                                                                                                                                                                                                                                           |
   |                                                               | **Tags:**\ atp.Status=draft                                                                                                                                                                                                               |
   +---------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                      | ARObject, ``Identifiable<ARMetaClass_Identifiable>``, MultilanguageReferrable,                                                                                                                                                            |
   |                                                               | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                                 |
   +---------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                                |                                                                                                                                                                                                                                           |
   |                                                               |                                                                                                                                                                                                                                           |
   |                                                               | :ref:`PersistencyDataElement<ARMetaClass_PersistencyDataElement>`,                                                                                                                                                                        |
   |                                                               | :ref:`PersistencyFileElement<ARMetaClass_PersistencyFileElement>`                                                                                                                                                                         |
   +---------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                 | **Type**                                                                                                | **Mult.** | **Kind** | **Note**                                                                                                 |
   +---------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------+
   | updateStrategy\ _`PersistencyInterfaceElement.updateStrategy` | :ref:`PersistencyElementLevelUpdateStrategyEnum<ARMetaClass_PersistencyElementLevelUpdateStrategyEnum>` | 0..1      | attr     | This attribute can be used to specify the update strategy of the respective PersistencyInterfaceElement. |
   |                                                               |                                                                                                         |           |          |                                                                                                          |
   |                                                               |                                                                                                         |           |          | **Tags:**\ atp.Status=draft                                                                              |
   +---------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------+

.. sw_req:: Semantics of PersistencyInterface.PersistencyInterface.minimumSustainedSize
   :id: PER_TPS_MANI_01194
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   Attribute :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`.\ `PersistencyInterface.minimumSustainedSize`_
   can be used for the definition of a minimum amount of storage that the
   :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>` will need to allocate from the application designer's
   point of view.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01194

      Verified by BTs exercising minimumSustainedSize


.. _Table__AR_MetaModel_PersistencyInterface:

   +--------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                          | **PersistencyInterface**\ _`ARMetaClass_PersistencyInterface` (abstract)                                                                                                                                                                                       |
   +====================================================================+================================================================================================================================================================================================================================================================+
   | **Package**                                                        | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                                                                                                       |
   +--------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                           | This meta-class provides the abstract ability to define a PortInterface for the support of persistency use cases.                                                                                                                                              |
   |                                                                    |                                                                                                                                                                                                                                                                |
   |                                                                    | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                    |
   +--------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                           | ``ARElement<ARMetaClass_ARElement>``, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType,                                                                                                                                                        |
   |                                                                    | CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``, MultilanguageReferrable,                                                                                                                                                                  |
   |                                                                    | ``PackageableElement<ARMetaClass_PackageableElement>``, ``PortInterface<ARMetaClass_PortInterface>``\ ,                                                                                                                                                        |
   |                                                                    | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                                                      |
   +--------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                                     |                                                                                                                                                                                                                                                                |
   |                                                                    |                                                                                                                                                                                                                                                                |
   |                                                                    | :ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>`,                                                                                                                                                                           |
   |                                                                    | :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>`                                                                                                                                                                    |
   +--------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                      | **Type**                                                                                                      | **Mult.** | **Kind** | **Note**                                                                                                                |
   +--------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | minimumSustainedSize\ _`PersistencyInterface.minimumSustainedSize` | PositiveInteger                                                                                               | 0..1      | attr     | The value of this attribute represents the minimum size required at design time for the enclosing PersistencyInterface. |
   |                                                                    |                                                                                                               |           |          |                                                                                                                         |
   |                                                                    |                                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +--------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | redundancy\ _`PersistencyInterface.redundancy`                     | :ref:`PersistencyRedundancyEnum<ARMetaClass_PersistencyRedundancyEnum>`                                       | 0..1      | attr     | This attribute represents a requirement towards the redundancy of storage.                                              |
   |                                                                    |                                                                                                               |           |          |                                                                                                                         |
   |                                                                    |                                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +--------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | redundancyHandling\ _`PersistencyInterface.redundancyHandling`     | :ref:`PersistencyRedundancyHandling<ARMetaClass_PersistencyRedundancyHandling>`                               | \*        | aggr     | This aggregation represents the chosen approaches to handle redundancy for the various use cases implemented by         |
   |                                                                    |                                                                                                               |           |          | subclasses                                                                                                              |
   |                                                                    |                                                                                                               |           |          |                                                                                                                         |
   |                                                                    |                                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +--------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | updateStrategy\ _`PersistencyInterface.updateStrategy`             | :ref:`PersistencyCollectionLevelUpdateStrategyEnum<ARMetaClass_PersistencyCollectionLevelUpdateStrategyEnum>` | 0..1      | attr     | This attribute can be used to specify the update strategy of the respective PersistencyInterface as a whole.            |
   |                                                                    |                                                                                                               |           |          |                                                                                                                         |
   |                                                                    |                                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +--------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+


.. _chap_3a_PersistencyInterfaceRedundancy:

Redundancy Handling
^^^^^^^^^^^^^^^^^^^

.. sw_req:: Specification of redundancy of persistent data
   :id: PER_TPS_MANI_01204
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The attribute :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`.\ `PersistencyInterface.redundancy`_ can be
   taken to specify whether the respective key-value storage or file storage shall store data redundantly from the
   perspective of the designer of the software-component.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01204

      Implcitly verified by all BTs specifying redundancy on the interface-level.

The details are left to an integrator who may also decide to overrule the value of
:ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`.\ `PersistencyInterface.redundancy`_ entirely if there is
a use case for that.


.. _Table__AR_MetaModel_PersistencyRedundancyEnum:

   +-----------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Enumeration**                                                       | **PersistencyRedundancyEnum**\ _`ARMetaClass_PersistencyRedundancyEnum`                                                 |
   +=======================================================================+=========================================================================================================================+
   | **Package**                                                           | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::ComSpec                                                      |
   +-----------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                              | This meta-class provides a way to specify in which way redundancy shall be applied on collection level.                 |
   |                                                                       |                                                                                                                         |
   |                                                                       | **Tags:**\ atp.Status=draft                                                                                             |
   +-----------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Literal**                                                           | **Description**                                                                                                         |
   +-----------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | none\ _`PersistencyRedundancyEnum.none`                               | This value represents the requirement that redundancy measures are not applied on persistency storage level.            |
   |                                                                       |                                                                                                                         |
   |                                                                       | **Tags:**                                                                                                               |
   |                                                                       |                                                                                                                         |
   |                                                                       | atp.EnumerationLiteralIndex=1                                                                                           |
   |                                                                       |                                                                                                                         |
   |                                                                       | atp.Status=draft                                                                                                        |
   +-----------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | redundant\ _`PersistencyRedundancyEnum.redundant`                     | This value represents the requirement that redundancy measures are applied on persistency storage level.                |
   |                                                                       |                                                                                                                         |
   |                                                                       | The nature of the redundant persistent storage is not further qualified and subject to integrator decisions.            |
   |                                                                       |                                                                                                                         |
   |                                                                       | **Tags:**                                                                                                               |
   |                                                                       |                                                                                                                         |
   |                                                                       | atp.EnumerationLiteralIndex=0                                                                                           |
   |                                                                       |                                                                                                                         |
   |                                                                       | atp.Status=draft                                                                                                        |
   +-----------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | redundantPerElement\ _`PersistencyRedundancyEnum.redundantPerElement` | This value represents the requirement that redundancy measures are applied on key-value level of a key-value storage or |
   |                                                                       | on file level of a file storage.                                                                                        |
   |                                                                       |                                                                                                                         |
   |                                                                       | The nature of the redundancy used on the persistent storage is not further qualified and subject to integrator          |
   |                                                                       | decisions.                                                                                                              |
   |                                                                       |                                                                                                                         |
   |                                                                       | **Tags:**                                                                                                               |
   |                                                                       |                                                                                                                         |
   |                                                                       | atp.EnumerationLiteralIndex=2                                                                                           |
   |                                                                       |                                                                                                                         |
   |                                                                       | atp.Status=draft                                                                                                        |
   +-----------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Modeling of redundancy in the context of PersistencyInterface
   :id: PER_TPS_MANI_01319
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   As an alternative to the ability to use :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`.\
   `PersistencyInterface.redundancy`_ for announcing the consideration of redundancy at all, the design level for
   persistency also provides the ability to provide a more detailed definition of redundant behavior for both key-value
   storage and files by means of the aggregation of
   :ref:`PersistencyRedundancyHandling<ARMetaClass_PersistencyRedundancyHandling>` at
   :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`.

   This modeling is attached to the abstract base class :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>` in
   order to let both aspects of persistency (i.e. key-value storage and file storage) on the AUTOSAR adaptive platform
   benefit from the existence of meta-class
   :ref:`PersistencyRedundancyHandling<ARMetaClass_PersistencyRedundancyHandling>`.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01319

      Verify that redundancy can be specifed at the interface level of both FS and KVS.


.. _Table__AR_MetaModel_PersistencyRedundancyHandling:

   +-----------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                     | **PersistencyRedundancyHandling**\ _`ARMetaClass_PersistencyRedundancyHandling` (abstract)                                                                                                                |
   +===============================================+===========================================================================================================================================================================================================+
   | **Package**                                   | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::Persistency                                                                                                                             |
   +-----------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                      | This abstract base class represents a formal description of redundancy.                                                                                                                                   |
   |                                               |                                                                                                                                                                                                           |
   |                                               | **Tags:**\ atp.Status=draft                                                                                                                                                                               |
   +-----------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                      | ARObject                                                                                                                                                                                                  |
   +-----------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                |                                                                                                                                                                                                           |
   |                                               |                                                                                                                                                                                                           |
   |                                               | :ref:`PersistencyRedundancyChecksum<ARMetaClass_PersistencyRedundancyChecksum>`,                                                                                                                          |
   |                                               | :ref:`PersistencyRedundancyMOutOfN<ARMetaClass_PersistencyRedundancyMOutOfN>`                                                                                                                             |
   +-----------------------------------------------+---------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------+
   | **Attribute**                                 | **Type**                                                                                          | **Mult.** | **Kind** | **Note**                                                                       |
   +-----------------------------------------------+---------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------+
   | scope\ _`PersistencyRedundancyHandling.scope` | :ref:`PersistencyRedundancyHandlingScopeEnum<ARMetaClass_PersistencyRedundancyHandlingScopeEnum>` | 0..1      | attr     | This attribute controls the scope in which the redundancy handling is applied. |
   |                                               |                                                                                                   |           |          |                                                                                |
   |                                               |                                                                                                   |           |          | **Tags:**\ atp.Status=draft                                                    |
   +-----------------------------------------------+---------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------+

.. sw_req:: Definition of redundancy on interface level may be overruled in deployment
   :id: PER_TPS_MANI_01320
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The modeling of redundancy by means of :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`.\
   `PersistencyInterface.redundancyHandling`_ represents the intention of the designer of the
   :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`.

   While this is certainly a valuable input to the deployment phase, it is explicitly foreseen that an integrator may
   overrule the design decision regarding persistency based on superior knowledge only available at deployment time.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01320

      Verify that redundacy specified at deployment level overrides the redundancy specified at interface level.

.. _`Specification of redundancy on the level of PersistencyInterface`:

.. .. figure:: img/AR_MetaModel_DOC_PersistencyRedundancyHandlingDesign.png

..    Specification of redundancy on the level of :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`

.. sw_req:: Mutual exclusive existence of PersistencyInterface.PersistencyInterface.redundancy and PersistencyInterface.PersistencyInterface.redundancyHandling
   :id: PER_CONSTR_1746
   :status: rejected
   :reject_reason: Implemented by tooling
   :safety_level: QM
   :securityrelevant: True
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   For each :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`, either the attribute
   `PersistencyInterface.redundancy`_ or the aggregation of
   :ref:`PersistencyRedundancyHandling<ARMetaClass_PersistencyRedundancyHandling>` in the role
   `PersistencyInterface.redundancyHandling`_ may exist.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1746

      Ensure that an error is raised in the case that both Redundancy and RedundancyHandling are specified
      for a given PersistencyInterface.


.. _Table__AR_MetaModel_PersistencyRedundancyHandlingScopeEnum:

   +-------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------+
   | **Enumeration**                                                                     | **PersistencyRedundancyHandlingScopeEnum**\ _`ARMetaClass_PersistencyRedundancyHandlingScopeEnum`         |
   +=====================================================================================+===========================================================================================================+
   | **Package**                                                                         | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::Persistency                             |
   +-------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------+
   | **Note**                                                                            | This meta-class provides values to control the scope of redundancy measures in the persistency deployment |
   |                                                                                     |                                                                                                           |
   |                                                                                     | **Tags:**\ atp.Status=draft                                                                               |
   +-------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------+
   | **Literal**                                                                         | **Description**                                                                                           |
   +-------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------+
   | persistencyRedundancyHandlingScopeElement\                                          | The redundancy handling shall be applied on element level (key-value pair and file).                      |
   | _`PersistencyRedundancyHandlingScopeEnum.persistencyRedundancyHandlingScopeElement` |                                                                                                           |
   |                                                                                     | **Tags:**                                                                                                 |
   |                                                                                     |                                                                                                           |
   |                                                                                     | atp.EnumerationLiteralIndex=0                                                                             |
   |                                                                                     |                                                                                                           |
   |                                                                                     | atp.Status=draft                                                                                          |
   +-------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------+
   | persistencyRedundancyHandlingScopeStorage\                                          | The redundancy handling shall be applied on storage (key-value storage and file storage) level.           |
   | _`PersistencyRedundancyHandlingScopeEnum.persistencyRedundancyHandlingScopeStorage` |                                                                                                           |
   |                                                                                     | **Tags:**                                                                                                 |
   |                                                                                     |                                                                                                           |
   |                                                                                     | atp.EnumerationLiteralIndex=1                                                                             |
   |                                                                                     |                                                                                                           |
   |                                                                                     | atp.Status=draft                                                                                          |
   +-------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------+

.. sw_req:: Standardized values of attribute PersistencyRedundancyChecksum.PersistencyRedundancyChecksum.algorithmFamily
   :id: PER_TPS_MANI_01207
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The following values of attribute :ref:`PersistencyRedundancyChecksum<ARMetaClass_PersistencyRedundancyChecksum>`.\
   `PersistencyRedundancyChecksum.algorithmFamily`_ are standardized by AUTOSAR:

   - **CRC_J1850**\ _`CRC_J1850`
   - **CRC_CCITT_FALSE**\ _`CRC_CCITT_FALSE`
   - **CRC_ETHERNET**\ _`CRC_ETHERNET`
   - **CRC_0x42F0E1EBA9EA3693**\ _`CRC_0x42F0E1EBA9EA3693`
   - **CRC_8H2F**\ _`CRC_8H2F`
   - **CRC_16ARC**\ _`CRC_16ARC`
   - **CRC_32P4**\ _`CRC_32P4`

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01207

      Verify that CRCs from the above list are supported. Verify that CRC types not in the list cause a configuration-time error.

.. sw_req:: Allowed combinations of PersistencyRedundancyChecksum.PersistencyRedundancyChecksum.length and PersistencyRedundancyChecksum.algorithmFamily
   :id: PER_CONSTR_1668
   :status: rejected
   :reject_reason: Implemented by tooling
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The allowed combinations of :ref:`PersistencyRedundancyChecksum<ARMetaClass_PersistencyRedundancyChecksum>`.\
   `PersistencyRedundancyChecksum.length`_ and `PersistencyRedundancyChecksum.algorithmFamily`_ are documented in
   Table `table_3a_PersistencyCrc`_.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1668

      Ensure that an error is raised in the case that the checksum length does not match the size of the
      referenced CRC algorithm.

.. _table_3a_PersistencyCrc:

   +----------------------------+-------+--------+--------+--------+
   |                            | **8** | **16** | **32** | **64** |
   +============================+=======+========+========+========+
   | **CRC_J1850**              | x     |        |        |        |
   +----------------------------+-------+--------+--------+--------+
   | **CRC_CCITT_FALSE**        |       | x      |        |        |
   +----------------------------+-------+--------+--------+--------+
   | **CRC_ETHERNET**           |       |        | x      |        |
   +----------------------------+-------+--------+--------+--------+
   | **CRC_0x42F0E1EBA9EA3693** |       |        |        | x      |
   +----------------------------+-------+--------+--------+--------+
   | **CRC_8H2F**               | x     |        |        |        |
   +----------------------------+-------+--------+--------+--------+
   | **CRC_16ARC**              |       | x      |        |        |
   +----------------------------+-------+--------+--------+--------+
   | **CRC_32P4**               |       |        | x      |        |
   +----------------------------+-------+--------+--------+--------+


.. _Table__AR_MetaModel_PersistencyRedundancyChecksum:

   +-------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                         | **PersistencyRedundancyChecksum**\ _`ARMetaClass_PersistencyRedundancyChecksum` (abstract)                                    |
   +===================================================================+===============================================================================================================================+
   | **Package**                                                       | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::Persistency                                                 |
   +-------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                          | Abstract class that defines the common attributes for implementations of redundancy.                                          |
   |                                                                   |                                                                                                                               |
   |                                                                   | **Tags:**\ atp.Status=draft                                                                                                   |
   +-------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                          | ARObject                                                                                                                      |
   |                                                                   |                                                                                                                               |
   |                                                                   | ARObject, :ref:`PersistencyRedundancyHandling<ARMetaClass_PersistencyRedundancyHandling>`                                     |
   +-------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                                    |                                                                                                                               |
   |                                                                   |                                                                                                                               |
   |                                                                   | :ref:`PersistencyRedundancyCrc<ARMetaClass_PersistencyRedundancyCrc>`,                                                        |
   |                                                                   | :ref:`PersistencyRedundancyHash<ARMetaClass_PersistencyRedundancyHash>`                                                       |
   +-------------------------------------------------------------------+-----------------+-----------+----------+--------------------------------------------------------------------------------------+
   | **Attribute**                                                     | **Type**        | **Mult.** | **Kind** | **Note**                                                                             |
   +-------------------------------------------------------------------+-----------------+-----------+----------+--------------------------------------------------------------------------------------+
   | algorithmFamily\ _`PersistencyRedundancyChecksum.algorithmFamily` | String          | 1         | attr     | This attribute identifies the algorithm family that is used to execute the CRC/Hash. |
   |                                                                   |                 |           |          |                                                                                      |
   |                                                                   |                 |           |          | **Tags:**\ atp.Status=draft                                                          |
   +-------------------------------------------------------------------+-----------------+-----------+----------+--------------------------------------------------------------------------------------+
   | length\ _`PersistencyRedundancyChecksum.length`                   | PositiveInteger | 1         | attr     | This attribute describes the length of the CRC/Hash in the unit bits.                |
   |                                                                   |                 |           |          |                                                                                      |
   |                                                                   |                 |           |          | **Tags:**\ atp.Status=draft                                                          |
   +-------------------------------------------------------------------+-----------------+-----------+----------+--------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_PersistencyRedundancyCrc:

   +---------------+---------------------------------------------------------------------------------------------+
   | **Class**     | **PersistencyRedundancyCrc**\ _`ARMetaClass_PersistencyRedundancyCrc`                       |
   +===============+=============================================================================================+
   | **Package**   | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::Persistency               |
   +---------------+---------------------------------------------------------------------------------------------+
   | **Note**      | This meta-class formally describes the usage of a CRC for the implementation of redundancy. |
   |               |                                                                                             |
   |               | **Tags:**\ atp.Status=draft                                                                 |
   +---------------+---------------------------------------------------------------------------------------------+
   | **Base**      | ARObject                                                                                    |
   |               |                                                                                             |
   |               | ARObject, :ref:`PersistencyRedundancyChecksum<ARMetaClass_PersistencyRedundancyChecksum>`,  |
   |               | :ref:`PersistencyRedundancyHandling<ARMetaClass_PersistencyRedundancyHandling>`             |
   +---------------+-----------------------------------------------------------+-----------+----------+----------+
   | **Attribute** | **Type**                                                  | **Mult.** | **Kind** | **Note** |
   +---------------+-----------------------------------------------------------+-----------+----------+----------+
   | --            | --                                                        | --        | --       | --       |
   +---------------+-----------------------------------------------------------+-----------+----------+----------+


.. _Table__AR_MetaModel_PersistencyRedundancyHash:

   +-------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------+
   | **Class**                                                                           | **PersistencyRedundancyHash**\ _`ARMetaClass_PersistencyRedundancyHash`                      |
   +=====================================================================================+==============================================================================================+
   | **Package**                                                                         | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::Persistency                |
   +-------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------+
   | **Note**                                                                            | This meta-class formally describes the usage of a Hash for the implementation of redundancy. |
   |                                                                                     |                                                                                              |
   |                                                                                     | **Tags:**\ atp.Status=draft                                                                  |
   +-------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------+
   | **Base**                                                                            | ARObject                                                                                     |
   |                                                                                     |                                                                                              |
   |                                                                                     | ARObject, :ref:`PersistencyRedundancyChecksum<ARMetaClass_PersistencyRedundancyChecksum>`,   |
   |                                                                                     | :ref:`PersistencyRedundancyHandling<ARMetaClass_PersistencyRedundancyHandling>`              |
   +-------------------------------------------------------------------------------------+--------------------------------+-----------+----------+--------------------------------------+
   | **Attribute**                                                                       | **Type**                       | **Mult.** | **Kind** | **Note**                             |
   +-------------------------------------------------------------------------------------+--------------------------------+-----------+----------+--------------------------------------+
   | initializationVectorLength\ _`PersistencyRedundancyHash.initializationVectorLength` | PositiveInteger                | 0..1      | attr     | Length of the initialization vector. |
   |                                                                                     |                                |           |          |                                      |
   |                                                                                     |                                |           |          | **Tags:**\ atp.Status=draft          |
   +-------------------------------------------------------------------------------------+--------------------------------+-----------+----------+--------------------------------------+

.. sw_req:: Value of PersistencyRedundancyMOutOfN.PersistencyRedundancyMOutOfN.n
   :id: PER_CONSTR_10046
   :status: rejected
   :reject_reason: Implemented by tooling
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The value of Value of :ref:`PersistencyRedundancyMOutOfN<ARMetaClass_PersistencyRedundancyMOutOfN>`.\
   `PersistencyRedundancyMOutOfN.n`_ shall be set at least to 2 and at most to 255, i.e. the allowed interval is [2..255].

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_10046

      Verify that setting the value to 1 or 256 or above is correctly rejected. Other values should be accepted.

.. sw_req:: Value of PersistencyRedundancyMOutOfN.PersistencyRedundancyMOutOfN.m
   :id: PER_CONSTR_1751
   :status: rejected
   :reject_reason: Implemented by tooling
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The value of attribute :ref:`PersistencyRedundancyMOutOfN<ARMetaClass_PersistencyRedundancyMOutOfN>`.\
   `PersistencyRedundancyMOutOfN.m`_ shall be set at least to 1 and at most to the value of attribute
   :ref:`PersistencyRedundancyMOutOfN<ARMetaClass_PersistencyRedundancyMOutOfN>`.\ `PersistencyRedundancyMOutOfN.n`_, i.e.
   the allowed interval is [1..\ :ref:`PersistencyRedundancyMOutOfN<ARMetaClass_PersistencyRedundancyMOutOfN>`.\
   `PersistencyRedundancyMOutOfN.n`_].

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1751

      Ensure that an error is raised in the case that ``m`` is outside of the range ``[1..n]``.


.. _Table__AR_MetaModel_PersistencyRedundancyMOutOfN:

   +--------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Class**                            | **PersistencyRedundancyMOutOfN**\ _`ARMetaClass_PersistencyRedundancyMOutOfN`                                          |
   +======================================+========================================================================================================================+
   | **Package**                          | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::Persistency                                          |
   +--------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Note**                             | This meta-class provides the ability to describe redundancy via an "M out of N" approach. In this case N is the number |
   |                                      | of copies created and M is the minimum number of identical copies to justify a reliable read access to the data.       |
   |                                      |                                                                                                                        |
   |                                      | **Tags:**\ atp.Status=draft                                                                                            |
   +--------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Base**                             | ARObject                                                                                                               |
   |                                      |                                                                                                                        |
   |                                      | ARObject, :ref:`PersistencyRedundancyHandling<ARMetaClass_PersistencyRedundancyHandling>`                              |
   +--------------------------------------+----------------------+-----------+----------+--------------------------------------------------------------------------+
   | **Attribute**                        | **Type**             | **Mult.** | **Kind** | **Note**                                                                 |
   +--------------------------------------+----------------------+-----------+----------+--------------------------------------------------------------------------+
   | m\ _`PersistencyRedundancyMOutOfN.m` | PositiveInteger      | 1         | attr     | This attribute represents the "M" coordinate in the "M out of N" scheme. |
   |                                      |                      |           |          |                                                                          |
   |                                      |                      |           |          | **Tags:**\ atp.Status=draft                                              |
   +--------------------------------------+----------------------+-----------+----------+--------------------------------------------------------------------------+
   | n\ _`PersistencyRedundancyMOutOfN.n` | PositiveInteger      | 1         | attr     | This attribute represents the "N" coordinate in the "M out of N" scheme. |
   |                                      |                      |           |          |                                                                          |
   |                                      |                      |           |          | **Tags:**\ atp.Status=draft                                              |
   +--------------------------------------+----------------------+-----------+----------+--------------------------------------------------------------------------+


.. _chap_3a_PersistencyInterfaceUpdate:

Update Handling
^^^^^^^^^^^^^^^

.. sw_req:: Semantics of PersistencyInterface.PersistencyInterface.updateStrategy
   :id: PER_TPS_MANI_01139
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The attribute :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`.\ `PersistencyInterface.updateStrategy`_
   can be used to specify the strategy for updating the actual persistent elements used in the context of the
   :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>` that corresponds to
   :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`.

   This update strategy shall be applied to the :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>` as a whole
   except for the explicitly modeled :ref:`PersistencyInterfaceElement<ARMetaClass_PersistencyInterfaceElement>`\ s that
   define their own `PersistencyInterfaceElement.updateStrategy`_.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01139

      Implicitly verified in all tests specifying UPDATE-STRATEGY at the interface definition.


.. _Table__AR_MetaModel_PersistencyCollectionLevelUpdateStrategyEnum:

   +----------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+
   | **Enumeration**                                                            | **PersistencyCollectionLevelUpdateStrategyEnum**\ _`ARMetaClass_PersistencyCollectionLevelUpdateStrategyEnum` |
   +============================================================================+===============================================================================================================+
   | **Package**                                                                | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                      |
   +----------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                   | This enumeration provides possible values for the update strategy on interface/storage level.                 |
   |                                                                            |                                                                                                               |
   |                                                                            | **Tags:**\ atp.Status=draft                                                                                   |
   +----------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+
   | **Literal**                                                                | **Description**                                                                                               |
   +----------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+
   | delete\ _`PersistencyCollectionLevelUpdateStrategyEnum.delete`             | The update strategy is to delete all values on the level of the respective collection.                        |
   |                                                                            |                                                                                                               |
   |                                                                            | **Tags:**                                                                                                     |
   |                                                                            |                                                                                                               |
   |                                                                            | atp.EnumerationLiteralIndex=1                                                                                 |
   |                                                                            |                                                                                                               |
   |                                                                            | atp.Status=draft                                                                                              |
   +----------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+
   | keepExisting\ _`PersistencyCollectionLevelUpdateStrategyEnum.keepExisting` | The update strategy is to keep the existing values on the level of the respective collection.                 |
   |                                                                            |                                                                                                               |
   |                                                                            | **Tags:**                                                                                                     |
   |                                                                            |                                                                                                               |
   |                                                                            | atp.EnumerationLiteralIndex=0                                                                                 |
   |                                                                            |                                                                                                               |
   |                                                                            | atp.Status=draft                                                                                              |
   +----------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+

.. sw_req:: Semantics of PersistencyInterfaceElement.PersistencyInterfaceElement.updateStrategy
   :id: PER_TPS_MANI_01140
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE, SC_PER_FILE_STORAGE

   The attribute :ref:`PersistencyInterfaceElement<ARMetaClass_PersistencyInterfaceElement>`.\
   `PersistencyInterfaceElement.updateStrategy`_ can be used to specify the strategy for updating the actual persistent
   element that corresponds to :ref:`PersistencyInterfaceElement<ARMetaClass_PersistencyInterfaceElement>`.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01140

      Implicitly verified by BTs using UPDATE-STRATEGY on interfaces.


.. _Table__AR_MetaModel_PersistencyElementLevelUpdateStrategyEnum:

   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+
   | **Enumeration**                                                         | **PersistencyElementLevelUpdateStrategyEnum**\ _`ARMetaClass_PersistencyElementLevelUpdateStrategyEnum` |
   +=========================================================================+=========================================================================================================+
   | **Package**                                                             | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                |
   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+
   | **Note**                                                                | This enumeration provides possible values for the update strategy on element level.                     |
   |                                                                         |                                                                                                         |
   |                                                                         | **Tags:**\ atp.Status=draft                                                                             |
   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+
   | **Literal**                                                             | **Description**                                                                                         |
   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+
   | delete\ _`PersistencyElementLevelUpdateStrategyEnum.delete`             | The update strategy is to delete the value of the respective data item.                                 |
   |                                                                         |                                                                                                         |
   |                                                                         | **Tags:**                                                                                               |
   |                                                                         |                                                                                                         |
   |                                                                         | atp.EnumerationLiteralIndex=2                                                                           |
   |                                                                         |                                                                                                         |
   |                                                                         | atp.Status=draft                                                                                        |
   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+
   | keepExisting\ _`PersistencyElementLevelUpdateStrategyEnum.keepExisting` | The update strategy is to keep the existing value of the respective data item.                          |
   |                                                                         |                                                                                                         |
   |                                                                         | **Tags:**                                                                                               |
   |                                                                         |                                                                                                         |
   |                                                                         | atp.EnumerationLiteralIndex=1                                                                           |
   |                                                                         |                                                                                                         |
   |                                                                         | atp.Status=draft                                                                                        |
   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+
   | overwrite\ _`PersistencyElementLevelUpdateStrategyEnum.overwrite`       | The update strategy is to overwrite the respective data item.                                           |
   |                                                                         |                                                                                                         |
   |                                                                         | **Tags:**                                                                                               |
   |                                                                         |                                                                                                         |
   |                                                                         | atp.EnumerationLiteralIndex=0                                                                           |
   |                                                                         |                                                                                                         |
   |                                                                         | atp.Status=draft                                                                                        |
   +-------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+

The behavior of the software in terms of applying an update strategy is explained in detail
in `DOC_SWS_2d_Persistency`_.


Persistency Key Value Storage Interface
---------------------------------------

.. sw_req:: Purpose of PersistencyKeyValueStorageInterface
   :id: PER_TPS_MANI_01065
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   The purpose of the :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>` is to
   support the persistent access to data in a key-value storage.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01065

      Implicitly verified by all tests using KVS


.. _Table__AR_MetaModel_PersistencyKeyValueStorageInterface:

   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                 | **PersistencyKeyValueStorageInterface**\ _`ARMetaClass_PersistencyKeyValueStorageInterface`                                                                                                                                  |
   +===========================================================================================+==============================================================================================================================================================================================================================+
   | **Package**                                                                               | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                                                                     |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                  | This meta-class provides the ability to implement a PortInterface for supporting persistency use cases for data.                                                                                                             |
   |                                                                                           |                                                                                                                                                                                                                              |
   |                                                                                           | **Tags:**                                                                                                                                                                                                                    |
   |                                                                                           |                                                                                                                                                                                                                              |
   |                                                                                           | atp.Status=draft                                                                                                                                                                                                             |
   |                                                                                           |                                                                                                                                                                                                                              |
   |                                                                                           | atp.recommendedPackage=PersistencyKeyValueStorageInterfaces                                                                                                                                                                  |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                  | ``ARElement<ARMetaClass_ARElement>``, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType,                                                                                                                      |
   |                                                                                           | CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``, MultilanguageReferrable,                                                                                                                                |
   |                                                                                           | ``PackageableElement<ARMetaClass_PackageableElement>``,    ``PortInterface<ARMetaClass_PortInterface>``\ ,                                                                                                                   |
   |                                                                                           | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                    |
   |                                                                                           |                                                                                                                                                                                                                              |
   |                                                                                           | ``ARElement<ARMetaClass_ARElement>``, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType,                                                                                                                      |
   |                                                                                           | CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``, MultilanguageReferrable,                                                                                                                                |
   |                                                                                           | ``PackageableElement<ARMetaClass_PackageableElement>``,                                                                                                                                                                      |
   |                                                                                           | :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`,  ``PortInterface<ARMetaClass_PortInterface>``\ ,                                                                                                              |
   |                                                                                           | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                    |
   +-------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                             | **Type**                                                                          | **Mult.** | **Kind** | **Note**                                                                                                          |
   +-------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------+
   | dataElement\ _`PersistencyKeyValueStorageInterface.dataElement`                           | :ref:`PersistencyDataElement<ARMetaClass_PersistencyDataElement>`                 | \*        | aggr     | This aggregation represents the collection of PersistencyDataElements in the context of the enclosing Persistency |
   |                                                                                           |                                                                                   |           |          | KeyValueStorageInterface.                                                                                         |
   |                                                                                           |                                                                                   |           |          |                                                                                                                   |
   |                                                                                           |                                                                                   |           |          | **Tags:**\ atp.Status=draft                                                                                       |
   +-------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------+
   | dataTypeForSerialization\ _`PersistencyKeyValueStorageInterface.dataTypeForSerialization` | ``AbstractImplementationDataType<ARMetaClass_AbstractImplementationDataType>``    | \*        | ref      | This reference identifies the AbstractImplementationData Types that shall be supported for storing in a key-value |
   |                                                                                           |                                                                                   |           |          | storage in addition to the types already determined from tha aggregation of PersistencyDataElement.               |
   |                                                                                           |                                                                                   |           |          |                                                                                                                   |
   |                                                                                           |                                                                                   |           |          | **Tags:**\ atp.Status=draft                                                                                       |
   +-------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Semantics of PersistencyKeyValueStorageInterface.PersistencyKeyValueStorageInterface.dataTypeForSerialization
   :id: PER_TPS_MANI_01135
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   The reference :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>`.\
   `PersistencyKeyValueStorageInterface.dataTypeForSerialization`_ can be taken to get information about data types for
   which a serialization algorithm has to be generated in order to support the persistent storage of objects of such data
   type.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01135

      <Verification criteria text>

In contrast to other kinds of ``PortInterface<ARMetaClass_PortInterface>``\ s it is **not required** to define
elements of a :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>`. If this is
intended, however, the aggregation
:ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>`.\
`PersistencyKeyValueStorageInterface.dataElement`_ shall be used for this purpose.

.. sw_req:: Semantics of PersistencyKeyValueStorageInterface.PersistencyKeyValueStorageInterface.dataElement
   :id: PER_TPS_MANI_01138
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   By aggregating :ref:`PersistencyDataElement<ARMetaClass_PersistencyDataElement>` in the role
   `PersistencyKeyValueStorageInterface.dataElement`_, it is possible to explicitly model key-value pairs (and some of
   their properties) accessible to the application software within the context of a
   :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>`.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01138

      Implicitly verified by all BTs using KVS.

.. sw_req:: Collection of data types that requires serialization support
   :id: PER_TPS_MANI_01180
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   The collection of data types that requires serialization support consists of

   - ``AbstractImplementationDataType<ARMetaClass_AbstractImplementationDataType>``\ s referenced in the role
     :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>`.\
     `PersistencyKeyValueStorageInterface.dataTypeForSerialization`_
   - either

     - ``AbstractImplementationDataType<ARMetaClass_AbstractImplementationDataType>``\ s taken to type a
       :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>`.\
       `PersistencyKeyValueStorageInterface.dataElement`_ or
     - ``AbstractImplementationDataType<ARMetaClass_AbstractImplementationDataType>``\ s mapped to
       ``ApplicationDataType<ARMetaClass_ApplicationDataType>``\ s taken to type a
       :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>`.\
       `PersistencyKeyValueStorageInterface.dataElement`_ by means of
       ``PortInterfaceToDataTypeMapping<ARMetaClass_PortInterfaceToDataTypeMapping>``.\
       ``PortInterfaceToDataTypeMapping.dataTypeMappingSet`` that also refers to the enclosing
       :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>`.


   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01180

      <Verification criteria text>


.. _Table__AR_MetaModel_PersistencyDataElement:

   +---------------+--------------------------------------------------------------------------------------------------------------------+
   | **Class**     | **PersistencyDataElement**\ _`ARMetaClass_PersistencyDataElement`                                                  |
   +===============+====================================================================================================================+
   | **Package**   | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                           |
   +---------------+--------------------------------------------------------------------------------------------------------------------+
   | **Note**      | This meta-class represents the ability to formally specify a piece of data that is subject to persistency in the   |
   |               | context of the enclosing PersistencyKeyValueStorageInterface.                                                      |
   |               |                                                                                                                    |
   |               | PersistencyDataElement represents also a key-value pair of the deployed PersistencyKeyValueStorage and provides an |
   |               | initial value.                                                                                                     |
   |               |                                                                                                                    |
   |               | **Tags:**\ atp.Status=draft                                                                                        |
   +---------------+--------------------------------------------------------------------------------------------------------------------+
   | **Base**      | ARObject, AtpFeature, AtpPrototype, ``AutosarDataPrototype<ARMetaClass_AutosarDataPrototype>``\ ,                  |
   |               | ``DataPrototype<ARMetaClass_DataPrototype>``\ ,    ``Identifiable<ARMetaClass_Identifiable>``\ ,                   |
   |               | MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                 |
   |               |                                                                                                                    |
   |               | ARObject, AtpFeature, AtpPrototype, ``AutosarDataPrototype<ARMetaClass_AutosarDataPrototype>``\ ,                  |
   |               | ``DataPrototype<ARMetaClass_DataPrototype>``\ ,    ``Identifiable<ARMetaClass_Identifiable>``\ ,                   |
   |               | MultilanguageReferrable, :ref:`PersistencyInterfaceElement<ARMetaClass_PersistencyInterfaceElement>`\ ,            |
   |               | :ref:`Referrable<ARMetaClass_Referrable>`                                                                          |
   +---------------+----------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute** | **Type**                                                                         | **Mult.** | **Kind** | **Note** |
   +---------------+----------------------------------------------------------------------------------+-----------+----------+----------+
   | --            | --                                                                               | --        | --       | --       |
   +---------------+----------------------------------------------------------------------------------+-----------+----------+----------+

Please note that a :ref:`PersistencyDataElement<ARMetaClass_PersistencyDataElement>` can be typed by either an
`ApplicationDataType<ARMetaClass_ApplicationDataType>` or else a
:ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>`.


Persistency File Storage Interface
----------------------------------

.. sw_req:: Purpose of PersistencyFileStorageInterface
   :id: PER_TPS_MANI_01067
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   The purpose of meta-class :ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>` is to
   support access to an abstract representation of file storage.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01067

      Implicitly verified by tests using FS

As far as AUTOSAR persistency is concerned, a file can have binary or text content. If it has text content then the
content of the file is expected to be encoded as UTF-8 encoding with UNIX line endings.

.. sw_req:: Semantics of PersistencyFileStorageInterface.PersistencyFileStorageInterface.maxNumberOfFiles
   :id: PER_TPS_MANI_01068
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   Any :ref:`PortPrototype<ARMetaClass_PortPrototype>` typed by a
   :ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>` has the ability to access a number
   of files.

   The upper bound of the number of files represented by a given :ref:`PortPrototype<ARMetaClass_PortPrototype>` typed by
   a :ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>` can be configured using the
   attribute :ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>`.\
   `PersistencyFileStorageInterface.maxNumberOfFiles`_.

   The value of attribute :ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>`.\
   `PersistencyFileStorageInterface.maxNumberOfFiles`_ **includes** the explicitly modeled
   :ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>`.\
   `PersistencyFileStorageInterface.fileElement`_\ s.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01068

      Value is implicitly checked in BTs

Please note that the existence of the
:ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>` does not violate the restrictions
set by the POSIX subset PSE51 defined in IEEE1003.13 `DOC_IEEE1003_2e_13_2d_2003`_.


.. _Table__AR_MetaModel_PersistencyFileStorageInterface:

   +-----------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                             | **PersistencyFileStorageInterface**\ _`ARMetaClass_PersistencyFileStorageInterface`                                                                                                                               |
   +=======================================================================+===================================================================================================================================================================================================================+
   | **Package**                                                           | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                                                          |
   +-----------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                              | This meta-class provides the ability to implement a PortInterface for supporting persistency use cases for files.                                                                                                 |
   |                                                                       |                                                                                                                                                                                                                   |
   |                                                                       | **Tags:**                                                                                                                                                                                                         |
   |                                                                       |                                                                                                                                                                                                                   |
   |                                                                       | atp.Status=draft                                                                                                                                                                                                  |
   |                                                                       |                                                                                                                                                                                                                   |
   |                                                                       | atp.recommendedPackage=PersistencyFileStorageInterfaces                                                                                                                                                           |
   +-----------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                              | ``ARElement<ARMetaClass_ARElement>``, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType,                                                                                                           |
   |                                                                       | CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``, MultilanguageReferrable,                                                                                                                     |
   |                                                                       | ``PackageableElement<ARMetaClass_PackageableElement>``,    ``PortInterface<ARMetaClass_PortInterface>``\ ,                                                                                                        |
   |                                                                       | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                         |
   |                                                                       |                                                                                                                                                                                                                   |
   |                                                                       | ``ARElement<ARMetaClass_ARElement>``, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType,                                                                                                           |
   |                                                                       | CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``, MultilanguageReferrable,                                                                                                                     |
   |                                                                       | ``PackageableElement<ARMetaClass_PackageableElement>``,                                                                                                                                                           |
   |                                                                       | :ref:`PersistencyInterface<ARMetaClass_PersistencyInterface>`,    ``PortInterface<ARMetaClass_PortInterface>``\ ,                                                                                                 |
   |                                                                       | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                         |
   +-----------------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                         | **Type**                                                          | **Mult.** | **Kind** | **Note**                                                                                                               |
   +-----------------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | fileElement\ _`PersistencyFileStorageInterface.fileElement`           | :ref:`PersistencyFileElement<ARMetaClass_PersistencyFileElement>` | \*        | aggr     | This aggregation represents the collection of PersistencyFileStorages in the context of the enclosing                  |
   |                                                                       |                                                                   |           |          | PersistencyFileStorageInterface.                                                                                       |
   |                                                                       |                                                                   |           |          |                                                                                                                        |
   |                                                                       |                                                                   |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +-----------------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | maxNumberOfFiles\ _`PersistencyFileStorageInterface.maxNumberOfFiles` | PositiveInteger                                                   | 0..1      | attr     | This attribute represents the definition of an upper bound for the handling of files at run-time in the context of the |
   |                                                                       |                                                                   |           |          | enclosing PersistencyFileStorageInterface.                                                                             |
   |                                                                       |                                                                   |           |          |                                                                                                                        |
   |                                                                       |                                                                   |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +-----------------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+

A :ref:`PortPrototype<ARMetaClass_PortPrototype>` typed by a
:ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>` allows for abstracting the actual
calls to the operating system away from the scope of the application software and into the modules of the *AUTOSAR
adaptive platform*.

.. sw_req:: Semantics of PersistencyFileElement
   :id: PER_TPS_MANI_01142
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   By aggregating :ref:`PersistencyFileElement<ARMetaClass_PersistencyFileElement>` in the role
   `PersistencyFileStorageInterface.fileElement`_, it is possible to explicitly model files (and some of their properties)
   accessible to the application software within the context of a
   :ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>`.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01142

      Verified by tests using files within FS


.. _Table__AR_MetaModel_PersistencyFileElement:

   +--------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                        | **PersistencyFileElement**\ _`ARMetaClass_PersistencyFileElement`                                                                                         |
   +==================================================+===========================================================================================================================================================+
   | **Package**                                      | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                  |
   +--------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                         | This meta-class has the ability to represent a file at design time such that it is possible to configure the behavior                                     |
   |                                                  | for accessing the represented file at run-time.                                                                                                           |
   |                                                  |                                                                                                                                                           |
   |                                                  | **Tags:**\ atp.Status=draft                                                                                                                               |
   +--------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                         | ARObject,    ``Identifiable<ARMetaClass_Identifiable>``, MultilanguageReferrable,                                                                         |
   |                                                  | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                 |
   |                                                  |                                                                                                                                                           |
   |                                                  | ARObject,    ``Identifiable<ARMetaClass_Identifiable>``, MultilanguageReferrable,                                                                         |
   |                                                  | :ref:`PersistencyInterfaceElement<ARMetaClass_PersistencyInterfaceElement>`, :ref:`Referrable<ARMetaClass_Referrable>`                                    |
   +--------------------------------------------------+-----------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                    | **Type**  | **Mult.** | **Kind** | **Note**                                                                                                               |
   +--------------------------------------------------+-----------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | contentUri\ _`PersistencyFileElement.contentUri` | UriString | 1         | attr     | This attribute represents the URI that identifies the initial content of the PersistencyFile.                          |
   |                                                  |           |           |          |                                                                                                                        |
   |                                                  |           |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +--------------------------------------------------+-----------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+
   | fileName\ _`PersistencyFileElement.fileName`     | String    | 1         | attr     | This attribute holds filename part of the storage location for the PersistencyFileProxy, e.g. file on the file system. |
   |                                                  |           |           |          |                                                                                                                        |
   |                                                  |           |           |          | **Tags:**\ atp.Status=draft                                                                                            |
   +--------------------------------------------------+-----------+-----------+----------+------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Value of PersistencyFileStorageInterface.fileElement.PersistencyFileElement.fileName
   :id: PER_CONSTR_1581
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   Within the scope of any given :ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>`, the
   value of all `PersistencyFileStorageInterface.fileElement`_.\ `PersistencyFileElement.fileName`_ shall be unique.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_1581

      Ensure that an error is thrown at configuration time in the case that two file names within a given PersistencyFileStorageInterface
      are identical. In addition, ensure that the same file name can be used in distinct PersistencyFileStorageInterfaces.

.. sw_req:: Existence of initial values for PersistencyFileElement
   :id: PER_CONSTR_10080
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   For each :ref:`PersistencyFileElement<ARMetaClass_PersistencyFileElement>`, if the value of attribute
   `PersistencyInterfaceElement.updateStrategy`_ is set to the value `PersistencyElementLevelUpdateStrategyEnum.delete`_,
   then attribute :ref:`PersistencyFileElement<ARMetaClass_PersistencyFileElement>`.\ `PersistencyFileElement.contentUri`_
   shall not exist.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_10080

      Verify that an error is shown at configuration time when file-element update-strategy is set to delete and contentUri is present.

