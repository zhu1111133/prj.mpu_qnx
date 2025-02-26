******************
Application Design
******************


Service Interface
=================


.. _chap_3a_serviceinterfaceoverview:

Overview
--------

.. stake_req:: Meaning of ServiceInterface
   :id: STK_TPS_MANI_01001
   :status: accepted
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   .. note:: Trigger is not supported
   
   Meta-class :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` inherits from :ref:`PortInterface<ARMetaClass_PortInterface>` and allows for a heterogeneous aggregation of elements, i.e. it is possible to mix
   
   - aggregation of :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` in the role `ServiceInterface.event`_ with
   - aggregation of meta-class :ref:`Field<ARMetaClass_Field>` in the role `ServiceInterface.field`_ with
   - aggregation of :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` in the role `ServiceInterface.method`_
   - aggregation of :ref:`Trigger<ARMetaClass_Trigger>` in the role `ServiceInterface.trigger`_

   **within the same** :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   
   (**RS_MANI_00001**, **RS_MANI_00003**)

The purpose of this modeling is to embrace the concept of service-oriented communication **DOC_SOA_2d_RM_2d_CS** and better support this paradigm for communication on the *AUTOSAR adaptive platform*.

Please note that, in terms of semantics, the :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` represents a sort of second-class citizen (that only makes sense in the presence of :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` in the role `ServiceInterface.method`_\ ) in the scope of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.

More information can be found in section `Error Handling`_.

.. _`Modeling of the ServiceInterface`:

.. figure:: img/AR_MetaModel_DOC_ServiceInterface.png
   
   Modeling of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`
   
.. stake_req:: Applicability of a ServiceInterface
   :id: STK_CONSTR_1483
   :status: rejected
   :reject_reason: Delegated to STUDIO since this is a constraint.
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: High priority, since this is implemented in COM.
   
   The applicability of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` shall be limited to the *AUTOSAR adaptive platform*, i.e. a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` shall only be taken to type a **PortPrototype** if the latter is aggregated by an **AdaptiveApplicationSwComponentType** or by a **CompositionSwComponentType** defined in the context of an **Executable**.

Please note that on the *AUTOSAR adaptive platform* there are use-cases for the utilization of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` **without** the existence of a corresponding PortPrototype. For more explanation, please refer to [:need:`STK_TPS_MANI_01032`].


.. _Table__AR_MetaModel_ServiceInterface:
   
   +------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                      | **ServiceInterface**\ _`ARMetaClass_ServiceInterface`                                                                                                                                                                                                                                                                                                        |
   +================================================+==============================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                                    | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                                                                                                                                                                                                     |
   +------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                       | This represents the ability to define a PortInterface that consists of a heterogeneous collection of methods, events and fields.                                                                                                                                                                                                                             |
   |                                                |                                                                                                                                                                                                                                                                                                                                                              |
   |                                                | **Tags:**                                                                                                                                                                                                                                                                                                                                                    |
   |                                                |                                                                                                                                                                                                                                                                                                                                                              |
   |                                                | atp.Status=draft                                                                                                                                                                                                                                                                                                                                             |
   |                                                |                                                                                                                                                                                                                                                                                                                                                              |
   |                                                | atp.recommendedPackage=ServiceInterfaces                                                                                                                                                                                                                                                                                                                     |
   +------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                       | **ARElement**, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`PortInterface<ARMetaClass_PortInterface>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------+
   | **Attribute**                                  | **Type**                                                                                                                                                                                                                                   | **Mult.** | **Kind** | **Note**                                                                                 |
   +------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------+
   | event\ _`ServiceInterface.event`               | :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>`                                                                                                                                                                            | \*        | aggr     | This represents the collection of events defined in the context of a ServiceInterface.   |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | **Stereotypes:** atpVariation                                                            |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | \ **Tags:**                                                                              |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | atp.Status=draft                                                                         |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | vh.latestBindingTime=blueprintDerivationTime                                             |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | xml.sequenceOffset=30                                                                    |
   +------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------+
   | field\ _`ServiceInterface.field`               | :ref:`Field<ARMetaClass_Field>`                                                                                                                                                                                                            | \*        | aggr     | This represents the collection of fields defined in the context of a ServiceInterface.   |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | **Stereotypes:** atpVariation                                                            |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | \ **Tags:**                                                                              |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | atp.Status=draft                                                                         |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | vh.latestBindingTime=blueprintDerivationTime                                             |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | xml.sequenceOffset=40                                                                    |
   +------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------+
   | majorVersion\ _`ServiceInterface.majorVersion` | PositiveInteger                                                                                                                                                                                                                            | 0..1      | attr     | Major version of the service contract.                                                   |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | **Tags:**                                                                                |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | atp.Status=draft                                                                         |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | xml.sequenceOffset=10                                                                    |
   +------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------+
   | method\ _`ServiceInterface.method`             | :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`                                                                                                                                                                            | \*        | aggr     | This represents the collection of methods defined in the context of a ServiceInterface.  |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | **Stereotypes:** atpVariation                                                            |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | \ **Tags:**                                                                              |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | atp.Status=draft                                                                         |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | vh.latestBindingTime=blueprintDerivationTime                                             |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | xml.sequenceOffset=50                                                                    |
   +------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------+
   | minorVersion\ _`ServiceInterface.minorVersion` | PositiveInteger                                                                                                                                                                                                                            | 0..1      | attr     | Minor version of the service contract.                                                   |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | **Tags:**                                                                                |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | atp.Status=draft                                                                         |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | xml.sequenceOffset=20                                                                    |
   +------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------+
   | trigger\ _`ServiceInterface.trigger`           | :ref:`Trigger<ARMetaClass_Trigger>`                                                                                                                                                                                                        | \*        | aggr     | This represents the collection of triggers defined in the context of a ServiceInterface. |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | **Stereotypes:** atpVariation                                                            |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | \ **Tags:**                                                                              |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | atp.Status=draft                                                                         |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | vh.latestBindingTime=blueprintDerivationTime                                             |
   |                                                |                                                                                                                                                                                                                                            |           |          |                                                                                          |
   |                                                |                                                                                                                                                                                                                                            |           |          | xml.sequenceOffset=60                                                                    |
   +------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------+

As already described in [TPS_SWCT_01844], AUTOSAR does not support the existence of optional `ClientServerOperation.argument`_\ s in a :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`.

This restriction is motivated by the lack of support for optional arguments in the APIs of the RTE on the *AUTOSAR classic platform*. For the sake of interoperability between the *classic platform* and the *adaptive platform*, this restriction is observed on the *AUTOSAR adaptive platform* as well.

.. stake_req:: Atomic unit of service discovery
   :id: STK_TPS_MANI_01007
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   As far as the application level is concerned, the atomic unit for **service discovery** on the *AUTOSAR adaptive platform* is the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   
   (**RS_MANI_00003**)

Please note that there is no obligation to have any `ServiceInterface.method`_, `ServiceInterface.event`_, `ServiceInterface.trigger`_, or `ServiceInterface.field`_ defined in the context of a given :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`. In other words, the existence of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` by itself represents a valid semantics that has a value on its own.

For example, a use case could exist where a given service instance that corresponds to such a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` is offered with the mere intention to signal that the ECU that provides the service instance is becoming ready for something, e.g. being diagnosed.

A tester could then take the existence of the offer as an indication to initiate a connection to the respective ECU.


Event
-----

.. stake_req:: Semantics of ServiceInterface.ServiceInterface.event
   :id: STK_TPS_MANI_01033
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   An `ServiceInterface.event`_ represents an update to a piece of data. The server decides when to send this update and makes sure that the `ServiceInterface.event`_ has full control over the value.
   
   The occurrence of an `ServiceInterface.event`_ is transmitted from a server to one or more client(s).
   
   (**RS_MANI_00003**)

.. stake_req:: Initial value for ServiceInterface.event
   :id: STK_CONSTR_1494
   :status: rejected
   :reject_reason: Delegated to STUDIO since this is a constraint.
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: High priority, since this is implemented in COM.
   
   An :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.event`_ shall **not** have an `VariableDataPrototype.initValue`_.

For the client, the only way to get access to the value of an `ServiceInterface.event`_ is to receive an update of the `ServiceInterface.event`_ from the server.

As mentioned in [:need:`STK_CONSTR_1494`], the Server always has full control over the value of the `ServiceInterface.event`_ and when it is sent to clients. Therefore, the definition of an `VariableDataPrototype.initValue`_ is not necessary.


.. _Table__AR_MetaModel_VariableDataPrototype:
   
   +-----------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                     | **VariableDataPrototype**\ _`ARMetaClass_VariableDataPrototype`                                                                                                                                                                                                                |
   +===============================================+================================================================================================================================================================================================================================================================================+
   | **Package**                                   | M2::AUTOSARTemplates::SWComponentTemplate::Datatype::DataPrototypes                                                                                                                                                                                                            |
   +-----------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                      | A VariableDataPrototype is used to contain values in an ECU application. This means that most likely a VariableDataPrototype allocates "static" memory on the ECU. In some cases optimization strategies might lead to a situation where the memory allocation can be avoided. |
   |                                               |                                                                                                                                                                                                                                                                                |
   |                                               | In particular, the value of a VariableDataPrototype is likely to change as the ECU on which it is used executes.                                                                                                                                                               |
   |                                               |                                                                                                                                                                                                                                                                                |
   |                                               | A VariableDataPrototype is used to contain arbitrary values in a software component. In particular, the value of a VariableDataPrototype is likely to change over its lifetime.                                                                                                |
   +-----------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                      | ARObject, AtpFeature, AtpPrototype, **AutosarDataPrototype**, :ref:`DataPrototype<ARMetaClass_DataPrototype>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                               |
   +-----------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------+
   | **Attribute**                                 | **Type**                                                                                                                                                                                      | **Mult.** | **Kind** | **Note**                                                |
   +-----------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------+
   | initValue\ _`VariableDataPrototype.initValue` | **ValueSpecification**                                                                                                                                                                        | 0..1      | aggr     | Specifies initial value(s) of the VariableDataPrototype |
   +-----------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------+


Trigger
-------

.. stake_req:: Semantics of ServiceInterface.ServiceInterface.trigger
   :id: STK_TPS_MANI_03291
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   A `ServiceInterface.trigger`_ represents a special kind of an event without any data that is transmitted from a server to one or more client(s) and at which occurrence the Service Consumer shall react in a particular manner.
   
   (**RS_MANI_00003**)


.. _Table__AR_MetaModel_Trigger:
   
   +---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**     | **Trigger**\ _`ARMetaClass_Trigger`                                                                                                                                         |
   +===============+=============================================================================================================================================================================+
   | **Package**   | M2::AUTOSARTemplates::CommonStructure::TriggerDeclaration                                                                                                                   |
   +---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**      | The Trigger represents a special kind of an event (without data) at which occurrence the Service Consumer shall react in a particular manner.                               |
   +---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**      | ARObject, AtpClassifier, AtpFeature, AtpStructureElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>` |
   +---------------+-------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute** | **Type**                                                                                                                                  | **Mult.** | **Kind** | **Note** |
   +---------------+-------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | --            | --                                                                                                                                        | --        | --       | --       |
   +---------------+-------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+

Please note that the `ServiceInterface.trigger`_ is processed in the queued manner, i.e. the `ServiceInterface.trigger`_\ s are stored in a queue and are processed in \`\`first in first out'' order.


Field
-----

.. stake_req:: Semantics of ServiceInterface.ServiceInterface.field
   :id: STK_TPS_MANI_01034
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   A `ServiceInterface.field`_ represents a piece of data hosted by a server that exposes to one or more client(s) a get accessor and/or a set mutator.
   
   Clients can optionally receive notifications of changes of the `ServiceInterface.field`_'s value.
   
   (**RS_MANI_00003**)

In comparison to an `ServiceInterface.event`_, a `ServiceInterface.field`_ has a concrete value at any time. This conceptual difference can be explained along the following examples:

Let a traffic-sign detection be an example for the semantics of an `ServiceInterface.event`_. The detection of a traffic-sign represents a discrete event in time that would be raised by the service component any time a speed limit sign is detected.

On the other hand, let a temperature preset of the in-vehicle air-condition be an example for a `ServiceInterface.field`_ that has a concrete value at any given time. The concrete value can be set by a client, can be obtained on request of a client, and -- at the same time -- a change of the temperature preset represents relevant information by itself.

In summary, this means that if a `ServiceInterface.field`_ is defined with `Field.hasNotifier`_ and a client subscribes to it then the current value of the `ServiceInterface.field`_ is sent back immediately to the subscriber in an event-like notification pattern as soon as the subscription to the field becomes effective.

Additional update notifications will be sent to subscribers whenever the value of the `ServiceInterface.field`_ gets updated.

In more technical terms, the *get()* accessor method the current field value can be retrieved by the client. By means of calling the *set()* mutator method the `ServiceInterface.field`_ value can be updated by the client.

Please note that all features that a field provides are optional, given a fulfillment of [:need:`STK_CONSTR_1673`]. In the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.field`_ description it is defined whether the `ServiceInterface.field`_ supports the on-change-notification (\ `Field.hasNotifier`_\ ), the *get()* accessor (\ `Field.hasGetter`_\ ) or the *set()* mutator (\ `Field.hasSetter`_\ ).

Admittedly, the concept of the `ServiceInterface.field`_ is roughly equivalent to an aggregation of an `ServiceInterface.event`_ with correlated *get()*/*set()* `ServiceInterface.method`_\ s.

As far as the meta-model is concerned, the fact that a `ServiceInterface.field`_ shall have a concrete value at any time demands the **definition of an initial value** for the `ServiceInterface.field`_. This aspect is clarified by TPS_MANI_03212.

The existence of meta-class `ServiceInterface.field`_ as a first class citizen in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` expresses in addition to the existence of an individual `ServiceInterface.event`_ and individual `ServiceInterface.method`_\ s that the two defined accessor/mutator methods *get()* and *set()* are applied to the **same data object** and that the defined `ServiceInterface.field`_ notifier reports each value change of this data object to subscribers.

In other words, the semantics of meta-class :ref:`Field<ARMetaClass_Field>` is fully determined by the attributes `Field.hasGetter`_, `Field.hasSetter`_, and `Field.hasNotifier`_.

Therefore, a :ref:`Field<ARMetaClass_Field>` where all of these attributes are set to *False* wouldn't have any useful meaning and shall therefore not exist.

.. stake_req:: Existence of attributes Field.hasGetter, Field.hasSetter, and Field.hasNotifier
   :id: STK_CONSTR_1673
   :status: rejected
   :reject_reason: Delegated to STUDIO since this is a constraint
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   .. note:: High priority, Field is implemented and has the mentioned fields.
   
   For any given :ref:`Field<ARMetaClass_Field>`, all of the attributes
   
   - `Field.hasGetter`_
   - `Field.hasSetter`_
   - `Field.hasNotifier`_

   shall exist and at least one of the attributes shall be set to *True*.

Please note that [:need:`STK_CONSTR_1673`] allows that a :ref:`Field<ARMetaClass_Field>` may be defined with a notifier but without the two defined methods *get()* and *set()*. As described above a subscriber to a `ServiceInterface.field`_ notifier will get the current value of the :ref:`Field<ARMetaClass_Field>` immediately after the subscription. This functionality makes a :ref:`Field<ARMetaClass_Field>` without *get()*/*set()* methods useful in some functional cases compared to the usage of an `ServiceInterface.event`_ where the value would only be sent after the event is triggered.


.. _Table__AR_MetaModel_Field:
   
   +-----------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                         | **Field**\ _`ARMetaClass_Field`                                                                                                                                                                                                                                       |
   +===================================+=======================================================================================================================================================================================================================================================================+
   | **Package**                       | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                                                                                                              |
   +-----------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                          | This meta-class represents the ability to define a piece of data that can be accessed with read and/or write semantics. It is also possible to generate a notification if the value of the data changes.                                                              |
   |                                   |                                                                                                                                                                                                                                                                       |
   |                                   | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                           |
   +-----------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                          | ARObject, AtpFeature, AtpPrototype, **AutosarDataPrototype**, :ref:`DataPrototype<ARMetaClass_DataPrototype>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                      |
   +-----------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------+
   | **Attribute**                     | **Type**                                                                                                                                                 | **Mult.** | **Kind** | **Note**                                                                            |
   +-----------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------+
   | hasGetter\ _`Field.hasGetter`     | Boolean                                                                                                                                                  | 1         | attr     | This attribute controls whether read access is foreseen to this field.              |
   |                                   |                                                                                                                                                          |           |          |                                                                                     |
   |                                   |                                                                                                                                                          |           |          | **Tags:**\ atp.Status=draft                                                         |
   +-----------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------+
   | hasNotifier\ _`Field.hasNotifier` | Boolean                                                                                                                                                  | 1         | attr     | This attribute controls whether a notification semantics is foreseen to this field. |
   |                                   |                                                                                                                                                          |           |          |                                                                                     |
   |                                   |                                                                                                                                                          |           |          | **Tags:**\ atp.Status=draft                                                         |
   +-----------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------+
   | hasSetter\ _`Field.hasSetter`     | Boolean                                                                                                                                                  | 1         | attr     | This attribute controls whether write access is foreseen to this field.             |
   |                                   |                                                                                                                                                          |           |          |                                                                                     |
   |                                   |                                                                                                                                                          |           |          | **Tags:**\ atp.Status=draft                                                         |
   +-----------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------+


Method
------

.. stake_req:: Semantics of ServiceInterface.ServiceInterface.method
   :id: STK_TPS_MANI_01035
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   A `ServiceInterface.method`_ represents a function that is executed by and in the scope of a server on request of one or more client(s).
   
   (**RS_MANI_00003**)


.. _Table__AR_MetaModel_ClientServerOperation:
   
   +-----------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                       | **ClientServerOperation**\ _`ARMetaClass_ClientServerOperation`                                                                                                                                                                                                                          |
   +=================================================================+==========================================================================================================================================================================================================================================================================================+
   | **Package**                                                     | M2::AUTOSARTemplates::SWComponentTemplate::PortInterface                                                                                                                                                                                                                                 |
   +-----------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                        | An operation declared within the scope of a client/server interface.                                                                                                                                                                                                                     |
   |                                                                 |                                                                                                                                                                                                                                                                                          |
   |                                                                 | A remote procedure call declared within the scope of the current interface.                                                                                                                                                                                                              |
   +-----------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                        | ARObject, AtpClassifier, AtpFeature, AtpStructureElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                              |
   +-----------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                   | **Type**                                                        | **Mult.** | **Kind** | **Note**                                                                                                                                                                                        |
   +-----------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | argument\ _`ClientServerOperation.argument` (ordered)           | :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>` | \*        | aggr     | An argument of this ClientServerOperation                                                                                                                                                       |
   |                                                                 |                                                                 |           |          |                                                                                                                                                                                                 |
   |                                                                 |                                                                 |           |          | **Stereotypes:** atpVariation                                                                                                                                                                   |
   |                                                                 |                                                                 |           |          |                                                                                                                                                                                                 |
   |                                                                 |                                                                 |           |          | \ **Tags:**\ vh.latestBindingTime=blueprintDerivationTime                                                                                                                                       |
   +-----------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | fireAndForget\ _`ClientServerOperation.fireAndForget`           | Boolean                                                         | 0..1      | attr     | This attribute defines whether this method is a fire&forget method (true) or not (false).                                                                                                       |
   |                                                                 |                                                                 |           |          |                                                                                                                                                                                                 |
   |                                                                 |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                     |
   +-----------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | possibleApError\ _`ClientServerOperation.possibleApError`       | :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`       | \*        | ref      | This reference identifies AdaptivePlatformApplicationErrors as a possible error raised by the enclosing ClientServerOperation.                                                                  |
   |                                                                 |                                                                 |           |          |                                                                                                                                                                                                 |
   |                                                                 |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                     |
   +-----------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | possibleApErrorSet\ _`ClientServerOperation.possibleApErrorSet` | :ref:`ApApplicationErrorSet<ARMetaClass_ApApplicationErrorSet>` | \*        | ref      | This reference represents the ability to refer to an entire group of ApApplicationErrors as one model element instead of having to refer to all the represented ApApplicationErrors separately. |
   |                                                                 |                                                                 |           |          |                                                                                                                                                                                                 |
   |                                                                 |                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                     |
   +-----------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


Fire and Forget Method
^^^^^^^^^^^^^^^^^^^^^^

A so-called \`\`fire & forget'' method represents a special form of a `ServiceInterface.method`_ dedicated to the sole purpose of conveying information from a client to a server.

There is no expectation that the implementation of the `ServiceInterface.method`_ executes any kind of algorithm other than to merely accept the incoming data.

Spun from this angle, the semantics of a \`\`fire & forget'' method is comparable to the semantics of an `ServiceInterface.event`_, only reverse.

In other words, the \`\`fire & forget'' method conveys the data and the occurrence of the data **from a client to a server**. For comparison, the `ServiceInterface.event`_ is used to convey information in combination with the occurrence of the information from **a server to a client**.

The *occurrence* aspect of this statement has the consequence that e.g. the number of \`\`fire & forget'' calls can be counted by the implementation of the server and this meta-information could be taken to convey additional semantics on top of the actual data.

.. stake_req:: Semantics of attribute ServiceInterface.method.ClientServerOperation.fireAndForget
   :id: STK_TPS_MANI_01064
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The activation of the \`\`fire & forget'' semantics of a given `ServiceInterface.method`_ is achieved by setting the value of attribute `ServiceInterface.method`_.\ `ClientServerOperation.fireAndForget`_ to value *true*.
   
   (**RS_MANI_00003**)

.. stake_req:: Semantics of ServiceInterface.ServiceInterface.method with ClientServerOperation.fireAndForget set to true
   :id: STK_TPS_MANI_03118
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   A `ServiceInterface.method`_ with `ClientServerOperation.fireAndForget`_ set to the value *true* represents a void-return-method where the client is not expecting any kind of acknowledge or handshake from the server side.
   
   (**RS_MANI_00003**)

.. stake_req:: ServiceInterface.method with attribute ClientServerOperation.fireAndForget set to true shall not have any inout or out arguments
   :id: STK_CONSTR_3374
   :status: rejected
   :reject_reason: Delegated to STUDIO since this is a constraint.
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: High priority, since this is implemented in COM.
   
   A `ServiceInterface.method`_ that has the value of attribute `ClientServerOperation.fireAndForget`_ set to *true* is not allowed to have any `ClientServerOperation.argument`_\ s with **ArgumentDataPrototype.direction** **ArgumentDirectionEnum.inout** or **ArgumentDirectionEnum.out**.

.. stake_req:: ServiceInterface.method with attribute ClientServerOperation.fireAndForget set to true shall not reference an ApApplicationError
   :id: STK_CONSTR_3375
   :status: rejected
   :reject_reason: Delegated to STUDIO since this is a constraint.
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: High priority, since this is implemented in COM.
   
   A `ServiceInterface.method`_ that has the value of attribute `ClientServerOperation.fireAndForget`_ set to *true* is not allowed to reference
   
   - an :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` in role `ClientServerOperation.possibleApError`_ and/or
   - an :ref:`ApApplicationErrorSet<ARMetaClass_ApApplicationErrorSet>` in the role `ClientServerOperation.possibleApErrorSet`_.

.. stake_req:: Default value for the attribute ClientServerOperation.fireAndForget of meta-class ClientServerOperation
   :id: STK_TPS_MANI_03119
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the attribute `ClientServerOperation.fireAndForget`_ is not defined then it shall be assumed that no \`\`fire & forget'' semantics is intended.
   
   (**RS_MANI_00003**)


Versioning of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s
----------------------------------------------------------------------

Using multiple versions of the same :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` supports an independent life cycle of services and allows to change and enhance :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s without affection of existing consumers. This chapter describes how different versions of the same :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` can be modeled.

A version of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` may be defined for example as :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` with an own **Referrable.shortName** (e.g. Service_Version1, Service_Version2) or as :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` that is located in an own **ARPackage** (e.g. /Version1/Service, /Version2/Service).

It is also allowed to assign a different *namespace* to the different :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` versions to influence the generated code, e.g. to generate com::version1::Service and com::version2::Service.

It is expected that if using different versions of the same :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in one **Executable** then different *namespace*\ s shall be used for each :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` version.

The attributes :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.majorVersion`_ and :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.minorVersion`_ provide the possibility to define version information at the level of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.

.. stake_req:: Semantic versioning of ServiceInterface.ServiceInterface.majorVersion and ServiceInterface.ServiceInterface.minorVersion
   :id: STK_TPS_MANI_03616
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   Service contract versioning rules:
   
   - for backwards-incompatible interface or behavior changes the `ServiceInterface.majorVersion`_ number shall be increased and the `ServiceInterface.minorVersion`_ number shall be set to 0
   - for backwards-compatible interface or behavior changes the `ServiceInterface.majorVersion`_ number shall be unchanged and the `ServiceInterface.minorVersion`_ number shall be increased.

   (**RS_MANI_00064**)

   .. note:: This requirement was fully delegated from SOMEIP to COM. Tested in BT_ServiceVersioning. Also present in COMCLIENT.ecucfgdsl

Note that it is expected that the decision about backwards compatibility is made by the service designer. In other words AUTOSAR does not define formal criteria for the backwards compatibility of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s.

As for the modeling of several versions of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`, the fully qualified **Referrable.shortName**\ s of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s have to be different. The :ref:`ServiceInterfacePedigree<ARMetaClass_ServiceInterfacePedigree>` allows to collect the set of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s which form the collection of different versions of the same *Service*.


.. _Table__AR_MetaModel_ServiceInterfacePedigree:
   
   +----------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                      | **ServiceInterfacePedigree**\ _`ARMetaClass_ServiceInterfacePedigree`                                                                                                                                                                               |
   +================================================================+=====================================================================================================================================================================================================================================================+
   | **Package**                                                    | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                                                                                            |
   +----------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                       | Collection of ServiceInterfaces that belong to the same versioning.                                                                                                                                                                                 |
   |                                                                |                                                                                                                                                                                                                                                     |
   |                                                                | **Tags:**                                                                                                                                                                                                                                           |
   |                                                                |                                                                                                                                                                                                                                                     |
   |                                                                | atp.Status=draft                                                                                                                                                                                                                                    |
   |                                                                |                                                                                                                                                                                                                                                     |
   |                                                                | atp.recommendedPackage=ServiceInterfacePedigrees                                                                                                                                                                                                    |
   +----------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                       | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +----------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------+
   | **Attribute**                                                  | **Type**                                                                                                                                           | **Mult.** | **Kind** | **Note**                                                                |
   +----------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------+
   | serviceInterface\ _`ServiceInterfacePedigree.serviceInterface` | :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`                                                                                              | \*        | ref      | Reference to the ServiceInterfaces which belong to the same versioning. |
   |                                                                |                                                                                                                                                    |           |          |                                                                         |
   |                                                                |                                                                                                                                                    |           |          | **Tags:**\ atp.Status=draft                                             |
   +----------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------+

The other consumers of this service do not need to switch to using the latest version of this :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`, but can continue to use older versions of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` they were designed for and tested with.


Versioning driven by transport layer
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Each transport layer mechanism (e.g. SOME/IP) may define its own compatibility rules. Therefore, for each individual transport layer an own impact assessment on the compatibility needs to be performed whether the changed service interface has an incompatible representation on this transport layer.

The compatibility depends on the features that are used on the transport layer. For example, in SOME/IP a length field that is put in front of a struct allows that during deserialization unknown elements at the end of an extensible data struct are skipped.

An additional option in SOME/IP is the usage of Data IDs in front of optional struct members. With this approach the receiver can skip unknown members of the struct, i.e. where the Data ID is unknown.

Therefore, on the Application Design level, all changes of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s shall be handled carefully since only the used transport layer and the used features on the transport layer decide whether the change is compatible or not.

If one wants to make sure that two **AutosarDataPrototype**\ s inside a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` are compatible then both **AutosarDataPrototype**\ s shall be typed by an identical :ref:`AutosarDataType<ARMetaClass_AutosarDataType>`.

During the :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>` the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` is mapped to a middleware transport layer where the necessary middleware transport layer specific configuration settings are performed, as described in chapter **Service Interface Deployment**.

For example, it is possible to assign the same SOME/IP **SomeipServiceInterfaceDeployment.serviceInterfaceId** to different versions of the same :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`, but a different **SomeipServiceVersion.majorVersion** or **SomeipServiceVersion.minorVersion**.

This approach takes into account that the compatibility of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s is heavily influenced by the used transport binding.

.. _`Example for different versions of the same ServiceInterface`:

.. figure:: img/ServiceInterfaceVersioning.png
   
   Example for different versions of the same :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`
   
Please note that the compatibility rules for SOME/IP are described in **DOC_PRS_2d_SOMEIPProtocol**.


Namespace
---------

The definition of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` has a direct impact on the code of an application on the *AUTOSAR adaptive platform*.

Without going into too much detail at this point, it is necessary to support the definition of a *namespace* in the context of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.

The namespace shall be used to encapsulate source code related to the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` and thus avoid name clashes with the content of other definitions of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s.

In principle, the definition of the namespace around a concrete :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` could be derived from the structure of **ARPackage**\ s in which the definition of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` is contained. However, this approach puts some constraints of the package structure.

The same :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` may be used in different projects that may or may not demand the usage of a specific *different* package structure.

This placement of the same :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in potentially different package hierarchies would lead to the definition of different namespaces, and thus the necessity to create or generate the code representing the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` **plus** the code that uses this definition again and again.

One way to overcome this potential issue is to attach a dedicated namespace definition to the definition of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` itself.

This approach is documented in Figure `Specification of namespaces in PortInterfaces`_.

.. _`Specification of namespaces in PortInterfaces`:

.. figure:: img/AR_MetaModel_DOC_NamespaceAndPortInterface.png
   
   Specification of namespaces in :ref:`PortInterface<ARMetaClass_PortInterface>`\ s
   
.. stake_req:: Semantics of ServiceInterface.PortInterface.namespace
   :id: STK_TPS_MANI_01004
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The aggregation :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `PortInterface.namespace`_ shall be used to define the namespace to be used for the source code that corresponds to the given :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   
   (**RS_MANI_00003**)

.. stake_req:: The definition of the namespace of a ServiceInterface may follow a hierarchical pattern
   :id: STK_TPS_MANI_01005
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The namespace of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` may follow a hierarchical pattern, as supported by many modern programming languages.
   
   The separator between the elements of the hierarchical namespace definition depends on the used programming language and is not explicitly defined in the model.
   
   The model only defines the elements of the hierarchical namespace pattern.
   
   (**RS_MANI_00003**)

.. _`Example for the definition of a namespace for a given \ARMetaClass{ServiceInterface}`:


.. code-block:: 
   
   <SERVICE-INTERFACE>
     <SHORT-NAME>MyServiceInterface</SHORT-NAME>
     <NAMESPACES>
        <SYMBOL-PROPS>
           <SHORT-NAME>first</SHORT-NAME>
           <SYMBOL>com</SYMBOL>
        </SYMBOL-PROPS>
        <SYMBOL-PROPS>
           <SHORT-NAME>second</SHORT-NAME>
            <SYMBOL>myCompany</SYMBOL>
        </SYMBOL-PROPS>
        <SYMBOL-PROPS>
           <SHORT-NAME>third</SHORT-NAME>
           <SYMBOL>software</SYMBOL>
        </SYMBOL-PROPS>
     </NAMESPACES>
   </SERVICE-INTERFACE>
   
   
   Example for the definition of a namespace for a given \ARMetaClass{ServiceInterface}
   
As the consequence of the ability to define a hierarchical namespace, the aggregation :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `PortInterface.namespace`_ is qualified as being *ordered*.

This means that the order of individual elements to the collection of `PortInterface.namespace`_\ s has a semantical relevance.

.. stake_req:: Ordered definition of ServiceInterface.PortInterface.namespace
   :id: STK_TPS_MANI_01006
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   In a hierarchical definition of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `PortInterface.namespace`_ the order of `PortInterface.namespace`_ fragments shall be maintained in the translation of the namespace to source code.
   
   In other words, the first `PortInterface.namespace`_ fragment shall appear first, followed by the second `PortInterface.namespace`_ fragment, and so on.
   
   (**RS_MANI_00003**)


.. _Table__AR_MetaModel_PortInterface:
   
   +-------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                       | **PortInterface**\ _`ARMetaClass_PortInterface` (abstract)                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              |
   +=================================================+=========================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                                     | M2::AUTOSARTemplates::SWComponentTemplate::PortInterface                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                |
   +-------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                        | Abstract base class for an interface that is either provided or required by a port of a software component.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             |
   +-------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                        | **ARElement**, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   +-------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                  | ApplicationInterface, **ClientServerInterface**, DataInterface, **ModeSwitchInterface**, **TriggerInterface**                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           |
   |                                                 |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |
   |                                                 | **AbstractRawDataStreamInterface**, **AbstractSynchronizedTimeBaseInterface**, **ClientServerInterface**, **CryptoInterface**, DataInterface, **DiagnosticPortInterface**, **LogAndTraceInterface**, **ModeSwitchInterface**, **PersistencyInterface**, PlatformHealthManagementInterface, **SecurityEventReportInterface**, :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`, **TriggerInterface**                                                                                                                                                                                                                                                                                                                                                                                                                |
   +-------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                   | **Type**                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      | **Mult.** | **Kind** | **Note**                                                                                                                                                                         |
   +-------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | namespace\ _`PortInterface.namespace` (ordered) | :ref:`SymbolProps<ARMetaClass_SymbolProps>`                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   | \*        | aggr     | This represents the SymbolProps used for the definition of a hierarchical namespace applicable for the generation of code artifacts out of the definition of a ServiceInterface. |
   |                                                 |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               |           |          |                                                                                                                                                                                  |
   |                                                 |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               |           |          | **Stereotypes:** atpSplitable                                                                                                                                                    |
   |                                                 |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               |           |          |                                                                                                                                                                                  |
   |                                                 |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               |           |          | \ **Tags:**                                                                                                                                                                      |
   |                                                 |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               |           |          |                                                                                                                                                                                  |
   |                                                 |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               |           |          | atp.Splitkey=namespace.shortName                                                                                                                                                 |
   |                                                 |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               |           |          |                                                                                                                                                                                  |
   |                                                 |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               |           |          | atp.Status=draft                                                                                                                                                                 |
   +-------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | --                                              | --                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            | --        | --       | --                                                                                                                                                                               |
   +-------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_SymbolProps:
   
   +---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**     | **SymbolProps**\ _`ARMetaClass_SymbolProps`                                                                                                                                                                                                                                                           |
   +===============+=======================================================================================================================================================================================================================================================================================================+
   | **Package**   | M2::AUTOSARTemplates::SWComponentTemplate::Components                                                                                                                                                                                                                                                 |
   +---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**      | This meta-class represents the ability to contribute a part of a namespace.                                                                                                                                                                                                                           |
   |               |                                                                                                                                                                                                                                                                                                       |
   |               | If applied to Classic Platform: This meta-class represents the ability to attach with the symbol attribute a symbolic name that is conform to C language requirements to another meta-class, e.g. AtomicSwComponentType, that is a potential subject to a name clash on the level of RTE source code. |
   |               |                                                                                                                                                                                                                                                                                                       |
   |               | If applied to Adaptive Platform: This meta-class represents the ability to contribute a part of a namespace.                                                                                                                                                                                          |
   +---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**      | ARObject, ImplementationProps, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                                                              |
   +---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute** | **Type**                                                                                                                                                                                                                                                            | **Mult.** | **Kind** | **Note** |
   +---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | --            | --                                                                                                                                                                                                                                                                  | --        | --       | --       |
   +---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+

The Listing `Example for the definition of a namespace for a given \ARMetaClass{ServiceInterface}`_ exemplifies the statement made by [:need:`STK_TPS_MANI_01006`], i.e. the resulting name space in e.g. C++ would look like sketched in Listing `Resulting namespace for the example \ARMetaClass{ServiceInterface}`_.

.. _`Resulting namespace for the example \ARMetaClass{ServiceInterface}`:


.. code-block:: 
   
   namespace com {
       namespace myCompany {
           namespace software {
   
           }
       }
   }
   
   
   Resulting namespace for the example \ARMetaClass{ServiceInterface}
   

Error Handling
--------------

The modeling of error handling on the *AUTOSAR adaptive platform* slightly differs from the approach implemented on the *AUTOSAR classic platform*.

In particular, the formal representation of an error during the execution of a `ServiceInterface.method`_ is done in a global scope, i.e. such a definition can be reused arbitrarily by any :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.

.. stake_req:: Semantics of ApApplicationError
   :id: STK_TPS_MANI_01190
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   Meta-class :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` represents the ability to define the existence of an error during the execution of a `ServiceInterface.method`_ independently of the scope of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` or :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`.
   
   (**RS_MANI_00002**)


.. _Table__AR_MetaModel_ApApplicationError:
   
   +------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                      | **ApApplicationError**\ _`ARMetaClass_ApApplicationError`                                                                                                                                                                                           |
   +================================================+=====================================================================================================================================================================================================================================================+
   | **Package**                                    | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                                                                                            |
   +------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                       | This meta-class represents the ability to formally specify the semantics of an application error on the AUTOSAR adaptive platform                                                                                                                   |
   |                                                |                                                                                                                                                                                                                                                     |
   |                                                | **Tags:**                                                                                                                                                                                                                                           |
   |                                                |                                                                                                                                                                                                                                                     |
   |                                                | atp.Status=draft                                                                                                                                                                                                                                    |
   |                                                |                                                                                                                                                                                                                                                     |
   |                                                | atp.recommendedPackage=ApplicationErrors                                                                                                                                                                                                            |
   +------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                       | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +------------------------------------------------+------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                  | **Type**                                                                                             | **Mult.** | **Kind** | **Note**                                                                                                              |
   +------------------------------------------------+------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | errorCode\ _`ApApplicationError.errorCode`     | Integer                                                                                              | 1         | attr     | This attribute has the ability to specify the error code value within the enclosing AdaptivePlatformApplicationError. |
   |                                                |                                                                                                      |           |          |                                                                                                                       |
   |                                                |                                                                                                      |           |          | **Tags:**\ atp.Status=draft                                                                                           |
   +------------------------------------------------+------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | errorDomain\ _`ApApplicationError.errorDomain` | :ref:`ApApplicationErrorDomain<ARMetaClass_ApApplicationErrorDomain>`                                | 1         | ref      | This reference represents the error domain of the ApApplicationError.                                                 |
   |                                                |                                                                                                      |           |          |                                                                                                                       |
   |                                                |                                                                                                      |           |          | **Tags:**\ atp.Status=draft                                                                                           |
   +------------------------------------------------+------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+

.. stake_req:: Semantics of ApApplicationErrorSet
   :id: STK_TPS_MANI_01198
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   Meta-class :ref:`ApApplicationErrorSet<ARMetaClass_ApApplicationErrorSet>` has the ability to group references to :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` and thus represents a \`\`proxy'' to this group of references towards the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`.
   
   The use case for this modeling ability is that some :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`\ s may have to reference an identical significant number of :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s.
   
   Letting each of the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`\ s repeat the same set of references to :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` is considered unnecessary and therefore the ability to refer to a group instead of individual references is provided as an alternative.
   
   (**RS_MANI_00026**)

The decision whether an :ref:`ApApplicationErrorSet<ARMetaClass_ApApplicationErrorSet>` is defined and referenced from specific :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`\ s has to be done on an individual basis. AUTOSAR just wants to make this business as straightforward as possible.

.. _`Modeling of ApApplicationError on the AUTOSAR adaptive platform`:

.. figure:: img/AR_MetaModel_DOC_AdaptiveApplicationError.png
   
   Modeling of :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` on the *AUTOSAR adaptive platform*
   
Please note that it is also positively possible to mix the usage of :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`.\ `ClientServerOperation.possibleApError`_ and :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`.\ `ClientServerOperation.possibleApErrorSet`_.


.. _Table__AR_MetaModel_ApApplicationErrorSet:
   
   +-----------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                       | **ApApplicationErrorSet**\ _`ARMetaClass_ApApplicationErrorSet`                                                                                                                                                                                     |
   +=================================================================+=====================================================================================================================================================================================================================================================+
   | **Package**                                                     | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                                                                                            |
   +-----------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                        | This meta-class acts as a reference target that represents an entire collection of APApplicationErrors. This takes the burden from ClientServerOperations that reference a larger number of ApApplicationErrors.                                    |
   |                                                                 |                                                                                                                                                                                                                                                     |
   |                                                                 | **Tags:**                                                                                                                                                                                                                                           |
   |                                                                 |                                                                                                                                                                                                                                                     |
   |                                                                 | atp.Status=draft                                                                                                                                                                                                                                    |
   |                                                                 |                                                                                                                                                                                                                                                     |
   |                                                                 | atp.recommendedPackage=ApplicationErrorSets                                                                                                                                                                                                         |
   +-----------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                        | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +-----------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                   | **Type**                                                                                                 | **Mult.** | **Kind** | **Note**                                                                                                          |
   +-----------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------+
   | apApplicationError\ _`ApApplicationErrorSet.apApplicationError` | :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`                                                | \*        | ref      | This reference represents the collection of ApApplicationError represented by the enclosing ApApplicationErrorSet |
   |                                                                 |                                                                                                          |           |          |                                                                                                                   |
   |                                                                 |                                                                                                          |           |          | **Tags:**\ atp.Status=draft                                                                                       |
   +-----------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------+

As :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` is no longer defined within the scope of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`, there is no need to define a mapping between two :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s by means of a dedicated sub-class of ServiceInterfaceElementMapping.

.. stake_req:: Modeling of possible errors
   :id: STK_TPS_MANI_01191
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   A :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` aggregated by a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterface.method`_ shall reference
   
   - one or more :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ (s) in the role `ClientServerOperation.possibleApError`_
   - one or more :ref:`ApApplicationErrorSet<ARMetaClass_ApApplicationErrorSet>`\ (s) in the role `ClientServerOperation.possibleApErrorSet`_

   to formally specify the existence of possible errors raised by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`.
   
   (**RS_MANI_00026**)

.. stake_req:: Semantics of ApApplicationErrorDomain
   :id: STK_TPS_MANI_01192
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   Meta-class :ref:`ApApplicationErrorDomain<ARMetaClass_ApApplicationErrorDomain>` shall be used to define a specific error domain that can potentially be standardized by AUTOSAR.
   
   Therefore, the definition of such an error domain is not defined in the scope of the :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` itself. Instead, an :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` identifies the applicable error domain by means of a reference in the role `ApApplicationError.errorDomain`_.
   
   It is possible to attach the definition of a `ApApplicationErrorDomain.namespace`_ to :ref:`ApApplicationErrorDomain<ARMetaClass_ApApplicationErrorDomain>` because this information is relevant for the language binding.
   
   (**RS_MANI_00026**)

.. stake_req:: Supported value range for attribute ApApplicationErrorDomain.ApApplicationErrorDomain.value
   :id: STK_CONSTR_1627
   :status: rejected
   :reject_reason: Delegated to STUDIO, since this is a constraint.
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: High priority (app error domain is implemented).
   
   The supported value range of attribute :ref:`ApApplicationErrorDomain<ARMetaClass_ApApplicationErrorDomain>`.\ `ApApplicationErrorDomain.value`_ is limited to the interval [0..18446744073709551616].


.. _Table__AR_MetaModel_ApApplicationErrorDomain:
   
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                  | **ApApplicationErrorDomain**\ _`ARMetaClass_ApApplicationErrorDomain`                                                                                                                                                                               |
   +============================================================+=====================================================================================================================================================================================================================================================+
   | **Package**                                                | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                                                                                            |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                   | This meta-class represents the ability to define a global error domain for an ApApplicationError.                                                                                                                                                   |
   |                                                            |                                                                                                                                                                                                                                                     |
   |                                                            | **Tags:**                                                                                                                                                                                                                                           |
   |                                                            |                                                                                                                                                                                                                                                     |
   |                                                            | atp.Status=draft                                                                                                                                                                                                                                    |
   |                                                            |                                                                                                                                                                                                                                                     |
   |                                                            | atp.recommendedPackage=ApplicationErrorDomains                                                                                                                                                                                                      |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                   | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------+
   | **Attribute**                                              | **Type**                                                                                                                                            | **Mult.** | **Kind** | **Note**                                                               |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------+
   | namespace\ _`ApApplicationErrorDomain.namespace` (ordered) | :ref:`SymbolProps<ARMetaClass_SymbolProps>`                                                                                                         | \*        | aggr     | This aggregation defines the namespace of the ApApplicationErrorDomain |
   |                                                            |                                                                                                                                                     |           |          |                                                                        |
   |                                                            |                                                                                                                                                     |           |          | **Tags:**\ atp.Status=draft                                            |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------+
   | value\ _`ApApplicationErrorDomain.value`                   | PositiveUnlimitedInteger                                                                                                                            | 1         | attr     | This attribute identifies the error category.                          |
   |                                                            |                                                                                                                                                     |           |          |                                                                        |
   |                                                            |                                                                                                                                                     |           |          | **Tags:**\ atp.Status=draft                                            |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------+

.. stake_req:: Existence of reference ApApplicationError.ApApplicationError.errorDomain
   :id: STK_CONSTR_1625
   :status: rejected
   :reject_reason: Delegated to STUDIO, since this is a constraint.
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: High priority (app error domain is implemented).
   
   For each :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`, the reference `ApApplicationError.errorDomain`_ shall exist.
   
   In other words, the association of an :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` with a corresponding :ref:`ApApplicationErrorDomain<ARMetaClass_ApApplicationErrorDomain>` is mandatory.

.. stake_req:: Unique ApApplicationError.Referrable.shortName
   :id: STK_CONSTR_1664
   :status: rejected
   :reject_reason: Delegated to STUDIO, since this is a constraint.
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (app error short name is not implemented).
   
   Within the set of all :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s that reference a given :ref:`ApApplicationErrorDomain<ARMetaClass_ApApplicationErrorDomain>` in the role `ApApplicationError.errorDomain`_ the attribute :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ **Referrable.shortName** shall have a unique value.

.. stake_req:: Unique ApApplicationError.ApApplicationError.errorCode
   :id: STK_CONSTR_1665
   :status: rejected
   :reject_reason: Delegated to STUDIO, since this is a constraint.
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: High priority (app error code is implemented).
   
   Within the set of all :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s that reference a given :ref:`ApApplicationErrorDomain<ARMetaClass_ApApplicationErrorDomain>` in the role `ApApplicationError.errorDomain`_ the attribute :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorCode`_ shall have a unique value.

Rationale for the existence of [:need:`STK_CONSTR_1664`] and [:need:`STK_CONSTR_1665`]: the language binding for C++ foresees the usage of attributes :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ **Referrable.shortName** and :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorCode`_ for the creation of an *enum* within the context of the :ref:`ApApplicationErrorDomain<ARMetaClass_ApApplicationErrorDomain>`.

Duplicates in terms of labels of enumerators or values of enumerators lead to compile-time errors.


Service Interface Data Type Mapping
-----------------------------------

An important step in the workflow of implementing software on the *AUTOSAR adaptive platform* is the creation of a code-based representation of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` to make it accessible for the application code.

This creation of a code-based representation is usually automatized and will be executed by a code generator. This code generator needs an input from the model. The main input for this purpose is obviously the definition of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` itself.

However, this is not sufficient. The designer of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` is free to use :ref:`ApplicationDataType<ARMetaClass_ApplicationDataType>`\ s for the specification of the details of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.

It is therefore necessary to provide the definition of an **AbstractImplementationDataType** for each of the used :ref:`ApplicationDataType<ARMetaClass_ApplicationDataType>`. In the meta-model, this correspondence is implemented by means of the meta-class :ref:`DataTypeMappingSet<ARMetaClass_DataTypeMappingSet>`\ \.

However, from the methodological point of view it is considered inappropriate to let :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` directly refer to one or more :ref:`DataTypeMappingSet<ARMetaClass_DataTypeMappingSet>`\ (s).

For clarification, this would mean that the mapping of :ref:`ApplicationDataType<ARMetaClass_ApplicationDataType>` to **AbstractImplementationDataType** becomes an integral part of the definition of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` although the mapping itself does not really contribute to the actual semantics of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.

As a consequence, the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` would have to be updated whenever the mapping between data types changes.

But since the definition of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s are usually considered very stable a frequent update for the mere purpose of acknowledging a change in the data type mapping is not acceptable.

In this concrete case, the described problem can be circumvented by the definition of a mapping class that refers to both a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` and a :ref:`DataTypeMappingSet<ARMetaClass_DataTypeMappingSet>` and therefore create the correspondence without the need to update the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.

Although the prelude into this chapter suggests the existence of a meta-class that maps a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` to one or more :ref:`DataTypeMappingSet<ARMetaClass_DataTypeMappingSet>`\ (s) the actual meta-model is designed with a broader focus.

In the future, there could be further kinds of :ref:`PortInterface<ARMetaClass_PortInterface>`\ s beside the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` that need to fulfill the same use case.

Consequently, the name of the meta-class created for this purpose is :ref:`PortInterfaceToDataTypeMapping<ARMetaClass_PortInterfaceToDataTypeMapping>`.

.. _`Modeling of PortInterfaceToDataTypeMapping`:

.. figure:: img/AR_MetaModel_DOC_PortInterfaceToDatatypeMapping.png
   
   Modeling of :ref:`PortInterfaceToDataTypeMapping<ARMetaClass_PortInterfaceToDataTypeMapping>`
   
.. stake_req:: PortInterfaceToDataTypeMapping is only applicable to ServiceInterface or PersistencyKeyValueStorageInterface
   :id: STK_CONSTR_1507
   :status: rejected
   :reject_reason: Delegated to STUDIO, since this is a constraint.
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (not implemented).
   
   :ref:`PortInterfaceToDataTypeMapping<ARMetaClass_PortInterfaceToDataTypeMapping>`.\ `PortInterfaceToDataTypeMapping.portInterface`_ shall only refer to **either** a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` **or** a **PersistencyKeyValueStorageInterface**.


.. _Table__AR_MetaModel_PortInterfaceToDataTypeMapping:
   
   +--------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                | **PortInterfaceToDataTypeMapping**\ _`ARMetaClass_PortInterfaceToDataTypeMapping`                                                                                                                                                                   |
   +==========================================================================+=====================================================================================================================================================================================================================================================+
   | **Package**                                                              | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                                                                                            |
   +--------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                 | This meta-class represents the ability to associate a PortInterface with a DataTypeMappingSet. This association is needed for the generation of header files in the scope of a single PortInterface.                                                |
   |                                                                          |                                                                                                                                                                                                                                                     |
   |                                                                          | The association is intentionally made outside the scope of the PortInterface itself because the designers of a PortInterface most likely will not want to add details about the level of ImplementationDataType.                                    |
   |                                                                          |                                                                                                                                                                                                                                                     |
   |                                                                          | **Tags:**                                                                                                                                                                                                                                           |
   |                                                                          |                                                                                                                                                                                                                                                     |
   |                                                                          | atp.Status=draft                                                                                                                                                                                                                                    |
   |                                                                          |                                                                                                                                                                                                                                                     |
   |                                                                          | atp.recommendedPackage=PortInterfaceToDataTypeMappings                                                                                                                                                                                              |
   +--------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                 | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +--------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------+
   | **Attribute**                                                            | **Type**                                                                                                                                                | **Mult.** | **Kind** | **Note**                                                           |
   +--------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------+
   | dataTypeMappingSet\ _`PortInterfaceToDataTypeMapping.dataTypeMappingSet` | :ref:`DataTypeMappingSet<ARMetaClass_DataTypeMappingSet>`                                                                                               | 1..\*     | ref      | This represents the reference to the applicable dataTypemappingSet |
   |                                                                          |                                                                                                                                                         |           |          |                                                                    |
   |                                                                          |                                                                                                                                                         |           |          | **Tags:**                                                          |
   |                                                                          |                                                                                                                                                         |           |          |                                                                    |
   |                                                                          |                                                                                                                                                         |           |          | atp.Status=draft                                                   |
   |                                                                          |                                                                                                                                                         |           |          |                                                                    |
   |                                                                          |                                                                                                                                                         |           |          | atp.StatusComment=Reserved for adaptive platform                   |
   +--------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------+
   | portInterface\ _`PortInterfaceToDataTypeMapping.portInterface`           | :ref:`PortInterface<ARMetaClass_PortInterface>`                                                                                                         | 1         | ref      | This represents the reference to the applicable PortInterface      |
   |                                                                          |                                                                                                                                                         |           |          |                                                                    |
   |                                                                          |                                                                                                                                                         |           |          | **Tags:**                                                          |
   |                                                                          |                                                                                                                                                         |           |          |                                                                    |
   |                                                                          |                                                                                                                                                         |           |          | atp.Status=draft                                                   |
   |                                                                          |                                                                                                                                                         |           |          |                                                                    |
   |                                                                          |                                                                                                                                                         |           |          | atp.StatusComment=Reserved for adaptive platform                   |
   +--------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------+


.. _Table__AR_MetaModel_DataTypeMappingSet:
   
   +--------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                    | **DataTypeMappingSet**\ _`ARMetaClass_DataTypeMappingSet`                                                                                                                                                                                                                           |
   +==============================================================+=====================================================================================================================================================================================================================================================================================+
   | **Package**                                                  | M2::AUTOSARTemplates::SWComponentTemplate::Datatype::Datatypes                                                                                                                                                                                                                      |
   +--------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                     | This class represents a list of mappings between ApplicationDataTypes and ImplementationDataTypes. In addition, it can contain mappings between ImplementationDataTypes and ModeDeclarationGroups.                                                                                  |
   |                                                              |                                                                                                                                                                                                                                                                                     |
   |                                                              | **Tags:**\ atp.recommendedPackage=DataTypeMappingSets                                                                                                                                                                                                                               |
   +--------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                     | **ARElement**, ARObject, AtpBlueprint, AtpBlueprintable, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +--------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                | **Type**                                                                                                                                        | **Mult.** | **Kind** | **Note**                                                                                                   |
   +--------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------+
   | dataTypeMap\ _`DataTypeMappingSet.dataTypeMap`               | :ref:`DataTypeMap<ARMetaClass_DataTypeMap>`                                                                                                     | \*        | aggr     | This is one particular association between an ApplicationDataType and its AbstractImplementationDataType.  |
   +--------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------+
   | modeRequestTypeMap\ _`DataTypeMappingSet.modeRequestTypeMap` | ModeRequestTypeMap                                                                                                                              | \*        | aggr     | This is one particular association between an ModeDeclarationGroup and its AbstractImplementationDataType. |
   +--------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_DataTypeMap:
   
   +---------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                     | **DataTypeMap**\ _`ARMetaClass_DataTypeMap`                                                                                                                          |
   +===============================================================+======================================================================================================================================================================+
   | **Package**                                                   | M2::AUTOSARTemplates::SWComponentTemplate::Datatype::Datatypes                                                                                                       |
   +---------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                      | This class represents the relationship between ApplicationDataType and its implementing AbstractImplementationDataType.                                              |
   +---------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                      | ARObject                                                                                                                                                             |
   +---------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------+
   | **Attribute**                                                 | **Type**                                                                          | **Mult.** | **Kind** | **Note**                                                  |
   +---------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------+
   | applicationDataType\ _`DataTypeMap.applicationDataType`       | :ref:`ApplicationDataType<ARMetaClass_ApplicationDataType>`                       | 0..1      | ref      | This is the corresponding ApplicationDataType             |
   +---------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------+
   | implementationDataType\ _`DataTypeMap.implementationDataType` | **AbstractImplementationDataType**                                                | 0..1      | ref      | This is the corresponding AbstractImplementationDataType. |
   +---------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------+
   | --                                                            | --                                                                                | --        | --       | --                                                        |
   +---------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------+


Communication Group pattern
---------------------------

The Communication Group defines a specific pattern of the usage of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in a bi-directional way.

The details can be found in SWS_CommunicationManagement **DOC_SWS_2d_CommunicationManagement**. In order to define a Communication Group several :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ **Identifiable.category** values are defined.

.. stake_req:: Standardized values of ServiceInterface.Identifiable.category
   :id: STK_TPS_MANI_03628
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The AUTOSAR Standard reserves the following values for attribute :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ Identifiable.category:
   
   - *COMMUNICATION_GROUP*\ _`COMMUNICATION_GROUP`
   - *COMMUNICATION_GROUP_SERVER*\ _`COMMUNICATION_GROUP_SERVER`
   - *COMMUNICATION_GROUP_CLIENT*\ _`COMMUNICATION_GROUP_CLIENT`

   It is possible to use a custom, non-standardized value for the attribute :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ **Identifiable.category** but this option comes with the obligation to use a value that is guaranteed to not clash with possible future extensions of the collection of standardized values, e.g. use company name in the **Identifiable.category** value.

The general idea of the Communication Group pattern is that a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` of **Identifiable.category** `COMMUNICATION_GROUP`_ is created to describe the information to be transported (the msg and responseMsg data types). There will not be any instance of this :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` of **Identifiable.category** `COMMUNICATION_GROUP`_ in the system, it is just a design artifact.

Out of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` of **Identifiable.category** `COMMUNICATION_GROUP`_ the two :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s for the server (\ **Identifiable.category** `COMMUNICATION_GROUP_SERVER`_\ ) and the client (\ **Identifiable.category** `COMMUNICATION_GROUP_CLIENT`_\ ) roles are created. The rules how this creation shall be done are defined in SWS_CommunicationManagement **DOC_SWS_2d_CommunicationManagement**.

.. _`Example of Communication Group categories`:

.. figure:: img/CommunicationGroupCategory.png
   
   Example of Communication Group categories
   

Service Interface Mapping
=========================

Please note that, according to [:need:`STK_TPS_MANI_01007`], the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` becomes the single basis for both *VFB*-based and *external* (i.e. using communication networks) communication.

This concept is in stark contrast to the approach on the *AUTOSAR classic platform* where different model elements are used for the *VFB*-level (\ :ref:`PortInterface<ARMetaClass_PortInterface>`\ ) and the network-level (\ **SystemSignal**, **ISignal**, and :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`\ ).

