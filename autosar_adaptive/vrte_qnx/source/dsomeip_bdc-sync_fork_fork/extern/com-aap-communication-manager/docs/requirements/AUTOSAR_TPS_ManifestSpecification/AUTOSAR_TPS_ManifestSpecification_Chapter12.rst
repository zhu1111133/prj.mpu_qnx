**************************
Signal-based communication
**************************


.. _SignalbasedCommunicationOverview:

Overview
========

The applications on the adaptive platform communicate with each other in a service-oriented manner. But there is also a use case where applications on the *AUTOSAR adaptive platform* need to communicate with software-components running on the *AUTOSAR classic platform*.

If the remote ECU on the *AUTOSAR classic platform* communicates via SOME/IP in a service-oriented manner and uses the SOME/IP transformer to serialize its data, then the communication with the :ref:`Machine<ARMetaClass_Machine>` on the *AUTOSAR adaptive platform* can be established directly without any adaptations of neither the ECU nor the :ref:`Machine<ARMetaClass_Machine>`.

If the counterpart on the *AUTOSAR classic platform* ECU communicates using signal-based communication over, e.g., CAN or FlexRay, the translation of the signal-based content into :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s needs to be established. The preconditions for this use-case are defined in section `Signal-based prerequisites`_.

Such a `signal/service translation`_ may happen in a Gateway that is implemented on an ECU on the *AUTOSAR classic platform*. Such a solution is out of scope of this document since it is handled using the *AUTOSAR classic platform* configuration means. This approach is defined in the System Template specification for the Classic platform **DOC_TPS_2d_SystemTemplate**. It is up to the vehicle architecture design to choose whether the `signal/service translation`_ shall be implemented on a Classic platform ECU or on an Adaptive platform Machine.

Another alternative for this translation is to happen directly on the :ref:`Machine<ARMetaClass_Machine>` on the *AUTOSAR adaptive platform* by an Application that is running in the Process, as sketched in `signal-service-translation in Application on Adaptive Machine`_.

This Application communicates with other applications on the *AUTOSAR adaptive platform* in the service-oriented way over ara::com; but it is also able to transmit and receive **ISignal**\ s as well as communicate signal-based with remote ECUs on the *AUTOSAR classic platform*.

In order to make this possible, software that conforms to the specification of the COM stack on the *AUTOSAR classic platform* needs to be executed on the :ref:`Machine<ARMetaClass_Machine>` on the *AUTOSAR adaptive platform*.

For the configuration of this software, the System Description based on the System Template on the *AUTOSAR classic platform* is used that contains a communication matrix description with **Pdu**\ s and **ISignal**\ s.

This chapter introduces a modeling that creates a bridge between the service-oriented communication based on :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s of the *AUTOSAR adaptive platform* and the signal-based communication involving the definition of **Pdu**\ s and **ISignal**\ s that are used on the *AUTOSAR classic platform*.

The `signal/service translation`_ mapping, together with the *AUTOSAR classic platform* System Description, allows to configure the communication between a :ref:`Machine<ARMetaClass_Machine>` on the *AUTOSAR adaptive platform* and an ECU on the *AUTOSAR classic platform*. Please note that in a setup like the one sketched in `signal-service-translation in Application on Adaptive Machine`_, the *AUTOSAR classic platform* System Description would also contain a Pdu or Signal Gateway configuration between the Ethernet and the CAN network to forward the PDUs between the networks.

.. _`signal-service-translation in Application on Adaptive Machine`:

.. figure:: img/SignalToServiceTranslation.png
   
   `signal-service-translation`_ in Application on Adaptive Machine
   
The *translated service instance* is accessed from the application software using the ara::com API. The translation is designed as a *network binding* similar to the binding of *SOME/IP*. So the communication direction is

- if the signal-based payload is received by the :ref:`Machine<ARMetaClass_Machine>` then the application software has a **RPortPrototype**
- if the signal-based payload is sent by the :ref:`Machine<ARMetaClass_Machine>` then the application software has a **PPortPrototype**.

Another approach for the usage of `signal/service translation`_ is the interaction of a Classic AUTOSAR Instance and an Adaptive AUTOSAR Instance running on the same virtualization technology.

In such a setup, the IPC technology is able to transport :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`\ s between the two platform instances. It is not defined whether the IPC technology requires any Message Header (according to section `Message Header`_\ ) being part of the payload. Thus, no dedicated configuration for this Message Header (specifically the configuration of the Header ID) is required in case this information can already be derived from the protocol information of the underlying IPC technology (e.g. dedicated IPC channels for different messages).

Figure `signal/service translation using IPC technology`_ sketches an example setup where a virtualization technology enables the transport of messages between a Classic and an Adaptive Platform instance.

.. _`signal/service translation using IPC technology`:

.. figure:: img/SignalToServiceTranslation_IPC.png
   
   `signal/service translation`_ using IPC technology
   
Based on the `signal/service translation`_ network binding there are several approaches for further processing the translated information (illustrated in figure `signal/service translation and PassThroughConnector`_\ ):

- The application software on the *AUTOSAR adaptive platform* directly consumes/produces the translated service (1) 
  
  This is the typical approach if there is only one piece of application software on the *AUTOSAR adaptive platform* interested in the translated data.
- The application software on the *AUTOSAR adaptive platform* manages and performs a functional routing (2) 
  
  This is the approach if the translated data shall be available as a service again for further processing. Here it is up to the implementation of the application software on the *AUTOSAR adaptive platform* how the translated data is routed to the secondary service, especially whether data combination and data conversion are applied.
- Pass Through Connectors: The translated service is passed through to be available to further application software on the *AUTOSAR adaptive platform*. This is the approach if there exist several further application software on the *AUTOSAR adaptive platform* which are using the translated service. In this case the translation only has be performed once. Two cases can be distinguished:

  - The translated service and the secondary service use the same :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` (3)
  - The translated service and the secondary service use different (but compatible) :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s (4)


.. _`signal/service translation and PassThroughConnector`:

.. figure:: img/SignalToServiceTranslation_PassThrough.png
   
   `signal/service translation`_ and PassThroughConnector
   
The methodological approach is that out of the `signal/service translation`_ mapping descriptions it is possible to automatically generate the network binding code for the `signal/service translation`_.

If there is a **CompositionSwComponentType** defined with :ref:`PassThroughSwConnector<ARMetaClass_PassThroughSwConnector>`\ s then also the **AdaptiveApplicationSwComponentType** implementing the pass through behavior can be generated (see section `Translation pass-through composition`_\ ).

Please note that the configuration of such signal-based communication on an adaptive machine may be solved in two different ways:

#. The communication matrix definition (ARXML System Description) and the `signal/service translation`_ mapping is available on the target machine and is interpreted at run-time (like the manifest approach).
#. The communication matrix definition (ARXML System Description) and the `signal/service translation`_ mapping is built off-board and the application executable gets uploaded to the target :ref:`Machine<ARMetaClass_Machine>` in response to changes in the communication matrix.

The **Executable** utilizing the `signal/service translation`_ and/or implementing the :ref:`PassThroughSwConnector<ARMetaClass_PassThroughSwConnector>`\ s is considered to belong to the **APPLICATION_LEVEL** domain as defined in **STK_CONSTR_1605**. This also applies to cases where the code implementing the :ref:`PassThroughSwConnector<ARMetaClass_PassThroughSwConnector>`\ s has been generated automatically by some tooling.

.. stake_req:: Translation-Executable Identifiable.category
   :id: STK_TPS_MANI_03643
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The **Identifiable.category** value of the **Executable** utilizing the `signal/service translation`_ and/or implementing the :ref:`PassThroughSwConnector<ARMetaClass_PassThroughSwConnector>`\ s shall be set to **APPLICATION_LEVEL**.
   
   (**RS_MANI_00063**)

The following terminology is used in the context of `signal/service translation`_:

_`signal/service translation`\ *Signal/service translation* defines the feature this chapter is concerned with. It does not prescribe a specific translation direction.

_`signal-service-translation`\ *Signal-service-translation* defines the translation direction from a signal-based to a service oriented representation.

_`service-signal-translation`\ *Service-signal-translation* defines the translation direction from a service oriented to a signal-based representation.


Signal-based prerequisites
==========================

The identification of the received and sent messages and their actual length needs to be determined for each individual **Pdu**. Depending on the transport technology and configuration, a Message Header might be required. If the transport technology can determine the kind of **Pdu** and the length out of its protocol information, then the Message Header may be omitted.

If a custom transport technology is used (e.g. IPC between a Classic Platform instance and an Adaptive Platform instance), it depends on that specific transport technology whether a Message Header and length information is required or not.

As the sole communication network currently supported is *Ethernet*, the **Pdu**\ s have to be transported on that network.

Although there is in theory the possibility to directly put the **Pdu** on the *Ethernet*, this approach would require an individual *Socket* per **Pdu**. This is an approach where especially Classic platform ECUs do not have enough resources available to allow individual *Socket*\ s per **Pdu**. Nevertheless, there is also support by the `signal/service translation`_ to have no Message Header defined for *Ethernet* transport.

In case of *Ethernet* transport and the approach of several **Pdu**\ s sharing a *Socket*, there is a need to use a dedicated Message Header per **Pdu**. This is illustrated in figure `Network architecture for signal-service-translation`_. The Classic Platform ECU routes the **Pdu**\ s from a *CAN* network to the *Ethernet*.

.. _`Network architecture for signal-service-translation`:

.. figure:: img/SignalToServiceTranslation_GatewayPrerequisite.png
   
   Network architecture for signal-service-translation
   
In order to have efficient transport of many **Pdu**\ s on *Ethernet* additionally the *SOME/IP* collection mechanism may be used (i.e. definition of **SocketConnectionIpduIdentifier.pduCollectionTrigger**, **SocketConnectionIpduIdentifier.pduCollectionSemantics**, **SocketConnectionIpduIdentifier.pduCollectionPduTimeout**\ ).


Message Header
--------------

In case of *Ethernet* transport and the approach of several **Pdu**\ s sharing a *Socket*, the identification of the received and sent messages is done using a 64 bit wide Message Header. This Message Header is composed of a 32 bit wide Message ID and a 32 bit wide Message Length field.

.. stake_req:: signal/service translation header format
   :id: STK_TPS_MANI_03652
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to SOMEIP
   :tags: DELEGATED
   
   If a Message Header is used then the message-transporting signal-based **Pdu**\ s shall have a 32 bit wide Message ID field and a 32 bit wide Message Length field.
   
   (**RS_MANI_00063**)

.. stake_req:: signal/service translation header endianness
   :id: STK_TPS_MANI_03653
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to SOMEIP
   :tags: DELEGATED
   
   The header of a message-transporting signal-based **Pdu**\ s shall be encoded in big endian.
   
   (**RS_MANI_00063**)

There are three variants supported by the `signal/service translation`_ approach how the Message Header is interpreted:

   - **Partial SOME/IP Header** 
      : _`Partial SOME/IP Header` 32 bit wide Message ID field and 32 bit wide Length field (just Message ID and Length, then signal-based payload. Message ID according to the rules of SOME/IP: ServiceId and EventId)
      
   - **Arbitrary Message Header** 
      : _`Arbitrary Message Header` 32 bit wide Message ID field and 32 bit wide Length field (e.g. CAN-Id taken as Message Id) with signal-based payload
      
   - **No Message Header** 
      : _`No Message Header` No standardized Message Header is defined.
      

In figure `SOME/IP Message Header Format`_, the *Full SOME/IP Header* is shown for illustration purposes. In the context of `signal/service translation`_ the *Full SOME/IP Header* is not used. The *Signal-Based Header* can either be configured according to the `Partial SOME/IP Header`_, the `Arbitrary Message Header`_, or the `No Message Header`_ approach.

.. _`SOME/IP Message Header Format`:

.. figure:: img/SignalToServiceTranslation_MessageHeaderFormat.png
   
   SOME/IP Message Header Format
   
Which Message Header variant is used for a dedicated message is defined according to the input configuration:

.. stake_req:: Definition of Partial SOME/IP Header ID
   :id: STK_TPS_MANI_03654
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If there is a :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` of **Identifiable.category** *SIGNALBASED_WITH_HEADER* defined for the `signal-service-translation`_ (resp. :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` for the `service-signal-translation`_\ ), then the Message ID shall be interpreted according to the SOME/IP Message ID rules. Namely the Message ID is composed of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ **SomeipServiceInterfaceDeployment.serviceInterfaceId** and the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ **SomeipEventDeployment.eventId**.
   
   (**RS_MANI_00063**)

   .. note:: This requirement was fully delegated from SOMEIP to COM. Not implemented, could not find any check against SIGNALBASED_NO_HEADER.

.. stake_req:: Definition of Arbitrary Message Header ID
   :id: STK_TPS_MANI_03577
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If there is a :ref:`RequiredUserDefinedServiceInstance<ARMetaClass_RequiredUserDefinedServiceInstance>` of **Identifiable.category** *SIGNALBASED_WITH_HEADER* defined for the `signal-service-translation`_ (resp. :ref:`ProvidedUserDefinedServiceInstance<ARMetaClass_ProvidedUserDefinedServiceInstance>` for the `service-signal-translation`_\ ), then the Message ID shall be taken from the **SocketConnectionIpduIdentifier**.\ **SocketConnectionIpduIdentifier.headerId** attribute.
   
   (**RS_MANI_00063**)

   .. note:: Not implemented, related SWS_CM requirements regarding RequiredUserDefinedServiceInstance are set to new/changed, also no check could be found against SIGNALBASED_WITH_HEADER

.. stake_req:: SocketConnectionIpduIdentifier.headerId required in case of Arbitrary Message Header
   :id: STK_CONSTR_3650
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to STUDIO
   :tags: DELEGATED
   
   If [:need:`STK_TPS_MANI_03577`] applies, then the respective **SocketConnectionIpduIdentifier**.\ **SocketConnectionIpduIdentifier.headerId** shall be defined.

   .. note:: Low priority for STUDIO since [:need:`STK_TPS_MANI_03577`] is not implemented

There is also the possibility to define the `No Message Header`_ option:

.. stake_req:: Definition of No Message Header - implicit SOME/IP Message Identification
   :id: STK_TPS_MANI_03655
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to SOMEIP
   :tags: DELEGATED
   
   If there is a :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` of **Identifiable.category** *SIGNALBASED_NO_HEADER* defined for the `signal-service-translation`_ (resp. :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` for the `service-signal-translation`_\ ), then no Message Header shall be used. In this case it is either possible to derive the Message identification from the assignment to unambiguous communication channels or the Message identification is derived from protocol information of the underlying IPC technology.
   
   (**RS_MANI_00063**)

