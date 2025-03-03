*****************************************************
Additional Specification of Communication Management
*****************************************************

TODO: Update Change History and reconsider format.

.. container::

   +-------------------------+-----------------+-------------------------+------------------------------------------------+
   | Document Change History |                 |                         |                                                |
   +-------------------------+-----------------+-------------------------+------------------------------------------------+
   | Date                    | Release         | Changed by              | Description                                    |
   +-------------------------+-----------------+-------------------------+------------------------------------------------+
   | 2019-06-30              | VRTE 2019 PI-II | VRTE Communication Team | -  Introduced Shared Memory Split Requirements |
   |                         |                 |                         | -  S2S Adapter requirements                    |
   |                         |                 |                         | -  Introduced API requirements to AOS          |
   |                         |                 |                         | -  Extended AUTOSAR requirements               |
   |                         |                 |                         | -  SOME/IP, Serializer and Gateway extensions  |
   |                         |                 |                         | -  Minor changes and bugfixes                  |
   +-------------------------+-----------------+-------------------------+------------------------------------------------+
   |                         |                 |                         |                                                |
   +-------------------------+-----------------+-------------------------+------------------------------------------------+
   |                         |                 |                         |                                                |
   +-------------------------+-----------------+-------------------------+------------------------------------------------+
   |                         |                 |                         |                                                |
   +-------------------------+-----------------+-------------------------+------------------------------------------------+

Introduction and functional overview
====================================

Acronyms and Abbreviations
==========================

Related documentation
=====================

Constraints and assumptions
===========================

Dependencies to other functional clusters
=========================================

Requirements Tracing
====================

Functional specification
========================

For some of the below EXT requirements the term 'active subscriber' is used. For reference, the following definition of an active subscriber is extracted from the COM_SWS:

An active subscriber is an adaptive application that has invoked the *Subscribe* method of the respective *Field* or *Event* class and has not canceled the subscription by invoking the *Unsubscribe* method of the respective *Field* or *Event* class and where the subscription has not yet expired since the TTL contained in the SOME/IP SubscribeEventgroup message has been exceeded.

Additionally below requirements use the term 'locally offered' Skeleton. A Skeleton is locally offered, if its *OfferService* method has been called and *StopOfferService* has not been called or the last call of *StopOfferService* precedes the last call of *OfferService*.


.. sw_req:: Conditions for discarding events
   :id: SWS_CM_EXT_00099
   :status: accepted
   :satisfied_by: SC_COM_ARA_COM, SC_COM_BINDING_PIPC, SC_COM_PIPC
   :safety_level: QM
   
   A Proxy Event is considered subscribed if its *Subscribe* method has been called and unsubscribed if its *Subscribe* method has not been called yet or its *Unsubscribe* method has been called. If a Proxy Event is not subscribed, events addressed towards it shall be discarded without further action.

   .. verify:: Events are discarded when not subscribed.
      :id: VC_SWS_CM_EXT_000099

      If a Proxy event is not subscribed as described in the requirement, a received event is discarded.


.. sw_req:: Re-usage of existing implementations for Getter & Setter Methods in Proxy Fields
   :id: SWS_CM_EXT_00100
   :status: verified
   :satisfied_by: SC_COM_BINDING
   
   Since the Get & Set Methods in Proxy Fields can be realized by re-using existing implementations for Method communication, these shall be used.
   
   .. note:: Re-usage of existing implementations in turn means that all tested & proven functionality of these Method implementations is also applicable to the Fields using them.
   
   .. verify:: Fields re-use Method implementations.
      :id: VC_SWS_CM_EXT_00100
      
      The class binding::FieldSubscriber holds instances adhering to IProxyMethod. Calls to the Field's Get & Set methods are forwarded to these instances.