The usage of different model elements optimally supports the existence of different granularity for *VFB*-based vs. network-based communication.

In other words, design of communication on the network level may be subject to different design restrictions, e.g. keep the bus load caused by service discovery manageable by defining coarse-grained communication packages.

Opposed to that, designers on the *VFB* level may want to define interface granularity to achieve maximum reusability.

.. _`Modeling of the ServiceInterfaceMapping`:

.. figure:: img/AR_MetaModel_DOC_ServiceInterfaceMapping.png
   
   Modeling of the :ref:`ServiceInterfaceMapping<ARMetaClass_ServiceInterfaceMapping>`
   
.. stake_req:: Semantics of meta-class ServiceInterfaceMapping
   :id: STK_TPS_MANI_01002
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   In order to sort out a potentially different motivation between the definition of
   
   - :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s explicitly designed for *VFB*-based communication and
   - :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s explicitly designed for network-based communication

   meta-class :ref:`ServiceInterfaceMapping<ARMetaClass_ServiceInterfaceMapping>` is available to map
   
   - (fine-grained) :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s for the *VFB*-communication to
   - (coarse-grained) :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s for network communication.

   (**RS_MANI_00017**)

.. stake_req:: Usage of ServiceInterfaceMapping
   :id: STK_TPS_MANI_01032
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   It is possible to derive a dedicated **AdaptiveApplicationSwComponentType** that implements the mapping functionality. A **SwComponentPrototype** derived from this so-called *facade* software-component would expose **PortPrototype**\ s for each of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s.
   
   Other **SwComponentPrototype**\ s could then \`\`connect'' to the **PortPrototype**\ s typed by :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s referenced in the role `ServiceInterfaceMapping.sourceServiceInterface`_.
   
   This means that the **PortPrototype** typed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` referenced in the role `ServiceInterfaceMapping.compositeServiceInterface`_ is used for external communication.
   
   :ref:`PassThroughSwConnector<ARMetaClass_PassThroughSwConnector>`\ s can be used to describe in the modeled *facade* **CompositionSwComponentType** which \`\`fine-grained'' Ports are combined to a \`\`coarse-grained'' Port that is used for network communication. The mapping of Service Interface elements of the \`\`fine-grained'' Ports to the Service Interface elements of the \`\`course-grained'' Port is described with the :ref:`ServiceInterfaceMapping<ARMetaClass_ServiceInterfaceMapping>` or rather **ServiceInterfaceElementMapping**.
   
   (**RS_MANI_00017**)

Please note that the modeling of a *facade* **SwComponentType** does not make any assumptions about the implementation and about the realization of such a *facade* functionality. The *facade* may be realized by an Adaptive Software Component/Application or it may be realized by a \`\`Network-Daemon''. AUTOSAR does not define any instructions for the implementation of such a functionality and the decision is project specific. The behavioral aspects of such a \`\`facade'' (e.g. when is the coarse-grained ServiceInstance offered) are also project-specific and are not predefined by AUTOSAR.

.. _`Concept of a facade software-component`:

.. figure:: img/FacadeSoftwareComponent.png
   
   Concept of a facade software-component
   
Figure `Concept of a facade software-component`_ summarizes the idea behind the creation of a *facade* software-component. The latter is able to \`\`bundle'' the communication of different **PortPrototype**\ s owned by potentially different **SwComponentType**\ s for external communication.

In other words, elements *event1* owned by *SWC1* and *event2* owned by *SWC1* are combined into one :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` used to type one **PortPrototype** of the *facade* software-component.

