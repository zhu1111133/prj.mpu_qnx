Interaction Endpoint for Application
====================================

The interaction of software-components with the outside world can take several forms, e.g. service-oriented
communication or the interaction with a persistent data storage.

A formal representation of the interaction needs to be described as an anchor point for adding various additional
configuration attributes that make sense in this context but would not make sense in the context of a
``PortInterface<ARMetaClass_PortInterface>``\ .

There is a model element that already has a long-standing tradition in the AUTOSAR meta-model for exactly the described
purpose: the :ref:`PortPrototype<ARMetaClass_PortPrototype>`.

The following sub-chapters discuss the interaction by means of :ref:`PortPrototype<ARMetaClass_PortPrototype>`\ s with
software \`\`outside'' a given software-component with the focus on different kinds of interaction that require
different ways to further contribute model elements for configuration.


Interaction with Persistent Key-Value Storage
---------------------------------------------

The usage of :ref:`PortPrototype<ARMetaClass_PortPrototype>`\ s for the purpose of interacting with *persistent
key-value storage* is less restricted than in the case of service-oriented communication. In other words, it is
perfectly valid to use a :ref:`PRPortPrototype<ARMetaClass_PRPortPrototype>` where applicable.

.. sw_req:: Semantics of PortPrototype typed by PersistencyKeyValueStorageInterface
   :id: PER_TPS_MANI_01073
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   The usage of a specific sub-class of :ref:`PortPrototype<ARMetaClass_PortPrototype>` typed by
   :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>` indicates the intended
   semantics of interaction:

   - The usage of a :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` indicates that the persistent data can only be **read
     from** the persistent storage.
   - The usage of a :ref:`PPortPrototype<ARMetaClass_PPortPrototype>` indicates that the persistent data can only be
     **written to** the persistent storage.
   - The usage of a :ref:`PRPortPrototype<ARMetaClass_PRPortPrototype>` indicates that the persistent data can be **read
     from** as well as **written to** the persistent storage.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01073

      Implicitly verified by tests exercising the read/write/only characteristics of a KVS.

Please note that the :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>` is
described in chapter `Persistency Key Value Storage Interface`_.


Interaction with Persistent File Storage
----------------------------------------