.. sw_req:: Re-usage of existing implementations for Notifier Events in Proxy Fields
   :id: SWS_CM_EXT_00109
   :status: verified
   :satisfied_by: SC_COM_BINDING
   
   Since the Notifier Events in Proxy Fields can be realized by re-using existing implementations for Event communication, these shall be used.
   
   .. note:: Re-usage of existing implementations in turn means that all tested & proven functionality of these Event implementations is also applicable to the Fields using them.
   
   .. verify:: Fields re-use Event implementations.
      :id: VC_SWS_CM_EXT_00109
      
      The class binding::FieldSubscriber holds an instance adhering to IProxyEvent. Calls to the Field's Event-related methods are forwarded to this instance.


.. sw_req:: Forwarding calls to Subscribe & Unsubscribe to the SOME/IP lib
   :id: SWS_CM_EXT_00101
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_BINDING_PIPC, SC_COM_SIPGW_GATEWAY
   :safety_level: QM
   
   If *Subscribe* is called for one Event within a Proxy, it shall be checked whether the no. of subscribers to the event changes from zero to one. In that case the *subscribe* call of the SOME/IP library shall be invoked.

   If *Unsubscribe* is called for one Event within a Proxy, it shall be checked whether the no. of subscribers to the event changes from one to zero. In that case the *unsubscribe* call of the SOME/IP library shall be invoked.

   .. verify:: Subscribe and Unsubscribe calls are forwarded to the SOME/IP lib.
      :id: VC_SWS_CM_EXT_00101

      Calling the Proxy Event's Subscribe method will lead to a call of the SOME/IP lib's subscribe method,
      calling its Unsubscribe method will lead to a call of the SOME/IP lib's unsubscribe method.


.. sw_req:: Silently discarding SOME/IP event messages for unsubscribed events
   :id: SWS_CM_EXT_00102
   :status: delegated
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :safety_level: QM
   
   For a SOME/IP-deployed event a received event message shall be silently discarded, if the SOME/IP lib's respective subscribe method has not been called, or the unsubscribe method has been called, or the TTL of the SOME/IP SubscribeEventgroup message has expired.


.. sw_req:: Forwarding calls to Send to the SOME/IP lib
   :id: SWS_CM_EXT_00103
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_BINDING_PIPC, SC_COM_SIPGW_GATEWAY
   :safety_level: QM
   
   If *Send* is called for one Event within a locally offered Skeleton, the *send_message* method of the SOME/IP lib shall be invoked with the event's deployment configuration and the event data.

   .. verify:: Send calls are forwarded to the SOME/IP lib.
      :id: VC_SWS_CM_EXT_00103

      Calling the Skeleton Event's Send method will lead to a call of the SOME/IP lib's send_message method, with the event's deployment configuration and the event data as method arguments.


.. sw_req:: Conditions for sending of a SOME/IP event message
   :id: SWS_CM_EXT_00104
   :status: delegated
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   
   The sending of a SOME/IP event message shall be requested by invoking the *send_message* method of the SOME/IP lib if there is at least one active subscriber and the offer of the service containing the event has not been stopped (either because the TTL contained in the SOME/IP OfferService message has expired or because the *stop_offer_service* method has been called).


.. sw_req:: Forwarding Field Notifier updates to the SOME/IP lib
   :id: SWS_CM_EXT_00105
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_BINDING_PIPC, SC_COM_SIPGW_GATEWAY
   :safety_level: QM
   
   If *Update* is called for one Field within a locally offered Skeleton or if the *Future* returned by the *SetHandler* registered with *RegisterSetHandler* becomes ready, the *send_message* method of the SOME/IP lib shall be invoked with the event's deployment configuration and the event data.

   .. verify:: Update calls are forwarded to the SOME/IP lib.
      :id: VC_SWS_CM_EXT_00105

      Calling the Skeleton Field's Update method will lead to a call of the SOME/IP lib's send_message method, with the event's deployment configuration and the event data as method arguments. 