From the communication-related outside point-of-view, *SWC3* acts like a facade to the \`\`inner structure'' created by *SWC1* and *SWC2* that is, by way of the existence of *SWC3*, abstracted away.

.. stake_req:: Restriction of sub-class of CompositionSwComponentType.CompositionSwComponentType.connector
   :id: STK_CONSTR_5056
   :status: rejected
   :reject_reason: Delegated to STUDIO, since this is a constraint.
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (not implemented).
   
   In the context of a **CompositionSwComponentType**.\ **CompositionSwComponentType.connector** (transitively) referenced by a **Executable**.\ **Executable.rootSwComponentPrototype**, the only supported sub-class of **SwConnector** is :ref:`PassThroughSwConnector<ARMetaClass_PassThroughSwConnector>`.

.. stake_req:: PassThroughSwConnector and ServiceInterfaceMapping
   :id: STK_CONSTR_5057
   :status: rejected
   :reject_reason: Delegated to STUDIO, since this is a constraint.
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (not implemented).

   If a :ref:`PassThroughSwConnector<ARMetaClass_PassThroughSwConnector>` is defined between two Ports in a **CompositionSwComponentType** either:
   
   - a :ref:`ServiceInterfaceMapping<ARMetaClass_ServiceInterfaceMapping>` between the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s of these two Ports shall be defined and the :ref:`PassThroughSwConnector<ARMetaClass_PassThroughSwConnector>` shall reference the relevant :ref:`ServiceInterfaceMapping<ARMetaClass_ServiceInterfaceMapping>` in the role **SwConnector.mapping** or
   - **ServiceInterfaceElementMapping**\ s for elements of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s of the two Ports shall be defined and the :ref:`PassThroughSwConnector<ARMetaClass_PassThroughSwConnector>` shall reference the relevant **ServiceInterfaceElementMapping**\ s in the role `PassThroughSwConnector.serviceInterfaceElementMapping`_.

.. _`Example for the application of a ServiceInterfaceMapping`:

.. figure:: img/AR_MetaModel_DOC_InterfaceMappingExample.png
   
   Example for the application of a :ref:`ServiceInterfaceMapping<ARMetaClass_ServiceInterfaceMapping>`
   
.. stake_req:: Concept behind ServiceInterfaceMapping
   :id: STK_TPS_MANI_01022
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The concept behind the definition of a :ref:`ServiceInterfaceMapping<ARMetaClass_ServiceInterfaceMapping>` is that **all elements** of the `ServiceInterfaceMapping.sourceServiceInterface`_ are required to have a **counterpart of the same kind** (\ :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.event`_, :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.field`_, or :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.method`_\ ) and with the identical **Referrable.shortName**.
   
   (**RS_MANI_00017**)

The regulation stated in [:need:`STK_TPS_MANI_01022`] is exemplified in Figure `Example for the application of a ServiceInterfaceMapping`_.

Please note that the creation of a :ref:`ServiceInterfaceMapping<ARMetaClass_ServiceInterfaceMapping>` is considered an atomic step, it is unlikely that such a :ref:`ServiceInterfaceMapping<ARMetaClass_ServiceInterfaceMapping>` is partially created and then later finished by a different party.

After all, there are mutually exclusive ways to specify the mapping, and any creator of a partial mapping of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s could not be sure which of the alternatives apply for a specific pairing of one :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` with another without already knowing the other :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` (in which case the mapping can already be completed).