.. stake_req:: Definition of No Message Header - implicit Arbitrary Message Identification
   :id: STK_TPS_MANI_03656
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to SOMEIP
   :tags: DELEGATED
   
   If there is a :ref:`RequiredUserDefinedServiceInstance<ARMetaClass_RequiredUserDefinedServiceInstance>` of **Identifiable.category** *SIGNALBASED_NO_HEADER* defined for the `signal-service-translation`_ (resp. :ref:`ProvidedUserDefinedServiceInstance<ARMetaClass_ProvidedUserDefinedServiceInstance>` for the `service-signal-translation`_\ ), then no Message Header shall be used. In this case it is either possible to derive the Message identification from the assignment to unambiguous communication channels or the Message identification is derived from protocol information of the underlying IPC technology.
   
   (**RS_MANI_00063**)


Signal-based Deployment
=======================

The signal-service-translation is embedded in the *SOME/IP* deployment using :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`. The attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ **SomeipEventDeployment.serializer** defines whether the **SerializationTechnologyEnum.someip** or the **SerializationTechnologyEnum.signalBased** serialization shall be used for a specific **ServiceInterface.event** (see also figure **SOME/IP deployment of ServiceInterface**\ ).

.. stake_req:: Signal-based ServiceInterface binding over Ethernet
   :id: STK_TPS_MANI_03578
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   In case of signal-based communication over *Ethernet* the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` is used to define the **Pdu** transport over the network.
   
   (**RS_MANI_00063**)

This aspect is described in section `Signal-based prerequisites`_.

.. _`Example of 1 PPortPrototype mapped to one VLAN`:

.. figure:: img/Scenario_1PPort_1VLAN.png
   
   Example of 1 **PPortPrototype** mapped to one VLAN
   
.. stake_req:: Signal-based ServiceEventDeployment over Ethernet
   :id: STK_TPS_MANI_03579
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to SOMEIP
   :tags: DELEGATED

   .. note:: Verified in SOMEIP.
   
   If the attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ **SomeipEventDeployment.serializer** equals **SerializationTechnologyEnum.signalBased** then the **ServiceInterface.event** referenced by :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>`.\ **ServiceEventDeployment.event** shall be handled using signal-service-translation.
   
   (**RS_MANI_00063**)

Figure `Example of 1 PPortPrototype mapped to one VLAN`_ illustrates a use-case where a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` has two :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`\ s, one with **SerializationTechnologyEnum.signalBased** **SomeipEventDeployment.serializer** technology and one with **SerializationTechnologyEnum.someip**.

The translation use-case is defined by having one **RPortPrototype** receiving the **SerializationTechnologyEnum.signalBased** serialized messages and one **PPortPrototype** providing the **SerializationTechnologyEnum.someip** serialized service.


`signal/service translation`_ Mapping
=====================================

This chapter describes the mapping of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` elements of a specific :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` to :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`\ s.

Note that according to [:need:`STK_TPS_MANI_03555`] the same Ethernet socket (via :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`, :ref:`PduTriggering<ARMetaClass_PduTriggering>`, and **SocketConnection**\ ) may be used for signal-based and service-oriented communication at the same time.

This allows to define one service instance which consists of events with different serialization technologies (i.e. **SerializationTechnologyEnum.someip** and **SerializationTechnologyEnum.signalBased**\ ).

.. stake_req:: No signal/service translation for methods
   :id: STK_TPS_MANI_03627
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   As Methods and Field getter/setter are already serialized using the **SerializationTechnologyEnum.someip** serialization there is no need for `signal/service translation`_ for them.
   
   (**RS_MANI_00029**)

   .. note:: No implementation for S2S Methods

Therefore, Methods and Field getter/setter are directly accessible using ara::com via the *Signal Based Network Binding* as defined in Communication Management **DOC_SWS_2d_CommunicationManagement**. For passing methods through refer to section `Translation pass-through composition`_.


Direction of `signal/service translation`_ Mapping
--------------------------------------------------

The definition of the translation mappings has no explicitly modeled direction (has no source or target point of view). Each individual mapping (\ **AbstractSignalBasedToISignalTriggeringMapping**\ ) takes one element from a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` and one :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`.

.. stake_req:: Determination of translation direction
   :id: STK_TPS_MANI_03635
   :status: accepted
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The translation direction is determined by
   
   - the **CommConnectorPort.communicationDirection** of the referenced **ISignalPort** which is referenced by the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`
   - the kind of service instance which is referenced from the :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` in the role **ServiceInstanceToSignalMapping.serviceInstance**. It can be either a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` or a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>`.

   (**RS_MANI_00029**)

   .. note:: Missing DdsRequiredServiceInstance, DdsProvidedServiceInstance and in ServiceInstanceToSignalMapping missing usage of UserDefinedProvidedServiceInstance/UserDefinedRequiredServiceInstance

.. stake_req:: Consistent ISignal communication direction CommunicationDirectionType.in and RequiredApServiceInstance
   :id: STK_CONSTR_3636
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to STUDIO
   :tags: DELEGATED
   
   .. note:: High priority for STUDIO, ServiceInstanceToSignalMapping is present for SOMEIP required/provided service instances

   If the :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>`.\ **ServiceInstanceToSignalMapping.serviceInstance** refers to a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` then any :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>`.\ **ServiceInstanceToSignalMapping.eventElementMapping** (respectively :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>`.\ **ServiceInstanceToSignalMapping.fieldMapping**\ ) shall refer to an :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` which in turn refers to an **ISignalPort** with **CommConnectorPort.communicationDirection** equal to **CommunicationDirectionType.in**.

.. stake_req:: Consistent ISignal communication direction CommunicationDirectionType.out and ProvidedApServiceInstance
   :id: STK_CONSTR_3637
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to STUDIO
   :tags: DELEGATED

   .. note:: High priority for STUDIO, ServiceInstanceToSignalMapping is present for SOMEIP required/provided service instances
   
   If the :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>`.\ **ServiceInstanceToSignalMapping.serviceInstance** refers to a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` then any :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>`.\ **ServiceInstanceToSignalMapping.eventElementMapping** (respectively :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>`.\ **ServiceInstanceToSignalMapping.fieldMapping**\ ) shall refer to an :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` which in turn refers to an **ISignalPort** with **CommConnectorPort.communicationDirection** equal to **CommunicationDirectionType.out**.


.. _Table__AR_MetaModel_ServiceInstanceToSignalMapping:
   
   +----------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                  | **ServiceInstanceToSignalMapping**\ _`ARMetaClass_ServiceInstanceToSignalMapping`                                                                                                                                                                                                                               |
   +============================================================================+=================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                                | M2::AUTOSARTemplates::AdaptivePlatform::SignalBasedCommunication                                                                                                                                                                                                                                                |
   +----------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                   | This meta-class is defined for a specific ServiceInstance and contains the mappings of elements of a ServiceInterface for which the ServiceInstance is defined to individual ISignalTriggerings.                                                                                                                |
   |                                                                            |                                                                                                                                                                                                                                                                                                                 |
   |                                                                            | **Tags:**                                                                                                                                                                                                                                                                                                       |
   |                                                                            |                                                                                                                                                                                                                                                                                                                 |
   |                                                                            | atp.Status=draft                                                                                                                                                                                                                                                                                                |
   |                                                                            |                                                                                                                                                                                                                                                                                                                 |
   |                                                                            | atp.recommendedPackage=ServiceInstanceToSignalMapping                                                                                                                                                                                                                                                           |
   +----------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                   | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                          |
   +----------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                              | **Type**                                                                                                                | **Mult.** | **Kind** | **Note**                                                                                                                                                       |
   +----------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | eventElementMapping\ _`ServiceInstanceToSignalMapping.eventElementMapping` | **SignalBasedEventElementToISignalTriggeringMapping**                                                                   | \*        | aggr     | Mapping of an event or an element inside of the event to an ISignalTriggering.                                                                                 |
   |                                                                            |                                                                                                                         |           |          |                                                                                                                                                                |
   |                                                                            |                                                                                                                         |           |          | **Tags:**\ atp.Status=draft                                                                                                                                    |
   +----------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | fieldMapping\ _`ServiceInstanceToSignalMapping.fieldMapping`               | **SignalBasedFieldToISignalTriggeringMapping**                                                                          | \*        | aggr     | Mapping of a field to ISignalTriggerings.                                                                                                                      |
   |                                                                            |                                                                                                                         |           |          |                                                                                                                                                                |
   |                                                                            |                                                                                                                         |           |          | **Tags:**\ atp.Status=draft                                                                                                                                    |
   +----------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | methodMapping\ _**ServiceInstanceToSignalMapping.methodMapping**           | :ref:`SignalBasedMethodToISignalTriggeringMapping<ARMetaClass_SignalBasedMethodToISignalTriggeringMapping>`             | 0..1      | aggr     | Mapping of a method to ISignalTriggerings.                                                                                                                     |
   |                                                                            |                                                                                                                         |           |          |                                                                                                                                                                |
   |                                                                            |                                                                                                                         |           |          | **Tags:**\ atp.Status=draft                                                                                                                                    |
   +----------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | serviceInstance\ _`ServiceInstanceToSignalMapping.serviceInstance`         | :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>`                                     | 0..1      | ref      | Reference to a ServiceInstance from which the corresponding ServiceInterface elements will be transported in the signal-based way over a communication medium. |
   |                                                                            |                                                                                                                         |           |          |                                                                                                                                                                |
   |                                                                            |                                                                                                                         |           |          | **Tags:**\ atp.Status=draft                                                                                                                                    |
   +----------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | triggerMapping\ _**ServiceInstanceToSignalMapping.triggerMapping**         | **SignalBasedTriggerToISignalTriggeringMapping**                                                                        | \*        | aggr     | Mapping of a trigger to an ISignalTriggering.                                                                                                                  |
   |                                                                            |                                                                                                                         |           |          |                                                                                                                                                                |
   |                                                                            |                                                                                                                         |           |          | **Tags:**\ atp.Status=draft                                                                                                                                    |
   +----------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+

The :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` refers to an :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` and thereby defines which **AdaptivePlatformServiceInstance.serviceInterfaceDeployment** elements will be mapped by the aggregated **ServiceInstanceToSignalMapping.eventElementMapping**, **ServiceInstanceToSignalMapping.methodMapping** and/or **ServiceInstanceToSignalMapping.fieldMapping** to :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`\ s. This is described in detail in the following chapters.

The :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` which refers to the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` (which in turn is referenced by the :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>`\ ) defines on which :ref:`CommunicationConnector<ARMetaClass_CommunicationConnector>` (i.e. network / VLAN) the signal based communication shall be performed.

.. stake_req:: Relation of ServiceInstanceToSignalMapping and CommunicationConnector
   :id: STK_TPS_MANI_03629
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` referring to the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` defines on which :ref:`CommunicationConnector<ARMetaClass_CommunicationConnector>` the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` shall be communicated. If a :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` refers to the same :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` then the signal based communication shall be performed on the referenced :ref:`CommunicationConnector<ARMetaClass_CommunicationConnector>`.
   
   (**RS_MANI_00029**)

   .. note:: UserDefinedCommunicationConnector and EthernetCommunicationConnector are both present in ARXML and used
 
.. _`Relation of ServiceInstanceToSignalMapping and CommunicationConnector`:

.. figure:: img/AR_Metamodel_DOC_SignalBasedCommunicationConnector.png
   
   Relation of :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` and :ref:`CommunicationConnector<ARMetaClass_CommunicationConnector>`
   

SignalBasedEvent Mapping
------------------------

It is required that every **ServiceInterface.event** with **SerializationTechnologyEnum.signalBased** serialization has a :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` defined.

.. _`Mapping of Event elements to ISignals`:

.. figure:: img/AR_Metamodel_DOC_SignalBasedEventToISignalMapping.png
   
   Mapping of Event elements to ISignals
   
.. stake_req:: Existence of ServiceInstanceToSignalMapping for an ServiceInterface.event with SerializationTechnologyEnum.signalBased serialization
   :id: STK_CONSTR_3550
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to STUDIO
   :tags: DELEGATED

   .. note:: High priority for STUDIO, SomeipEventDeployment is used
   
   If an **ServiceInterface.event** is referenced by a :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>` in the role **ServiceEventDeployment.event** and the attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ **SomeipEventDeployment.serializer** is set to **SerializationTechnologyEnum.signalBased** then a :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` shall exist with **ServiceInstanceToSignalMapping.eventElementMapping** referring to the **ServiceInterface.event** in the role **SignalBasedEventElementToISignalTriggeringMapping.dataPrototypeInServiceInterfaceRef**.

In case of composite payload it is important that the mapping definition is complete from the target point of view:

.. stake_req:: Full mapping of target ISignalGroup
   :id: STK_CONSTR_3551
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to STUDIO
   :tags: DELEGATED

   .. note:: High priority for STUDIO, ISignalGroup is used in ecucfgdsl
   
   If an :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` is part of a :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` and the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` refers to an **ISignalPort** with **CommConnectorPort.communicationDirection** equals **CommunicationDirectionType.out** and the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` refers to an **ISignalGroup** in the role **ISignalTriggering.iSignalGroup** then a **SignalBasedEventElementToISignalTriggeringMapping** shall exist for every **ISignal** referenced by the **ISignalGroup** in the role **ISignalGroup.iSignal**.

.. stake_req:: Full mapping of target ServiceInterface.event
   :id: STK_CONSTR_3552
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to STUDIO
   :tags: DELEGATED

   .. note:: High priority for STUDIO
   
   If the :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` refers to a :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` and the **SignalBasedEventElementToISignalTriggeringMapping.dataPrototypeInServiceInterfaceRef** refers to a :ref:`DataPrototype<ARMetaClass_DataPrototype>` which is part of a composite data type then a **SignalBasedEventElementToISignalTriggeringMapping** shall exist for every :ref:`DataPrototype<ARMetaClass_DataPrototype>` that is part of the composite data type.

.. stake_req:: ServiceInterface.ServiceInterface.event to ISignalTriggering mapping
   :id: STK_TPS_MANI_03124
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The **SignalBasedEventElementToISignalTriggeringMapping** meta-class provides the ability to map a :ref:`DataPrototype<ARMetaClass_DataPrototype>` defined in the context of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` to one :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` of the **ISignal** or **ISignalGroup**.
   
   (**RS_MANI_00029**)

   .. note:: Used in BT_S2S test


.. _Table__AR_MetaModel_SignalBasedEventElementToISignalTriggeringMapping:
   
   +-----------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                                                   | **SignalBasedEventElementToISignalTriggeringMapping**\ _`ARMetaClass_SignalBasedEventElementToISignalTriggeringMapping`                                                                                                                                                                               |
   +=============================================================================================================================+=======================================================================================================================================================================================================================================================================================================+
   | **Package**                                                                                                                 | M2::AUTOSARTemplates::AdaptivePlatform::SignalBasedCommunication                                                                                                                                                                                                                                      |
   +-----------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                                                    | This meta-class defines the mapping of a ServiceInterface event or an element that is defined inside of the event in case that the datatype is composite to an ISignalTriggering.                                                                                                                     |
   |                                                                                                                             |                                                                                                                                                                                                                                                                                                       |
   |                                                                                                                             | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                           |
   +-----------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                                                    | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                           |
   |                                                                                                                             |                                                                                                                                                                                                                                                                                                       |
   |                                                                                                                             | ARObject, **AbstractSignalBasedToISignalTriggeringMapping**, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                        |
   +-----------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                                                               | **Type**                                                                                  | **Mult.** | **Kind** | **Note**                                                                                                                                                                           |
   +-----------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | dataPrototypeInServiceInterfaceRef\ _`SignalBasedEventElementToISignalTriggeringMapping.dataPrototypeInServiceInterfaceRef` | **DataPrototypeInServiceInterfaceRef**                                                    | 1         | aggr     | Reference to a DataPrototype or to an internal structure of a DataPrototype in the context of a ServiceInterface.                                                                  |
   |                                                                                                                             |                                                                                           |           |          |                                                                                                                                                                                    |
   |                                                                                                                             |                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                        |
   +-----------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | filter\ _`SignalBasedEventElementToISignalTriggeringMapping.filter`                                                         | **DataFilter**                                                                            | 0..1      | aggr     | Defines an optional filter to be applied during translation.                                                                                                                       |
   |                                                                                                                             |                                                                                           |           |          |                                                                                                                                                                                    |
   |                                                                                                                             |                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                        |
   +-----------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | iSignalTriggering\ _`SignalBasedEventElementToISignalTriggeringMapping.iSignalTriggering`                                   | :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`                                   | 0..1      | ref      | Reference to the ISignalTriggering that is used to transport a piece of data of an event that is defined in a ServiceInterface in a signal-based way over a communication channel. |
   |                                                                                                                             |                                                                                           |           |          |                                                                                                                                                                                    |
   |                                                                                                                             |                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                        |
   +-----------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | transmissionTrigger\ _`SignalBasedEventElementToISignalTriggeringMapping.transmissionTrigger`                               | Boolean                                                                                   | 0..1      | attr     | Defines whether the source element triggers the sending of the respective payload.                                                                                                 |
   |                                                                                                                             |                                                                                           |           |          |                                                                                                                                                                                    |
   |                                                                                                                             |                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                        |
   +-----------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

