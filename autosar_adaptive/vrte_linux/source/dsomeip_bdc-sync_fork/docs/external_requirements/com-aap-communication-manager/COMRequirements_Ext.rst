COM_Ext Requirements Owned or Tested by SOMEIP
==========================================

.. sw_req:: Silently discarding SOME/IP event messages for unsubscribed events.
   :id: SWS_CM_EXT_00102
   :status: verified
   :satisfied_by: SC_DSOMEIP_LIB, SC_DSOMEIP_SD_LIB
   :safety_level: QM
   :securityrelevant: False
   
   For a SOME/IP-deployed event a received event message shall be silently discarded, if the SOME/IP lib's respective subscribe method has not been called, or the unsubscribe method has been called, or the TTL of the SOME/IP SubscribeEventgroup message has expired.

   .. verify:: An event is silently discarded if the requirement's conditions are met.
      :id: VC_SWS_CM_EXT_00102

      For all conditions mentioned in the requirement, the event is silently discarded.


.. sw_req:: Conditions for sending of a SOME/IP event message
   :id: SWS_CM_EXT_00104
   :status: accepted
   :satisfied_by: SC_DSOMEIP_LIB, SC_DSOMEIP_SD_LIB
   :safety_level: QM
   :securityrelevant: False
   
   The sending of a SOME/IP event message shall be requested by invoking the *send_message* method of the SOME/IP lib if there is at least one active subscriber and the offer of the service containing the event has not been stopped (either because the TTL contained in the SOME/IP OfferService message has expired or because the *stop_offer_service* method has been called).

   .. note:: The SOME/IP event message is sent wrongly even if the TTL contained in the SOME/IP OfferService message has expired.

   .. verify:: Conditions for sending of a SOME/IP event message is correct
      :id: VC_SWS_CM_EXT_00104

      SOME/IP event message is sent if there is at least one active subscriber and either the TTL contained in SOME/IP OfferService message has not yet expired, or the offer of the service has not been stopped.
      SOME/IP event message is not sent if there is no active subscriber, the TTL contained in SOME/IP OfferService message has already expired, or the offer of the service has been stopped.

.. sw_req:: Sending SOME/IP StopSubscribeEventgroup messages
   :id: SWS_CM_EXT_00106
   :status: verified
   :satisfied_by: SC_DSOMEIP_LIB, SC_DSOMEIP_SD_LIB
   :safety_level: QM
   :securityrelevant: False
   
   Stopping the subscription of an *Event* of an *Eventgroup* by invoking the *unsubscribe* method of the SOME/IP lib shall *not* cause the sending of a SOME/IP StopSubscribeEventgroup message if there are still active subscriptions for other *Event*\ s of the same *Eventgroup*.
   
   Stopping the subscription of the *last* *Event* of an *Eventgroup* by invoking the *unsubscribe* method of the SOME/IP lib shall cause the sending of a SOME/IP StopSubscribeEventgroup message.

   .. verify:: StopSubscribeEventgroup is sent only when all subscriptions to Events of an Eventgroup are stopped
      :id: VC_SWS_CM_EXT_00106
      
      StopSubscribeEventgroup is sent only when all subscriptions to Events of an Eventgroup are stopped


.. sw_req:: Conditions for sending of a SOME/IP request message
   :id: SWS_CM_EXT_00108
   :status: verified
   :satisfied_by: SC_DSOMEIP_LIB, SC_DSOMEIP_SD_LIB
   :safety_level: QM
   :securityrelevant: False
   
   The sending of a SOME/IP request message shall be requested by invoking the SOME/IP lib's *send_message* method with the respective method deployment config and method data if the providing service instance has not stopped offering the service (either because the TTL contained in the SOME/IP OfferService message has expired or the service has sent a SOME/IP StopOfferService message).
   
   .. verify:: Conditions for sending of a SOME/IP request message is correctly
      :id: VC_SWS_CM_EXT_00108

      SOME/IP request message is sent if the providing service instance has not stopped offering the service or if the TTL contained in SOME/IP OfferService message of the service instance has not yet expired.
      SOME/IP request message is not sent if the providing service instance has stopped offering the service or if the TTL contained in SOME/IP OfferService message of the service instance has alredy expired.