Therefore, there is no need to set the lower multiplicity of the references to :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` to 0.


.. _Table__AR_MetaModel_ServiceInterfaceMapping:
   
   +---------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                       | **ServiceInterfaceMapping**\ _`ARMetaClass_ServiceInterfaceMapping`                                                                                                               |
   +=================================================================================+===================================================================================================================================================================================+
   | **Package**                                                                     | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::ServiceInterfaceMapping                                                                                                |
   +---------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                        | Specifies one ServiceInterfaceMapping that allows to define that a ServiceInterface is composite of several other ServiceInterfaces.                                              |
   |                                                                                 |                                                                                                                                                                                   |
   |                                                                                 | **Tags:**                                                                                                                                                                         |
   |                                                                                 |                                                                                                                                                                                   |
   |                                                                                 | atp.Status=draft                                                                                                                                                                  |
   |                                                                                 |                                                                                                                                                                                   |
   |                                                                                 | atp.recommendedPackage=ServiceInterfaceMappings                                                                                                                                   |
   +---------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                        | ARObject, AtpBlueprint, AtpBlueprintable, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PortInterfaceMapping, :ref:`Referrable<ARMetaClass_Referrable>` |
   +---------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------+
   | **Attribute**                                                                   | **Type**                                                                            | **Mult.** | **Kind** | **Note**                                                             |
   +---------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------+
   | compositeServiceInterface\ _`ServiceInterfaceMapping.compositeServiceInterface` | :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`                               | 1         | ref      | This represents the composite ServiceInterface.                      |
   |                                                                                 |                                                                                     |           |          |                                                                      |
   |                                                                                 |                                                                                     |           |          | **Tags:**\ atp.Status=draft                                          |
   +---------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------+
   | sourceServiceInterface\ _`ServiceInterfaceMapping.sourceServiceInterface`       | :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`                               | 1..\*     | ref      | ServiceInterface that is mapped into the composite ServiceInterface. |
   |                                                                                 |                                                                                     |           |          |                                                                      |
   |                                                                                 |                                                                                     |           |          | **Tags:**\ atp.Status=draft                                          |
   +---------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------+

.. stake_req:: Limitation of the applicability of ServiceInterfaceMapping
   :id: STK_TPS_MANI_01003
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The applicability of the :ref:`ServiceInterfaceMapping<ARMetaClass_ServiceInterfaceMapping>` is limited to cases where the **Referrable.shortName**\ s of the elements of the `ServiceInterfaceMapping.compositeServiceInterface`_ are **unique** in the context of the `ServiceInterfaceMapping.compositeServiceInterface`_.
   
   (**RS_MANI_00017**)

Note that the :ref:`ServiceInterfaceMapping<ARMetaClass_ServiceInterfaceMapping>` is not an up-front association (by means of **SwConnector**\ s) between communication ends in the sense of section `Versioning of ServiceInterfaces`_.

As stated in [:need:`STK_TPS_MANI_01032`], the :ref:`ServiceInterfaceMapping<ARMetaClass_ServiceInterfaceMapping>` allows for the derivation of a facade software-component or a proper configuration of the communication middleware.

The compatibility between the `ServiceInterfaceMapping.sourceServiceInterface`_\ s and the `ServiceInterfaceMapping.compositeServiceInterface`_ is achieved by an adequate transformation implemented in the facade software-component or the configuration of the middleware.

Thus, connecting :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s (or parts of them) via :ref:`ServiceInterfaceMapping<ARMetaClass_ServiceInterfaceMapping>`\ s is not constrained by any compatibility rules apart from the ones stated in [:need:`STK_TPS_MANI_01022`].

.. _`Overview of the modeling of the ServiceInterfaceMapping and ServiceInterfaceElementMapping`:

.. figure:: img/AR_MetaModel_DOC_ServiceInterfaceMappingOverview.png
   
   Overview of the modeling of the :ref:`ServiceInterfaceMapping<ARMetaClass_ServiceInterfaceMapping>` and ServiceInterfaceElementMapping
   

.. _Table__AR_MetaModel_PassThroughSwConnector:
   
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                | **PassThroughSwConnector**\ _`ARMetaClass_PassThroughSwConnector`                                                                                                                                                                                                                                                                                   |
   +==========================================================================================+=====================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                                              | M2::AUTOSARTemplates::SWComponentTemplate::Composition                                                                                                                                                                                                                                                                                              |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                 | This kind of SwConnector can be used inside a CompositionSwComponentType to connect two delegation PortPrototypes.                                                                                                                                                                                                                                  |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                 | ARObject, AtpClassifier, AtpFeature, AtpStructureElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`, **SwConnector**                                                                                                                                                        |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                            | **Type**                                                                          | **Mult.** | **Kind** | **Note**                                                                                                                                                                                                                                 |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | providedOuterPort\ _`PassThroughSwConnector.providedOuterPort`                           | **AbstractProvidedPortPrototype**                                                 | 0..1      | ref      | This represents the provided outer delegation PortPrototype of the PassThroughSwConnector.                                                                                                                                               |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | requiredOuterPort\ _`PassThroughSwConnector.requiredOuterPort`                           | **AbstractRequiredPortPrototype**                                                 | 0..1      | ref      | This represents the required outer delegation PortPrototype of the PassThroughSwConnector.                                                                                                                                               |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | serviceInterfaceElementMapping\ _`PassThroughSwConnector.serviceInterfaceElementMapping` | **ServiceInterfaceElementMapping**                                                | \*        | ref      | Reference to a ServiceInterfaceElementMapping specifying the mapping of unequal named ServiceInterface elements of the two different ServiceInterfaces typing the two PortPrototypes which are referenced by the PassThroughSwConnector. |
   |                                                                                          |                                                                                   |           |          |                                                                                                                                                                                                                                          |
   |                                                                                          |                                                                                   |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                              |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


Serialization Properties
========================

In Adaptive AUTOSAR, the serialization code is generated out of the service description and is compiled and executed in the application context.

The meta-class :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` defines the serialization for a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` element and provides the necessary serialization settings with the **TransformationProps** element.

The existence of a :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` demands the existence of serialization code that is linked with the application component object file to an application binary.

The serialization of SOME/IP is based on the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` specification. If an **AutosarDataPrototype** that is used within a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` is composite like a structure, union or array then SOME/IP supports the configuration of length fields that will be put in front of the serialized data.

AUTOSAR supports the configuration of such serialization settings on two different levels:

- Modeling on :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` element level that is valid for all available occurrences of a :ref:`DataPrototype<ARMetaClass_DataPrototype>` in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` element. This case is described in detail in chapter `Default Values for Serialization Properties`_.
- Fine granular modeling on the level of :ref:`DataPrototype<ARMetaClass_DataPrototype>`\ s described in this chapter. This case is described in detail in chapter `Individual Definition of Serialization Properties`_.


Default Values for Serialization Properties
-------------------------------------------

.. stake_req:: SOME/IP serialization
   :id: STK_TPS_MANI_03101
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` meta-class that is referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_ provides the ability to define a SOME/IP serialization settings for :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` elements that are referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.event`_, `TransformationPropsToServiceInterfaceElementMapping.trigger`_, `TransformationPropsToServiceInterfaceElementMapping.method`_ or `TransformationPropsToServiceInterfaceElementMapping.field`_.
   
   (**RS_MANI_00008**, **RS_MANI_00025**)

.. stake_req:: TransformationPropsToServiceInterfaceElementMapping is restricted to one single ServiceInterface
   :id: STK_CONSTR_3395
   :status: rejected
   :reject_reason: Delegated to STUDIO since this is a constraint
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: High priority, implemented in SOMEIP.
   
   All :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` elements that are referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.event`_, `TransformationPropsToServiceInterfaceElementMapping.trigger`_, `TransformationPropsToServiceInterfaceElementMapping.method`_ or `TransformationPropsToServiceInterfaceElementMapping.field`_ shall be aggregated by the same :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterface.event`_, `ServiceInterface.trigger`_, `ServiceInterface.method`_ or `ServiceInterface.field`_.

.. stake_req:: ApSomeipTransformationProps for TransformationPropsToServiceInterfaceElementMapping.triggers
   :id: STK_TPS_MANI_03288
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` are assigned to a `TransformationPropsToServiceInterfaceElementMapping.trigger`_ then only the attribute `ApSomeipTransformationProps.sessionHandling`_ is relevant for the SOME/IP transformation. All other attributes of the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` are irrelevant for `TransformationPropsToServiceInterfaceElementMapping.trigger`_\ s and will be ignored by the SOME/IP transformation.
   
   (**RS_MANI_00008**, **RS_MANI_00025**)

.. stake_req:: Default size for all array and map length fields
   :id: STK_TPS_MANI_03103
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The attribute `ApSomeipTransformationProps.sizeOfArrayLengthField`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` referenced by :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_ defines the size of a length field generated by SOME/IP in front of all available variable size arrays (vectors), fixed size arrays and associative_maps defined in :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` elements that are referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.event`_, `TransformationPropsToServiceInterfaceElementMapping.method`_ or `TransformationPropsToServiceInterfaceElementMapping.field`_.
   
   (**RS_MANI_00008**, **RS_MANI_00025**)

.. _`Association of serialization properties with a ServiceInterface`:

.. figure:: img/AR_MetaModel_DOC_TransformationPropsToServiceInterfaceElementMapping.png
   
   Association of serialization properties with a ServiceInterface
   
.. stake_req:: Default size for all structure length fields
   :id: STK_TPS_MANI_03104
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The attribute `ApSomeipTransformationProps.sizeOfStructLengthField`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` referenced by :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_ defines the size of a length field generated by SOME/IP in front of all available structures defined in :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` elements that are referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.event`_, `TransformationPropsToServiceInterfaceElementMapping.method`_ or `TransformationPropsToServiceInterfaceElementMapping.field`_.
   
   (**RS_MANI_00008**, **RS_MANI_00025**)

.. stake_req:: Default size for all string length fields
   :id: STK_TPS_MANI_03117
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   
   The attribute `ApSomeipTransformationProps.sizeOfStringLengthField`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` referenced by :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_ defines the size of a length field generated by SOME/IP in front of all available strings defined in :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` elements that are referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.event`_, `TransformationPropsToServiceInterfaceElementMapping.method`_ or `TransformationPropsToServiceInterfaceElementMapping.field`_.
   
   (**RS_MANI_00008**, **RS_MANI_00025**)

.. stake_req:: Default size for all union length fields
   :id: STK_TPS_MANI_03105
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   
   The attribute `ApSomeipTransformationProps.sizeOfUnionLengthField`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` referenced by :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_ defines the size of a length field generated by SOME/IP in front of all available unions defined in :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` elements that are referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.event`_, `TransformationPropsToServiceInterfaceElementMapping.method`_ or `TransformationPropsToServiceInterfaceElementMapping.field`_.
   
   (**RS_MANI_00008**, **RS_MANI_00025**)

.. stake_req:: Default size for all union type selector fields
   :id: STK_TPS_MANI_03106
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The attribute `ApSomeipTransformationProps.sizeOfUnionTypeSelectorField`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` referenced by :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_ defines the size of a type field generated by SOME/IP in front of all available unions defined in :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` elements that are referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.event`_, `TransformationPropsToServiceInterfaceElementMapping.method`_ or `TransformationPropsToServiceInterfaceElementMapping.field`_.
   
   (**RS_MANI_00008**, **RS_MANI_00025**)

.. stake_req:: Default alignment for all dynamic DataPrototypes
   :id: STK_TPS_MANI_03107
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The attribute `ApSomeipTransformationProps.alignment`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` referenced by :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_ defines the padding for alignment purposes that will be added by SOME/IP after the serialized data of all variable data length data elements defined in :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` elements that are referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.event`_, `TransformationPropsToServiceInterfaceElementMapping.method`_ or `TransformationPropsToServiceInterfaceElementMapping.field`_.
   
   (**RS_MANI_00008**, **RS_MANI_00025**)

.. stake_req:: Default Byte Order for all DataPrototypes
   :id: STK_TPS_MANI_03108
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The attribute `ApSomeipTransformationProps.byteOrder`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` referenced by :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_ defines the Byte Order in the serialized data stream resulting from :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` elements that are referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.event`_, `TransformationPropsToServiceInterfaceElementMapping.method`_ or `TransformationPropsToServiceInterfaceElementMapping.field`_.
   
   (**RS_MANI_00008**, **RS_MANI_00025**)

.. stake_req:: Existence of attribute TransformationPropsToServiceInterfaceElementMapping.TransformationPropsToServiceInterfaceElementMapping.transformationProps.ApSomeipTransformationProps.sessionHandling
   :id: STK_CONSTR_1614
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (session handling is not supported at the moment)
   
   The attribute :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.sessionHandling`_ shall only exist if the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` that refers to the respective :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` in the role `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_ does **not** refer to a :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` in the role `TransformationPropsToServiceInterfaceElementMapping.method`_.

.. stake_req:: Default encoding for all DataPrototypes typed by CppImplementationDataType of Identifiable.category STRING
   :id: STK_TPS_MANI_01210
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The attribute `ApSomeipTransformationProps.stringEncoding`_ of a :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` referenced by :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_ defines the string encoding in the serialized data stream resulting from :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` elements that are referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.event`_, `TransformationPropsToServiceInterfaceElementMapping.method`_ or `TransformationPropsToServiceInterfaceElementMapping.field`_.
   
   (**RS_MANI_00008**, **RS_MANI_00025**)

.. stake_req:: Existence of attribute ApSomeipTransformationProps.ApSomeipTransformationProps.stringEncoding
   :id: STK_CONSTR_1675
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (string encoding is not supported at the moment)
   
   The attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.stringEncoding`_ shall only exist for a `TransformationPropsToServiceInterfaceElementMapping.event`_, `TransformationPropsToServiceInterfaceElementMapping.method`_ or `TransformationPropsToServiceInterfaceElementMapping.field`_ (referenced by the same :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`\ ) that consists of or contains a :ref:`DataPrototype<ARMetaClass_DataPrototype>` typed by a :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` of Identifiable.category **STRING**.

Please note that more details about :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` can be found in chapter `Individual Definition of Serialization Properties`_.

.. stake_req:: Allowed values for attribute ApSomeipTransformationProps.ApSomeipTransformationProps.stringEncoding
   :id: STK_CONSTR_1678
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (string encoding is not supported at the moment)
   
   Imposed by technical restrictions in the definition of the SOME/IP message format **DOC_PRS_2d_SOMEIPProtocol**, only two possible values of attribute :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.stringEncoding`_ are allowed:
   
   - *UTF-8*\ _`UTF-8`: UCS Transformation Format 8
   - *UTF-16*\ _`UTF-16`: Character encoding for Unicode *code points* based on 16 bit *code units* **DOC_ISO_2d_10646**


.. _Table__AR_MetaModel_ApSomeipTransformationProps:
   
   +---------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                               | **ApSomeipTransformationProps**\ _`ARMetaClass_ApSomeipTransformationProps`                                                                                                                                                                                                                                                                                                                                            |
   +=========================================================================================================+========================================================================================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                                                             | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::SerializationProperties                                                                                                                                                                                                                                                                                                                                     |
   +---------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                                | SOME/IP serialization properties.                                                                                                                                                                                                                                                                                                                                                                                      |
   |                                                                                                         |                                                                                                                                                                                                                                                                                                                                                                                                                        |
   |                                                                                                         | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                                                                                                                                            |
   +---------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                                | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`, **TransformationProps**                                                                                                                                                                                                                                                                   |
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                                           | **Type**                                                                                      | **Mult.** | **Kind** | **Note**                                                                                                                                                                                                                                                                                        |
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | alignment\ _`ApSomeipTransformationProps.alignment`                                                     | PositiveInteger                                                                               | 0..1      | attr     | Defines the padding for alignment purposes that will be added by the SOME/IP transformer after the serialized data of the variable data length data element. The alignment shall be specified in Bits.                                                                                          |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                     |
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | byteOrder\ _`ApSomeipTransformationProps.byteOrder`                                                     | ByteOrderEnum                                                                                 | 0..1      | attr     | Specifies the byte order of data in the serialized data stream.                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                     |
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | implementsLegacyStringSerialization\ _`ApSomeipTransformationProps.implementsLegacyStringSerialization` | Boolean                                                                                       | 0..1      | attr     | This attribute indicates that Strings in the SOME/IP message shall NOT be serialized according to the SOME/IP specification for Strings.                                                                                                                                                        |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | If this attribute is set to true, BOM and null-termination shall NOT be added in the serialization for Strings in the payload.                                                                                                                                                                  |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | If this attribute is set to false (or not set) BOM and null-termination shall be added in the serialization for Strings in the payload according to the SOME/IP specification for Strings.                                                                                                      |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | NOTE! This attribute is not future safe, and will be removed in an upcoming AUTOSAR release!                                                                                                                                                                                                    |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                     |
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | isDynamicLengthFieldSize\ _`ApSomeipTransformationProps.isDynamicLengthFieldSize`                       | Boolean                                                                                       | 0..1      | attr     | This attribute represents the ability to control the setting of the wire type for TLV encoding.                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | If the attribute is set to True then wire type 5-7 shall be used.                                                                                                                                                                                                                               |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | If the attribute does not exist or is set to False then wire type 4 shall be used.                                                                                                                                                                                                              |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                     |
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | sessionHandling\ _`ApSomeipTransformationProps.sessionHandling`                                         | :ref:`SOMEIPTransformerSessionHandlingEnum<ARMetaClass_SOMEIPTransformerSessionHandlingEnum>` | 0..1      | attr     | Defines whether the SOME/IP transformer shall use session handling for Sender/Receiver communication.                                                                                                                                                                                           |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                     |
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | sizeOfArrayLengthField\ _`ApSomeipTransformationProps.sizeOfArrayLengthField`                           | PositiveInteger                                                                               | 0..1      | attr     | Configures the SOME/IP serialization for the referenced dataPrototype in case of a variable size Array (Vector), fixed-size Array or an Associative_Map. It describes the size of the length field (in Bytes) that will be put in front of the Array or Associative_Map in the SOME/IP message. |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                     |
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | sizeOfStringLengthField\ _`ApSomeipTransformationProps.sizeOfStringLengthField`                         | PositiveInteger                                                                               | 0..1      | attr     | Configures the SOME/IP serialization for the referenced dataPrototype in case of a String. It describes the size of the length field (in Bytes) that will be put in front of the String in the SOME/IP message.                                                                                 |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                     |
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | sizeOfStructLengthField\ _`ApSomeipTransformationProps.sizeOfStructLengthField`                         | PositiveInteger                                                                               | 0..1      | attr     | Configures the SOME/IP serialization for the referenced dataPrototype in case of an Struct. It describes the size of the length field (in Bytes) that will be put in front of the Struct in the SOME/IP message.                                                                                |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                     |
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | sizeOfUnionLengthField\ _`ApSomeipTransformationProps.sizeOfUnionLengthField`                           | PositiveInteger                                                                               | 0..1      | attr     | Configures the SOME/IP serialization for the referenced dataPrototype in case of a Union. It describes the size of the length field (in Bytes) that will be put in front of the Union in the SOME/IP message.                                                                                   |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                     |
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | sizeOfUnionTypeSelectorField\ _`ApSomeipTransformationProps.sizeOfUnionTypeSelectorField`               | PositiveInteger                                                                               | 0..1      | attr     | Configures the SOME/IP serialization for the referenced dataPrototype in case of a Union. It describes the size of the type selector field (in Bytes) that will be put in front of the Union in the SOME/IP message.                                                                            |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                     |
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | stringEncoding\ _`ApSomeipTransformationProps.stringEncoding`                                           | BaseTypeEncodingString                                                                        | 0..1      | attr     | Configures the encoding for SOME/IP serialization for the referenced dataPrototype in case of an String.                                                                                                                                                                                        |
   |                                                                                                         |                                                                                               |           |          |                                                                                                                                                                                                                                                                                                 |
   |                                                                                                         |                                                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                     |
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

.. stake_req:: UserDefined serialization
   :id: STK_TPS_MANI_03102
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The :ref:`UserDefinedTransformationProps<ARMetaClass_UserDefinedTransformationProps>` meta-class that is referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_ provides the ability to define a User defined serialization for :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` elements that are referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` in the role `TransformationPropsToServiceInterfaceElementMapping.event`_, `TransformationPropsToServiceInterfaceElementMapping.method`_ or `TransformationPropsToServiceInterfaceElementMapping.field`_.
   
   (**RS_MANI_00014**, **RS_MANI_00025**)

Please note that :ref:`UserDefinedTransformationProps<ARMetaClass_UserDefinedTransformationProps>` is derived from meta-class :ref:`Identifiable<ARMetaClass_Identifiable>` and therefore has the ability to describe special data (\ **AdminData.sdg**\ ) by which it is possible to define custom structural extensions of an AUTOSAR model in a generic way. For more information about special data please refer to **DOC_TPS_2d_GenericStructureTemplate**.