In the example sketched in `Example for a mapping of event content to a Signal`_ the *TestEvent* in the *TestServiceInterface* is of type *struct1* that consists of a primitive element *a* and struct *b*. The struct *b* consists of the primitive elements *x*, *y* and *z*.

One :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` with several **SignalBasedEventElementToISignalTriggeringMapping**\ s is necessary to map the *TestEvent* to the corresponding :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`\ s.

One **SignalBasedEventElementToISignalTriggeringMapping** maps the :ref:`DataPrototype<ARMetaClass_DataPrototype>` that represents the *TestEvent* to an :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` of an **ISignalGroup**. Here the **DataPrototypeInServiceInterfaceRef.dataPrototype** role of **DataPrototypeInServiceInterfaceRef** is used to refer to the **DataPrototypeInServiceInterfaceInstanceRef.targetDataPrototype** according to the rules defined in [:need:`STK_TPS_MANI_01136`] and [:need:`STK_TPS_MANI_01137`].

Additional **SignalBasedEventElementToISignalTriggeringMapping**\ s are necessary to map the primitive :ref:`DataPrototype<ARMetaClass_DataPrototype>`\ s *a*, *x*, *y* and *z* to :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`\ s of **ISignal**\ s located in the **ISignalGroup**.

The example shows the mapping of *z* to the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`. Here the **DataPrototypeInServiceInterfaceRef.elementInImplDatatype** role of **DataPrototypeInServiceInterfaceRef** is used to refer to the **PortInterfaceElementInImplementationDatatypeRef.targetDataPrototype** since it refers to the internal structure of an **AutosarDataPrototype** which is typed by a :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>`. The context of this reference is defined by the *TestEvent* and struct *b*.

.. _`Example for a mapping of event content to a Signal`:

.. figure:: img/AR_MetaModel_DOC_ServiceInstanceToSignal_EventMapping_z.png
   
   Example for a mapping of event content to a Signal
   

SignalBasedTrigger Mapping
--------------------------

It is required that every **ServiceInterface.trigger** with **SerializationTechnologyEnum.signalBased** serialization has a :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` defined:

.. stake_req:: Existence of ServiceInstanceToSignalMapping for an ServiceInterface.trigger with SerializationTechnologyEnum.signalBased serialization
   :id: STK_CONSTR_5318
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to STUDIO
   :tags: DELEGATED

   .. note:: Low priority for STUDIO, could not find trigger reference in SomeipEventDeployment
   
   If a **ServiceInterface.trigger** is referenced by a :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>` in the role **ServiceInterface.trigger** and the attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ **SomeipEventDeployment.serializer** is set to **SerializationTechnologyEnum.signalBased** then a :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` shall exist with **ServiceInstanceToSignalMapping.triggerMapping** referring to the **ServiceInterface.trigger** in the role **SignalBasedTriggerToISignalTriggeringMapping.trigger**.

.. stake_req:: ServiceInterface.ServiceInterface.trigger to ISignalTriggering mapping
   :id: STK_TPS_MANI_03287
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The **SignalBasedTriggerToISignalTriggeringMapping** meta-class provides the ability to map a **ServiceInterface.trigger** defined in the context of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` to one :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` of the **ISignal**.
   
   (**RS_MANI_00063**)

   .. note:: Could not find trigger reference in SomeipEventDeployment

.. _`Mapping of a Trigger to an ISignal`:

.. figure:: img/AR_Metamodel_DOC_SignalBasedTriggerToISignalMapping.png
   
   Mapping of a Trigger to an ISignal
   
Please note that [1198] and [1199] that are defined in the System Template specification **DOC_TPS_2d_SystemTemplate** apply for the **ISignal** to which the **ServiceInterface.trigger** is mapped via the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` by the **SignalBasedTriggerToISignalTriggeringMapping**. This means that the **ISignal.length** of the **ISignal** shall be 0 and an update bit shall be defined for the **ISignal** in case that no **DataTransformation** is used.


.. _Table__AR_MetaModel_SignalBasedTriggerToISignalTriggeringMapping:
   
   +--------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                            | **SignalBasedTriggerToISignalTriggeringMapping**\ _`ARMetaClass_SignalBasedTriggerToISignalTriggeringMapping`                                                                                                                                       |
   +======================================================================================+=====================================================================================================================================================================================================================================================+
   | **Package**                                                                          | M2::AUTOSARTemplates::AdaptivePlatform::SignalBasedCommunication                                                                                                                                                                                    |
   +--------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                             | This meta-class defines the mapping of a ServiceInterface trigger to an ISignalTriggering.                                                                                                                                                          |
   |                                                                                      |                                                                                                                                                                                                                                                     |
   |                                                                                      | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                         |
   +--------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                             | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                         |
   |                                                                                      |                                                                                                                                                                                                                                                     |
   |                                                                                      | ARObject, **AbstractSignalBasedToISignalTriggeringMapping**, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                      |
   +--------------------------------------------------------------------------------------+---------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                        | **Type**                                                | **Mult.** | **Kind** | **Note**                                                                                                                                                           |
   +--------------------------------------------------------------------------------------+---------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | iSignalTriggering\ _`SignalBasedTriggerToISignalTriggeringMapping.iSignalTriggering` | :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` | 0..1      | ref      | Reference to the ISignalTriggering that is used to transport the trigger that is defined in a ServiceInterface in a signal-based way over a communication channel. |
   |                                                                                      |                                                         |           |          |                                                                                                                                                                    |
   |                                                                                      |                                                         |           |          | **Tags:**\ atp.Status=draft                                                                                                                                        |
   +--------------------------------------------------------------------------------------+---------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | trigger\ _`SignalBasedTriggerToISignalTriggeringMapping.trigger`                     | :ref:`Trigger<ARMetaClass_Trigger>`                     | 0..1      | ref      | Reference to a trigger defined in the context of a ServiceInterface.                                                                                               |
   |                                                                                      |                                                         |           |          |                                                                                                                                                                    |
   |                                                                                      |                                                         |           |          | **Tags:**\ atp.Status=draft                                                                                                                                        |
   +--------------------------------------------------------------------------------------+---------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+


SignalBasedField Mapping
------------------------

.. stake_req:: ServiceInterface.ServiceInterface.field mapping to ISignalTriggerings
   :id: STK_TPS_MANI_03126
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The **SignalBasedFieldToISignalTriggeringMapping** meta-class provides the ability to map a **ServiceInterface.field**
   
   - to one :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` for the **ISignalGroup** representing the Notifier or
   - to one :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` for the **ISignal** representing the primitive Notifier element or
   - to one :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` for the **ISignal** representing the Getter-Call and one :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` for the **ISignal** representing the Getter-Return or
   - to one :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` for the **ISignal** representing the Setter-Call and one :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` for the **ISignal** representing the Setter-Return.

   (**RS_MANI_00029**)

   .. note:: Not implemented

It means that several **SignalBasedFieldToISignalTriggeringMapping**\ s may be necessary to map a **ServiceInterface.field** to the corresponding :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`\ s.

It is required that every **ServiceInterface.field** using a :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>`.\ **SomeipFieldDeployment.notifier** with **SerializationTechnologyEnum.signalBased** serialization has a :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` defined:

.. stake_req:: Existence of ServiceInstanceToSignalMapping for an ServiceInterface.field with SerializationTechnologyEnum.signalBased serialization
   :id: STK_CONSTR_3553
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to STUDIO
   :tags: DELEGATED

   .. note:: Low priority for STUDIO
   
   If a **ServiceInterface.field** is referenced by a :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>` in the role **ServiceFieldDeployment.field** and that :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>` aggregates a :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>` in the role **SomeipFieldDeployment.notifier** and the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>` has an attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ **SomeipEventDeployment.serializer** set to **SerializationTechnologyEnum.signalBased** then there shall exist a :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` with a **ServiceInstanceToSignalMapping.fieldMapping** referring to the **ServiceInterface.field** in the role **SignalBasedEventElementToISignalTriggeringMapping.dataPrototypeInServiceInterfaceRef** and the **SignalBasedFieldToISignalTriggeringMapping** shall refer to a :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` in the role **SignalBasedFieldToISignalTriggeringMapping.notifierSignalTriggering**.

In the example sketched in `Example for a mapping of a field to Signals`_ the *testField* in the *testServiceInterface* is of type *struct1* that consists of the primitive elements *a* and *b*. The *testField* defines a notifier and a setter method.


.. _Table__AR_MetaModel_SignalBasedFieldToISignalTriggeringMapping:
   
   +----------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                                            | **SignalBasedFieldToISignalTriggeringMapping**\ _`ARMetaClass_SignalBasedFieldToISignalTriggeringMapping`                                                                                                                                                         |
   +======================================================================================================================+===================================================================================================================================================================================================================================================================+
   | **Package**                                                                                                          | M2::AUTOSARTemplates::AdaptivePlatform::SignalBasedCommunication                                                                                                                                                                                                  |
   +----------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                                             | This meta-class defines the mapping of a ServiceInterface field to ISignalTriggerings that represent the notifier elements, the getter call and response, the setter call and response on a signal-based communication channel.                                   |
   |                                                                                                                      |                                                                                                                                                                                                                                                                   |
   |                                                                                                                      | .                                                                                                                                                                                                                                                                 |
   |                                                                                                                      |                                                                                                                                                                                                                                                                   |
   |                                                                                                                      | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                       |
   +----------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                                             | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                       |
   |                                                                                                                      |                                                                                                                                                                                                                                                                   |
   |                                                                                                                      | ARObject, **AbstractSignalBasedToISignalTriggeringMapping**, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                    |
   +----------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                                                        | **Type**                                                                                  | **Mult.** | **Kind** | **Note**                                                                                                                                       |
   +----------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | dataPrototypeInServiceInterfaceRef\ _`SignalBasedFieldToISignalTriggeringMapping.dataPrototypeInServiceInterfaceRef` | **DataPrototypeInServiceInterfaceRef**                                                    | 1         | aggr     | Reference to a DataPrototype or to an internal structure of a DataPrototype in the context of a ServiceInterface.                              |
   |                                                                                                                      |                                                                                           |           |          |                                                                                                                                                |
   |                                                                                                                      |                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                    |
   +----------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | filter\ _**SignalBasedFieldToISignalTriggeringMapping.filter**                                                       | **DataFilter**                                                                            | 0..1      | aggr     | Defines an optional filter to be applied during translation.                                                                                   |
   |                                                                                                                      |                                                                                           |           |          |                                                                                                                                                |
   |                                                                                                                      |                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                    |
   +----------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | getterCallSignal\ _`SignalBasedFieldToISignalTriggeringMapping.getterCallSignal`                                     | :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`                                   | 0..1      | ref      | Reference to the ISignalTriggering that is used to transport the getter method call in a signal-based way over a communication channel.        |
   |                                                                                                                      |                                                                                           |           |          |                                                                                                                                                |
   |                                                                                                                      |                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                    |
   +----------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | getterReturnSignal\ _`SignalBasedFieldToISignalTriggeringMapping.getterReturnSignal`                                 | :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`                                   | 0..1      | ref      | Reference to the ISignalTriggering that is used to transport the getter method response in a signal-based way over a communication channel.    |
   |                                                                                                                      |                                                                                           |           |          |                                                                                                                                                |
   |                                                                                                                      |                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                    |
   +----------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | notifierSignalTriggering\ _`SignalBasedFieldToISignalTriggeringMapping.notifierSignalTriggering`                     | :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`                                   | 0..1      | ref      | Reference to the ISignalTriggering that is used to transport a piece of data of a notifier in a signal-based way over a communication channel. |
   |                                                                                                                      |                                                                                           |           |          |                                                                                                                                                |
   |                                                                                                                      |                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                    |
   +----------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | setterCallSignal\ _`SignalBasedFieldToISignalTriggeringMapping.setterCallSignal`                                     | :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`                                   | 0..1      | ref      | Reference to the ISignalTriggering that is used to transport the setter method call in a signal-based way over a communication channel.        |
   |                                                                                                                      |                                                                                           |           |          |                                                                                                                                                |
   |                                                                                                                      |                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                    |
   +----------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | setterReturnSignal\ _`SignalBasedFieldToISignalTriggeringMapping.setterReturnSignal`                                 | :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`                                   | 0..1      | ref      | Reference to the ISignalTriggering that is used to transport the setter method response in a signal-based way over a communication channel.    |
   |                                                                                                                      |                                                                                           |           |          |                                                                                                                                                |
   |                                                                                                                      |                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                    |
   +----------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | transmissionTrigger\ _`SignalBasedFieldToISignalTriggeringMapping.transmissionTrigger`                               | Boolean                                                                                   | 0..1      | attr     | Defines whether the source notifier element triggers the sending of the respective payload.                                                    |
   |                                                                                                                      |                                                                                           |           |          |                                                                                                                                                |
   |                                                                                                                      |                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                    |
   +----------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+

.. _`Mapping of Fields to ISignals`:

.. figure:: img/AR_Metamodel_DOC_SignalBasedFieldToISignalMapping.png
   
   Mapping of Fields to ISignals
   
One **SignalBasedFieldToISignalTriggeringMapping** maps the *TestField* to :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`\ s for the Setter-Call and Setter-Return. Here the **DataPrototypeInServiceInterfaceRef.dataPrototype** role of **DataPrototypeInServiceInterfaceRef** is used to refer to the **DataPrototypeInServiceInterfaceInstanceRef.targetDataPrototype** (\ **ServiceInterface.field**\ ) according to the rules defined in [:need:`STK_TPS_MANI_01136`] and [:need:`STK_TPS_MANI_01137`].