.. sw_req:: Sending SOME/IP StopSubscribeEventgroup messages
   :id: SWS_CM_EXT_00106
   :status: delegated
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :safety_level: QM
   
   Stopping the subscription of an *Event* of an *Eventgroup* by invoking the *unsubscribe* method of the SOME/IP lib shall *not* cause the sending of a SOME/IP StopSubscribeEventgroup message if there are still active subscriptions for other *Event*\ s of the same *Eventgroup*.
   
   Stopping the subscription of the *last* *Event* of an *Eventgroup* by invoking the *unsubscribe* method of the SOME/IP lib shall cause the sending of a SOME/IP StopSubscribeEventgroup message.


.. sw_req:: Forwarding calls to Set & Get to the SOME/IP lib
   :id: SWS_CM_EXT_00107
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_BINDING_PIPC, SC_COM_SIPGW_GATEWAY
   :safety_level: QM
   
   If *Set* or *Get* is called for one Field within a Proxy, the service availability shall be checked by calling the SOME/IP lib's *is_available* method.
   If the service is available, the *send_message* method of the SOME/IP lib shall be invoked with the method's deployment configuration and the method data.

   .. verify:: SOME/IP lib's send_message is called when sending a field request message.
      :id: VC_SWS_CM_EXT_00107

      Calling the Proxy Field's Get or Set method will lead to a call of the SOME/IP lib's send_message method, with the method's deployment configuration and the method data.

.. sw_req:: Conditions for sending of a SOME/IP request message
   :id: SWS_CM_EXT_00108
   :status: delegated
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   
   The sending of a SOME/IP request message shall be requested by invoking the SOME/IP lib's *send_message* method with the respective method deployment config and method data if the providing service instance has not stopped offering the service (either because the TTL contained in the SOME/IP OfferService message has expired or the service has sent a SOME/IP StopOfferService message).


PIPC Binding
------------

.. sw_req:: Subscription State API
   :id: SWS_CM_EXT_00300
   :status: accepted
   :satisfied_by: SC_COM_ARA_COM
   :relates_to: 
   :safety_level: QM
   
   The Communication Management shall provide an API *ara::com::SubscriptionState GetSubscriptionState() const;* as mentioned by SWS_CM_00316.

   .. verify:: The API is available.
      :id: VC_SWS_CM_EXT_00300

      The API exists for Proxy Events.


.. sw_req:: Mapping PIPC Subscription States to ARA Subscription States
   :id: SWS_CM_EXT_00301
   :status: accepted
   :satisfied_by: SC_COM_BINDING_PIPC
   :relates_to: 
   :safety_level: QM
   
   The Subscription States from the PIPC namespace shall be mapped to their according ARA Subscription States.

   .. verify:: PIPC's Subscription States are mapped properly.
      :id: VC_SWS_CM_EXT_00301

      The following mappings are done:

      - pipc::pub_sub::SubscriberPublicState::kSubscribed -> ara::com::SubscriptionState::kSubscribed
      - pipc::pub_sub::SubscriberPublicState::kNotSubscribed -> ara::com::SubscriptionState::kNotSubscribed
      - pipc::pub_sub::SubscriberPublicState::kSubscriptionPending -> ara::com::SubscriptionState::kSubscriptionPending


.. sw_req:: Mapping PIPC replies to a Method call's Future
   :id: SWS_CM_EXT_00200
   :status: verified
   :satisfied_by: SC_COM_BINDING_PIPC
   
   For replies to a PIPC RPC request, the following conditions shall be checked:

    - The payload is valid, meaning either a value of 'true' is passed for void output or the sample pointer is valid for non-void output
    - In case E2E is used, the payload check succeeds
    - In case serialization is used, the deserialization succeeds

   Only if all checks succeed, the request's promise shall be set to the (deserialized) payload of the received reply.
   If any check fails, the request's promise shall be set to an error.
   
   .. verify:: The request's promise is set to a value or an error as described.
      :id: VC_SWS_CM_EXT_00200
      
      A reply is received and its promise is set to a value if all checks succeed or to an error otherwise.

  

Communication API specification
===============================