.. _Table__AR_MetaModel_TransformationPropsToServiceInterfaceElementMapping:
   
   +-------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                       | **TransformationPropsToServiceInterfaceElementMapping**\ _`ARMetaClass_TransformationPropsToServiceInterfaceElementMapping`                                                                                                                         |
   +=================================================================================================+=====================================================================================================================================================================================================================================================+
   | **Package**                                                                                     | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::ApplicationStructure                                                                                                                                                                     |
   +-------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                        | This meta-class represents the ability to associate a ServiceInterface element with TransformationProps. The referenced elements of the Service Interface will be serialized according to the settings defined in the TransformationProps.          |
   |                                                                                                 |                                                                                                                                                                                                                                                     |
   |                                                                                                 | **Tags:**                                                                                                                                                                                                                                           |
   |                                                                                                 |                                                                                                                                                                                                                                                     |
   |                                                                                                 | atp.Status=draft                                                                                                                                                                                                                                    |
   |                                                                                                 |                                                                                                                                                                                                                                                     |
   |                                                                                                 | atp.recommendedPackage=TransformationPropsToServiceInterfaceElementMappings                                                                                                                                                                         |
   +-------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                        | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +-------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                                   | **Type**                                                                                       | **Mult.** | **Kind** | **Note**                                                                                                                    |
   +-------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------+
   | event\ _`TransformationPropsToServiceInterfaceElementMapping.event`                             | :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>`                                | \*        | ref      | This represents the reference to one or several events of one ServiceInterface.                                             |
   |                                                                                                 |                                                                                                |           |          |                                                                                                                             |
   |                                                                                                 |                                                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                 |
   +-------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------+
   | field\ _`TransformationPropsToServiceInterfaceElementMapping.field`                             | :ref:`Field<ARMetaClass_Field>`                                                                | \*        | ref      | This represents the reference to one or several fields of one ServiceInterface.                                             |
   |                                                                                                 |                                                                                                |           |          |                                                                                                                             |
   |                                                                                                 |                                                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                 |
   +-------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------+
   | method\ _`TransformationPropsToServiceInterfaceElementMapping.method`                           | :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`                                | \*        | ref      | This represents the reference to one or several methods of one ServiceInterface.                                            |
   |                                                                                                 |                                                                                                |           |          |                                                                                                                             |
   |                                                                                                 |                                                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                 |
   +-------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------+
   | tlvDataIdDefinition\ _`TransformationPropsToServiceInterfaceElementMapping.tlvDataIdDefinition` | :ref:`TlvDataIdDefinitionSet<ARMetaClass_TlvDataIdDefinitionSet>`                              | \*        | ref      | This reference identifies the TlvDataIdDefinitions relevant for the enclosing TransformationPropsToServiceInterfaceMapping. |
   |                                                                                                 |                                                                                                |           |          |                                                                                                                             |
   |                                                                                                 |                                                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                 |
   +-------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------+
   | transformationProps\ _`TransformationPropsToServiceInterfaceElementMapping.transformationProps` | **TransformationProps**                                                                        | 0..1      | ref      | This represents the reference to the applicable Serialization properties.                                                   |
   |                                                                                                 |                                                                                                |           |          |                                                                                                                             |
   |                                                                                                 |                                                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                 |
   +-------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------+
   | trigger\ _`TransformationPropsToServiceInterfaceElementMapping.trigger`                         | :ref:`Trigger<ARMetaClass_Trigger>`                                                            | \*        | ref      | This represents the reference to one or several triggers of one ServiceInterface.                                           |
   |                                                                                                 |                                                                                                |           |          |                                                                                                                             |
   |                                                                                                 |                                                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                 |
   +-------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_UserDefinedTransformationProps:
   
   +---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**     | **UserDefinedTransformationProps**\ _`ARMetaClass_UserDefinedTransformationProps`                                                                                                        |
   +===============+==========================================================================================================================================================================================+
   | **Package**   | M2::AUTOSARTemplates::SystemTemplate::Transformer                                                                                                                                        |
   +---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**      | The class UserDefinedTransformationProps specifies specific configuration properties of a user defined serializer.                                                                       |
   +---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**      | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`, **TransformationProps**                                     |
   +---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute** | **Type**                                                                                                                                               | **Mult.** | **Kind** | **Note** |
   +---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | --            | --                                                                                                                                                     | --        | --       | --       |
   +---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+


Individual Definition of Serialization Properties
-------------------------------------------------

.. stake_req:: TransformationProps on the level of DataPrototypes overwrites TransformationProps settings on the level of a ServiceInterface
   :id: STK_TPS_MANI_03109
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The fine granular modeling of **TransformationProps** on the level of :ref:`DataPrototype<ARMetaClass_DataPrototype>`\ s overwrites the **TransformationProps** settings defined on the level of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` described with the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.
   
   (**RS_MANI_00025**)

.. stake_req:: Selective definition of serialization settings
   :id: STK_CONSTR_3361
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (serialization is not supported in SOMEIP at the moment, for events, fields and methods)
   
   If a :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>` is defined for a composite :ref:`DataPrototype<ARMetaClass_DataPrototype>` of an element of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` (\ `ServiceInterface.method`_, `ServiceInterface.field`_, `ServiceInterface.event`_\ ) and if the reference `SomeipDataPrototypeTransformationProps.someipTransformationProps`_ exists then :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>` that define the reference `SomeipDataPrototypeTransformationProps.someipTransformationProps`_ shall be defined for all other composite :ref:`DataPrototype<ARMetaClass_DataPrototype>`\ s of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` element as well.

.. _`Overview about SOME/IP Serialization Properties`:

.. figure:: img/AR_Metamodel_DOC_SomeipTransformationProps.png
   
   Overview about SOME/IP Serialization Properties
   

.. _Table__AR_MetaModel_TransformationPropsSet:
   
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                          | **TransformationPropsSet**\ _`ARMetaClass_TransformationPropsSet`                                                                                                                                                                                   |
   +====================================================================+=====================================================================================================================================================================================================================================================+
   | **Package**                                                        | M2::AUTOSARTemplates::SystemTemplate::Transformer                                                                                                                                                                                                   |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                           | Collection of TransformationProps.                                                                                                                                                                                                                  |
   |                                                                    |                                                                                                                                                                                                                                                     |
   |                                                                    | **Tags:**\ atp.recommendedPackage=TransformationPropsSets                                                                                                                                                                                           |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                           | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------+
   | **Attribute**                                                      | **Type**                                                                                                                                                                    | **Mult.** | **Kind** | **Note**                                       |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------+
   | transformationProps\ _`TransformationPropsSet.transformationProps` | **TransformationProps**                                                                                                                                                     | \*        | aggr     | Transformer specific configuration properties. |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------+


.. _Table__AR_MetaModel_SOMEIPTransformerSessionHandlingEnum:
   
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+
   | **Enumeration**                                                                          | **SOMEIPTransformerSessionHandlingEnum**\ _`ARMetaClass_SOMEIPTransformerSessionHandlingEnum` |
   +==========================================================================================+===============================================================================================+
   | **Package**                                                                              | M2::AUTOSARTemplates::SystemTemplate::Transformer                                             |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+
   | **Note**                                                                                 | Enables or disable session handling for SOME/IP transformer                                   |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+
   | **Literal**                                                                              | **Description**                                                                               |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+
   | sessionHandlingActive\ _`SOMEIPTransformerSessionHandlingEnum.sessionHandlingActive`     | The SOME/IP Transformer shall use session handling                                            |
   |                                                                                          |                                                                                               |
   |                                                                                          | **Tags:**\ atp.EnumerationLiteralIndex=0                                                      |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+
   | sessionHandlingInactive\ _`SOMEIPTransformerSessionHandlingEnum.sessionHandlingInactive` | The SOME/IP Transformer doesn't use session handling                                          |
   |                                                                                          |                                                                                               |
   |                                                                                          | **Tags:**\ atp.EnumerationLiteralIndex=1                                                      |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------+

.. stake_req:: Size of a length field for a chosen array or map
   :id: STK_TPS_MANI_03070
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The attribute `ApSomeipTransformationProps.sizeOfArrayLengthField`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` defines the size of a length field generated by SOME/IP in front of a variable size array (vector), fixed size array or associative_map for which the :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>` is defined, i.e. the variable size array (vector), fixed size array or associative_map that is referenced within the aggregated **DataPrototypeInServiceInterfaceRef**.
   
   (**RS_MANI_00008**, **RS_MANI_00024**)

.. stake_req:: Restriction in usage of ApSomeipTransformationProps.ApSomeipTransformationProps.sizeOfArrayLengthField
   :id: STK_CONSTR_3353
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: High priority (sizeOfArrayLengthField implemented)
   
   The value of the attribute `ApSomeipTransformationProps.sizeOfArrayLengthField`_ shall be either 0, 1, 2 or 4.

.. stake_req:: ApSomeipTransformationProps.ApSomeipTransformationProps.sizeOfArrayLengthField that equals 0
   :id: STK_CONSTR_3447
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: High priority (sizeOfArrayLengthField implemented)
   
   The `ApSomeipTransformationProps.sizeOfArrayLengthField`_ value of 0 is only allowed to be used if a fixed size array for which the :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>` is defined is referenced within the aggregated **DataPrototypeInServiceInterfaceRef**.

The setting of `ApSomeipTransformationProps.sizeOfArrayLengthField`_ for fixed size arrays supports a backward compatible extension of such arrays with additional array elements.

.. stake_req:: Size of a length field for a chosen structure
   :id: STK_TPS_MANI_03071
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The attribute `ApSomeipTransformationProps.sizeOfStructLengthField`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` defines the size of a length field generated by SOME/IP in front of a structure for which the :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>` is defined, i.e. the structure that is referenced within the aggregated **DataPrototypeInServiceInterfaceRef**.
   
   (**RS_MANI_00008**, **RS_MANI_00024**)

.. stake_req:: Restriction in usage of ApSomeipTransformationProps.ApSomeipTransformationProps.sizeOfStructLengthField
   :id: STK_CONSTR_3354
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: High priority (sizeOfStructLengthField implemented)
   
   The value of the attribute `ApSomeipTransformationProps.sizeOfStructLengthField`_ shall be either 0, 1, 2 or 4.

.. stake_req:: Size of a length field for a chosen string
   :id: STK_TPS_MANI_03116
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The attribute `ApSomeipTransformationProps.sizeOfStringLengthField`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` defines the size of a length field generated by SOME/IP in front of a String for which the :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>` is defined, i.e. the String that is referenced within the aggregated **DataPrototypeInServiceInterfaceRef**.
   
   (**RS_MANI_00008**, **RS_MANI_00024**)

.. stake_req:: Restriction in usage of ApSomeipTransformationProps.ApSomeipTransformationProps.sizeOfStringLengthField
   :id: STK_CONSTR_3372
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: High priority (sizeOfStringLengthField implemented)
   
   The value of the attribute `ApSomeipTransformationProps.sizeOfStringLengthField`_ shall be either 0, 1, 2 or 4.

.. stake_req:: On-the-wire encoding for a chosen string
   :id: STK_TPS_MANI_03217
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The attribute `ApSomeipTransformationProps.stringEncoding`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` defines the on-the-wire encoding of a String for which the :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>` is defined, i.e. the String that is referenced within the aggregated **DataPrototypeInServiceInterfaceRef**.
   
   (**RS_MANI_00008**, **RS_MANI_00024**)

.. stake_req:: Size of a length field for a chosen union
   :id: STK_TPS_MANI_03072
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The attribute `ApSomeipTransformationProps.sizeOfUnionLengthField`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` defines the size of a length field generated by SOME/IP in front of a union for which the :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>` is defined, i.e. the union that is referenced within the aggregated **DataPrototypeInServiceInterfaceRef**.
   
   (**RS_MANI_00008**, **RS_MANI_00024**)

.. stake_req:: Restriction in usage of ApSomeipTransformationProps.ApSomeipTransformationProps.sizeOfUnionLengthField
   :id: STK_CONSTR_3355
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: High priority (sizeOfUnionLengthField implemented)
   
   The value of the attribute `ApSomeipTransformationProps.sizeOfUnionLengthField`_ shall be either 0, 1, 2 or 4.

.. stake_req:: Alignment of a dynamic DataPrototype
   :id: STK_TPS_MANI_03073
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The attribute `ApSomeipTransformationProps.alignment`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` defines the padding for alignment purposes that will be added by SOME/IP after the serialized data of the variable data length data element for which the :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>` is defined, i.e. the variable data length DataPrototype that is referenced within the aggregated **DataPrototypeInServiceInterfaceRef**.
   
   (**RS_MANI_00008**, **RS_MANI_00024**)

.. stake_req:: Restriction in usage of ApSomeipTransformationProps.ApSomeipTransformationProps.alignment
   :id: STK_CONSTR_3356
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (not implemented)
   
   The value of the attribute `ApSomeipTransformationProps.alignment`_ shall be either 8, 16, 32, 64, 128, or 256.

.. stake_req:: Size of a type selector field for a chosen union
   :id: STK_TPS_MANI_03074
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The attribute `ApSomeipTransformationProps.sizeOfUnionTypeSelectorField`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` defines the size of a type selector field generated by SOME/IP in front of a union for which the :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>` is defined, i.e. the union that is referenced within the aggregated **DataPrototypeInServiceInterfaceRef**.
   
   (**RS_MANI_00008**, **RS_MANI_00024**)

.. stake_req:: Restriction in usage of ApSomeipTransformationProps.ApSomeipTransformationProps.sizeOfUnionTypeSelectorField
   :id: STK_CONSTR_3357
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: High priority (sizeOfUnionTypeSelectorField implemented)
   
   The value of the attribute `ApSomeipTransformationProps.sizeOfUnionTypeSelectorField`_ shall be either 1, 2 or 4.

.. stake_req:: Usage of ApSomeipTransformationProps.ApSomeipTransformationProps.sessionHandling
   :id: STK_TPS_MANI_03235
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The `ApSomeipTransformationProps.sessionHandling`_ attribute defined in an :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` that is referenced by :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>` is not relevant for the :ref:`DataPrototype<ARMetaClass_DataPrototype>`\ s that are referenced in the :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.
   
   (**RS_MANI_00008**, **RS_MANI_00024**)

.. stake_req:: Usage of ApSomeipTransformationProps.ApSomeipTransformationProps.byteOrder
   :id: STK_TPS_MANI_03278
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The `ApSomeipTransformationProps.byteOrder`_ attribute defined in an :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` that is referenced by :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>` shall be ignored for the `SomeipDataPrototypeTransformationProps.dataPrototype`_\ s for which the :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>` apply.
   
   (**RS_MANI_00008**, **RS_MANI_00024**)

The `ApSomeipTransformationProps.byteOrder`_ attribute defines the byte order of the complete payload in the SOME/IP message and therefore the configuration via :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` is the only valid option to define the byte order for a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` element. Please note that according to SOME/IP, the header is encoded in network byte order (Big Endian).

The `ApSomeipTransformationProps.sessionHandling`_ attribute is used for the activation/deactivation of the SessionHandling for Events/Notifiers and therefore the usage via :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` is the only valid configuration option.


.. _Table__AR_MetaModel_SomeipDataPrototypeTransformationProps:
   
   +------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                      | **SomeipDataPrototypeTransformationProps**\ _`ARMetaClass_SomeipDataPrototypeTransformationProps`                                                                                                                                                                                                                                                                                                                                                                                                                                            |
   +================================================================================================+==============================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                                                    | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::SerializationProperties                                                                                                                                                                                                                                                                                                                                                                                                                                                           |
   +------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                       | This meta-class represents the ability to define data transformation props specifically for a SOME/IP serialization for a given DataPrototype.                                                                                                                                                                                                                                                                                                                                                                                               |
   |                                                                                                |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              |
   |                                                                                                | **Tags:**                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    |
   |                                                                                                |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              |
   |                                                                                                | atp.Status=draft                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             |
   |                                                                                                |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              |
   |                                                                                                | atp.recommendedPackage=SomeipDataPrototypeTransformationPropss                                                                                                                                                                                                                                                                                                                                                                                                                                                                               |
   +------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                       | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                                                                                                                                                                                       |
   +------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                                  | **Type**                                                                                  | **Mult.** | **Kind** | **Note**                                                                                                                                                                                                                                                                                                                                                                                                                  |
   +------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | dataPrototype\ _`SomeipDataPrototypeTransformationProps.dataPrototype`                         | **DataPrototypeInServiceInterfaceRef**                                                    | \*        | aggr     | Collection of DataPrototypes for which the settings in SomeipDataPrototypeTransformationProps are valid. For reuse reasons the SomeipDataPrototypeTransformationProps is able to aggregate several DataPrototypes.                                                                                                                                                                                                        |
   |                                                                                                |                                                                                           |           |          |                                                                                                                                                                                                                                                                                                                                                                                                                           |
   |                                                                                                |                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                                                                                                                                               |
   +------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | networkRepresentation\ _`SomeipDataPrototypeTransformationProps.networkRepresentation`         | :ref:`SwDataDefProps<ARMetaClass_SwDataDefProps>`                                         | 0..1      | aggr     | Optional specification of the actual network representation for the referenced primitive DataPrototype. If a network representation is provided then the baseType available in the SwDataDefProps shall be used as input for the serialization/deserialization. If the networkRepresentation is not provided then the baseType of the AbstractImplementationDataType shall be used for the serialization/deserialization. |
   |                                                                                                |                                                                                           |           |          |                                                                                                                                                                                                                                                                                                                                                                                                                           |
   |                                                                                                |                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                                                                                                                                               |
   +------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | someipTransformationProps\ _`SomeipDataPrototypeTransformationProps.someipTransformationProps` | :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`               | 0..1      | ref      | This reference represents the ability to define data transformation props specifically for a SOME/IP serialization.                                                                                                                                                                                                                                                                                                       |
   |                                                                                                |                                                                                           |           |          |                                                                                                                                                                                                                                                                                                                                                                                                                           |
   |                                                                                                |                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                                                                                                                                               |
   +------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

The modeling of the reference to a :ref:`DataPrototype<ARMetaClass_DataPrototype>` in the context of a :ref:`PortInterface<ARMetaClass_PortInterface>` that is typed by an :ref:`ApplicationDataType<ARMetaClass_ApplicationDataType>` or by a :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` is depicted in Figure **SomeipServiceInstanceToMachineMapping** with TP and IP configuration.

.. stake_req:: AutosarDataPrototype is the target of the DataPrototypeInServiceInterfaceRef
   :id: STK_TPS_MANI_01136
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the target of an **DataPrototypeInServiceInterfaceRef** is an **AutosarDataPrototype** the role **DataPrototypeInServiceInterfaceRef**.\ **DataPrototypeInServiceInterfaceRef.dataPrototype** shall be used to describe the reference **independently** of whether the **AutosarDataPrototype** is typed by an :ref:`ApplicationDataType<ARMetaClass_ApplicationDataType>` or a :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` and even **independently** of whether the :ref:`AutosarDataType<ARMetaClass_AutosarDataType>` of the **AutosarDataPrototype** represents a composite data type.
   
   (**RS_MANI_00008**, **RS_MANI_00024**)

.. stake_req:: Applicable use cases for DataPrototypeInServiceInterfaceRef
   :id: STK_TPS_MANI_01137
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   Table `table_3a_UsageOfDataPrototypeInServiceInterfaceRef`_ contains a comprehensive list of use cases for the usage of **DataPrototypeInServiceInterfaceRef**.
   
   (**RS_MANI_00008**, **RS_MANI_00024**)


.. _table_3a_UsageOfDataPrototypeInServiceInterfaceRef:
   
   +------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------+
   | **Use case**                                                                                                                                                                                               | **Role**                                                     |
   +============================================================================================================================================================================================================+==============================================================+
   | **AutosarDataPrototype** typed by an :ref:`ApplicationDataType<ARMetaClass_ApplicationDataType>`                                                                                                           | **DataPrototypeInServiceInterfaceRef.dataPrototype**         |
   +------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------+
   | :ref:`DataPrototype<ARMetaClass_DataPrototype>` in **AutosarDataPrototype** typed by an ApplicationCompositeDataType                                                                                       | **DataPrototypeInServiceInterfaceRef.dataPrototype**         |
   +------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------+
   | **AutosarDataPrototype** typed by a :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>`                                                                                                | **DataPrototypeInServiceInterfaceRef.dataPrototype**         |
   +------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------+
   | :ref:`DataPrototype<ARMetaClass_DataPrototype>` in **AutosarDataPrototype** typed by a :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>`                                             | **DataPrototypeInServiceInterfaceRef.elementInImplDatatype** |
   +------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------+

From a careful observation of Table `table_3a_UsageOfDataPrototypeInServiceInterfaceRef`_ it should be clear that there is no valid use case to simultaneously use the two roles **DataPrototypeInServiceInterfaceRef.dataPrototype** and **DataPrototypeInServiceInterfaceRef.elementInImplDatatype** in the context of the same **DataPrototypeInServiceInterfaceRef**.

.. stake_req:: Existence of DataPrototypeInServiceInterfaceRef.DataPrototypeInServiceInterfaceRef.dataPrototype vs. DataPrototypeInServiceInterfaceRef.DataPrototypeInServiceInterfaceRef.elementInImplDatatype
   :id: STK_CONSTR_1551
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: High priority (DataPrototypeInServiceInterfaceRef implemented)
   
   For every given **DataPrototypeInServiceInterfaceRef**, either the aggregation **DataPrototypeInServiceInterfaceRef**.\ **DataPrototypeInServiceInterfaceRef.dataPrototype** or **DataPrototypeInServiceInterfaceRef**.\ **DataPrototypeInServiceInterfaceRef.elementInImplDatatype** shall exist.

The usage of the :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.networkRepresentation`_ is explained in more detail in the System Template **DOC_TPS_2d_SystemTemplate** in [TPS_SYST_02136] and [TPS_SYST_02137].


Assignment of TLV properties
----------------------------


Assignment of TLV Data IDs
^^^^^^^^^^^^^^^^^^^^^^^^^^

.. stake_req:: Assignment of TLV data ids
   :id: STK_TPS_MANI_01097
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The assignment of TLV data ids is done in the context of the specification of :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`, namely by means of the attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.tlvDataIdDefinition`_.\ `TlvDataIdDefinition.id`_.
   
   (**RS_MANI_00030**)

.. _`Modeling of the TLV data id`:

.. figure:: img/AR_MetaModel_DOC_TlvDataIdDefinition.png
   
   Modeling of the TLV data id
   
This approach takes benefit from the fact that the :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>` is able to create references to relevant model elements.

The assignment of the TLV data id is therefore done by creating such a reference and assigning a TLV data id to it by means of the attribute :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`.\ `TlvDataIdDefinition.id`_.

Please note that the assignment of TLV data ids is compulsory for an entire data structure that has at least one optional member. In a nutshell, this conclusion (that is also backed by [PRS_SOMEIP_00230], see **DOC_PRS_2d_SOMEIPProtocol**\ ) is the motivation for the existence of [:need:`STK_CONSTR_1594`], and [:need:`STK_CONSTR_1595`].

Please note further that the assignment of TLV data ids is not restricted to data structures with optional members. There is also a use case to support sending the elements of a specific data structure in arbitrary order even if none of the elements is considered optional.

.. stake_req:: Reference from TransformationPropsToServiceInterfaceElementMapping to TlvDataIdDefinitionSet
   :id: STK_TPS_MANI_01270
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The reference from :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` to :ref:`TlvDataIdDefinitionSet<ARMetaClass_TlvDataIdDefinitionSet>` means that it is in the hand of the creator of a model to decide whether a global scope should be assumed or whether the definition needs to be customized for a specific case.
   
   (**RS_MANI_00030**)