.. _`Example for a mapping of a field to Signals`:

.. figure:: img/AR_Metamodel_DOC_ServiceInstanceToSignal_FieldMapping.png
   
   Example for a mapping of a field to Signals
   
Additional **SignalBasedFieldToISignalTriggeringMapping**\ s are necessary to map the field notifier to the corresponding :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`\ s. One **SignalBasedFieldToISignalTriggeringMapping** maps the *TestField* to the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` of the **ISignalGroup** that collects all **ISignal**\ s that transport the content of the notifier.

The primitive :ref:`DataPrototype<ARMetaClass_DataPrototype>`\ s *a* and *b* are mapped by additional **SignalBasedFieldToISignalTriggeringMapping**\ s to :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`\ s of **ISignal**\ s located in the **ISignalGroup**.

Here, the **DataPrototypeInServiceInterfaceRef.elementInImplDatatype** role of **DataPrototypeInServiceInterfaceRef** is used to refer to the **PortInterfaceElementInImplementationDatatypeRef.targetDataPrototype** since it refers to the internal structure of an **AutosarDataPrototype** which is typed by a :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>`. The context of this reference is defined by the *testField*.


SignalBasedMethod Mapping
-------------------------

.. stake_req:: ServiceInterface.ServiceInterface.method to ISignalTriggerings mapping
   :id: STK_TPS_MANI_03125
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The :ref:`SignalBasedMethodToISignalTriggeringMapping<ARMetaClass_SignalBasedMethodToISignalTriggeringMapping>` meta-class provides the ability to map a **ServiceInterface.method** to one :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` for the **ISignal** representing the Method-Call and one :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` for the **ISignal** representing the Method-Return.
   
   (**RS_MANI_00029**)

   .. note:: Not implemented


.. _Table__AR_MetaModel_SignalBasedMethodToISignalTriggeringMapping:
   
   +-----------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                     | **SignalBasedMethodToISignalTriggeringMapping**\ _`ARMetaClass_SignalBasedMethodToISignalTriggeringMapping`                                                                                                                                  |
   +===============================================================================================+==============================================================================================================================================================================================================================================+
   | **Package**                                                                                   | M2::AUTOSARTemplates::AdaptivePlatform::SignalBasedCommunication                                                                                                                                                                             |
   +-----------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                      | This meta-class defines the mapping of a ServiceInterface method to a ISignalTriggering.                                                                                                                                                     |
   |                                                                                               |                                                                                                                                                                                                                                              |
   |                                                                                               | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                  |
   +-----------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                      | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                  |
   |                                                                                               |                                                                                                                                                                                                                                              |
   |                                                                                               | ARObject, **AbstractSignalBasedToISignalTriggeringMapping**, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                               |
   +-----------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                                 | **Type**                                                                       | **Mult.** | **Kind** | **Note**                                                                                                                             |
   +-----------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | callSignalTriggering\ _**SignalBasedMethodToISignalTriggeringMapping.callSignalTriggering**     | :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`                        | 0..1      | ref      | Reference to the ISignalTriggering that is used to transport the method call in a signal-based way over a communication channel.   |
   |                                                                                               |                                                                                |           |          |                                                                                                                                      |
   |                                                                                               |                                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                          |
   +-----------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | method\ _`SignalBasedMethodToISignalTriggeringMapping.method`                                 | :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`                | 1         | ref      | Reference to a method defined in the context of a ServiceInterface.                                                                  |
   |                                                                                               |                                                                                |           |          |                                                                                                                                      |
   |                                                                                               |                                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                          |
   +-----------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | returnSignalTriggering\ _`SignalBasedMethodToISignalTriggeringMapping.returnSignalTriggering` | :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`                        | 0..1      | ref      | Reference to the ISignalTriggering that is used to transport the method response in a signal-based way over a communication channel. |
   |                                                                                               |                                                                                |           |          |                                                                                                                                      |
   |                                                                                               |                                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                          |
   +-----------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+

Please note that the :ref:`SignalBasedMethodToISignalTriggeringMapping<ARMetaClass_SignalBasedMethodToISignalTriggeringMapping>` shall also be used for the mapping of **ServiceInterface.method**\ s where the value of attribute **ServiceInterface.method**.\ **ClientServerOperation.fireAndForget** is set to *true*. In this case, only the **SignalBasedMethodToISignalTriggeringMapping.callSignalTriggering** shall be used since in the fire and forget Message Exchange Pattern only one message is sent from the service consumer to the service provider.

.. _`Mapping of Methods to ISignals`:

.. figure:: img/AR_Metamodel_DOC_SignalBasedMethodToISignalMapping.png
   
   Mapping of Methods to ISignals
   
In the example sketched in `Example for a mapping of a method to Signals`_ the *Calibrate* method in the *TestServiceInterface2* is mapped with a single :ref:`SignalBasedMethodToISignalTriggeringMapping<ARMetaClass_SignalBasedMethodToISignalTriggeringMapping>` to :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`\ s for the Call and Return.

.. _`Example for a mapping of a method to Signals`:

.. figure:: img/AR_MetaModel_DOC_ServiceInstanceToSignal_MethodMapping.png
   
   Example for a mapping of a method to Signals


Service Discovery and Static Communication Configuration
========================================================

Although the :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`\ s, which are candidate for `signal/service translation`_, may be communicated to/from CAN or FlexRay networks (where there is no service discovery support available) the messages still might be candidate for service discovery and event subscription on the Ethernet network. In such cases the gateway ECU connecting the Can/FlexRay networks to the Ethernet network is responsible to provide service discovery and event subscription support as part of the gateway operation.

Only SOME/IP services support service discovery configuration. Whether or not service discovery shall be done in case of the `Partial SOME/IP Header`_ approach is defined by the **Identifiable.category** of the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` or :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>`. If no SOME/IP is used the possibility to define a static configuration is described in section `Static Communication Configuration`_.

.. stake_req:: signal-service-translation SOME/IP Service Discovery Find
   :id: STK_TPS_MANI_03657
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to SOMEIP team, since Service Discovery is implemented by SOMEIP
   :tags: DELEGATED
   
   If there is a :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` of **Identifiable.category** *SIGNALBASED_WITH_HEADER* defined for the `signal-service-translation`_, then this :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` shall be handled using SOME/IP service discovery.
   
   (**RS_MANI_00063**)

.. stake_req:: signal-service-translation SOME/IP Service Discovery Offer
   :id: STK_TPS_MANI_03658
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to SOMEIP team, since Service Discovery is implemented by SOMEIP
   :tags: DELEGATED
   
   If there is a :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` of **Identifiable.category** *SIGNALBASED_WITH_HEADER* defined for the `service-signal-translation`_, then this :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` shall be handled using SOME/IP service discovery.
   
   (**RS_MANI_00063**)

.. stake_req:: No signal-service-translation SOME/IP Service Discovery Find
   :id: STK_TPS_MANI_03659
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to SOMEIP team, since Service Discovery is implemented by SOMEIP
   :tags: DELEGATED
   
   If there is a :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` of **Identifiable.category** *SIGNALBASED_NO_HEADER* defined for the `signal-service-translation`_, then this :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` shall not be handled using SOME/IP service discovery.
   
   This case is currently not supported as there is no support for static configuration of SOME/IP based communication.
   
   (**RS_MANI_00063**)

.. stake_req:: No signal-service-translation SOME/IP Service Discovery Offer
   :id: STK_TPS_MANI_03660
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to SOMEIP team, since Service Discovery is implemented by SOMEIP
   :tags: DELEGATED
   
   If there is a :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` of **Identifiable.category** *SIGNALBASED_NO_HEADER* defined for the `service-signal-translation`_, then this :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` shall not be handled using SOME/IP service discovery. This case is currently not supported as there is no support for static configuration of SOME/IP based communication.
   
   (**RS_MANI_00063**)


Service discovery control
-------------------------

The `signal/service translation`_ needs to determine when the translated service (service which originates in signal-based messages) shall actually be offered/subscribed.

.. _`signal/service translation properties`:

.. figure:: img/AR_MetaModel_DOC_SignalServiceTranslationControlAP.png
   
   `signal/service translation`_ properties
   
Attributes defining the behavior of `signal/service translation`_ are available at the :ref:`SignalServiceTranslationProps<ARMetaClass_SignalServiceTranslationProps>`. The reference `SignalServiceTranslationEventProps.serviceElementMapping`_ determines to which service instance these settings apply.


.. _Table__AR_MetaModel_SignalServiceTranslationPropsSet:
   
   +--------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                        | **SignalServiceTranslationPropsSet**\ _`ARMetaClass_SignalServiceTranslationPropsSet`                                                                                                                                                               |
   +==================================================================================================+=====================================================================================================================================================================================================================================================+
   | **Package**                                                                                      | M2::AUTOSARTemplates::CommonStructure::SignalServiceTranslation                                                                                                                                                                                     |
   +--------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                         | Collection of SignalServiceTranslationProps.                                                                                                                                                                                                        |
   |                                                                                                  |                                                                                                                                                                                                                                                     |
   |                                                                                                  | **Tags:**\ atp.recommendedPackage=SignalServiceTranslationProps                                                                                                                                                                                     |
   +--------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                         | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                              |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------+
   | **Attribute**                                                                                    | **Type**                                                                                                                                                                      | **Mult.** | **Kind** | **Note**                                     |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------+
   | signalServiceTranslationProps\ _`SignalServiceTranslationPropsSet.signalServiceTranslationProps` | :ref:`SignalServiceTranslationProps<ARMetaClass_SignalServiceTranslationProps>`                                                                                               | \*        | aggr     | Collection of SignalServiceTranslationProps. |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------+


.. _Table__AR_MetaModel_SignalServiceTranslationProps:
   
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                               | **SignalServiceTranslationProps**\ _`ARMetaClass_SignalServiceTranslationProps`                                                                                             |
   +=========================================================================================================+=============================================================================================================================================================================+
   | **Package**                                                                                             | M2::AUTOSARTemplates::CommonStructure::SignalServiceTranslation                                                                                                             |
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                                | This element allows to define the properties which are applicable for the signal/service translation service.                                                               |
   +---------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                                | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                 |
   +---------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------+
   | **Attribute**                                                                                           | **Type**                                                                                    | **Mult.** | **Kind** | **Note**                                               |
   +---------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------+
   | serviceControl\ _`SignalServiceTranslationProps.serviceControl`                                         | :ref:`SignalServiceTranslationControlEnum<ARMetaClass_SignalServiceTranslationControlEnum>` | 1         | attr     | Defines how the service instance control shall behave. |
   +---------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------+
   | signalServiceTranslationEventProps\ _`SignalServiceTranslationProps.signalServiceTranslationEventProps` | :ref:`SignalServiceTranslationEventProps<ARMetaClass_SignalServiceTranslationEventProps>`   | \*        | aggr     | Defines properties for a single translated event.      |
   +---------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------+


.. _Table__AR_MetaModel_SignalServiceTranslationEventProps:
   
   +------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                          | **SignalServiceTranslationEventProps**\ _`ARMetaClass_SignalServiceTranslationEventProps`                                                                                                                                                  |
   +====================================================================================+============================================================================================================================================================================================================================================+
   | **Package**                                                                        | M2::AUTOSARTemplates::CommonStructure::SignalServiceTranslation                                                                                                                                                                            |
   +------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                           | This element allows to define the properties which are applicable for the signal/service translation event.                                                                                                                                |
   +------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                           | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                      | **Type**                                                                                                        | **Mult.** | **Kind** | **Note**                                                                                          |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
   | safeTranslation\ _`SignalServiceTranslationEventProps.safeTranslation`             | Boolean                                                                                                         | 1         | attr     | Defined whether the translation shall happen in a safe way.                                       |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
   | secureTranslation\ _`SignalServiceTranslationEventProps.secureTranslation`         | Boolean                                                                                                         | 1         | attr     | Defined whether the translation shall happen in a secure way.                                     |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
   | serviceElementMapping\ _`SignalServiceTranslationEventProps.serviceElementMapping` | **AbstractSignalBasedToISignalTriggeringMapping**                                                               | \*        | ref      | Reference to the collection of SignalBased to ISignalTriggerung mappings the properties apply to. |
   |                                                                                    |                                                                                                                 |           |          |                                                                                                   |
   |                                                                                    |                                                                                                                 |           |          | **Tags:**\ atp.Status=draft                                                                       |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------+

At which point in time a specific service instance (originating from `signal/service translation`_\ ) is actually offered / subscribed at the service discovery can be defined per service instance:

Possible approaches for service availability/subscription are:

- `SignalServiceTranslationControlEnum.translationStart`_ - right after translation software is started
- `SignalServiceTranslationControlEnum.serviceDiscovery`_ - availability of related service instance

The attribute :ref:`SignalServiceTranslationProps<ARMetaClass_SignalServiceTranslationProps>`.\ `SignalServiceTranslationProps.serviceControl`_ defines the service instance control behavior.


.. _Table__AR_MetaModel_SignalServiceTranslationControlEnum:
   
   +---------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   | **Enumeration**                                                           | **SignalServiceTranslationControlEnum**\ _`ARMetaClass_SignalServiceTranslationControlEnum`      |
   +===========================================================================+==================================================================================================+
   | **Package**                                                               | M2::AUTOSARTemplates::CommonStructure::SignalServiceTranslation                                  |
   +---------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   | **Note**                                                                  | This enumeration allows to define how the service instance offer/subscribe control shall behave. |
   +---------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   | **Literal**                                                               | **Description**                                                                                  |
   +---------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   | serviceDiscovery\ _`SignalServiceTranslationControlEnum.serviceDiscovery` | Defines the start of service control when other service is available.                            |
   |                                                                           |                                                                                                  |
   |                                                                           | **Tags:**\ atp.EnumerationLiteralIndex=2                                                         |
   +---------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   | translationStart\ _`SignalServiceTranslationControlEnum.translationStart` | Defines the start of service control at translation start.                                       |
   |                                                                           |                                                                                                  |
   |                                                                           | **Tags:**\ atp.EnumerationLiteralIndex=0                                                         |
   +---------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+


Service control right after translation start
---------------------------------------------

If the availability of the signal-based PDUs is not controlled then the respective translated services offers/subscriptions may be activated immediately at start of the translation software.

.. stake_req:: Service offer at startup
   :id: STK_TPS_MANI_03580
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   For a provided translated service instance, if the :ref:`SignalServiceTranslationProps<ARMetaClass_SignalServiceTranslationProps>`.\ `SignalServiceTranslationProps.serviceControl`_ equals `SignalServiceTranslationControlEnum.translationStart`_ then the translation software shall - right after translation software start - *offer* the respective translated service instance.
   
   (**RS_MANI_00063**)

.. stake_req:: Service find at startup
   :id: STK_TPS_MANI_03581
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   For a required translated service instance, if the :ref:`SignalServiceTranslationProps<ARMetaClass_SignalServiceTranslationProps>`.\ `SignalServiceTranslationProps.serviceControl`_ equals `SignalServiceTranslationControlEnum.translationStart`_ then the translation shall right after translation software start issue the *find* of the respective translated service instance and *subscribe* to its event groups.
   
   (**RS_MANI_00063**)


Service control due to availability of related service instance
---------------------------------------------------------------

There are scenarios where the signal-based PDUs are actually controlled using SOME/IP Service Discovery. So there are services defined using events/methods/fields and the service instances are offered / subscribed using the SOME/IP Service Discovery, just the payload of such services is not serialized according to the SOME/IP transformer rules (or a subset of events uses signal-based serialization). Therefore, a `signal/service translation`_ is required for the payload.


.. _chap_3a_sigion__7353a82c:

`signal-service-translation`_
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. stake_req:: Service find for required signal
   :id: STK_TPS_MANI_03582
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to SOMEIP team, since Service Discovery is implemented by SOMEIP
   :tags: DELEGATED
   
   For a required translated service instance, if the :ref:`SignalServiceTranslationProps<ARMetaClass_SignalServiceTranslationProps>`.\ `SignalServiceTranslationProps.serviceControl`_ equals `SignalServiceTranslationControlEnum.serviceDiscovery`_ then upon startup the translation software component shall issue a *service find* for the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` which is referenced by the :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` in the role **ServiceInstanceToSignalMapping.serviceInstance**.
   
   (**RS_MANI_00063**)

.. stake_req:: Service subscribe for required signal
   :id: STK_TPS_MANI_03583
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to SOMEIP team, since Service Discovery is implemented by SOMEIP
   :tags: DELEGATED
   
   For a required translated service instance, if the :ref:`SignalServiceTranslationProps<ARMetaClass_SignalServiceTranslationProps>`.\ `SignalServiceTranslationProps.serviceControl`_ equals `SignalServiceTranslationControlEnum.serviceDiscovery`_ and the *service find* of [:need:`STK_TPS_MANI_03582`] was successful then the translation software component shall issue a *subscribe* to all :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ **SomeipServiceInterfaceDeployment.eventGroup**\ s.
   
   (**RS_MANI_00063**)


.. _chap_3a_serion__2a0c542e:

`service-signal-translation`_
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. stake_req:: Service offer for provided signal
   :id: STK_TPS_MANI_03606
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to SOMEIP team, since Service Discovery is implemented by SOMEIP
   :tags: DELEGATED
   
   For a provided translated service instance, if the :ref:`SignalServiceTranslationProps<ARMetaClass_SignalServiceTranslationProps>`.\ `SignalServiceTranslationProps.serviceControl`_ equals `SignalServiceTranslationControlEnum.serviceDiscovery`_ then upon startup the translation software component shall issue an *offer* for the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` which is referenced by the :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` in the role **ServiceInstanceToSignalMapping.serviceInstance**.
   
   (**RS_MANI_00063**)


Static Communication Configuration
----------------------------------

In case no service discovery shall be applied, it is possible to define a static configuration for non SOME/IP communication. The actual representation of the required information is not standardized, thus the information can be provided using the model extension mechanism, as exemplified in appendix **Custom Model Extension**.


Static Communication Configuration for the Server
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

If a :ref:`ProvidedUserDefinedServiceInstance<ARMetaClass_ProvidedUserDefinedServiceInstance>` shall be statically configured for communication on Ethernet, then several elements need to be defined:

- *localUdpPortNumber*: a port number for the local UPD port needs to be defined on which the service will be provided using UDP protocol.
- *localTcpPortNumber*: a port number for the local TCP port needs to be defined on which the service will be provided using TCP protocol.
- :ref:`UserDefinedServiceInstanceToMachineMapping<ARMetaClass_UserDefinedServiceInstanceToMachineMapping>`: a mapping needs to be defined (for the local connection where the service will be provided) that associates the :ref:`ProvidedUserDefinedServiceInstance<ARMetaClass_ProvidedUserDefinedServiceInstance>` to an :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` (VLAN).
- *remotePeers*: a list of remote IP-Address and Port combinations needs to be defined where the messages will be sent to. A mix of unicast and multicast IP-Addresses is supported.
- *udpCollectionBufferTimeout*: Maximum time, an outgoing message may be delayed, due to data collection.
- *udpCollectionTrigger*: Defines whether the element contributes to the triggering of the UDP data transmission if data collection is enabled.
- *udpCollectionBufferSizeThreshold*: Specifies the amount of data in bytes that shall be buffered for data transmission over the UDP connection in case data collection is enabled.