Interaction with **persistent file storage** can involve the ability to read from and write to a file by the same
application. Therefore, the existence of a :ref:`PRPortPrototype<ARMetaClass_PRPortPrototype>` typed by a
:ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>` shall be supported.

.. sw_req:: Semantics of PortPrototype typed by PersistencyFileStorageInterface
   :id: PER_TPS_MANI_01081
   :status: accepted
   :safety_level: QM
   :securityrelevant: True
   :satisfied_by: SC_PER_FILE_STORAGE

   The usage of a specific sub-class of :ref:`PortPrototype<ARMetaClass_PortPrototype>` typed by
   :ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>` indicates the intended semantics of
   interaction:

   - The usage of a :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` indicates that the corresponding file(s) can be
     **opened for read access**.
   - The usage of a :ref:`PPortPrototype<ARMetaClass_PPortPrototype>` indicates that the corresponding file(s) can be
     **opened or created for write access**. Also, there is the ability to **delete** a file.
   - The usage of a :ref:`PRPortPrototype<ARMetaClass_PRPortPrototype>` indicates that the corresponding file(s) can be
     **opened or created for read and write access**. Also, there is the ability to **delete** a file.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01081

      Verified by tests exercising the read/write/only characteristics of a KVS.

   .. note::
      Note that according to the specification there is no such thing as a 'write-only' storage due to the inheritance
      of the 'ReadAccessor' class by the 'ReadWriteAccessor' class. See section 4.1 of the persistency SWS.

Please note that the :ref:`PersistencyFileStorageInterface<ARMetaClass_PersistencyFileStorageInterface>` is described
in chapter `Persistency File Storage Interface`_.

Port Prototypes typed by Persistency Data Interfaces
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: Further qualification of properties of PortPrototypes typed by PersistencyKeyValueStorageInterfaces
   :id: PER_TPS_MANI_01314
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   For :ref:`PortPrototype<ARMetaClass_PortPrototype>`\ s typed by
   :ref:`PersistencyKeyValueStorageInterface<ARMetaClass_PersistencyKeyValueStorageInterface>`\ s it is possible to define
   further qualifying attributes for the required side.

   For this purpose meta-class :ref:`PersistencyDataRequiredComSpec<ARMetaClass_PersistencyDataRequiredComSpec>` is
   provided.

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01314

      Implicitly verified by any test containing DataRequiredComSpec definitions in the manifest

.. _`Modeling of ComSpec for persistency`:

.. .. figure:: img/AR_MetaModel_DOC_PersistencyDataComSpec.png

..    Modeling of *ComSpec* for persistency

.. sw_req:: Definition of initial value for PersistencyDataElement
   :id: PER_TPS_MANI_01160
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   The definition of an initial value for a :ref:`PersistencyDataElement<ARMetaClass_PersistencyDataElement>` can be done
   on the level of a :ref:`PortPrototype<ARMetaClass_PortPrototype>` by means of
   :ref:`PersistencyDataRequiredComSpec<ARMetaClass_PersistencyDataRequiredComSpec>`.\
   `PersistencyDataRequiredComSpec.initValue`_

   (`RS_MANI_00027`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01160

      Implicitly verified in all tests containing InitValues inside ComSpecs.


.. _Table__AR_MetaModel_PersistencyDataRequiredComSpec:

   +------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                  | **PersistencyDataRequiredComSpec**\ _`ARMetaClass_PersistencyDataRequiredComSpec`                                                                                                                          |
   +============================================================+============================================================================================================================================================================================================+
   | **Package**                                                | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::ComSpec                                                                                                                                         |
   +------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                   | This meta-class represents the ability to define port-specific attributes for supporting use cases of data persistency                                                                                     |
   |                                                            | on the required side.                                                                                                                                                                                      |
   |                                                            |                                                                                                                                                                                                            |
   |                                                            | **Tags:**\ atp.Status=draft                                                                                                                                                                                |
   +------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                   | ARObject, ``RPortComSpec<ARMetaClass_RPortComSpec>``                                                                                                                                                       |
   +------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                              | **Type**                                                          | **Mult.** | **Kind** | **Note**                                                                                                        |
   +------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+
   | dataElement\ _`PersistencyDataRequiredComSpec.dataElement` | :ref:`PersistencyDataElement<ARMetaClass_PersistencyDataElement>` | 1         | ref      | This refrence represents the PersistencyDataElement for which the PersistencyDataRequiredComSpec applies.       |
   |                                                            |                                                                   |           |          |                                                                                                                 |
   |                                                            |                                                                   |           |          | **Tags:**\ atp.Status=draft                                                                                     |
   +------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+
   | initValue\ _`PersistencyDataRequiredComSpec.initValue`     | ``ValueSpecification<ARMetaClass_ValueSpecification>``            | 0..1      | aggr     | This aggregation represents the definition of an initial value for the PersistencyDataElement referenced by the |
   |                                                            |                                                                   |           |          | enclosing PersistencyDataRequiredComSpec                                                                        |
   |                                                            |                                                                   |           |          |                                                                                                                 |
   |                                                            |                                                                   |           |          | **Tags:**\ atp.Status=draft                                                                                     |
   +------------------------------------------------------------+-------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+

.. sw_req:: Existence of initial values in the definition of PersistencyDataRequiredComSpec
   :id: PER_CONSTR_10081
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_KEY_VALUE_STORAGE

   For each :ref:`PersistencyDataRequiredComSpec<ARMetaClass_PersistencyDataRequiredComSpec>`, if the the value of
   attribute `PersistencyDataRequiredComSpec.dataElement`_.\ `PersistencyInterfaceElement.updateStrategy`_ is set to the
   value `PersistencyElementLevelUpdateStrategyEnum.delete`_, then attribute
   :ref:`PersistencyDataRequiredComSpec<ARMetaClass_PersistencyDataRequiredComSpec>`.\
   `PersistencyDataRequiredComSpec.initValue`_ shall not exist.

   .. verify:: <VC Head>
      :id: VC_PER_CONSTR_10081

      Verify that an error is shown at configuration time when com-spec update-strategy is set to delete and contentUri is present.