.. _Table__AR_MetaModel_TlvDataIdDefinitionSet:
   
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                          | **TlvDataIdDefinitionSet**\ _`ARMetaClass_TlvDataIdDefinitionSet`                                                                                                                                                                                   |
   +====================================================================+=====================================================================================================================================================================================================================================================+
   | **Package**                                                        | M2::AUTOSARTemplates::SystemTemplate::Transformer                                                                                                                                                                                                   |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                           | This meta-class acts as a container of TlvDataIdDefinitions to be used in a given context                                                                                                                                                           |
   |                                                                    |                                                                                                                                                                                                                                                     |
   |                                                                    | **Tags:**\ atp.recommendedPackage=TlvDataDefinitionSets                                                                                                                                                                                             |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                           | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +--------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                      | **Type**                                                                                                      | **Mult.** | **Kind** | **Note**                                                                                                     |
   +--------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | tlvDataIdDefinition\ _`TlvDataIdDefinitionSet.tlvDataIdDefinition` | :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`                                                   | \*        | aggr     | This aggregation represents the collection of TlVDataTidDefinitions aggregated by the TlvDataIdDefinitionSet |
   |                                                                    |                                                                                                               |           |          |                                                                                                              |
   |                                                                    |                                                                                                               |           |          | **Stereotypes:** atpSplitable                                                                                |
   |                                                                    |                                                                                                               |           |          |                                                                                                              |
   |                                                                    |                                                                                                               |           |          | \ **Tags:**\ atp.Splitkey=tlvDataIdDefinition.id                                                             |
   +--------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+

.. stake_req:: Consistent assignment of TLV data ids to ApplicationRecordDataType
   :id: STK_CONSTR_1594
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (TLV not implemented)
   
   For every :ref:`ApplicationRecordDataType<ARMetaClass_ApplicationRecordDataType>` where direct members set the attribute :ref:`ApplicationRecordElement<ARMetaClass_ApplicationRecordElement>`.\ **ApplicationRecordElement.isOptional** to the value *True* references to **all direct members** of this :ref:`ApplicationRecordDataType<ARMetaClass_ApplicationRecordDataType>` shall be created on the basis of the definition of :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`.

.. stake_req:: Consistent assignment of TLV data ids to CppImplementationDataType or CppImplementationDataTypeElement
   :id: STK_CONSTR_1595
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (TLV not implemented)
   
   For every :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` of **Identifiable.category** **STRUCTURE** where direct members set the attribute :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>`.\ **CppImplementationDataTypeElement.isOptional** to the value *True* references to **all direct members** of this :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` shall be created on the basis of the definition of :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`.

The definition of a :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>` that refers to an eligible model element is not limited to scenarios where optional elements are defined. It is also possible to define :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>` for arbitrary methods or data structures.

A typical use case could be to prepare the argument list or sub-elements for future extensions. However, if one argument or sub-element is referenced then it is necessary to define references from :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`\ s to all other arguments or sub-elements as well.

.. stake_req:: Completeness of the existence of a set of TlvDataIdDefinition.TlvDataIdDefinition.tlvArguments
   :id: STK_CONSTR_1593
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (TLV not implemented)
   
   If the reference :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`.\ `TlvDataIdDefinition.tlvArgument`_ exists for one `ClientServerOperation.argument`_ of a given :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` then further :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`.\ `TlvDataIdDefinition.tlvArgument`_ shall exist **for all** `ClientServerOperation.argument`_\ s of the given :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` and all affected :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>` shall be aggregated by the same :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.

Although it would be possible to apply an optimization in the definition of the TLV configuration such that the TLV configuration could be defined direction-specific, AUTOSAR defines that such a mixed TLV configuration shall not be used.

.. stake_req:: Completeness of the existence of a set of TlvDataIdDefinition.TlvDataIdDefinition.tlvRecordElements
   :id: STK_CONSTR_1603
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (TLV not implemented)
   
   If the reference :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`.\ `TlvDataIdDefinition.tlvRecordElement`_ exists for one **ApplicationRecordDataType.element** of a given :ref:`ApplicationRecordDataType<ARMetaClass_ApplicationRecordDataType>` then further :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`.\ `TlvDataIdDefinition.tlvRecordElement`_ shall exist **for all** **ApplicationRecordDataType.element**\ s of the given :ref:`ApplicationRecordDataType<ARMetaClass_ApplicationRecordDataType>` and all affected :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>` shall be aggregated by the same :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.

.. stake_req:: Completeness of the existence of a set of TlvDataIdDefinition.TlvDataIdDefinition.tlvImplementationDataTypeElements
   :id: STK_CONSTR_1604
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (TLV not implemented)
   
   If the reference :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`.\ `TlvDataIdDefinition.tlvImplementationDataTypeElement`_ exists for one **CppImplementationDataType.subElement** of a given :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` or :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>` then further :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`.\ `TlvDataIdDefinition.tlvImplementationDataTypeElement`_ shall exist **for all** **CppImplementationDataType.subElement**\ s of the given :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` or :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>` and all affected :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>` shall be aggregated by the same :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.


.. _Table__AR_MetaModel_TlvDataIdDefinition:
   
   +-------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                 | **TlvDataIdDefinition**\ _`ARMetaClass_TlvDataIdDefinition`                                                                                                                                                                            |
   +===========================================================================================+========================================================================================================================================================================================================================================+
   | **Package**                                                                               | M2::AUTOSARTemplates::SystemTemplate::Transformer                                                                                                                                                                                      |
   +-------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                  | This meta-class represents the ability to define the tlvDataId.                                                                                                                                                                        |
   +-------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                  | ARObject                                                                                                                                                                                                                               |
   +-------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                             | **Type**                                                                                        | **Mult.** | **Kind** | **Note**                                                                                                      |
   +-------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------+
   | id\ _`TlvDataIdDefinition.id`                                                             | PositiveInteger                                                                                 | 1         | attr     | This attribute represents the definition of the value of the TlvDataId                                        |
   |                                                                                           |                                                                                                 |           |          |                                                                                                               |
   |                                                                                           |                                                                                                 |           |          | **Stereotypes:** atpIdentityContributor                                                                       |
   +-------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------+
   | tlvArgument\ _`TlvDataIdDefinition.tlvArgument`                                           | :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>`                                 | 0..1      | ref      | This reference assigns a tlvDataId to a given argument of a ClientServerOperation.                            |
   +-------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------+
   | tlvImplementationDataTypeElement\ _`TlvDataIdDefinition.tlvImplementationDataTypeElement` | :ref:`AbstractImplementationDataTypeElement<ARMetaClass_AbstractImplementationDataTypeElement>` | 0..1      | ref      | This reference associates the definition of a TLV data id with a given AbstractImplementationDataTypeElement. |
   +-------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------+
   | tlvRecordElement\ _`TlvDataIdDefinition.tlvRecordElement`                                 | :ref:`ApplicationRecordElement<ARMetaClass_ApplicationRecordElement>`                           | 0..1      | ref      | This reference associates the definition of a TLV data id with a given ApplicationRecordElement.              |
   +-------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------+

The definition of a :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`.\ `TlvDataIdDefinition.id`_ has the purpose to provide means to unambiguously identify the argument or sub-element. For this purpose, the value of the `TlvDataIdDefinition.id`_ needs to be unique in the respective context.

.. stake_req:: Scope of the uniqueness of the value of TlvDataIdDefinition.TlvDataIdDefinition.id for references to ArgumentDataPrototype
   :id: STK_CONSTR_1596
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (TLV not implemented)
   
   For all :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>` that are referencing :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>`\ s of a given :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` in the role `TlvDataIdDefinition.tlvArgument`_, the attribute :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`.\ `TlvDataIdDefinition.id`_ **shall exist** **and have a unique value per communication direction**, i.e. in the context of the collection of all
   
   - `ClientServerOperation.argument`_\ s where attribute **ArgumentDataPrototype.direction** is set to either **ArgumentDirectionEnum.in** or **ArgumentDirectionEnum.inout**
   - `ClientServerOperation.argument`_\ s where attribute **ArgumentDataPrototype.direction** is set to either **ArgumentDirectionEnum.out** or **ArgumentDirectionEnum.inout**
   - `ClientServerOperation.argument`_\ s where attribute **ArgumentDataPrototype.direction** is set to **ArgumentDirectionEnum.inout** (if the `ServiceInterface.method`_ **only** has `ClientServerOperation.argument`_\ s where attribute **ArgumentDataPrototype.direction** is set to **ArgumentDirectionEnum.inout**\ )

   of the respective enclosing :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`.

Rationale for the existence of [:need:`STK_CONSTR_1596`]: `ClientServerOperation.argument`_\ s where attribute **ArgumentDataPrototype.direction** is set to either **ArgumentDirectionEnum.in** or **ArgumentDirectionEnum.inout** are never sent in the same SOME/IP message as `ClientServerOperation.argument`_\ s where attribute **ArgumentDataPrototype.direction** is set to either **ArgumentDirectionEnum.out** or **ArgumentDirectionEnum.inout**.

.. stake_req:: Scope of the uniqueness of the value of TlvDataIdDefinition.TlvDataIdDefinition.id for references to ApplicationRecordElement
   :id: STK_CONSTR_1597
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (TLV not implemented)
   
   For all :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>` that are referencing :ref:`ApplicationRecordElement<ARMetaClass_ApplicationRecordElement>`\ s of a given :ref:`ApplicationDataType<ARMetaClass_ApplicationDataType>` in the role `TlvDataIdDefinition.tlvRecordElement`_ the attribute :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`.\ `TlvDataIdDefinition.id`_ **shall exist** **and have a unique value** in the context of respective enclosing :ref:`ApplicationRecordDataType<ARMetaClass_ApplicationRecordDataType>`.

.. stake_req:: Scope of the uniqueness of the value of TlvDataIdDefinition.TlvDataIdDefinition.id for references to CppImplementationDataTypeElement
   :id: STK_CONSTR_1598
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (TLV not implemented)
   
   For all :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>` that are referencing :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>`\ s of a given :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>`/:ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>` in the role `TlvDataIdDefinition.tlvImplementationDataTypeElement`_ the attribute :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`.\ `TlvDataIdDefinition.id`_ **shall exist** **and have a unique value** in the context of respective enclosing :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` or :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>`.

Obviously, it is necessary to avoid ambiguity with respect to the definition of TLV data ids. Each model element that can be assigned such an id shall only be assigned one id.

.. stake_req:: TlvDataIdDefinition referencing ArgumentDataPrototype
   :id: STK_CONSTR_1599
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (TLV not implemented)
   
   Each :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>` shall be referenced **at most once** in the role `TlvDataIdDefinition.tlvArgument`_ in the context of the same :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.

.. stake_req:: TlvDataIdDefinition referencing ApplicationRecordElement
   :id: STK_CONSTR_1600
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (TLV not implemented)
   
   Each :ref:`ApplicationRecordElement<ARMetaClass_ApplicationRecordElement>` shall be referenced **at most once** in the role `TlvDataIdDefinition.tlvRecordElement`_ in the context of the same :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.

.. stake_req:: TlvDataIdDefinition referencing CppImplementationDataTypeElement
   :id: STK_CONSTR_1601
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (TLV not implemented)
   
   Each :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>` shall be referenced **at most once** in the role `TlvDataIdDefinition.tlvImplementationDataTypeElement`_ in the context of the same :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.

.. stake_req:: Existence of references TlvDataIdDefinition.TlvDataIdDefinition.tlvArgument, TlvDataIdDefinition.TlvDataIdDefinition.tlvRecordElement, and TlvDataIdDefinition.TlvDataIdDefinition.tlvImplementationDataTypeElement
   :id: STK_CONSTR_1748
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (TLV not implemented)
   
   For each :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`, only one out of the following references shall exist:
   
   - reference to an :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>` in the role `TlvDataIdDefinition.tlvArgument`_
   - reference to an :ref:`ApplicationRecordElement<ARMetaClass_ApplicationRecordElement>` in the role `TlvDataIdDefinition.tlvRecordElement`_
   - reference to an :ref:`AbstractImplementationDataTypeElement<ARMetaClass_AbstractImplementationDataTypeElement>` in the role `TlvDataIdDefinition.tlvImplementationDataTypeElement`_.


.. _Table__AR_MetaModel_AbstractImplementationDataTypeElement:
   
   +----------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**      | **AbstractImplementationDataTypeElement**\ _`ARMetaClass_AbstractImplementationDataTypeElement` (abstract)                                                                                        |
   +================+===================================================================================================================================================================================================+
   | **Package**    | M2::AUTOSARTemplates::CommonStructure::ImplementationDataTypes                                                                                                                                    |
   +----------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**       | This meta-class represents the ability to act as an abstract base class for specific derived meta-classes that support the modeling of ImplementationDataTypes for a particular language binding. |
   +----------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**       | ARObject, AtpClassifier, AtpFeature, AtpStructureElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                       |
   +----------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses** | **ImplementationDataTypeElement**                                                                                                                                                                 |
   |                |                                                                                                                                                                                                   |
   |                | :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>`, **ImplementationDataTypeElement**                                                                          |
   +----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute**  | **Type**                                                                                                                                                        | **Mult.** | **Kind** | **Note** |
   +----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | --             | --                                                                                                                                                              | --        | --       | --       |
   +----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+

.. stake_req:: Definition of static length field sizes in case of TLV usage
   :id: STK_CONSTR_1628
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (TLV not implemented)
   
   If the aggregation `TransformationPropsToServiceInterfaceElementMapping.tlvDataIdDefinition`_ exists for a given :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` then attributes
   
   - `ApSomeipTransformationProps.sizeOfArrayLengthField`_,
   - `ApSomeipTransformationProps.sizeOfStringLengthField`_,
   - `ApSomeipTransformationProps.sizeOfStructLengthField`_, and
   - `ApSomeipTransformationProps.sizeOfUnionLengthField`_

   shall have a value greater than 0.

Rationale for the existence of [:need:`STK_CONSTR_1628`]: The TLV serialization requires the usage of length fields:

- If `wire type`_ 4 is used (for more details, please refer to [:need:`STK_TPS_MANI_01186`]) then the length field size shall be statically configured.
- If `wire type`_\ s 5-7 are used (see [:need:`STK_TPS_MANI_01186`]) then the static configuration of the length field size shall also be present since not all length fields are preceded by a tag, e.g. structures contained in an array or the top-level structure contained in a SOME/IP event.

Without demanding the existence of length fields in such a case the result of a serialization could be ambiguous, i.e. make it impossible for the de-serializer to figure out the data layout.

.. stake_req:: Identical sizes of length fields in case of TLV usage
   :id: STK_CONSTR_1629
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (TLV not implemented)
   
   If the aggregation `TransformationPropsToServiceInterfaceElementMapping.tlvDataIdDefinition`_ exists for a given :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` then attributes
   
   - `ApSomeipTransformationProps.sizeOfArrayLengthField`_,
   - `ApSomeipTransformationProps.sizeOfStringLengthField`_,
   - `ApSomeipTransformationProps.sizeOfStructLengthField`_, and
   - `ApSomeipTransformationProps.sizeOfUnionLengthField`_

   shall have an identical value.

Rationale for the existence of [:need:`STK_CONSTR_1629`]: if `wire type`_ 4 is used (for more details, please refer to [:need:`STK_TPS_MANI_01186`]) and if the receiver encounters a member of a structure or an `ClientServerOperation.argument`_ with an unknown tag the de-serializer cannot determine the actual data type of the member of the structure or `ClientServerOperation.argument`_.

.. stake_req:: No definition of length field sizes on DataPrototype level in case of TLV usage
   :id: STK_CONSTR_1630
   :status: rejected
   :reject_reason: Delegated to STUDIO
   :safety_level: QM
   :securityrelevant: false
   :tags: DELEGATED

   .. note:: Low priority (TLV not implemented)
   
   If the reference in the role `TransformationPropsToServiceInterfaceElementMapping.tlvDataIdDefinition`_ exists for a given :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` then attributes
   
   - `ApSomeipTransformationProps.sizeOfArrayLengthField`_,
   - `ApSomeipTransformationProps.sizeOfStringLengthField`_,
   - `ApSomeipTransformationProps.sizeOfStructLengthField`_, and
   - `ApSomeipTransformationProps.sizeOfUnionLengthField`_

   shall not be individually defined on the level of a :ref:`DataPrototype<ARMetaClass_DataPrototype>` (i.e. by means of the reference :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_\ ) but only on the level of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` (i.e. by means of the reference :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_\ ).

Rationale for the existence of [:need:`STK_CONSTR_1630`]: if `wire type`_ 4 is used (for more details, please refer to [:need:`STK_TPS_MANI_01186`]) and if the receiver encounters a member or argument with an unknown tag the de-serializer needs to know the size of the length field.

The most reliable way to achieve this is to demand the definition of the size of the length field on the level of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.


Assignment of Wire Type Selection
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The TLV encoding supports the definition of a so-called `wire type`_ that controls how the information about the length of length fields shall be interpreted.

The meaning of specific settings of the `wire type`_ is defined in **DOC_PRS_2d_SOMEIPProtocol**.

.. stake_req:: Definition of the applicable wire type
   :id: STK_TPS_MANI_01186
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   Attribute :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.isDynamicLengthFieldSize`_ shall be used to define the applicable *wire type*\ _`wire type`.
   
   If the value of attribute :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.isDynamicLengthFieldSize`_ is set to *True* then `wire type`_ 5-7 shall be used.
   
   If the value of attribute :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.isDynamicLengthFieldSize`_ does not exist or is set to *False* then `wire type`_ 4 shall be used.
   
   (**RS_MANI_00030**)


Grant Design
============

The definition of intents (for example: **ClientComSpec**.\ **ClientComSpec.clientIntent**\ ) as described in chapter **Client ComSpec** is used to express the intention of the software designer to use (or refrain from using) specific APIs in the application software.

The definition of intents represents one aspect of the identity and Access Management (IAM). Another aspect of the IAM configuration is the definition of the actual permissions granted by the platform software.

The modeling of such grants is done on two levels:

- the definition of :ref:`GrantDesign<ARMetaClass_GrantDesign>` allows for the pre-specification of grants already on the design level. The modeling of :ref:`GrantDesign<ARMetaClass_GrantDesign>` is described in this chapter.
- the definition of **Grant** allows for the actual and final specification of grants from the perspective of the platform software. The modeling of Grant is described in chapter IAM configuration.

.. _`Modeling of grant designs for service discovery`:

.. figure:: img/AR_MetaModel_DOC_ComGrantDesignSD.png
   
   Modeling of grant designs for service discovery
   

.. _Table__AR_MetaModel_GrantDesign:
   
   +---------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                   | **GrantDesign**\ _`ARMetaClass_GrantDesign` (abstract)                                                                                                                                                                                                                       |
   +=============================================+==============================================================================================================================================================================================================================================================================+
   | **Package**                                 | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::GrantDesign                                                                                                                                                                                                       |
   +---------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                    | This meta-class serves as an abstract base class for the description of grants on design level.                                                                                                                                                                              |
   |                                             |                                                                                                                                                                                                                                                                              |
   |                                             | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                  |
   +---------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                    | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                       |
   +---------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                              |                                                                                                                                                                                                                                                                              |
   |                                             |                                                                                                                                                                                                                                                                              |
   |                                             | :ref:`ComFindServiceGrantDesign<ARMetaClass_ComFindServiceGrantDesign>`, **ComGrantDesign**, :ref:`ComOfferServiceGrantDesign<ARMetaClass_ComOfferServiceGrantDesign>`, :ref:`RawDataStreamGrantDesign<ARMetaClass_RawDataStreamGrantDesign>`                                |
   +---------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------+
   | **Attribute**                               | **Type**                                                                                                                                           | **Mult.** | **Kind** | **Note**                                                                                         |
   +---------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------+
   | processDesign\ _`GrantDesign.processDesign` | **ProcessDesign**                                                                                                                                  | 0..1      | ref      | This reference identifies the corresponding ProcessDesign that gives context to the GrantDesing. |
   |                                             |                                                                                                                                                    |           |          |                                                                                                  |
   |                                             |                                                                                                                                                    |           |          | **Tags:**\ atp.Status=draft                                                                      |
   +---------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------+

Abstract meta-class :ref:`GrantDesign<ARMetaClass_GrantDesign>` acts as the base class for the definition of grants on the design level.

Grants are specific for a given :ref:`Process<ARMetaClass_Process>`. In other words, two :ref:`Process<ARMetaClass_Process>`\ es created from the same **Executable** may be assigned different sets of grants. This specific relation shall also be available on the design level.

.. stake_req:: GrantDesign references ProcessDesign
   :id: STK_TPS_MANI_01231
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   Meta-class :ref:`GrantDesign<ARMetaClass_GrantDesign>` references **ProcessDesign** as a means to design the set of **Grant**\ s for the given :ref:`Process<ARMetaClass_Process>`.
   
   (**RS_MANI_00060**)


Com Grant Design
----------------

Subclasses of :ref:`GrantDesign<ARMetaClass_GrantDesign>` are created to cover specific aspects of grants for communication on the *AUTOSAR adaptive Platform*.

.. stake_req:: Semantics of meta-class ComOfferServiceGrantDesign
   :id: STK_TPS_MANI_01232
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The existence of a :ref:`ComOfferServiceGrantDesign<ARMetaClass_ComOfferServiceGrantDesign>` that references a specific **AbstractProvidedPortPrototype** in the role `ComOfferServiceGrantDesign.providedServicePort`_ indicates that the design foresees that the referenced **AbstractProvidedPortPrototype** shall be granted rights to offer the respective service.
   
   (**RS_MANI_00060**)

Please note that there is no explicitly modeled intent that corresponds to the existence of the :ref:`ComOfferServiceGrantDesign<ARMetaClass_ComOfferServiceGrantDesign>`. The understanding is that the mere existence of an **AbstractProvidedPortPrototype** typed by a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` indicates the intent to offer a service.

.. stake_req:: Semantics of meta-class ComFindServiceGrantDesign
   :id: STK_TPS_MANI_01233
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The existence of a :ref:`ComFindServiceGrantDesign<ARMetaClass_ComFindServiceGrantDesign>` that references a specific **AbstractRequiredPortPrototype** in the role `ComFindServiceGrantDesign.requiredServicePort`_ indicates that the design foresees that the referenced **AbstractRequiredPortPrototype** shall be granted rights to find the respective service.
   
   (**RS_MANI_00060**)

Please note that there is no explicitly modeled intent that corresponds to the existence of the :ref:`ComFindServiceGrantDesign<ARMetaClass_ComFindServiceGrantDesign>`.

The understanding is that the mere existence of an **AbstractRequiredPortPrototype** typed by a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` indicates the intent to find a service.