Static Communication Configuration for the Client
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

If a :ref:`RequiredUserDefinedServiceInstance<ARMetaClass_RequiredUserDefinedServiceInstance>` shall be statically configured for communication on Ethernet, then several elements need to be defined:

- *localUdpPortNumber*: a port number for the local UPD port needs to be defined on which the service will be consumed using UDP protocol.
- *localTcpPortNumber*: a port number for the local TCP port needs to be defined on which the service will be consumed using TCP protocol.
- :ref:`UserDefinedServiceInstanceToMachineMapping<ARMetaClass_UserDefinedServiceInstanceToMachineMapping>`: a mapping needs to be defined (for the local connection where the service will be consumed) that associates the :ref:`RequiredUserDefinedServiceInstance<ARMetaClass_RequiredUserDefinedServiceInstance>` to an :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` (VLAN).
- *eventMulticastUdpPort*: a port number for the local UDP port in case of multicast reception may be defined.
- *multicastIpAddress*: an IP-Address where the events will be consumed in case of multicast reception.
- *remotePeer*: an IP-Address and Port combination needs to be defined for the remote provider of the service.


Translation behavior
====================

The `signal/service translation`_ is defined as a network binding for the Communication Management **DOC_SWS_2d_CommunicationManagement** and it is not specified at which exact point in time or in which context the data transformation (i.e. `signal-service-translation`_ or `service-signal-translation`_\ ) will be executed.

The behavior of `signal-service-translation`_ is governed by the application software which calls *ara::com*-APIs to interact with the communication management.


:ref:`ServiceInterface<ARMetaClass_ServiceInterface>` representation of translation data
----------------------------------------------------------------------------------------

Due to update-bits (see section `Event and update-bit semantics`_\ ) and data filtering (see section `Data filtering`_\ ), the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` -- which is used to represent the `signal/service translation`_ information -- needs to be able to represent partially available information. For such cases, the AUTOSAR data type systems has defined the **CppImplementationDataTypeElement.isOptional** feature of structured data (see also the Software Component Template **DOC_TPS_2d_SoftwareComponentTemplate** for details).

For :ref:`ApplicationDataType<ARMetaClass_ApplicationDataType>`\ s, the optionality is configured at the :ref:`ApplicationRecordElement<ARMetaClass_ApplicationRecordElement>`.\ **ApplicationRecordElement.isOptional** attribute.

For :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>`\ s, the optionality is configured at the :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>`.\ **CppImplementationDataTypeElement.isOptional** attribute.

The goal of the `signal/service translation`_ mapping is to define the proper :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` representation for the corresponding :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`, respecting update bits and filtering.


Optional elements in case `signal-service-translation`_
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The approach for the `signal-service-translation`_ direction is: if a received **ISignal** or **ISignalGroup** has an update-bit defined (see section `Event and update-bit semantics`_\ ) or the reception is guarded by a reception-filter (see section `Data filtering`_\ ), then the corresponding element in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` event shall be defined as :ref:`ApplicationRecordElement<ARMetaClass_ApplicationRecordElement>`.\ **ApplicationRecordElement.isOptional** (resp. :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>`.\ **CppImplementationDataTypeElement.isOptional**\ ).

Figure `Example of update-bits for signal-service-translation`_ illustrates the usage of update-bits in the source :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` as the cause for the definition of **CppImplementationDataTypeElement.isOptional** members of the event.

The left part of figure `Example of update-bits for signal-service-translation`_ shows that the *signal group x1*, *signal y*, and *signal z* have update-bits defined and thus the resulting event definition for the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` needs to respect this. In this example the event *xyz* is defined as an :ref:`ApplicationRecordDataType<ARMetaClass_ApplicationRecordDataType>` containing 3 :ref:`ApplicationRecordElement<ARMetaClass_ApplicationRecordElement>`\ s where each **ApplicationRecordDataType.element** has the attribute **ApplicationRecordElement.isOptional** set to true.

The right part of figure `Example of update-bits for signal-service-translation`_ takes one specific :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` instance with only the *updateBit_y* set to 1, thus only the *signal y* shall be considered as updated. Therefore the resulting event notification contains an event *xyz* where only the member *y* is defined. The other two members of *xyz* are not set in this example.

.. _`Example of update-bits for signal-service-translation`:

.. figure:: img/SignalToServiceTranslation_UpdateBitOptionalExample.png
   
   Example of update-bits for `signal-service-translation`_
   

Optional elements in case `service-signal-translation`_
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The approach for the `service-signal-translation`_ direction is: if the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` event has a member with :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>`.\ **CppImplementationDataTypeElement.isOptional**, then the corresponding **ISignal** or **ISignalGroup** shall have an update-bit defined. During runtime, it will be checked which optional elements are actually defined in the event / field and the corresponding values are put into the :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`. Also the update-bits are set accordingly.

Figure `Example of update-bits for service-signal-translation`_ illustrates the usage of **CppImplementationDataTypeElement.isOptional** elements in the event / field definition as the cause for the definition of update-bits in the target :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`.

The left part of figure `Example of update-bits for service-signal-translation`_ shows that the *event klm* has two optional members (\ *k* and *l*\ ) and one mandatory member (\ *m*\ ). These are mapped into an :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` with two update-bits (\ *updateBit_k* and *updateBit_l*\ ).

The right part of figure `Example of update-bits for service-signal-translation`_ takes one specific *event klm* instance with values defined for *l* (which is optional but present) and *m* (which is not optional and therefore has to be present). There is no value defined for the optional member *k*. The resulting :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` takes the values for *l* and *m* and sets the update-bits accordingly (\ *updateBit_k=0* and *updateBit_l=1*\ ). The values for the not-set optional members stay unchanged.

.. _`Example of update-bits for service-signal-translation`:

.. figure:: img/SignalToServiceTranslation_UpdateBitServiceSignal.png
   
   Example of update-bits for `service-signal-translation`_
   

Event and update-bit semantics
------------------------------

A variety of sources may exist where the :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`\ s originate that are candidates for `signal/service translation`_. And the :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`\ s produced by the `signal/service translation`_ may be routed to many different targets in the vehicle network. It is essential to understand the semantics of the received and sent data in the scope of the `signal/service translation`_.

Often :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`\ s are transported using periodic transmission in order to not only transport data but also have a liveliness indication of the information producer and the communication path. If the sender would just transmit an :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` when the value changes, a receiver would not be able to detect whether the sender just did not send anything because there is no new information or whether the sender (or the transport path) has a malfunction and therefore an intended sent message was not able to get through.

In the simplest case, the arrival of one :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` actually represents the functional reception of all the included information. This means that the resulting event (resp. field) for the application software can be derived from the reception of that :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`. In the opposite direction, the notification of an event (resp. field) from the application software results in the sending of the `signal/service translation`_ :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`.

But there are scenarios where the layout of the :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` is composed of information from different sources or are produced at different points in time. In order to indicate which parts of the :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` actually have been updated and which parts have just been send because they are part of the :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`, the *update-bits* are used. These update-bits are part of the :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` payload and indicate whether the associated information has actually been sent intentionally or just has been sent because the :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` was sent as a whole.

If no update-bits are used, then every arrival of an :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` has to be considered as being updated by the producer as a whole.

If update-bits are used, then not all of the included information may actually have been produced by the sender. In an extreme case -- if all information of the :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` has associated update-bits -- all of the update-bits might not be set, resulting in reception of an :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` but without any effect to the `signal-service-translation`_.