.. _Table__AR_MetaModel_ComOfferServiceGrantDesign:
   
   +------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                              | **ComOfferServiceGrantDesign**\ _`ARMetaClass_ComOfferServiceGrantDesign`                                                                                                                                                                                                                        |
   +========================================================================+==================================================================================================================================================================================================================================================================================================+
   | **Package**                                                            | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::GrantDesign::ComGrant                                                                                                                                                                                                                 |
   +------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                               | This meta-class represents the ability to define a Grant for offering a service.                                                                                                                                                                                                                 |
   |                                                                        |                                                                                                                                                                                                                                                                                                  |
   |                                                                        | **Tags:**                                                                                                                                                                                                                                                                                        |
   |                                                                        |                                                                                                                                                                                                                                                                                                  |
   |                                                                        | atp.Status=draft                                                                                                                                                                                                                                                                                 |
   |                                                                        |                                                                                                                                                                                                                                                                                                  |
   |                                                                        | atp.recommendedPackage=GrantDesigns                                                                                                                                                                                                                                                              |
   +------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                               | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                           |
   |                                                                        |                                                                                                                                                                                                                                                                                                  |
   |                                                                        | **ARElement**, ARObject, CollectableElement, :ref:`GrantDesign<ARMetaClass_GrantDesign>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                          | **Type**                                                                                                                           | **Mult.** | **Kind** | **Note**                                                                                                                             |
   +------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | providedServicePort\ _`ComOfferServiceGrantDesign.providedServicePort` | **PPortPrototype**                                                                                                                 | 1         | iref     | This instanceRef identifies the PPortPrototype on which the service shall be offered.                                                |
   |                                                                        |                                                                                                                                    |           |          |                                                                                                                                      |
   |                                                                        |                                                                                                                                    |           |          | **Tags:**\ atp.Status=draft                                                                                                          |
   |                                                                        |                                                                                                                                    |           |          |                                                                                                                                      |
   |                                                                        |                                                                                                                                    |           |          | \ **InstanceRef implemented by:**\ \ **PPortPrototypeInExecutableInstanceRef**                                                       |
   +------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+

.. _`Modeling of grant designs for ServiceInterface.field`:

.. figure:: img/AR_MetaModel_DOC_ComGrantDesignField.png
   
   Modeling of grant designs for `ServiceInterface.field`_
   

.. _Table__AR_MetaModel_ComFindServiceGrantDesign:
   
   +-----------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                             | **ComFindServiceGrantDesign**\ _`ARMetaClass_ComFindServiceGrantDesign`                                                                                                                                                                                                                          |
   +=======================================================================+==================================================================================================================================================================================================================================================================================================+
   | **Package**                                                           | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::GrantDesign::ComGrant                                                                                                                                                                                                                 |
   +-----------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                              | This meta-class represents the ability to define a Grant for finding a service.                                                                                                                                                                                                                  |
   |                                                                       |                                                                                                                                                                                                                                                                                                  |
   |                                                                       | **Tags:**                                                                                                                                                                                                                                                                                        |
   |                                                                       |                                                                                                                                                                                                                                                                                                  |
   |                                                                       | atp.Status=draft                                                                                                                                                                                                                                                                                 |
   |                                                                       |                                                                                                                                                                                                                                                                                                  |
   |                                                                       | atp.recommendedPackage=GrantDesigns                                                                                                                                                                                                                                                              |
   +-----------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                              | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                           |
   |                                                                       |                                                                                                                                                                                                                                                                                                  |
   |                                                                       | **ARElement**, ARObject, CollectableElement, :ref:`GrantDesign<ARMetaClass_GrantDesign>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +-----------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                         | **Type**                                                                                                                           | **Mult.** | **Kind** | **Note**                                                                                                                             |
   +-----------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | requiredServicePort\ _`ComFindServiceGrantDesign.requiredServicePort` | **RPortPrototype**                                                                                                                 | 1         | iref     | This instanceRef identifies the RPortPrototype on which the service shall be found.                                                  |
   |                                                                       |                                                                                                                                    |           |          |                                                                                                                                      |
   |                                                                       |                                                                                                                                    |           |          | **Tags:**\ atp.Status=draft                                                                                                          |
   |                                                                       |                                                                                                                                    |           |          |                                                                                                                                      |
   |                                                                       |                                                                                                                                    |           |          | \ **InstanceRef implemented by:**\ \ **RPortPrototypeInExecutableInstanceRef**                                                       |
   +-----------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+

.. stake_req:: Semantics of ComFieldGrantDesign
   :id: STK_TPS_MANI_01234
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The existence of a :ref:`ComFieldGrantDesign<ARMetaClass_ComFieldGrantDesign>` that references a specific :ref:`Field<ARMetaClass_Field>` in the role `ServiceInterface.field`_ indicates that the design foresees that the application software shall be granted rights to access the respective :ref:`Field<ARMetaClass_Field>`. The nature of the access, i.e. get vs. set is specified by means of the attribute role.
   
   (**RS_MANI_00060**)


.. _Table__AR_MetaModel_ComFieldGrantDesign:
   
   +-------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                           | **ComFieldGrantDesign**\ _`ARMetaClass_ComFieldGrantDesign`                                                                                                                                                                                                                                                                                         |
   +=====================================+=====================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                         | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::GrantDesign::ComGrant                                                                                                                                                                                                                                                                    |
   +-------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                            | This meta-class represents the ability to define a Grant for a ServiceInterface.field.                                                                                                                                                                                                                                                              |
   |                                     |                                                                                                                                                                                                                                                                                                                                                     |
   |                                     | **Tags:**                                                                                                                                                                                                                                                                                                                                           |
   |                                     |                                                                                                                                                                                                                                                                                                                                                     |
   |                                     | atp.Status=draft                                                                                                                                                                                                                                                                                                                                    |
   |                                     |                                                                                                                                                                                                                                                                                                                                                     |
   |                                     | atp.recommendedPackage=GrantDesigns                                                                                                                                                                                                                                                                                                                 |
   +-------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                            | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                              |
   |                                     |                                                                                                                                                                                                                                                                                                                                                     |
   |                                     | **ARElement**, ARObject, CollectableElement, **ComGrantDesign**, :ref:`GrantDesign<ARMetaClass_GrantDesign>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                             |
   +-------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                       | **Type**                                                                                                                                                                                        | **Mult.** | **Kind** | **Note**                                                                                                                   |
   +-------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------+
   | field\ _`ComFieldGrantDesign.field` | :ref:`Field<ARMetaClass_Field>`                                                                                                                                                                 | 1         | iref     | Reference to the affected Field in the context of an Executable.                                                           |
   |                                     |                                                                                                                                                                                                 |           |          |                                                                                                                            |
   |                                     |                                                                                                                                                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                                |
   |                                     |                                                                                                                                                                                                 |           |          |                                                                                                                            |
   |                                     |                                                                                                                                                                                                 |           |          | \ **InstanceRef implemented by:**\ \ FieldInExecutableInstanceRef                                                          |
   +-------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------+
   | role\ _`ComFieldGrantDesign.role`   | :ref:`FieldAccessEnum<ARMetaClass_FieldAccessEnum>`                                                                                                                                             | 1         | attr     | This attribute provides the ability to further specify the access to the ServiceInterface.field from a design perspective. |
   |                                     |                                                                                                                                                                                                 |           |          |                                                                                                                            |
   |                                     |                                                                                                                                                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                                                |
   +-------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_FieldAccessEnum:
   
   +-----------------------------------------------+----------------------------------------------------------------------------------+
   | **Enumeration**                               | **FieldAccessEnum**\ _`ARMetaClass_FieldAccessEnum`                              |
   +===============================================+==================================================================================+
   | **Package**                                   | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::GrantDesign::ComGrant |
   +-----------------------------------------------+----------------------------------------------------------------------------------+
   | **Note**                                      | This meta-class provides values that qualify access to a field.                  |
   |                                               |                                                                                  |
   |                                               | **Tags:**\ atp.Status=draft                                                      |
   +-----------------------------------------------+----------------------------------------------------------------------------------+
   | **Literal**                                   | **Description**                                                                  |
   +-----------------------------------------------+----------------------------------------------------------------------------------+
   | getter\ _`FieldAccessEnum.getter`             | Access to the getter of the Field.                                               |
   |                                               |                                                                                  |
   |                                               | **Tags:**                                                                        |
   |                                               |                                                                                  |
   |                                               | atp.EnumerationLiteralIndex=0                                                    |
   |                                               |                                                                                  |
   |                                               | atp.Status=draft                                                                 |
   +-----------------------------------------------+----------------------------------------------------------------------------------+
   | getterSetter\ _`FieldAccessEnum.getterSetter` | Access to getter and setter of the field                                         |
   |                                               |                                                                                  |
   |                                               | **Tags:**                                                                        |
   |                                               |                                                                                  |
   |                                               | atp.EnumerationLiteralIndex=2                                                    |
   |                                               |                                                                                  |
   |                                               | atp.Status=draft                                                                 |
   +-----------------------------------------------+----------------------------------------------------------------------------------+
   | setter\ _`FieldAccessEnum.setter`             | Access to the setter of the Field.                                               |
   |                                               |                                                                                  |
   |                                               | **Tags:**                                                                        |
   |                                               |                                                                                  |
   |                                               | atp.EnumerationLiteralIndex=1                                                    |
   |                                               |                                                                                  |
   |                                               | atp.Status=draft                                                                 |
   +-----------------------------------------------+----------------------------------------------------------------------------------+

.. _`Modeling of grant designs for ServiceInterface.event`:

.. figure:: img/AR_MetaModel_DOC_ComGrantDesignEvent.png
   
   Modeling of grant designs for `ServiceInterface.event`_
   
.. stake_req:: Semantics of ComEventGrantDesign
   :id: STK_TPS_MANI_01235
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The existence of a :ref:`ComEventGrantDesign<ARMetaClass_ComEventGrantDesign>` that references a specific :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` that is aggregated in the role `ServiceInterface.event`_ by the enclosing :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` indicates that the design foresees that the application software shall be granted rights to access the respective `ServiceInterface.event`_.
   
   (**RS_MANI_00060**)

.. _`Modeling of grant designs for ServiceInterface.trigger`:

.. figure:: img/AR_MetaModel_DOC_ComGrantDesignTrigger.png
   
   Modeling of grant designs for `ServiceInterface.trigger`_
   

.. _Table__AR_MetaModel_ComEventGrantDesign:
   
   +-------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                           | **ComEventGrantDesign**\ _`ARMetaClass_ComEventGrantDesign`                                                                                                                                                                                                                                                                                         |
   +=====================================+=====================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                         | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::GrantDesign::ComGrant                                                                                                                                                                                                                                                                    |
   +-------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                            | This meta-class represents the ability to define a Grant for a ServiceInterface.event.                                                                                                                                                                                                                                                              |
   |                                     |                                                                                                                                                                                                                                                                                                                                                     |
   |                                     | **Tags:**                                                                                                                                                                                                                                                                                                                                           |
   |                                     |                                                                                                                                                                                                                                                                                                                                                     |
   |                                     | atp.Status=draft                                                                                                                                                                                                                                                                                                                                    |
   |                                     |                                                                                                                                                                                                                                                                                                                                                     |
   |                                     | atp.recommendedPackage=GrantDesigns                                                                                                                                                                                                                                                                                                                 |
   +-------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                            | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                              |
   |                                     |                                                                                                                                                                                                                                                                                                                                                     |
   |                                     | **ARElement**, ARObject, CollectableElement, **ComGrantDesign**, :ref:`GrantDesign<ARMetaClass_GrantDesign>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                             |
   +-------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                       | **Type**                                                                                                                                                                                                | **Mult.** | **Kind** | **Note**                                                                                                           |
   +-------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+
   | event\ _`ComEventGrantDesign.event` | :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>`                                                                                                                                         | 1         | iref     | This reference represents the affected event.                                                                      |
   |                                     |                                                                                                                                                                                                         |           |          |                                                                                                                    |
   |                                     |                                                                                                                                                                                                         |           |          | **Tags:**\ atp.Status=draft                                                                                        |
   |                                     |                                                                                                                                                                                                         |           |          |                                                                                                                    |
   |                                     |                                                                                                                                                                                                         |           |          | \ **InstanceRef implemented by:**\ \ **EventInExecutableInstanceRef**                                              |
   +-------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+

.. stake_req:: Semantics of ComTriggerGrantDesign
   :id: STK_TPS_MANI_03290
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The existence of a :ref:`ComTriggerGrantDesign<ARMetaClass_ComTriggerGrantDesign>` that references a specific :ref:`Trigger<ARMetaClass_Trigger>` that is aggregated in the role `ServiceInterface.trigger`_ by the enclosing :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` indicates that the design foresees that the application software shall be granted rights to access the respective `ServiceInterface.trigger`_.
   
   (**RS_MANI_00060**)


.. _Table__AR_MetaModel_ComTriggerGrantDesign:
   
   +-------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                 | **ComTriggerGrantDesign**\ _`ARMetaClass_ComTriggerGrantDesign`                                                                                                                                                                                                                                                                                     |
   +===========================================+=====================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                               | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::GrantDesign::ComGrant                                                                                                                                                                                                                                                                    |
   +-------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                  | This meta-class represents the ability to define a Grant for a ServiceInterface.trigger.                                                                                                                                                                                                                                                            |
   |                                           |                                                                                                                                                                                                                                                                                                                                                     |
   |                                           | **Tags:**                                                                                                                                                                                                                                                                                                                                           |
   |                                           |                                                                                                                                                                                                                                                                                                                                                     |
   |                                           | atp.Status=draft                                                                                                                                                                                                                                                                                                                                    |
   |                                           |                                                                                                                                                                                                                                                                                                                                                     |
   |                                           | atp.recommendedPackage=GrantDesigns                                                                                                                                                                                                                                                                                                                 |
   +-------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                  | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                              |
   |                                           |                                                                                                                                                                                                                                                                                                                                                     |
   |                                           | **ARElement**, ARObject, CollectableElement, **ComGrantDesign**, :ref:`GrantDesign<ARMetaClass_GrantDesign>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                             |
   +-------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------+
   | **Attribute**                             | **Type**                                                                                                                                                                                                                                                 | **Mult.** | **Kind** | **Note**                                                          |
   +-------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------+
   | trigger\ _`ComTriggerGrantDesign.trigger` | :ref:`Trigger<ARMetaClass_Trigger>`                                                                                                                                                                                                                      | 1         | iref     | This reference represents the affected trigger.                   |
   |                                           |                                                                                                                                                                                                                                                          |           |          |                                                                   |
   |                                           |                                                                                                                                                                                                                                                          |           |          | **Tags:**\ atp.Status=draft                                       |
   |                                           |                                                                                                                                                                                                                                                          |           |          |                                                                   |
   |                                           |                                                                                                                                                                                                                                                          |           |          | \ **InstanceRef implemented by:**\ TriggerInExecutableInstanceRef |
   +-------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------+

.. stake_req:: Semantics of ComMethodGrantDesign
   :id: STK_TPS_MANI_01236
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The existence of a :ref:`ComMethodGrantDesign<ARMetaClass_ComMethodGrantDesign>` that references a specific :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` that is aggregated in the role `ServiceInterface.method`_ by the enclosing :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` indicates that the design foresees that the application software shall be granted rights to call the respective `ServiceInterface.method`_.
   
   (**RS_MANI_00060**)

.. _`Modeling of grant designs for ServiceInterface.method`:

.. figure:: img/AR_MetaModel_DOC_ComGrantDesignMethod.png
   
   Modeling of grant designs for `ServiceInterface.method`_
   

.. _Table__AR_MetaModel_ComMethodGrantDesign:
   
   +----------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                              | **ComMethodGrantDesign**\ _`ARMetaClass_ComMethodGrantDesign`                                                                                                                                                                                                                                                                                       |
   +========================================+=====================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                            | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::GrantDesign::ComGrant                                                                                                                                                                                                                                                                    |
   +----------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                               | This meta-class represents the ability to define a Grant for a ServiceInterface.method.                                                                                                                                                                                                                                                             |
   |                                        |                                                                                                                                                                                                                                                                                                                                                     |
   |                                        | **Tags:**                                                                                                                                                                                                                                                                                                                                           |
   |                                        |                                                                                                                                                                                                                                                                                                                                                     |
   |                                        | atp.Status=draft                                                                                                                                                                                                                                                                                                                                    |
   |                                        |                                                                                                                                                                                                                                                                                                                                                     |
   |                                        | atp.recommendedPackage=GrantDesigns                                                                                                                                                                                                                                                                                                                 |
   +----------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                               | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                              |
   |                                        |                                                                                                                                                                                                                                                                                                                                                     |
   |                                        | **ARElement**, ARObject, CollectableElement, **ComGrantDesign**, :ref:`GrantDesign<ARMetaClass_GrantDesign>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                             |
   +----------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                          | **Type**                                                                                                                                                                              | **Mult.** | **Kind** | **Note**                                                                                                                             |
   +----------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | method\ _`ComMethodGrantDesign.method` | :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`                                                                                                                       | 1         | iref     | This reference identifies the corresponding method.                                                                                  |
   |                                        |                                                                                                                                                                                       |           |          |                                                                                                                                      |
   |                                        |                                                                                                                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                                          |
   |                                        |                                                                                                                                                                                       |           |          |                                                                                                                                      |
   |                                        |                                                                                                                                                                                       |           |          | \ **InstanceRef implemented by:**\ \ **RequiredMethodInExecutableInstanceRef**                                                       |
   +----------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+


Grant Design for Raw Streaming Data
-----------------------------------

The usage of a raw data stream is subject to restrictions imposed by the IAM. Therefore, meta-class :ref:`RawDataStreamGrantDesign<ARMetaClass_RawDataStreamGrantDesign>` exists to support this use case.

.. stake_req:: Granularity of meta-class RawDataStreamGrantDesign
   :id: STK_TPS_MANI_01284
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The granularity of the :ref:`RawDataStreamGrantDesign<ARMetaClass_RawDataStreamGrantDesign>` is the entire AbstractRawDataStreamInterface. It is not expected that a definition of an IAM policy makes sense on a smaller level, i.e. on the level of :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` aggregated by a AbstractRawDataStreamInterface.
   
   (**RS_MANI_00060**)

.. _`Modeling of the RawDataStreamGrantDesign`:

.. figure:: img/AR_MetaModel_DOC_RawDataStreamGrantDesign.png
   
   Modeling of the :ref:`RawDataStreamGrantDesign<ARMetaClass_RawDataStreamGrantDesign>`
   

.. _Table__AR_MetaModel_RawDataStreamGrantDesign:
   
   +----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                | **RawDataStreamGrantDesign**\ _`ARMetaClass_RawDataStreamGrantDesign`                                                                                                                                                                                                                            |
   +==========================================================+==================================================================================================================================================================================================================================================================================================+
   | **Package**                                              | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::GrantDesign::RawDataStreamGrant                                                                                                                                                                                                       |
   +----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                 | This meta-class represents the ability to define the IAM configuration for a RawDataStream on design level.                                                                                                                                                                                      |
   |                                                          |                                                                                                                                                                                                                                                                                                  |
   |                                                          | **Tags:**                                                                                                                                                                                                                                                                                        |
   |                                                          |                                                                                                                                                                                                                                                                                                  |
   |                                                          | atp.Status=draft                                                                                                                                                                                                                                                                                 |
   |                                                          |                                                                                                                                                                                                                                                                                                  |
   |                                                          | atp.recommendedPackage=GrantDesigns                                                                                                                                                                                                                                                              |
   +----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                 | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                           |
   |                                                          |                                                                                                                                                                                                                                                                                                  |
   |                                                          | **ARElement**, ARObject, CollectableElement, :ref:`GrantDesign<ARMetaClass_GrantDesign>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------+
   | **Attribute**                                            | **Type**                                                                                                                                                                                               | **Mult.** | **Kind** | **Note**                                                         |
   +----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------+
   | rawDataStream\ _`RawDataStreamGrantDesign.rawDataStream` | :ref:`RawDataStreamClientInterface<ARMetaClass_RawDataStreamClientInterface>`                                                                                                                          | 0..1      | ref      | This reference identifies the applicable RawDataStreamInterface. |
   |                                                          |                                                                                                                                                                                                        |           |          |                                                                  |
   |                                                          |                                                                                                                                                                                                        |           |          | **Tags:**\ atp.Status=draft                                      |
   +----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------+


.. _sec_3a_remoteAccessControlDesign:

Remote access control
---------------------

The definition of the deployment for the *Identity and Access Manager* and the definition of grants relies on the local enforcement of identity and access permissions. In other words it is possible for example to define that a particular `ServiceInterface.method`_ of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` is allowed to be called by a local :ref:`Process<ARMetaClass_Process>` on the local :ref:`Machine<ARMetaClass_Machine>`. But it is not possible to restrict the remote :ref:`Machine<ARMetaClass_Machine>`\ s that are allowed to call this `ServiceInterface.method`_.

The fact that the :ref:`Machine<ARMetaClass_Machine>` on which the service is running has no mean to make additional checks on the incoming requests enables processing of wrongly issued requests by a healthy remote :ref:`Machine<ARMetaClass_Machine>` as well as escalation of privileges by an attacker via issuing arbitrary request towards services from a compromised remote :ref:`Machine<ARMetaClass_Machine>`.

Most of the times it is not possible for a :ref:`Machine<ARMetaClass_Machine>` to recognize that its communicating peer is compromised because the attacker has access to all the resources of that :ref:`Machine<ARMetaClass_Machine>` and can run in stealth mode. An effective way to minimize the damage of a compromised remote :ref:`Machine<ARMetaClass_Machine>` is to enforce additional checks on the incoming requests at the receiver side ensuring that remote :ref:`Machine<ARMetaClass_Machine>` cannot go beyond what they could request in a healthy state.

.. _`Access policy enforcement based on the Subject ID from the network binding`:

.. figure:: img/AccessPolicyEnforcement.png
   
   Access policy enforcement based on the Subject ID from the network binding
   
The access control process aims at enforcing policies on the relation between a \`\`Subject'' and an \`\`Object''. In the example where an remote :ref:`Machine<ARMetaClass_Machine>` makes calls to a service interface, the remote :ref:`Machine<ARMetaClass_Machine>` is the Subject and the `ServiceInterface.method`_ of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` is the Object.

The access control process comprises of the two main operations, namely, Authentication and Authorization, which are mostly independent. During the authentication process the identity of the subject is verified and an authentic identifier is resolved. Authentication is an essential part of the chain to ensure that different subjects cannot impersonate each other.

In the next step, during Authorization, the identity of the Subject is checked upon the rules and policies defined for the accessing the Object to verify if the Subject's request is legitimate. These policies shall be defined by the system or the resource owner.

The authentication of the remote subject is based on the network binding. When a secure channel is established, the remote peer has already gone through an authentication protocol. Therefore, the identity information can be forwarded to the IAM to apply the corresponding defined policies that are defined for the requests coming from that channel as depicted in `Access policy enforcement based on the Subject ID from the network binding`_.

The remote subject is modeled as a specialization of :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>`. The different specializations will be presented in the following sections.


.. _Table__AR_MetaModel_AbstractIamRemoteSubject:
   
   +----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**      | **AbstractIamRemoteSubject**\ _`ARMetaClass_AbstractIamRemoteSubject` (abstract)                                                                                                                                                                    |
   +================+=====================================================================================================================================================================================================================================================+
   | **Package**    | M2::AUTOSARTemplates::AdaptivePlatform::SCREIAM                                                                                                                                                                                                     |
   +----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**       | This abstract meta-class defines the proxy information about the remote node.                                                                                                                                                                       |
   |                |                                                                                                                                                                                                                                                     |
   |                | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                         |
   +----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**       | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses** |                                                                                                                                                                                                                                                     |
   |                |                                                                                                                                                                                                                                                     |
   |                | :ref:`IPSecIamRemoteSubject<ARMetaClass_IPSecIamRemoteSubject>`, :ref:`IpIamRemoteSubject<ARMetaClass_IpIamRemoteSubject>`, :ref:`TlsIamRemoteSubject<ARMetaClass_TlsIamRemoteSubject>`                                                             |
   +----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute**  | **Type**                                                                                                                                                                                                          | **Mult.** | **Kind** | **Note** |
   +----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | --             | --                                                                                                                                                                                                                | --        | --       | --       |
   +----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+

With the modeling of **ComGrantDesign**\ s the permissions that are granted by the platform software are defined. As an option a **ComGrantDesign** is able to reference the :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>` in the role **ComGrantDesign.remoteSubject**.

.. stake_req:: Definition of ComMethodGrantDesign.ComGrantDesign.remoteSubject
   :id: STK_TPS_MANI_03238
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the :ref:`ComMethodGrantDesign<ARMetaClass_ComMethodGrantDesign>` references one or several :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>`\ s in the role **ComGrantDesign.remoteSubject** then the design foresees that only the defined **ComGrantDesign.remoteSubject**\ s shall be granted rights to access the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` that is referenced in the role `ComMethodGrantDesign.method`_ by the same :ref:`ComMethodGrantDesign<ARMetaClass_ComMethodGrantDesign>`.
   
   (**RS_MANI_00060**)

.. stake_req:: Definition of ComEventGrantDesign.ComGrantDesign.remoteSubject
   :id: STK_TPS_MANI_03239
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the :ref:`ComEventGrantDesign<ARMetaClass_ComEventGrantDesign>` references one or several :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>`\ s in the role **ComGrantDesign.remoteSubject** then the design foresees that only the defined **ComGrantDesign.remoteSubject**\ s shall be granted rights to access the :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` that is referenced in the role `ComEventGrantDesign.event`_ by the same :ref:`ComEventGrantDesign<ARMetaClass_ComEventGrantDesign>`.
   
   (**RS_MANI_00060**)

.. stake_req:: Definition of ComFieldGrantDesign.ComGrantDesign.remoteSubject
   :id: STK_TPS_MANI_03251
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the :ref:`ComFieldGrantDesign<ARMetaClass_ComFieldGrantDesign>` references one or several :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>`\ s in the role **ComGrantDesign.remoteSubject** then the design foresees that only the defined **ComGrantDesign.remoteSubject**\ s shall be granted rights to access the :ref:`Field<ARMetaClass_Field>` that is referenced in the role `ComFieldGrantDesign.field`_ by the same :ref:`ComFieldGrantDesign<ARMetaClass_ComFieldGrantDesign>`.
   
   (**RS_MANI_00060**)


Remote subject in case of TLS
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

This chapter defines how a :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>` is modeled in case of a TLS-based secure channel.

.. stake_req:: Modeling of a remote peer in case of TLS-based secure channel
   :id: STK_TPS_MANI_03240
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   In case of TLS-based secure channel the remote peer is modeled as :ref:`TlsIamRemoteSubject<ARMetaClass_TlsIamRemoteSubject>` that is identified either by
   
   - a :ref:`CryptoServiceCertificate<ARMetaClass_CryptoServiceCertificate>` that is referenced by the :ref:`TlsIamRemoteSubject<ARMetaClass_TlsIamRemoteSubject>` in the role `TlsIamRemoteSubject.acceptedRemoteCertificate`_,
   - a Pre-shared Key that is referenced by the :ref:`TlsIamRemoteSubject<ARMetaClass_TlsIamRemoteSubject>` via :ref:`TlsCryptoCipherSuite<ARMetaClass_TlsCryptoCipherSuite>` in the role `TlsIamRemoteSubject.acceptedCryptoCipherSuiteWithPsk`_.

   (**RS_MANI_00036**, **RS_MANI_00060**)

Please note that the security of a pre-shared key as authentication in TLS protocol depends on the number of entities sharing the same key. If multiple :ref:`Machine<ARMetaClass_Machine>`\ s are using the same shared key, one cannot reliably distinguish between those :ref:`Machine<ARMetaClass_Machine>`\ s because any of them can impersonate the others.

It can only be ensured that no other :ref:`Machine<ARMetaClass_Machine>` without the knowledge of the pre-shared key can established a secure channel.

The :ref:`TlsIamRemoteSubject<ARMetaClass_TlsIamRemoteSubject>` may be identified by using certificates in two ways. First, it is possible to directly specify the certificates that the :ref:`TlsIamRemoteSubject<ARMetaClass_TlsIamRemoteSubject>` may to use by referencing them and setting derivedCertificateAccepted to false.

This approach requires the presence of the remote certificate on the local Machine. Secondly, by setting derivedCertificateAccepted to true it is possible to specify the Common Name (as given in the X509 Certificate) of the :ref:`TlsIamRemoteSubject<ARMetaClass_TlsIamRemoteSubject>`.

.. _`Proxy information about the remote node in case of TLS`:

.. figure:: img/AR_MetaModel_DOC_SCREIAM_TLS.png
   
   Proxy information about the remote node in case of TLS
   
In that case, the `TlsIamRemoteSubject.acceptedRemoteCertificate`_\ s define the set of allowed root certificates for the certificate presented by the :ref:`TlsIamRemoteSubject<ARMetaClass_TlsIamRemoteSubject>`.

The reason for the upper multiplicity is that the OEM may have multiple suppliers for a :ref:`Machine<ARMetaClass_Machine>` and it shall be allowed to define that in such a case all these :ref:`Machine<ARMetaClass_Machine>`\ s are allowed to connect even though they have different certificate chains.

.. stake_req:: Modeling of relevant TlsSecureComProps for TlsIamRemoteSubject
   :id: STK_TPS_MANI_03241
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   With the :ref:`TlsIamRemoteSubject<ARMetaClass_TlsIamRemoteSubject>`.\ `TlsIamRemoteSubject.iamRelevantTlsSecureComProps`_ reference it is possible to define all :ref:`TlsSecureComProps<ARMetaClass_TlsSecureComProps>` that the :ref:`TlsIamRemoteSubject<ARMetaClass_TlsIamRemoteSubject>` supports to establish a secure channel.
   
   (**RS_MANI_00036**, **RS_MANI_00060**)


.. _Table__AR_MetaModel_TlsIamRemoteSubject:
   
   +-------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                 | **TlsIamRemoteSubject**\ _`ARMetaClass_TlsIamRemoteSubject`                                                                                                                                                                                                                                                                |
   +===========================================================================================+============================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                                               | M2::AUTOSARTemplates::AdaptivePlatform::SCREIAM                                                                                                                                                                                                                                                                            |
   +-------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                  | This meta-class defines the proxy information about the remote node in case of TLS.                                                                                                                                                                                                                                        |
   |                                                                                           |                                                                                                                                                                                                                                                                                                                            |
   |                                                                                           | **Tags:**                                                                                                                                                                                                                                                                                                                  |
   |                                                                                           |                                                                                                                                                                                                                                                                                                                            |
   |                                                                                           | atp.Status=draft                                                                                                                                                                                                                                                                                                           |
   |                                                                                           |                                                                                                                                                                                                                                                                                                                            |
   |                                                                                           | atp.recommendedPackage=IamRemoteSubjects                                                                                                                                                                                                                                                                                   |
   +-------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                  | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                     |
   |                                                                                           |                                                                                                                                                                                                                                                                                                                            |
   |                                                                                           | **ARElement**, ARObject, :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>`, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------+
   | **Attribute**                                                                             | **Type**                                                                                                                                                                                                   | **Mult.** | **Kind** | **Note**                                                                               |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------+
   | acceptedCryptoCipherSuiteWithPsk\ _`TlsIamRemoteSubject.acceptedCryptoCipherSuiteWithPsk` | :ref:`TlsCryptoCipherSuite<ARMetaClass_TlsCryptoCipherSuite>`                                                                                                                                              | \*        | ref      | This reference is used to identify a remote node by means of the preshared Key.        |
   |                                                                                           |                                                                                                                                                                                                            |           |          |                                                                                        |
   |                                                                                           |                                                                                                                                                                                                            |           |          | **Tags:**\ atp.Status=draft                                                            |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------+
   | acceptedRemoteCertificate\ _`TlsIamRemoteSubject.acceptedRemoteCertificate`               | :ref:`CryptoServiceCertificate<ARMetaClass_CryptoServiceCertificate>`                                                                                                                                      | \*        | ref      | This reference is used to identify a remote node by means of the certificate.          |
   |                                                                                           |                                                                                                                                                                                                            |           |          |                                                                                        |
   |                                                                                           |                                                                                                                                                                                                            |           |          | **Tags:**\ atp.Status=draft                                                            |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------+
   | certCommonName\ _`TlsIamRemoteSubject.certCommonName`                                     | String                                                                                                                                                                                                     | 0..1      | attr     | This attribute defines the common name (CN) of the certificate of the remote peer.     |
   |                                                                                           |                                                                                                                                                                                                            |           |          |                                                                                        |
   |                                                                                           |                                                                                                                                                                                                            |           |          | **Tags:**\ atp.Status=draft                                                            |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------+
   | derivedCertificateAccepted\ _`TlsIamRemoteSubject.derivedCertificateAccepted`             | Boolean                                                                                                                                                                                                    | 0..1      | attr     | This attribute defines whether a derivedCertificate is accepted (true) or not (false). |
   |                                                                                           |                                                                                                                                                                                                            |           |          |                                                                                        |
   |                                                                                           |                                                                                                                                                                                                            |           |          | **Tags:**\ atp.Status=draft                                                            |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------+
   | iamRelevantTlsSecureComProps\ _`TlsIamRemoteSubject.iamRelevantTlsSecureComProps`         | :ref:`TlsSecureComProps<ARMetaClass_TlsSecureComProps>`                                                                                                                                                    | \*        | ref      | This reference defines the local TlsSecureComProps that are relevant for IAM.          |
   |                                                                                           |                                                                                                                                                                                                            |           |          |                                                                                        |
   |                                                                                           |                                                                                                                                                                                                            |           |          | **Tags:**\ atp.Status=draft                                                            |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------+


Remote subject in case of IPsec
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

This chapter defines how a :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>` is modeled in case of a IPsec-based secure channel.

.. stake_req:: Modeling of a remote peer in case of IPsec-based secure channel
   :id: STK_TPS_MANI_03242
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   In case of IPsec-based secure channel the remote peer is modeled as :ref:`IPSecIamRemoteSubject<ARMetaClass_IPSecIamRemoteSubject>` that is identified by :ref:`IPSecRule<ARMetaClass_IPSecRule>`\ s that are referenced by `IPSecIamRemoteSubject.localIpSecRule`_. The :ref:`IPSecRule<ARMetaClass_IPSecRule>`\ s define all secure connections that the remote peer is allowed to establish.
   
   (**RS_MANI_00036**, **RS_MANI_00060**)

Please note that the local IP Address of the remote peer is defined by the :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>` that aggregates the :ref:`IPSecRule<ARMetaClass_IPSecRule>`\ s.


.. _Table__AR_MetaModel_IPSecIamRemoteSubject:
   
   +---------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                               | **IPSecIamRemoteSubject**\ _`ARMetaClass_IPSecIamRemoteSubject`                                                                                                                                                                                                                                                            |
   +=========================================================+============================================================================================================================================================================================================================================================================================================================+
   | **Package**                                             | M2::AUTOSARTemplates::AdaptivePlatform::SCREIAM                                                                                                                                                                                                                                                                            |
   +---------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                | This meta-class defines the proxy information about the remote node in case of IPsec.                                                                                                                                                                                                                                      |
   |                                                         |                                                                                                                                                                                                                                                                                                                            |
   |                                                         | **Tags:**                                                                                                                                                                                                                                                                                                                  |
   |                                                         |                                                                                                                                                                                                                                                                                                                            |
   |                                                         | atp.Status=draft                                                                                                                                                                                                                                                                                                           |
   |                                                         |                                                                                                                                                                                                                                                                                                                            |
   |                                                         | atp.recommendedPackage=IamRemoteSubjects                                                                                                                                                                                                                                                                                   |
   +---------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                     |
   |                                                         |                                                                                                                                                                                                                                                                                                                            |
   |                                                         | **ARElement**, ARObject, :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>`, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +---------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------+
   | **Attribute**                                           | **Type**                                                                                                                                                                                                                   | **Mult.** | **Kind** | **Note**                                                               |
   +---------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------+
   | localIpSecRule\ _`IPSecIamRemoteSubject.localIpSecRule` | :ref:`IPSecRule<ARMetaClass_IPSecRule>`                                                                                                                                                                                    | \*        | ref      | This reference is used to describe theRemoteSubjects local IPSecRules. |
   |                                                         |                                                                                                                                                                                                                            |           |          |                                                                        |
   |                                                         |                                                                                                                                                                                                                            |           |          | **Tags:**\ atp.Status=draft                                            |
   +---------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------+

.. _`Proxy information about the remote node in case of IPsec`:

.. figure:: img/AR_MetaModel_DOC_SCREIAM_IPsec.png
   
   Proxy information about the remote node in case of IPsec
   

Remote subject in case of IP communication
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Please note that it is possible to define a :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>` that is based on the general IP communication. In this case no details about how the communication is secured are given and actually securing the communication (e.g., cryptographically, via hardware mechanism, or appropriate network and switch design) is not part of the model. A :ref:`IpIamRemoteSubject<ARMetaClass_IpIamRemoteSubject>` is identified by a combination of a local and a remote IP address, local and remote port ranges, and a transport protocol.

.. stake_req:: Modeling of a remote peer in case of a general IP communication
   :id: STK_TPS_MANI_03244
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   In case of a general IP communication the remote peer is modeled as :ref:`IpIamRemoteSubject<ARMetaClass_IpIamRemoteSubject>` that is identified by the :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>` that is referenced by the `IpIamAuthenticConnectionProps.localNetworkEndpoint`_ reference. The defined remote peer is allowed to establish IP connections to the `IpIamAuthenticConnectionProps.remoteNetworkEndpoint`_ over the `IpIamAuthenticConnectionProps.ipProtocol`_ and the defined local port range and remote port range.
   
   (**RS_MANI_00060**)


.. _Table__AR_MetaModel_IpIamRemoteSubject:
   
   +--------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                | **IpIamRemoteSubject**\ _`ARMetaClass_IpIamRemoteSubject`                                                                                                                                                                                                                                                                  |
   +==========================================================================+============================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                              | M2::AUTOSARTemplates::AdaptivePlatform::SCREIAM                                                                                                                                                                                                                                                                            |
   +--------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                 | This meta-class defines the proxy information about the remote node in case of general IP communication.                                                                                                                                                                                                                   |
   |                                                                          |                                                                                                                                                                                                                                                                                                                            |
   |                                                                          | **Tags:**                                                                                                                                                                                                                                                                                                                  |
   |                                                                          |                                                                                                                                                                                                                                                                                                                            |
   |                                                                          | atp.Status=draft                                                                                                                                                                                                                                                                                                           |
   |                                                                          |                                                                                                                                                                                                                                                                                                                            |
   |                                                                          | atp.recommendedPackage=IamRemoteSubjects                                                                                                                                                                                                                                                                                   |
   +--------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                 | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                     |
   |                                                                          |                                                                                                                                                                                                                                                                                                                            |
   |                                                                          | **ARElement**, ARObject, :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>`, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +--------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------+
   | **Attribute**                                                            | **Type**                                                                                                                                                                                                                               | **Mult.** | **Kind** | **Note**                                                   |
   +--------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------+
   | authenticConnectionProps\ _`IpIamRemoteSubject.authenticConnectionProps` | :ref:`IpIamAuthenticConnectionProps<ARMetaClass_IpIamAuthenticConnectionProps>`                                                                                                                                                        | \*        | aggr     | Definition of IP rules assigned to the IpIamRemoteSubject. |
   |                                                                          |                                                                                                                                                                                                                                        |           |          |                                                            |
   |                                                                          |                                                                                                                                                                                                                                        |           |          | **Tags:**\ atp.Status=draft                                |
   +--------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------+


.. _Table__AR_MetaModel_IpIamAuthenticConnectionProps:
   
   +-------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                     | **IpIamAuthenticConnectionProps**\ _`ARMetaClass_IpIamAuthenticConnectionProps`                                                                                                                   |
   +===============================================================================+===================================================================================================================================================================================================+
   | **Package**                                                                   | M2::AUTOSARTemplates::AdaptivePlatform::SCREIAM                                                                                                                                                   |
   +-------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                      | This meta-class defines a set of properties for IP connections in the context of IAM configuration.                                                                                               |
   |                                                                               |                                                                                                                                                                                                   |
   |                                                                               | **Tags:**\ atp.Status=draft                                                                                                                                                                       |
   +-------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                      | ARObject                                                                                                                                                                                          |
   +-------------------------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                 | **Type**                                                            | **Mult.** | **Kind** | **Note**                                                                                             |
   +-------------------------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------+
   | ipProtocol\ _`IpIamAuthenticConnectionProps.ipProtocol`                       | IPTransportProtocolEnum                                             | 0..1      | attr     | This attribute defines the relevant IP protocol.                                                     |
   |                                                                               |                                                                     |           |          |                                                                                                      |
   |                                                                               |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                          |
   +-------------------------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------+
   | localNetworkEndpoint\ _`IpIamAuthenticConnectionProps.localNetworkEndpoint`   | **EthernetPhysicalChannel**                                         | 0..1      | ref      | This reference defines an authentic local NetworkEndpoint in terms of IAM configuration.             |
   |                                                                               |                                                                     |           |          |                                                                                                      |
   |                                                                               |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                          |
   +-------------------------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------+
   | localPortRangeEnd\ _`IpIamAuthenticConnectionProps.localPortRangeEnd`         | PositiveInteger                                                     | 0..1      | attr     | This attribute restricts the traffic monitoring and defines an end value for the local port range.   |
   |                                                                               |                                                                     |           |          |                                                                                                      |
   |                                                                               |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                          |
   +-------------------------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------+
   | localPortRangeStart\ _`IpIamAuthenticConnectionProps.localPortRangeStart`     | PositiveInteger                                                     | 0..1      | attr     | This attribute restricts the traffic monitoring and defines a start value for the local port range.  |
   |                                                                               |                                                                     |           |          |                                                                                                      |
   |                                                                               |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                          |
   +-------------------------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------+
   | remoteNetworkEndpoint\ _`IpIamAuthenticConnectionProps.remoteNetworkEndpoint` | **EthernetPhysicalChannel**                                         | 0..1      | ref      | This reference defines an authentic remote NetworkEndpoint in terms of IAM configuration.            |
   |                                                                               |                                                                     |           |          |                                                                                                      |
   |                                                                               |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                          |
   +-------------------------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------+
   | remotePortRangeEnd\ _`IpIamAuthenticConnectionProps.remotePortRangeEnd`       | PositiveInteger                                                     | 0..1      | attr     | This attribute restricts the traffic monitoring and defines an end value for the remote port range.  |
   |                                                                               |                                                                     |           |          |                                                                                                      |
   |                                                                               |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                          |
   +-------------------------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------+
   | remotePortRangeStart\ _`IpIamAuthenticConnectionProps.remotePortRangeStart`   | PositiveInteger                                                     | 0..1      | attr     | This attribute restricts the traffic monitoring and defines a start value for the remote port range. |
   |                                                                               |                                                                     |           |          |                                                                                                      |
   |                                                                               |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                          |
   +-------------------------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------+


Remote subject in case of SecOC communication
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The identity information in the case of SecOC depends on the group of :ref:`Machine<ARMetaClass_Machine>`\ s that are sharing the same cryptographic key.

In other words, if a valid SecOC message is received with a given key it is given that only remote :ref:`Machine<ARMetaClass_Machine>`\ s that \`\`know the key'' were able to send the message. The key is associated with a DataId and defines the \`\`object'' in the access control model. If a message received for a given DataID cannot be validated, then it will be dropped. Therefore, the access control between the remote subject and local object is taking place.

To summarize, the modeling of a Remote subject in case of SecOC cannot provide additional benefit neither by increasing the granularity of the subject identification nor providing new enforcement of rules on the object.