Another way to influence the translation behavior is the usage of reception data filters during `signal-service-translation`_ (see also section `Data filtering`_\ ). This also may lead to the situation that the reception of an :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` only triggers a subset of the contained information (or none at all).

The third check during `signal-service-translation`_ is the evaluation of the **SignalBasedEventElementToISignalTriggeringMapping**.\ **SignalBasedEventElementToISignalTriggeringMapping.transmissionTrigger** (resp. **SignalBasedFieldToISignalTriggeringMapping**.\ **SignalBasedFieldToISignalTriggeringMapping.transmissionTrigger**\ ). If an **ISignal** was actually taken to update the resulting event, the **SignalBasedEventElementToISignalTriggeringMapping.transmissionTrigger** defines whether that update actually causes the notification of the mapped event.

One use-case may be to define which `signal-service-translation`_ elements actually cause the sending of an event. So if -- due to update-bits and filters -- only least important elements have been translated, it can be defined that in such cases the event will not be triggered.

.. stake_req:: No SignalBasedEventElementToISignalTriggeringMapping.transmissionTrigger support for service-signal-translation direction
   :id: STK_CONSTR_3644
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to STUDIO, since this is a constraint.
   :tags: DELEGATED

   .. note:: High priority, since SignalBasedEventElementToISignalTriggerMapping is implemented.
   
   If a :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>`.\ **ServiceInstanceToSignalMapping.serviceInstance** refers to a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` then
   
   - every **SignalBasedEventElementToISignalTriggeringMapping** aggregated in the role **ServiceInstanceToSignalMapping.eventElementMapping** and
   - every **SignalBasedFieldToISignalTriggeringMapping** aggregated in the role **ServiceInstanceToSignalMapping.fieldMapping**

   shall not have a **SignalBasedEventElementToISignalTriggeringMapping**.\ **SignalBasedEventElementToISignalTriggeringMapping.transmissionTrigger** (respectively **SignalBasedFieldToISignalTriggeringMapping**.\ **SignalBasedFieldToISignalTriggeringMapping.transmissionTrigger**\ ) defined.

.. stake_req:: Definition of transmission triggers for signal-service-translation
   :id: STK_TPS_MANI_03646
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The attribute **SignalBasedEventElementToISignalTriggeringMapping**.\ **SignalBasedEventElementToISignalTriggeringMapping.transmissionTrigger**, respectively **SignalBasedFieldToISignalTriggeringMapping**.\ **SignalBasedFieldToISignalTriggeringMapping.transmissionTrigger**, defines which translation parts contribute to the transmission triggering for the mapped payload.
   
   (**RS_MANI_00063**)

.. stake_req:: Full translation before transmission triggering
   :id: STK_TPS_MANI_03647
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   In case there has been a transmission trigger caused by a source signal, the `signal-service-translation`_ shall first process all other mapped source signals for that target before sending out the target.
   
   (**RS_MANI_00063**)

.. stake_req:: Transmission trigger for signal-service-translation
   :id: STK_TPS_MANI_03648
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the attribute **SignalBasedEventElementToISignalTriggeringMapping**.\ **SignalBasedEventElementToISignalTriggeringMapping.transmissionTrigger**, respectively **SignalBasedFieldToISignalTriggeringMapping**.\ **SignalBasedFieldToISignalTriggeringMapping.transmissionTrigger**, equals *true* then the translation of the respective source signal causes the sending of the target (after all mapped sources have been processed, see [:need:`STK_TPS_MANI_03647`]).
   
   (**RS_MANI_00063**)

.. stake_req:: No transmission trigger for signal-service-translation
   :id: STK_TPS_MANI_03649
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the attribute **SignalBasedEventElementToISignalTriggeringMapping**.\ **SignalBasedEventElementToISignalTriggeringMapping.transmissionTrigger**, respectively **SignalBasedFieldToISignalTriggeringMapping**.\ **SignalBasedFieldToISignalTriggeringMapping.transmissionTrigger**, is not defined or has the value *false*, then the translation of that respective source signal does not cause the sending of the target.
   
   (**RS_MANI_00063**)

Note that in case none of the **SignalBasedEventElementToISignalTriggeringMapping** or **SignalBasedFieldToISignalTriggeringMapping** contributing to the target of a `signal-service-translation`_ has the attribute **SignalBasedEventElementToISignalTriggeringMapping**.\ **SignalBasedEventElementToISignalTriggeringMapping.transmissionTrigger** (respectively **SignalBasedFieldToISignalTriggeringMapping**.\ **SignalBasedFieldToISignalTriggeringMapping.transmissionTrigger**\ ) set to *true* then the translation target will not be sent.

The combination of update-bits, filters, and transmission triggers may be configured for one **ISignal** -- resulting in a sequential processing according to figure `Processing order reception`_.

.. _`Processing order reception`:

.. figure:: img/SignalToServiceTranslation_ProcessingOrderReception.png
   
   Processing order reception
   

Data filtering
--------------

Filtering can be used to potentially reduce the amount of generated event notifications in case of `signal-service-translation`_ direction. There is no filtering support available for the `service-signal-translation`_ direction, although the transmission mode selection can be used to influence the amount of sent :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`\ s (see section `Transfer properties and transmission modes for service-signal-translation`_\ ).

.. stake_req:: No filter support for service-signal-translation direction
   :id: STK_CONSTR_3643
   :status: rejected
   :reject_reason: Delegated to STUDIO since this is a constraint
   :safety_level: QM
   :securityrelevant: false
   
   .. note:: High priority, service-signal translation is implemented.
   
   If a :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>`.\ **ServiceInstanceToSignalMapping.serviceInstance** refers to a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` then
   
   - every **SignalBasedEventElementToISignalTriggeringMapping** aggregated in the role **ServiceInstanceToSignalMapping.eventElementMapping** and
   - every **SignalBasedFieldToISignalTriggeringMapping** aggregated in the role **ServiceInstanceToSignalMapping.fieldMapping**

   shall not have a **SignalBasedEventElementToISignalTriggeringMapping**.\ **SignalBasedEventElementToISignalTriggeringMapping.filter** (resp. **SignalBasedFieldToISignalTriggeringMapping**.\ **SignalBasedFieldToISignalTriggeringMapping.filter**\ ) defined.

If a data filtering shall be applied during the `signal-service-translation`_ then it is possible to define a **DataFilter** at the **SignalBasedEventElementToISignalTriggeringMapping** and **SignalBasedFieldToISignalTriggeringMapping** in the role **SignalBasedEventElementToISignalTriggeringMapping.filter**.

.. stake_req:: Data filtering during the signal-service-translation
   :id: STK_TPS_MANI_03621
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If there is a **SignalBasedEventElementToISignalTriggeringMapping**.\ **SignalBasedEventElementToISignalTriggeringMapping.filter** (resp. **SignalBasedFieldToISignalTriggeringMapping**.\ **SignalBasedFieldToISignalTriggeringMapping.filter**\ ) defined this filtering shall be implemented during the `signal-service-translation`_.
   
   This is the only supported application of **SignalBasedEventElementToISignalTriggeringMapping.filter**\ s for `signal-service-translation`_.
   
   (**RS_MANI_00063**)

.. stake_req:: Supported reception data filters
   :id: STK_TPS_MANI_03644
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The following **DataFilter** settings are supported by the `signal-service-translation`_:
   
   - **DataFilterTypeEnum.always**
   - **DataFilterTypeEnum.maskedNewEqualsX**
   - **DataFilterTypeEnum.maskedNewDiffersX**
   - **DataFilterTypeEnum.maskedNewDiffersMaskedOld**

   (**RS_MANI_00063**)

Note that the setting of **DataFilterTypeEnum.maskedNewDiffersMaskedOld** requires the translation software to keep the previous (\ *old*\ ) value for comparison.

The possibility to define an **DataFilterTypeEnum.always** filter allows to specify a filter for each mapped signal, even if that particular signal shall not contribute to the filter result - as it always yields *passed*. This allows to define a full set of filters and thus gives the possibility to check for complete filter definitions.

The usage of a *never* filter is not supported by the `signal-service-translation`_. Such a filter would always yield *not passed*, which is equivalent to not having a **SignalBasedEventElementToISignalTriggeringMapping** defined at all for this specific **ISignal**.

Potentially there could be several **SignalBasedEventElementToISignalTriggeringMapping**.\ **SignalBasedEventElementToISignalTriggeringMapping.filter**\ s (resp. **SignalBasedFieldToISignalTriggeringMapping**.\ **SignalBasedFieldToISignalTriggeringMapping.filter**\ s) defined in the context of one target element (in the example figure `Filter example during signal-service-translation`_ the *event xyz* the *x1* and *z*\ ).

In such a case ALL of the defined filters for the `scoped filtered element`_ have to pass in order to let the `signal/service translation`_ actually get effective. For the optional element *x1* to actually be set both, the *filter (a)* and *filter (c)*, have to pass. The optional element *z* will only be set if the *filter (z)* passes.

.. _`Filter example during signal-service-translation`:

.. figure:: img/SignalToServiceTranslation_FilterExample.png
   
   Filter example during `signal-service-translation`_
   
In case the target event of the `signal-service-translation`_ has no optional elements defined and at least one filter does not pass then the whole event is not sent. This is illustrated in figure `Filter example during signal-service-translation with no optional target elements`_, where the *event xyz* is considered to be the scoped element.

.. _`Filter example during signal-service-translation with no optional target elements`:

.. figure:: img/SignalToServiceTranslation_FilterExampleNoOptional.png
   
   Filter example during `signal-service-translation`_ with no optional target elements
   
The _`scoped filtered element`\ *scoped filtered element* is defined as either

- the filtered element, if it is defined as *optional*
- the closest *optional* element traversing from the filtered element and going towards the root element
- the root element itself, if there is no *optional* element traversing from the filtered element and going towards the root element.

.. stake_req:: Applicability of a filter to the scoped filtered element
   :id: STK_TPS_MANI_03645
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If a filter does not pass then the `scoped filtered element`_ shall not be considered for `signal-service-translation`_.
   
   (**RS_MANI_00063**)


Translation from one source
---------------------------

The simplest translation approach is a one source translation. If the translation target is primitive then it has by nature only one source. If the translation target is a composite data then it depends on the structure of the sources whether a one source translation is possible.

.. stake_req:: Service discovery control
   :id: STK_TPS_MANI_03620
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to SOMEIP, since service discovery is a feature that is part of SOMEIP SD.
   :tags: DELEGATED
   
   If the service discovery control is enabled for a specific service instance then any payload coming / going to that service instance shall be translated and forwarded to the mapped output(s).
   
   (**RS_MANI_00063**)

Every time an input signal or event arrives it is translated to the mapped output path. Since this is a one source translation the arrival of the input signal or event is the trigger for the translation. Therefore, if all the translation mappings have been performed the target payload can be sent out.

The example in figure `Example signal-service-translation and forwarding from one source`_ illustrates the full approach of a `signal-service-translation`_ with application component forwarding of the payload.

On the reception side, the :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` *uv1* is the source of the `signal-service-translation`_. The payload of the :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` is translated into an instance of the **ServiceInterface.event** *uv2*. The **ServiceInterface.event** is part of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` that types the **RPortPrototype** which defines the ara::com API at that **RPortPrototype**.

It is the job of the application component code to use the ara::com API and fetch the information from the **RPortPrototype** and forward it to the **PPortPrototype**. In this example, it is not further defined how that forwarding is implemented, but for such a simple use-case the usage of a :ref:`PassThroughSwConnector<ARMetaClass_PassThroughSwConnector>` could be used to express the desired forwarding. For further details on this approach, refer to section `Translation pass-through composition`_. Of course, also a custom code implementation can be used to fetch the data and forward it.

At the **PPortPrototype** a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` with an **ServiceInterface.event** *uv3* is defined. This is the basis to provide the information is a service-oriented manner to further software components. What kind of network binding is used for the transport of the **PPortPrototype** payload is not in scope of this example. However, the **PPortPrototype** could be mapped to any available kind of network binding available (SOME/IP, DDS, IPC, or even another `service-signal-translation`_\ ).

.. _`Example signal-service-translation and forwarding from one source`:

.. figure:: img/SignalToServiceTranslation_OneSource_SignalService.png
   
   Example `signal-service-translation`_ and forwarding from one source
   

Translation from several sources
--------------------------------

There is also the use-case to support the composition of data from different sources. However, because the sources will most likely not be received in a coordinated way, it would be hard to define an automatic behavior based on the usage of :ref:`PassThroughSwConnector<ARMetaClass_PassThroughSwConnector>`\ s for this setup. Thus, for the usage of :ref:`PassThroughSwConnector<ARMetaClass_PassThroughSwConnector>`\ s, it is required by the `signal/service translation`_ that the input for the `signal/service translation`_ comes from one source.

The merging of data from several sources can be implemented on application component level and still utilize the `signal/service translation`_ features to interface with **ISignal**\ s and :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`\ s. The code, however, which reads several source data and produces a consistent set of information is considered to be custom code.

.. _`Example signal-service-translation and forwarding from several sources`:

.. figure:: img/SignalToServiceTranslation_SeveralSources_SignalService.png
   
   Example `signal-service-translation`_ and forwarding from several sources
   
The example in figure `Example signal-service-translation and forwarding from several sources`_ shows a setup where several sources of information are coming from `signal-service-translation`_\ s. As the source information is accessed using ara::com APIs and the reception semantics is implementing a queue for each input source, the application component is responsible to fetch the data from the various sources and to decide which input data shall be put to the output event *klm*. As the output event *klm* does not have any optional members defined, it is required to provide all three members *k*, *l*, and *m* with valid values for each instance of *klm*.

Figure `Example service-signal-translation and forwarding from several sources`_ shows an example for several sources coming from service-oriented communication. The task of the application component is to fetch the input information for the source events *x1*, *y*, and *z*. The output event *xyz1* does not have any optional members, also the output :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` *xyz2* does not use any update bits, thus it is required for the application component to provide the full set of information for *a*, *b*, *y*, and *z* when the output event *xyz1* is produced.

.. _`Example service-signal-translation and forwarding from several sources`:

.. figure:: img/SignalToServiceTranslation_SeveralSources_ServiceSignal.png
   
   Example `service-signal-translation`_ and forwarding from several sources


Translation pass-through composition
====================================

In case a *Pass-through Composition* is defined (see figure `signal/service translation and PassThroughConnector`_\ ) the behavior for the defined pass-through definition shall be implemented. It is well possible to automatically generate the implementation of such a pass-through behavior out of the information given in the *Pass-through Composition*.

The mapping approach is already used in section **Service Interface Mapping** where the :ref:`PassThroughSwConnector<ARMetaClass_PassThroughSwConnector>` is used to define the matching **PortPrototype**\ s for the *facade* use-case. Specifically [:need:`STK_CONSTR_5056`] applies as well for the `signal/service translation`_.

SOME/IP services may consist of a mixture of events, fields and methods. While events and field notifiers are (potentially) subject to `signal/service translation`_ it is well-defined that methods (methods, getter- and setter-methods, and fire-and-forget methods) are serialized according to the SOME/IP serialization rules.

However, the mixed nature of a specific service instance makes it necessary that methods also have to be considered in the *Pass-through Composition*. It is not so much about the translation of the payload serialization, but the general wrapping of events, fields and methods in one service instance makes it necessary that methods get *passed through* as well.


Expected features of Classic platform
=====================================

Classic AUTOSAR SWS-COM Specification provides a variety of possibilities to pack signals into PDUs - from a structural as well as from a behavioral perspective. Also, the further layers in the COM-Stack may influence the PDUs layout.

The goal of this section is to specify which of these Classic COM-Stack features shall also be available on the Adaptive Platform `signal/service translation`_.


Processing order
----------------

For the features of the Classic platform COM-Stack there is a well-defined processing order in which the actions are performed upon Tx and Rx of data. It is required for the `signal/service translation`_ to ensure the same processing order.

.. stake_req:: Processing order of COM-Stack features
   :id: STK_TPS_MANI_03585
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   For the COM-Stack features the `signal/service translation`_ supports the processing order shall be the same as on the Classic platform.
   
   (**RS_MANI_00063**)


Reception data filter
---------------------

The reception filter support for `signal-service-translation`_ is defined in section `Data filtering`_.

The potentially defined reception filters at an **ISignalPort** shall be ignored, as [:need:`STK_TPS_MANI_03621`] is the only supported way to define **SignalBasedEventElementToISignalTriggeringMapping.filter**\ s for `signal-service-translation`_.

.. stake_req:: Reception data filter of COM-Stack
   :id: STK_TPS_MANI_03589
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` refers to an **ISignalPort** and that **ISignalPort** has a **ISignalPort.dataFilter** defined then the `signal-service-translation`_ shall ignore the filter definition.
   
   (**RS_MANI_00063**)


Reception of invalid signal
---------------------------

.. stake_req:: ISignal invalidation of COM-Stack
   :id: STK_TPS_MANI_03592
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` refers to an **ISignalPort** with **CommConnectorPort.communicationDirection** equal **CommunicationDirectionType.in** then the following values for **ISignalPort**.\ **ISignalPort.handleInvalid** shall be supported by the `signal/service translation`_:
   
   - **HandleInvalidEnum.dontInvalidate**
   - **HandleInvalidEnum.replace**

   (**RS_MANI_00063**)

.. stake_req:: ISignalPort.handleInvalid = HandleInvalidEnum.dontInvalidate behavior of COM-Stack
   :id: STK_TPS_MANI_03593
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` refers to an **ISignalPort** with **CommConnectorPort.communicationDirection** equal **CommunicationDirectionType.in** and the **ISignalPort**.\ **ISignalPort.handleInvalid** equals **HandleInvalidEnum.dontInvalidate** then the `signal/service translation`_ shall not perform any invalidation handling.
   
   (**RS_MANI_00063**)

.. stake_req:: ISignalPort.handleInvalid = HandleInvalidEnum.replace behavior of COM-Stack
   :id: STK_TPS_MANI_03594
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` refers to an **ISignalPort** with **CommConnectorPort.communicationDirection** equal **CommunicationDirectionType.in** and the **ISignalPort**.\ **ISignalPort.handleInvalid** equals **HandleInvalidEnum.replace** and the received value of the **ISignal** equals the **ISignal**.\ **ISignal.networkRepresentationProps**.\ **SwDataDefProps.invalidValue** then the `signal/service translation`_ shall *replace* the **SwDataDefProps.invalidValue** with the **ISignal**.\ **ISignal.initValue**.
   
   (**RS_MANI_00063**)


Update Bit handling
-------------------

For details on the handling of update bits refer to section `Translation behavior`_.

.. stake_req:: Update Bit support for ISignal
   :id: STK_TPS_MANI_03595
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` refers to an **ISignalPort** with **CommConnectorPort.communicationDirection** set to the value **CommunicationDirectionType.in** and the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` refers to an **ISignal** and that **ISignal** is mapped into an :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` with a :ref:`ISignalToIPduMapping<ARMetaClass_ISignalToIPduMapping>`.\ **ISignalToIPduMapping.updateIndicationBitPosition** defined, then the following rules apply:
   
   - If the received *update bit* is *true*, then the respective **ISignal** shall be considered for reception.
   - If the received *update bit* is *false*, then the respective **ISignal** shall not be considered for reception.

   (**RS_MANI_00063**)


Transfer properties and transmission modes for `service-signal-translation`_
----------------------------------------------------------------------------

.. stake_req:: Transfer properties and transmission modes of COM-Stack
   :id: STK_TPS_MANI_03590
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` refers to an **ISignalPort** with **CommConnectorPort.communicationDirection** equal **CommunicationDirectionType.out** and the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` refers to an **ISignal** and that **ISignal** is mapped into an :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` with an **ISignalIPdu.iPduTimingSpecification** and the **IPduTiming** has a **IPduTiming.transmissionModeDeclaration** defined and the :ref:`TransmissionModeDeclaration<ARMetaClass_TransmissionModeDeclaration>` has a `TransmissionModeDeclaration.transmissionModeCondition`_ defined and the following values for :ref:`TransmissionModeCondition<ARMetaClass_TransmissionModeCondition>`.\ `TransmissionModeCondition.dataFilter`_ shall be supported by the `service-signal-translation`_:
   
   - **DataFilterTypeEnum.always**
   - **DataFilterTypeEnum.never**
   - **DataFilterTypeEnum.maskedNewEqualsX**
   - **DataFilterTypeEnum.maskedNewDiffersX**

   (**RS_MANI_00063**)


.. _Table__AR_MetaModel_TransmissionModeCondition:
   
   +-----------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                 | **TransmissionModeCondition**\ _`ARMetaClass_TransmissionModeCondition`                                                                                          |
   +===========================================================+==================================================================================================================================================================+
   | **Package**                                               | M2::AUTOSARTemplates::SystemTemplate::Fibex::FibexCore::CoreCommunication::Timing                                                                                |
   +-----------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                  | Possibility to attach a condition to each signal within an I-PDU.                                                                                                |
   |                                                           |                                                                                                                                                                  |
   |                                                           | If at least one condition evaluates to true, TRANSMISSION MODE True shall be used for this I-Pdu. In all other cases, the TRANSMISSION MODE FALSE shall be used. |
   +-----------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                  | ARObject                                                                                                                                                         |
   +-----------------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------+
   | **Attribute**                                             | **Type**                                                                        | **Mult.** | **Kind** | **Note**                                                |
   +-----------------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------+
   | dataFilter\ _`TransmissionModeCondition.dataFilter`       | **DataFilter**                                                                  | 1         | aggr     | Possibilities to define conditions                      |
   +-----------------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------+
   | iSignalInIPdu\ _`TransmissionModeCondition.iSignalInIPdu` | :ref:`ISignalToIPduMapping<ARMetaClass_ISignalToIPduMapping>`                   | 1         | ref      | Reference to a signal to which a condition is attached. |
   +-----------------------------------------------------------+---------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------+


.. _Table__AR_MetaModel_TransmissionModeDeclaration:
   
   +-----------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                               | **TransmissionModeDeclaration**\ _`ARMetaClass_TransmissionModeDeclaration`                                                                                                                                                                                                                                                                                                                                                                                                                                                      |
   +=========================================================================================+==================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                                             | M2::AUTOSARTemplates::SystemTemplate::Fibex::FibexCore::CoreCommunication::Timing                                                                                                                                                                                                                                                                                                                                                                                                                                                |
   +-----------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                | AUTOSAR COM provides the possibility to define two different TRANSMISSION MODES (True and False) for each I-PDU.                                                                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                         |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  |
   |                                                                                         | As TransmissionMode selector the signal content can be evaluated via transmissionModeCondition (implemented directly in the COM module) or mode conditions can be defined with the modeDrivenTrueCondition or modeDrivenFalseCondition (evaluated by BswM and invoking Com_SwitchIpduTxMode COM API). If modeDrivenTrueCondition and modeDrivenFalseCondition are defined they shall never evaluate to true both at the same time.                                                                                               |
   |                                                                                         |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  |
   |                                                                                         | The mixing of Transmission Mode Switch via API and signal value is not allowed.                                                                                                                                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                | ARObject                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |
   +-----------------------------------------------------------------------------------------+-------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                           | **Type**                                                                | **Mult.** | **Kind** | **Note**                                                                                                                                                                                                                                                                                                                                                                                                                        |
   +-----------------------------------------------------------------------------------------+-------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | modeDrivenFalseCondition\ _`TransmissionModeDeclaration.modeDrivenFalseCondition`       | ModeDrivenTransmissionModeCondition                                     | \*        | aggr     | Defines the trigger for the Com_SwitchIpduTxMode Transmission Mode switch. Only if all defined modeDrivenFalseConditions evaluate to true (AND associated) the transmissionModeFalseTiming shall be activated. modeDrivenTrueCondition and modeDrivenFalseCondition shall never evaluate to true both at the same time.                                                                                                         |
   +-----------------------------------------------------------------------------------------+-------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | modeDrivenTrueCondition\ _`TransmissionModeDeclaration.modeDrivenTrueCondition`         | ModeDrivenTransmissionModeCondition                                     | \*        | aggr     | Defines the trigger for the Com_SwitchIpduTxMode Transmission Mode switch. Only if all defined modeDrivenTrueConditions evaluate to true (AND associated) the transmissionModeTrueTiming shall be activated. modeDrivenTrueCondition and modeDrivenFalseCondition shall never evaluate to true both at the same time.                                                                                                           |
   +-----------------------------------------------------------------------------------------+-------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | transmissionModeCondition\ _`TransmissionModeDeclaration.transmissionModeCondition`     | :ref:`TransmissionModeCondition<ARMetaClass_TransmissionModeCondition>` | \*        | aggr     | The Transmission Mode Selector evaluates the conditions for a subset of signals and decides which transmission mode should be used. In case only one transmission mode is used there is no need for the "TransmissionModeCondition" and its sub-structure. In case the transmission mode shall be switched using the COM-API "Com_SwitchIpduTxMode" there is no need for the "TransmissionModeCondition" and its sub-structure. |
   +-----------------------------------------------------------------------------------------+-------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | transmissionModeFalseTiming\ _`TransmissionModeDeclaration.transmissionModeFalseTiming` | TransmissionModeTiming                                                  | 0..1      | aggr     | Timing Specification if the COM Transmission Mode is false. The Transmission Mode Selector is defined to be false, if all Conditions evaluate to false.                                                                                                                                                                                                                                                                         |
   +-----------------------------------------------------------------------------------------+-------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | transmissionModeTrueTiming\ _`TransmissionModeDeclaration.transmissionModeTrueTiming`   | TransmissionModeTiming                                                  | 0..1      | aggr     | Timing Specification if the COM Transmission Mode is true. The Transmission Mode Selector is defined to be true, if at least one Condition evaluates to true.                                                                                                                                                                                                                                                                   |
   +-----------------------------------------------------------------------------------------+-------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


Deadline monitoring
-------------------

The application software is responsible for the deadline monitoring.


Signal and IPdu Transmission
----------------------------

The application software is responsible for the periodic production of data and triggering of sending.


IPdu multiplexing
-----------------

On low-payload networks there is the usage of IPdu Multiplexing to handle the limited number of identifiers for the respective network transport (e.g. CAN-Ids). The potential alternatives of a **MultiplexedIPdu** shall be represented as optional alternative :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` of **Identifiable.category** **STRUCTURE** in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` event or field.

.. stake_req:: Support for MultiplexedIPdu
   :id: STK_TPS_MANI_03597
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The `signal/service translation`_ shall support the handling of **MultiplexedIPdu** defined payload. The support shall be available for sending and receiving of **MultiplexedIPdu**\ s.
   
   (**RS_MANI_00063**)

.. stake_req:: Mapping of MultiplexedIPdu
   :id: STK_TPS_MANI_03638
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The content of the **MultiplexedIPdu** shall be mapped to a :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` of **Identifiable.category** **STRUCTURE** consisting of the elements:
   
   - **MultiplexedIPdu** static part: directly mapped into the top-level structure
   - **MultiplexedIPdu** dynamic part: each dynamic part alternative shall be mapped inside a :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>` of **Identifiable.category** **STRUCTURE**

   (**RS_MANI_00063**)

.. stake_req:: Mapping of MultiplexedIPdu static part
   :id: STK_TPS_MANI_03639
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The content of the **MultiplexedIPdu** static part shall be mapped to the a :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` of **Identifiable.category** **STRUCTURE** defined for the whole **MultiplexedIPdu** in [:need:`STK_TPS_MANI_03638`].
   
   (**RS_MANI_00063**)

.. stake_req:: Mapping of MultiplexedIPdu dynamic part
   :id: STK_TPS_MANI_03640
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The content of each **MultiplexedIPdu** dynamic part shall be mapped to one of the optional alternatives of the :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>` of **Identifiable.category** **STRUCTURE** with :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>`.\ **CppImplementationDataTypeElement.isOptional** set to *true* for each dynamic part in [:need:`STK_TPS_MANI_03638`].
   
   (**RS_MANI_00063**)

Note that even in cases where there is just one member mapped from a **MultiplexedIPdu** dynamic part there shall still be a wrapping :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>` of **Identifiable.category** **STRUCTURE** defined according to [:need:`STK_TPS_MANI_03640`].

.. stake_req:: No mapping of MultiplexedIPdu selector field value
   :id: STK_TPS_MANI_03641
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The selector field value of a **MultiplexedIPdu** shall not be mapped in the context of `signal-service-translation`_ (or `service-signal-translation`_\ ).
   
   (**RS_MANI_00063**)

.. _`Example mapping for MultiplexedIPdu`:

.. figure:: img/SignalToServiceTranslation_MultiplexedIPdu.png
   
   Example mapping for **MultiplexedIPdu**
   
In order to keep the event or field of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` status consistent there shall only be exactly one of the optional alternatives used.

.. stake_req:: Exactly one alternative defined for mapped event / field during runtime
   :id: STK_TPS_MANI_03642
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   Exactly one option (as defined in [:need:`STK_TPS_MANI_03640`] for the dynamic part) shall be defined in the event / field representing the **MultiplexedIPdu** during runtime.
   
   (**RS_MANI_00063**)

In figure `Example mapping for MultiplexedIPdu`_ an example for the mapping between a **MultiplexedIPdu** and the composite data type is illustrated.


End-to-End considerations
=========================

The `signal/service translation`_ on Adaptive platform follows a single-sided approach on ara::com. To the application software there is no difference whether the service is communicated using SOME/IP or DDS, or whether the service originates in a `signal/service translation`_. As the translation is running in the same :ref:`Process<ARMetaClass_Process>` as the application software itself, the application software has direct access to the translated service payload.

In case there is an E2E header attached and/or a secure communication defined the translation software needs to check the validity (for reception) or calculate the CRC/MAC (for sending) of signal-based payload.

The information whether and which E2E / Security profile is configured is defined in the System Template **DOC_TPS_2d_SystemTemplate** part belonging to the mapping information of sections `SignalBasedEvent Mapping`_, `SignalBasedField Mapping`_, and `SignalBasedMethod Mapping`_.

The assignment of the **ISignal**\ s to :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`\ s which in turn are assigned to :ref:`SecuredIPdu<ARMetaClass_SecuredIPdu>`\ s defines the security aspects.

The assignment of **ISignal**\ s to :ref:`EndToEndTransformationDescription<ARMetaClass_EndToEndTransformationDescription>`\ s define the safety aspects.


Safety
------

The attribute :ref:`SignalServiceTranslationEventProps<ARMetaClass_SignalServiceTranslationEventProps>`.\ `SignalServiceTranslationEventProps.safeTranslation`_ is used to explicitly require that the translation shall be configured in a safe transport and that the translation software shall handle the translation activity in an end-to-end preserving way.

.. stake_req:: Handling of safe signal/service translation in one Executable
   :id: STK_TPS_MANI_03607
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   It is required that the `signal-service-translation`_ (and `service-signal-translation`_\ ) of one Service/SignalGroup pair which are mapped to each other, shall be handled in one **Executable** to also cover a closed mapping from one E2E profile to another, if necessary.
   
   The `signal/service translation`_ of different (independent) Services/SignalGroups may be handled by different **Executable**\ s.
   
   (**RS_MANI_00063**)

.. stake_req:: Support for safe signal/service translation
   :id: STK_TPS_MANI_03608
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The translation of E2E protected data shall be supported in both directions, `signal-service-translation`_ and `service-signal-translation`_.
   
   (**RS_MANI_00063**)

.. stake_req:: Support for safe signal/service translation with same or different E2E profiles
   :id: STK_TPS_MANI_03609
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The translation of E2E protected data shall support the occurrence of
   
   - the same E2E profile on both sides of the communication and
   - different E2E profiles on each side of the communication.

   (**RS_MANI_00063**)

.. stake_req:: 1:n mapping for E2E protected data
   :id: STK_TPS_MANI_03610
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   It shall be possible to map the same E2E protected source data to several E2E protected target data (1:n).
   
   (**RS_MANI_00063**)

.. stake_req:: E2E protected target out of E2E protected sources
   :id: STK_TPS_MANI_03611
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The content of one E2E protected target shall only be composed out of data from E2E protected sources.
   
   (**RS_MANI_00063**)

The rationale for [:need:`STK_TPS_MANI_03611`] is to support the use-case where target data shall be E2E protected and it is composed of several sources.

.. stake_req:: No translation of not OK E2E protected data out of several sources
   :id: STK_TPS_MANI_03614
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If a E2E protected source data is mapped into a composed E2E protected target data (according to [:need:`STK_TPS_MANI_03611`]) and 
   
   if the E2E-Check for the source data returns any E2E error (not *E_OK*\ ) then 
   
   this source data shall not be forwarded to the respective target data and (if applicable) shall not trigger the transmission of the target.
   
   (**RS_MANI_00063**)

If source data is not verified as *E_OK* it is not translated. If the translated E2E protected data comes from several sources there may occur correlation and synchronicity issues during translation.

.. stake_req:: Sufficient ASIL level of translation software
   :id: STK_TPS_MANI_03612
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the :ref:`SignalServiceTranslationEventProps<ARMetaClass_SignalServiceTranslationEventProps>`.\ `SignalServiceTranslationEventProps.safeTranslation`_ equals true then the implementation of the translation software shall fulfill a sufficient ASIL.
   
   (**RS_MANI_00063**)

.. stake_req:: E2E protection configuration check
   :id: STK_CONSTR_3554
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to STUDIO team, since this is a constraint
   :tags: DELEGATED

   .. note:: Low priority, since SignalServiceTranslationProps are not implemented.
   
   If the :ref:`SignalServiceTranslationEventProps<ARMetaClass_SignalServiceTranslationEventProps>`.\ `SignalServiceTranslationEventProps.safeTranslation`_ equals true then the signal-based payload shall have an EndToEnd profile defined.

The current EndToEnd profiles for Classic platform rely on a periodic communication paradigm. For the translation software of the Adaptive platform this requires to know the specified period the payload has to be updated / checked for.

.. stake_req:: Expected check period of E2E-Protected payload
   :id: STK_TPS_MANI_03598
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   
   If the **RPortPrototype** has a **ReceiverComSpec**.\ **ReceiverComSpec.receptionProps**.\ `ReceptionComSpecProps.dataUpdatePeriod`_ defined for an **ServiceInterface.event** then the application software calling the *ara::com* APIs shall check periodically for updates using the specified period.
   
   (**RS_MANI_00063**)

.. stake_req:: Expected update period of E2E-Protected payload
   :id: STK_TPS_MANI_03599
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the **PPortPrototype** has a **SenderComSpec**.\ **SenderComSpec.transmissionProps**.\ `TransmissionComSpecProps.dataUpdatePeriod`_ defined for an **ServiceInterface.event** then the application software calling the *ara::com* APIs shall periodically update the **ServiceInterface.event** using the specified period.
   
   (**RS_MANI_00063**)


.. _Table__AR_MetaModel_ReceptionComSpecProps:
   
   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                   | **ReceptionComSpecProps**\ _`ARMetaClass_ReceptionComSpecProps`                                                                                                                                                                                        |
   +=============================================================+========================================================================================================================================================================================================================================================+
   | **Package**                                                 | M2::AUTOSARTemplates::SWComponentTemplate::Communication                                                                                                                                                                                               |
   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                    | This meta-class defines a set of reception attributes which the application software is assumed to implement.                                                                                                                                          |
   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                    | ARObject                                                                                                                                                                                                                                               |
   +-------------------------------------------------------------+-----------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                               | **Type**  | **Mult.** | **Kind** | **Note**                                                                                                                                                                                                            |
   +-------------------------------------------------------------+-----------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | dataUpdatePeriod\ _`ReceptionComSpecProps.dataUpdatePeriod` | TimeValue | 0..1      | attr     | This attribute defines the period in which the application shall check for updated data. This attribute is used for the configuration of the E2E protection, but may also indicate a general data reception period. |
   +-------------------------------------------------------------+-----------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | timeout\ _`ReceptionComSpecProps.timeout`                   | TimeValue | 0..1      | attr     | This attribute defines the time interval after which the application shall assume that the to be received data reception has timed out, i.e. the respective data has not been received for that amount of time.     |
   +-------------------------------------------------------------+-----------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_TransmissionComSpecProps:
   
   +----------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                            | **TransmissionComSpecProps**\ _`ARMetaClass_TransmissionComSpecProps`                                                                                                                                                                                     |
   +======================================================================+===========================================================================================================================================================================================================================================================+
   | **Package**                                                          | M2::AUTOSARTemplates::SWComponentTemplate::Communication                                                                                                                                                                                                  |
   +----------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                             | This meta-class defines a set of transmission attributes which the application software is assumed to implement.                                                                                                                                          |
   +----------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                             | ARObject                                                                                                                                                                                                                                                  |
   +----------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                        | **Type**                                                                          | **Mult.** | **Kind** | **Note**                                                                                                                                       |
   +----------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | dataUpdatePeriod\ _`TransmissionComSpecProps.dataUpdatePeriod`       | TimeValue                                                                         | 0..1      | attr     | This attribute defines the period in which the application is assumed to transmit the respective data.                                         |
   +----------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | minimumSendInterval\ _`TransmissionComSpecProps.minimumSendInterval` | TimeValue                                                                         | 0..1      | attr     | This attribute defines the minimum interval between two consecutive transmissions of the respective data the application is assumed to ensure. |
   +----------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | transmissionMode\ _`TransmissionComSpecProps.transmissionMode`       | :ref:`TransmissionModeDefinitionEnum<ARMetaClass_TransmissionModeDefinitionEnum>` | 0..1      | attr     | The attribute defines the mode in which the application is assumed to transmit the respective data.                                            |
   +----------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_TransmissionModeDefinitionEnum:
   
   +------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Enumeration**                                                        | **TransmissionModeDefinitionEnum**\ _`ARMetaClass_TransmissionModeDefinitionEnum`                                                                                                                                             |
   +========================================================================+===============================================================================================================================================================================================================================+
   | **Package**                                                            | M2::AUTOSARTemplates::SWComponentTemplate::Communication                                                                                                                                                                      |
   +------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                               | This meta-class defines possible settings for the transmission mode.                                                                                                                                                          |
   +------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Literal**                                                            | **Description**                                                                                                                                                                                                               |
   +------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | cyclic\ _`TransmissionModeDefinitionEnum.cyclic`                       | The data is assumed to be transmitted in a cyclic manner. The cycle is defined by dataUpdatePeriod.                                                                                                                           |
   |                                                                        |                                                                                                                                                                                                                               |
   |                                                                        | **Tags:**\ atp.EnumerationLiteralIndex=0                                                                                                                                                                                      |
   +------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | cyclicAndOnChange\ _`TransmissionModeDefinitionEnum.cyclicAndOnChange` | The data is assumed to be transmitted in a cyclic manner (with cycle time dataUpdatePeriod) and additionally there may be arbitrary transmission if the data value changes (minimumSendInterval to be respected, if defined). |
   |                                                                        |                                                                                                                                                                                                                               |
   |                                                                        | **Tags:**\ atp.EnumerationLiteralIndex=2                                                                                                                                                                                      |
   +------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | triggered\ _`TransmissionModeDefinitionEnum.triggered`                 | The data is assumed to be transmitted in an arbitrary manner (minimumSendInterval to be respected, if defined).                                                                                                               |
   |                                                                        |                                                                                                                                                                                                                               |
   |                                                                        | **Tags:**\ atp.EnumerationLiteralIndex=1                                                                                                                                                                                      |
   +------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


.. _chap_3a_sigion__97c9775c:

`signal-service-translation`_
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. stake_req:: signal-service-translation of E2E protected payload
   :id: STK_TPS_MANI_03600
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   `signal-service-translation`_ shall check the end-to-end status of every received signal-based payload. If the E2E-Check returns *E_OK* for the received payload then the data shall be forwarded to the respective sending of the translation software.
   
   (**RS_MANI_00063**)

Error handling:

.. stake_req:: signal-service-translation of E2E protected payload - timeout handling
   :id: STK_TPS_MANI_03601
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If no message is received within the specified message cycle time (timeout is detected), then no data shall be transmitted to the service-based part.
   
   (**RS_MANI_00063**)

.. stake_req:: signal-service-translation of E2E protected payload - error handling
   :id: STK_TPS_MANI_03602
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the E2E-Check returns any E2E error (not *E_OK*\ ), then the service-based message shall reflect that E2E error.
   
   (**RS_MANI_00063**)

Note: This is necessary to provide E2E information to the application software and support an End-to-End view on the data exchange from sender to receiver / provider to consumer.


.. _chap_3a_serion__47ef075a:

`service-signal-translation`_
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. stake_req:: service-signal-translation of E2E protected payload
   :id: STK_TPS_MANI_03603
   :status: implemented
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   `service-signal-translation`_ shall check the end-to-end status of every received service-oriented payload. If the E2E-Check returns *E_OK* for the received payload then the data can be forwarded to the respective sending of the translation software.
   
   (**RS_MANI_00063**)

Error handling:

.. stake_req:: service-signal-translation of E2E protected payload - timeout handling
   :id: STK_TPS_MANI_03604
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If no message is received within the specified message cycle time (timeout is detected), then no data shall be transmitted to the signal-based part.
   
   (**RS_MANI_00063**)

.. stake_req:: service-signal-translation of E2E protected payload - error handling
   :id: STK_TPS_MANI_03605
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If the service-oriented payload is handed over with any E2E error (not *E_OK*\ ), then the newly created signal-based E2E protected message shall reflect that E2E error.
   
   (**RS_MANI_00063**)

Note: This is necessary to provide E2E information to the receiving application and support an End-to-End view on the data exchange from sender to receiver/provider to consumer.


Security
--------

In the context of Signal Service Translation the Secure Onboard Communication *SecOC* **DOC_SWS_2d_SecureOnboardCommunication** is the major security technology. Further technologies (like *IPSec* or *TLS*\ ) have not been included in the considerations for `signal/service translation`_.

.. _`SecOC configuration`:

.. figure:: img/AR_MetaModel_DOC_CP_SecureCommunication_SecOC.png
   
   SecOC configuration
   
The configuration of *SecOC* on the signal-based communication is defined by having the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` used in one of the `signal/service translation`_ mappings refer to an **ISignal** and that **ISignal** is part of an :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`. A :ref:`PduTriggering<ARMetaClass_PduTriggering>` of this :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` is referenced by a :ref:`SecuredIPdu<ARMetaClass_SecuredIPdu>` in the role **SecuredIPdu.payload**.

The :ref:`SecuredIPdu<ARMetaClass_SecuredIPdu>` defines all the details which are required to *generate* / *verify* the cryptographic information. The description of the configuration is provided in the System Template of Classic platform **DOC_TPS_2d_SystemTemplate**.

.. _`Details on SecuredIPdu`:

.. figure:: img/AR_MetaModel_DOC_SecuredIPdu.png
   
   Details on :ref:`SecuredIPdu<ARMetaClass_SecuredIPdu>`
   
As the *SecOC* is highly embedded into the Classic platform architecture the `signal/service translation`_ approach on security is to use the same architecture for its specification.


Restrictions on Classic Platform SecOC
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. stake_req:: No support for SecuredIPdu.useAsCryptographicIPdu is true
   :id: STK_CONSTR_3555
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to STUDIO, since this is a constraint
   :tags: DELEGATED

   .. note:: High priority for STUDIO, since SecuredIPdus are supported and implemented.
   
   
   The `signal/service translation`_ does not support the case where the :ref:`PduTriggering<ARMetaClass_PduTriggering>` is referencing a :ref:`SecuredIPdu<ARMetaClass_SecuredIPdu>` where the attribute **SecuredIPdu.useAsCryptographicIPdu** is set to true.

The rationale for [:need:`STK_CONSTR_3555`] is that the separate handling of two PDUs for the transport of one secured message is not supported by the SOME/IP protocol. In such cases the `signal/service translation`_ has to be performed on a Classic platform gateway ECU.


Link between Classic Platform SecOC and **CryptoKeySlot**
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

While most of the information how to configure the SecOC behavior are available in the Classic platform model, there is also the need to define which **CryptoKeySlot** shall be used for the processing of the SecOC message.

.. _`Classic SecOC and Adaptive CryptoKeySlot`:

.. figure:: img/AR_MetaModel_DOC_SignalBasedSecOCCryptoKey.png
   
   Classic SecOC and Adaptive **CryptoKeySlot**
   
.. stake_req:: Definition of ServiceInterfaceElementSecureComConfig in the context of signal/service translation
   :id: STK_TPS_MANI_03636
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   A :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` at the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` shall be created for each Event or FieldNotifier if the following conditions apply:
   
   - the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is target of a :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` in the role **ServiceInstanceToSignalMapping.serviceInstance**
   - the :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` has a **SignalBasedEventElementToISignalTriggeringMapping** (resp. **SignalBasedFieldToISignalTriggeringMapping**\ ) that refers to an :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` that are part of an :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>`
   - that :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` is referenced by a :ref:`PduTriggering<ARMetaClass_PduTriggering>` which in turn is referenced by a :ref:`SecuredIPdu<ARMetaClass_SecuredIPdu>` in the role **SecuredIPdu.payload**
   - the :ref:`SecuredIPdu<ARMetaClass_SecuredIPdu>` is referenced by a :ref:`PduTriggering<ARMetaClass_PduTriggering>` and that :ref:`PduTriggering<ARMetaClass_PduTriggering>` refers to an **IPduPort** that has the attribute **serviceinterfaceelementsecurecomconfig.dataidIPduPort.rxSecurityVerification** set to true.

   (**RS_MANI_00063**)

.. stake_req:: Ignored attributes of ServiceInterfaceElementSecureComConfig in the context of signal/service translation
   :id: STK_TPS_MANI_03637
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   If a :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` qualifies according to [:need:`STK_TPS_MANI_03636`] then any attributes (e.g. **ServiceInterfaceElementSecureComConfig.dataId** and **ServiceInterfaceElementSecureComConfig.freshnessValueId**\ ) - except the reference in the role **ServiceInterfaceElementSecureComConfig.event** or **ServiceInterfaceElementSecureComConfig.fieldNotifier** - shall be ignored. The information how to configure the SecOC shall be taken from the :ref:`SecuredIPdu<ARMetaClass_SecuredIPdu>`.
   
   (**RS_MANI_00063**)

