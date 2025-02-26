COM Requirements Owned or Tested by SOMEIP
==========================================

.. sw_req:: Start of service discovery protocol on Server side
   :id: SWS_CM_00201__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: BP_DSOMEIP_EXT_COM_MNGR, SC_DSOMEIP_LIB, SC_DSOMEIP_SD_LIB
   
   The registration of a new offered service which is bound to SOME/IP shall trigger the start of the initial wait phase of the SOME/IP service discovery protocol.
   
   (`RS_CM_00204`_, `RS_CM_00101`_, `RS_SOMEIPSD_00024`_, `RS_SOMEIPSD_00013`_)
   
   .. verify:: OfferService messages are sent
      :id: VC_SWS_CM_00201
      
      The first OfferService message is sent in the Initial Wait phase based on INITIAL_DELAY..The delay is a random value between the minimum and maximum value of INITIAL_DELAY.
   
The different phases of SOME/IP Service Discovery on the Server side are configured in the Manifest in the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` element. The configuration is described in more detail in TPS_ManifestSpecification by

- [TPS_MANI_03012] (Initial Wait Phase),
- [TPS_MANI_03013] (Repetition Wait Phase),
- [TPS_MANI_03014] (Main Phase).

The corresponding timing parameters for these phases are configured via :ref:`InitialSdDelayConfig<ARMetaClass_InitialSdDelayConfig>` and :ref:`RequestResponseDelay<ARMetaClass_RequestResponseDelay>`. The sharing of timers is described in [TPS_MANI_03230].

.. sw_req:: Start of service discovery protocol on Client side
   :id: SWS_CM_00209__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: BP_DSOMEIP_EXT_COM_MNGR, SC_DSOMEIP_LIB, SC_DSOMEIP_SD_LIB

   The search for a new service which is bound to SOME/IP shall trigger the start of the initial wait phase.
   
   .. verify:: FindService messages are sent
      :id: VC_SWS_CM_00209
      
      - The first FindService message is sent in the Initial Wait phase based on INITIAL_DELAY.
      - The delay is a random value between the minimum and maximum value of INITIAL_DELAY. The succeeding FindService messages are sent in Repetition phase based on REPETITIONS_BASE_DELAY and REPETITIONS_MAX.
   
(See also [PRS_SOMEIPSD_00395], [PRS_SOMEIPSD_00397], [PRS_SOMEIPSD_00399], [PRS_SOMEIPSD_00416], [PRS_SOMEIPSD_00435], [PRS_SOMEIPSD_00752] and [PRS_SOMEIPSD_00133])

The different phases of SOME/IP Service Discovery on the Client side are configured in the Manifest in the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` element. The configuration is described in more detail in TPS_ManifestSpecification by

- [TPS_MANI_03026] (Initial Wait Phase),
- [TPS_MANI_03027] (Repetition Wait Phase).

The corresponding timing parameters for these phases are configured via :ref:`InitialSdDelayConfig<ARMetaClass_InitialSdDelayConfig>` and :ref:`RequestResponseDelay<ARMetaClass_RequestResponseDelay>`. The sharing of timers is described in [TPS_MANI_03231]. TTL for Find Service Entries is described in [TPS_MANI_03028].

.. sw_req:: Header Byte order
   :id: SWS_CM_10013__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: BP_DSOMEIP_EXT_COM_MNGR, SC_DSOMEIP_LIB

   All headers shall be encoded in network byte order Big Endian (MostSignificantByteFirst) [RFC 791].
   
   (`RS_CM_00204`_, `RS_SOMEIP_00026`_)
   
   .. verify:: SOME/IP Header is encoded correctly
      :id: VC_SWS_CM_10013
      
      SOME/IP Header is encoded in network byte order (most significant byte to least significat byte).
   
   .. note:: This means that Length and Type fields shall be always in network byte order.

.. sw_req:: Transport protocol for sending of a SOME/IP event message
   :id: SWS_CM_10288__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB

   The SOME/IP event message shall be transmitted using UDP if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]). The SOME/IP event message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.transportProtocol`_ in the Manifest if this threshold has not been reached (see [PRS_SOMEIPSD_00802]).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00010`_)
   
   .. verify:: Transport protocol used for sending SOME/IP event messages are correct
      :id: VC_SWS_CM_10288

      The transport protocol used for sending a SOME/IP event message is either UDP if the multicastThreshold of SomeipProvidedEventGroup has been reached or if not, the transport protocol defined by the attribute SomeipServiceInterfaceDeployment.eventDeployment.transportProtocol.

.. sw_req:: Source of a SOME/IP event message
   :id: SWS_CM_10289__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB

   The SOME/IP event message shall use the unicast IP address and port taken from the IPv4/v6 Endpoint Option (see [PRS_SOMEIPSD_00304]) of the SOME/IP OfferService message ([:need:`SWS_CM_00203`]) as source address and source port for the transmission.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00042`_)
   
   .. note:: The following are not yet supported:
   
      -  IPv6 Endpoint Option

   
   .. verify:: Source address and port for the transmission of a SOME/IP event message are correct
      :id: VC_SWS_CM_10289

      The source address and port used for the transmission of a SOME/IP event message are correct as specified in this requirement.

.. sw_req:: Destination of a SOME/IP event message
   :id: SWS_CM_10290__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB

   The SOME/IP event message shall use the multicast IP address and the port taken from the IPv4/v6 Multicast Option (see [PRS_SOMEIPSD_00322]) of the SOME/IP SubscribeEventgroupAck message (see [:need:`SWS_CM_00206`]) as destination address and destination port for the transmission if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]). The SOME/IP event message shall use the unicast IP address and the port taken from the IPv4/v6 Endpoint Option (see [PRS_SOMEIPSD_00304]) of the SOME/IP SubscribeEventgroup message ([:need:`SWS_CM_00205`]) as destination address and destination port for the transmission if this threshold has not been reached (see [PRS_SOMEIPSD_00134]). In case multiple Endpoint Options have been contained in the SOME/IP SubscribeEventgroup message, the one matching the selected transport protocol (see [:need:`SWS_CM_10289`]) shall be used.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00042`_)
   
   .. note:: The following are not yet supported:
   
      - Sending SOME/IP event message to an IPv6 endpoint
      - Sending SOME/IP event message to an IPv6 multicast endpoint

   
   .. verify:: Destination address and port for the transmission of a SOME/IP event message are correct
      :id: VC_SWS_CM_10290

      The destination address and port used for the transmission of a SOME/IP event message are correct as specified in this requirement.
   
.. sw_req:: Content of the SOME/IP event message
   :id: SWS_CM_10291__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   The entries in the SOME/IP event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) is unused for event messages (according to [PRS_SOMEIP_00702]) and thus shall be set to 0x0000.
   - In case of inactive Session Handling, see [:need:`SWS_CM_10240`], the Session ID (see [PRS_SOMEIP_00703]) is unused for event messages and thus shall be set to 0x0000 (see [PRS_SOMEIP_00932]) and [PRS_SOMEIP_00925]). In case of active Session Handling, see [:need:`SWS_CM_10240`], the Session ID is used for event messages and thus shall be incremented (with proper wrap around) upon every transmission of an event message (see [PRS_SOMEIP_00933], [PRS_SOMEIP_00934], [PRS_SOMEIP_00521], and [PRS_SOMEIP_00925]).

     The information whether the Session Handling is activated or deactivated for an event can be derived from the `ApSomeipTransformationProps.sessionHandling`_ attribute contained in the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` that is referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` that in turn points to the event.
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *NOTIFICATION* (0x02).
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for event messages and thus (according to [PRS_SOMEIP_00925]) shall be set to *E_OK* (0x00).
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.event`_\ ) according to the SOME/IP serialization rules.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_)
   
   .. note:: The required behavior is performed in IT_UDP, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Contents of the SOME/IP event message are correct
      :id: VC_SWS_CM_10291__SOMEIP
      
      The contents of the SOME/IP event message are correct as specified in this requirement.
   
The serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.
   
.. sw_req:: Identifying the right event
   :id: SWS_CM_10293__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Event ID (see [PRS_SOMEIP_00040]) and the `SomeipEventDeployment.eventId`_ attribute of the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right event shall be identified.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00022`_)
   
   .. note:: The required behavior is performed in IT_UDP, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Check (by executing the communication between the service publisher and the subscriber) if the event message of a subscribed event contains the same ServiceID and EventID as the one configured for this SomeIpServiceInterfaceDeployment and SomeIpEventDeployment
      :id: VC_SWS_CM_10293__SOMEIP
      
      Check (by executing the communication between the service publisher and the subscriber) if the event message of a subscribed event contains the same ServiceID and EventID as the one configured for this SomeIpServiceInterfaceDeployment and SomeIpEventDeployment

.. sw_req:: Transport protocol for sending of a SOME/IP request message
   :id: SWS_CM_10298__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   The SOME/IP request message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.methodDeployment`_.\ `SomeipMethodDeployment.transportProtocol`_ in the Manifest.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00006`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00010`_)
   
   .. note:: The required behavior is performed in IT_Methods, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Transport protocol for sending of SOME/IP request message is correct
      :id: VC_SWS_CM_10298__SOMEIP
      
      SOME/IP request message is sent using the transport protocol defined by SomeipServiceInterfaceDeployment.methodDeployment.transportProtocol. 

.. sw_req:: Identifying the right method
   :id: SWS_CM_10303__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Method ID (see [PRS_SOMEIP_00038]) and the `SomeipMethodDeployment.methodId`_ attribute of the :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right method shall be identified.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00006`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00021`_)
   
   .. note:: The required behavior is performed in IT_Methods, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Check (by executing the communication between the service publisher and the subscriber) if the subscription message contains the same ServiceID and MethodID as the one configured for this SomeIpServiceInterfaceDeployment and SomeIpMethodDeployment
      :id: VC_SWS_CM_10303__SOMEIP
      
      Check (by executing the communication between the service publisher and the subscriber) if the subscription message contains the same ServiceID and MethodID as the one configured for this SomeIpServiceInterfaceDeployment and SomeIpMethodDeployment

.. sw_req:: Transport protocol for sending of a SOME/IP response message
   :id: SWS_CM_10309__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   The SOME/IP response message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.methodDeployment`_.\ `SomeipMethodDeployment.transportProtocol`_ in the Manifest.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00010`_)
   
   .. note:: The required behavior is performed in IT_Methods, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Transport protocol used for sending SOME/IP response message is correct
      :id: VC_SWS_CM_10309__SOMEIP

      SOME/IP response message is sent using the transport protocol defined by SomeipServiceInterfaceDeployment.methodDeployment.transportProtocol.

.. sw_req:: Destination of a SOME/IP response message
   :id: SWS_CM_10311__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   The SOME/IP response message shall use the unicast source IP address and the source port of the corresponding received SOME/IP request message (see [:need:`SWS_CM_10299`]) as destination address and destination port for the transmission.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_)
   
   .. verify:: Check if the Destination IP-Address and the Destination Port of the response message is the same as the Source IP-Address and the Source Port of the request message
      :id: VC_SWS_CM_10311__SOMEIP
      
      - Check if the Destination IP-Address and the Destination Port of the response message is the same as the Source IP-Address and the Source Port of the request message.
      - Check that the response message is received on the socket used to send the request message.

.. sw_req:: Transport protocol for sending of a SOME/IP event message
   :id: SWS_CM_10320__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   The SOME/IP event message shall be transmitted using UDP if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]). The SOME/IP event message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.notifier`_.\ `SomeipEventDeployment.transportProtocol`_ in the Manifest if this threshold has not been reached (see [PRS_SOMEIPSD_00802]).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00010`_)
   
   .. verify:: Transport protocol used for sending SOME/IP event messages are correct
      :id: VC_SWS_CM_10320
      
      The transport protocol used for sending a SOME/IP event message is either UDP if the multicastThreshold of SomeipProvidedEventGroup has been reached or if not, the transport protocol defined by the attribute SomeipServiceInterfaceDeployment.fieldDeployment.notifier.transportProtocol.

.. sw_req:: Source of a SOME/IP event message
   :id: SWS_CM_10321__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   The source address and the source port of the SOME/IP event message shall set according to [:need:`SWS_CM_10289`].
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00042`_)
   
   .. verify:: Source address and port of SOME/IP event message are correct
      :id: VC_SWS_CM_10321
      
      Source address and port of SOME/IP event message are correct based on [SWS_CM_10289].

.. sw_req:: Destination of a SOME/IP event message
   :id: SWS_CM_10322__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   The destination address and the destination port of the SOME/IP event message shall be set according to [:need:`SWS_CM_10290`].
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00042`_)
   
   .. verify:: Destination address and port of SOME/IP event message are correct
      :id: VC_SWS_CM_10322
      
      Destination address and port of SOME/IP event message are correct based on [SWS_CM_10290].
   
.. sw_req:: Content of the SOME/IP event message
   :id: SWS_CM_10323__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   The entries in the SOME/IP event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.notifier`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) is unused for event messages (according to [PRS_SOMEIP_00702]) and thus shall be set to 0x0000.
   - In case of inactive Session Handling, see [:need:`SWS_CM_10240`], the Session ID (see [PRS_SOMEIP_00703]) is unused for event messages and thus shall be set to 0x0000 (see [PRS_SOMEIP_00932]) and [PRS_SOMEIP_00925]). In case of active Session Handling, see [:need:`SWS_CM_10240`], the Session ID is used for event messages and thus shall be incremented (with proper wrap around) upon every transmission of an event message (see [PRS_SOMEIP_00933], [PRS_SOMEIP_00934], [PRS_SOMEIP_00521], and [PRS_SOMEIP_00925]).

     The information whether the Session Handling is activated or deactivated for an event can be derived from the `ApSomeipTransformationProps.sessionHandling`_ attribute contained in the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` that is referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` that in turn points to the event.
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *NOTIFICATION* (0x02).
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for event messages and thus (according to [PRS_SOMEIP_00925]) shall be set to *E_OK* (0x00).
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`Field<ARMetaClass_Field>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.field`_\ ) according to the SOME/IP serialization rules.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_)
   
   .. note:: The required behavior is performed in IT_UDP, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Contents of the SOME/IP event message are correct
      :id: VC_SWS_CM_10323__SOMEIP
      
      The contents of the SOME/IP event message are correct as specified in this requirement.
   
The SOME/IP serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.

.. sw_req:: Identifying the right event
   :id: SWS_CM_10325__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Event ID (see [PRS_SOMEIP_00040]) and the `SomeipEventDeployment.eventId`_ attribute of the :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>`.\ `SomeipFieldDeployment.notifier`_\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right event shall be identified.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00022`_)
   
   .. note:: The required behavior is performed in IT_UDP, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Check (by executing the communication between the service publisher and the subscriber) if a subscribed field contains the same ServiceID and EventID as the one configured for this field via the parameters SomeIpServiceInterfaceDeployment and SomeIpFieldDeployment.
      :id: VC_SWS_CM_10325__SOMEIP
      
      Check (by executing the communication between the service publisher and the subscriber) if a subscribed field contains the same ServiceID and EventID as the one configured for this field via the parameters SomeIpServiceInterfaceDeployment and SomeIpFieldDeployment.

.. sw_req:: Transport protocol for sending of a SOME/IP request message
   :id: SWS_CM_10330__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   The SOME/IP request message for the *Set* method shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.set`_.\ `SomeipMethodDeployment.transportProtocol`_ in the Manifest. The SOME/IP request message for the *Get* method shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.get`_.\ `SomeipMethodDeployment.transportProtocol`_ respectively.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00010`_)
   
   .. note:: The required behavior is performed in IT_UDP, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Transport protocol used for sending SOME/IP request message is correct
      :id: VC_SWS_CM_10330
      
      SOME/IP request message is sent using the transport protocol defined by SomeipServiceInterfaceDeployment.fieldDeployment.set.transportProtocol or SomeipServiceInterfaceDeployment.fieldDeployment.get.transportProtocol.

.. sw_req:: Identifying the right method
   :id: SWS_CM_10335__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Method ID (see [PRS_SOMEIP_00038]) and the `SomeipMethodDeployment.methodId`_ attribute of the :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>`.\ `SomeipFieldDeployment.set`_\ s and :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>`.\ `SomeipFieldDeployment.get`_\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right method shall be identified.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00217`_, `RS_CM_00218`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00021`_)
   
   .. note:: The required behavior is performed in IT_UDP, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Check (by executing the communication between the service publisher and the subscriber) if a subscribed field contains the same ServiceID and MethodID (for Getter and Setter) as the one configured for this field via the parameters SomeIpServiceInterfaceDeployment and SomeIpFieldDeployment
      :id: VC_SWS_CM_10335__SOMEIP
      
      Check (by executing the communication between the service publisher and the subscriber) if a subscribed field contains the same ServiceID and MethodID (for Getter and Setter) as the one configured for this field via the parameters SomeIpServiceInterfaceDeployment and SomeIpFieldDeployment

.. sw_req:: Transport protocol for sending of a SOME/IP response message
   :id: SWS_CM_10341__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   The SOME/IP response message for the *Set* method shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.set`_.\ `SomeipMethodDeployment.transportProtocol`_ in the Manifest. The SOME/IP response message for the *Get* method shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.get`_.\ `SomeipMethodDeployment.transportProtocol`_ respectively.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00010`_)
   
   .. note:: The required behavior is performed in IT_UDP, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Transport protocol used for sending SOME/IP response message is correct
      :id: VC_SWS_CM_10341
      
      SOME/IP response message is sent using the transport protocol defined by SomeipServiceInterfaceDeployment.fieldDeployment.set.transportProtocol or SomeipServiceInterfaceDeployment.fieldDeployment.get.transportProtocol.

.. sw_req:: Data accumulation for UDP data transmission
   :id: SWS_CM_10387__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   To allow for the transmission of multiple SOME/IP event, method request and method response messages within a single UDP datagram, data accumulation for UDP data transmission shall be supported.
   
   (`RS_CM_00204`_)
   
   .. verify:: Data accumulation for UDP data transmission
      :id: VC_SWS_CM_10387

      Data accumulation for UDP data transmission is supported based on SWS_CM_10388, SWS_CM_10389 and SWS_CM_10390

.. sw_req:: Enabling of data accumulation for UDP data transmission
   :id: SWS_CM_10388__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   Data accumulation for UDP data transmission over the `SomeipServiceInstanceToMachineMapping.udpPort`_ and `EthernetCommunicationConnector.unicastNetworkEndpoint`_ defined on the :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` that is referenced by a :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>` shall be enabled if the attribute :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold`_ is set to a value. In this case all event and method messages that are configured for data accumulation shall be aggregated in a buffer until a transmission trigger (see [:need:`SWS_CM_10389`] and [:need:`SWS_CM_10390`]) arrives and the data transmission starts.
   
   (`RS_CM_00204`_)
   
   .. verify:: Enabling of data accumulation for UDP data transmission
      :id: VC_SWS_CM_10388

      All event and method messages that are configured for data accumulation are sent in a single packet when SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold is set to a value and the transmission trigger arrives.

.. sw_req:: Configuration of a data accumulation on a ProvidedSomeipServiceInstance for transmission over UDP
   :id: SWS_CM_10389__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   For a :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` all `SomeipMethodProps.method`_ responses and `SomeipEventProps.event`_\ s for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.never`_ shall be aggregated in a buffer until a trigger arrives that starts the data transmission.
   
   The following trigger options shall be supported:
   
   - a SOME/IP message needs to be transmitted for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.always`_.
   - the `SomeipCollectionProps.udpCollectionBufferTimeout`_ is reached for one of the SOME/IP message already aggregated in the buffer.
   - the buffer size defined by the attribute `SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold`_ is reached.
   - adding the `SomeipMethodProps.method`_ response or `SomeipEventProps.event`_ to the buffer would lead to a message larger than the maximum possible size (e.g. MTU size). In this case the actual buffer shall be triggered before handling the new event or method response.

   (`RS_CM_00204`_)
   
   .. verify:: Data accumulation on a ProvidedSomeipServiceInstance
      :id: VC_SWS_CM_10389

      Contents of the buffer for a ProvidedSomeipServiceInstance is sent based on the triggers mentioned in this requirement.

.. sw_req:: Configuration of a data accumulation on a RequiredSomeipServiceInstance for transmission over UDP
   :id: SWS_CM_10390__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   For a :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` all `SomeipMethodProps.method`_ requests for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.never`_ shall be aggregated in a buffer until a trigger arrives that starts the data transmission.
   
   The following trigger options shall be supported:
   
   - a SOME/IP message needs to be transmitted for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.always`_.
   - the `SomeipCollectionProps.udpCollectionBufferTimeout`_ is reached for one of the SOME/IP message already aggregated in the buffer.
   - the buffer size defined by the attribute `SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold`_ is reached.
   - adding the `SomeipMethodProps.method`_ request or `SomeipEventProps.event`_ to the buffer would lead to a message larger than the maximum possible size (e.g. MTU size). In this case the actual buffer shall be triggered before handling the new event or method response.

   (`RS_CM_00204`_)
   
   .. verify:: Data accumulation on a RequiredSomeipServiceInstance
      :id: VC_SWS_CM_10390

      Contents of the buffer for a RequiredSomeipServiceInstance is sent based on the triggers mentioned in this requirement.

.. sw_req:: SomeIpBurstTransmission
   :id: SWS_CM_10445__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   If parameter :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.burstSize`_, :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`.\ `SomeipMethodDeployment.burstSizeRequest`_ or :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`.\ `SomeipMethodDeployment.burstSizeResponse`_ is set to a value > 1 and the corresponding message is segmented no separationTime shall be applied for this number of segments. If not configured, SeparationTime will be applied between all frames.
   
   (`RS_SOMEIP_00051`_)
   
   .. verify:: separationTime shall not be applied for number of segments
      :id: VC_SWS_CM_10445
      
      When parameter SomeipEventDeployment.burstSize, SomeipMethodDeployment.burstSizeRequest or SomeipMethodDeployment.burstSizeResponse is set to a value > 1 and the corresponding message is segmented no separationTime shall be applied for this number of segments.

.. sw_req:: event message segmentation
   :id: SWS_CM_10454__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   If the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>` aggregates :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.maximumSegmentLength`_ *the SOME/IP event message* shall be transmitted/received using segmentation as described in [PRS_SOMEIP_00720] and following. If a :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.separationTime`_ is provided, it shall be considered on sender side.
   
   (`RS_SOMEIP_00051`_)

   .. verify:: SOME/IP event message is transmitted/received correctly
      :id: VC_SWS_CM_10454
      
      SOME/IP event message is transmitted/received correctly. The separationTime is considered on the sender side if it is provided. 

.. sw_req:: method request message segmentation
   :id: SWS_CM_10455__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   If the :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>` aggregates :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`.\ `SomeipMethodDeployment.maximumSegmentLengthRequest`_ *the SOME/IP request message* shall be transmitted/received using segmentation as described in [PRS_SOMEIP_00720] and following. If a :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`.\ `SomeipMethodDeployment.separationTimeRequest`_ is provided, it shall be considered on sender side.
   
   (`RS_SOMEIP_00051`_)
 
   .. verify:: SOME/IP request message is transmitted/received correctly
      :id: VC_SWS_CM_10455
      
      SOME/IP request message is transmitted/received correctly. The separationTimeRequest is considered on the sender side if it is provided. 

.. sw_req:: Small messages segmentation
   :id: SWS_CM_10457__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   For messages that would fit into one segment no segmentation (i.e. no *TP-Header*\ ) shall be applied.
   
   (`RS_SOMEIP_00051`_)
   
   .. verify:: Messages that fits into one segment has no segmentation
      :id: VC_SWS_CM_10457
      
      Messages that fits into one segment has no segmentation.

.. sw_req:: Transport protocol for sending of an event message
   :id: SWS_CM_80022__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   The event message shall be transmitted using UDP if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]).
   
   The event message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.transportProtocol`_ in the Manifest if this threshold has not been reached (see [PRS_SOMEIPSD_00802]).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00010`_, `RS_CM_00004`_)
   
   .. verify:: Transport protocol used for sending event messages are correct
      :id: VC_SWS_CM_80022
   
      The transport protocol used for sending of an event message is either UDP if the multicastThreshold of SomeipProvidedEventGroup has been reached or if not, the transport protocol defined by the attribute SomeipServiceInterfaceDeployment.eventDeployment.transportProtocol.

Based on [:need:`SWS_CM_10289`]:

.. sw_req:: Source of an event message
   :id: SWS_CM_80023__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   The event message shall use the unicast IP address and port taken from the IPv4/v6 Endpoint Option (see [PRS_SOMEIPSD_00304]) of the SOME/IP OfferService message ([:need:`SWS_CM_00203`]) as source address and source port for the transmission.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00042`_, `RS_CM_00004`_)
   
   .. note:: The following are not yet supported:

      - IPv6 Endpoint Option

   .. verify:: Source address and port for the transmission of an event message are correct
      :id: VC_SWS_CM_80023

      The source address and port used for the transmission of an event message are correct as specified in this requirement.
   
Based on [:need:`SWS_CM_10290`]:

.. sw_req:: Destination of an event message
   :id: SWS_CM_80024__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   The event message shall use the multicast IP address and the port taken from the IPv4/v6 Multicast Option (see [PRS_SOMEIPSD_00322]) of the SOME/IP SubscribeEventgroupAck message (see [:need:`SWS_CM_00206`]) as destination address and destination port for the transmission if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]). The event message shall use the unicast IP address and the port taken from the IPv4/v6 Endpoint Option (see [PRS_SOMEIPSD_00304]) of the SOME/IP SubscribeEventgroup message ([:need:`SWS_CM_00205`]) as destination address and destination port for the transmission if this threshold has not been reached (see [PRS_SOMEIPSD_00134]). In case multiple Endpoint Options have been contained in the SOME/IP SubscribeEventgroup message, the one matching the selected transport protocol (see [:need:`SWS_CM_80023`]) shall be used.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00042`_, `RS_CM_00004`_)
   
   .. note:: The following are not yet supported:

      - Sending SOME/IP event message to an IPv6 endpoint
      - Sending SOME/IP event message to an IPv6 multicast endpoint

      
   .. verify:: Destination address and port of event message is correct
      :id: VC_SWS_CM_80024

      The destination address and port used for the transmission of a event message are correct as specified in this requirement.
   
Based on the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ and `SomeipEventDeployment.eventId`_ the respective event is determined. If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.someip`_ `SomeipEventDeployment.serializer`_ the SOME/IP event handling applies.

Based on [:need:`SWS_CM_10291__SOMEIP`]:

.. sw_req:: Content of the SOME/IP serialized event message
   :id: SWS_CM_80025__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.someip`_ then 
   
   the entries in the SOME/IP serialized event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) is unused for event messages (according to [PRS_SOMEIP_00702]) and thus shall be set to 0x0000.
   - In case of inactive Session Handling, see [SWS_CM_80240], the Session ID (see [PRS_SOMEIP_00703]) is unused for event messages and thus shall be set to 0x0000 (see [PRS_SOMEIP_00932]) and [PRS_SOMEIP_00925]).

     In case of active Session Handling, see [SWS_CM_80240], the Session ID is used for event messages and thus shall be incremented (with proper wrap around) upon every transmission of an event message (see [PRS_SOMEIP_00933], [PRS_SOMEIP_00934], [PRS_SOMEIP_00521], and [PRS_SOMEIP_00925]).

     The information whether the Session Handling is activated or deactivated for an event can be derived from the `ApSomeipTransformationProps.sessionHandling`_ attribute contained in the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` that is referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` that in turn points to the event.
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *NOTIFICATION* (0x02).
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for event messages and thus (according to [PRS_SOMEIP_00925]) shall be set to *E_OK* (0x00).
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.event`_\ ) according to the SOME/IP serialization rules.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_CM_00004`_)
   
   .. verify:: Contents of the SOME/IP serialized event message are correct
      :id: VC_SWS_CM_80025__SOMEIP
      
      The contents of the SOME/IP serialized event message are correct as specified in this requirement.
   
If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.signalBased`_ the signal-based event handling applies. As the message containing the signal-based payload is going to be routed to the Classic platform (without the *SOME/IP Transformation*\ ) the header just contains the *Message Id* (i.e. *ServiceID* and *Event ID*\ ) (see [:need:`SWS_CM_80026__SOMEIP`]).

.. sw_req:: Content of the signal-based serialized event message
   :id: SWS_CM_80026__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then 
   
   the entries in the signal-based event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.event`_\ ) according to the signal-service-translation serialization rules defined in TPS-ManifestSpecification `DOC_TPS_2d_ManifestSpecification`_.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_CM_00004`_)
   
   .. note:: The required behavior is performed in IT_S2S, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Contents of the signal-based serialized event message are correct
      :id: VC_SWS_CM_80026__SOMEIP
         
      The contents of the signal-based serialized event message are correct as specified in this requirement.
   
If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.someip`_ `SomeipEventDeployment.serializer`_ the SOME/IP event handling applies.

Based on [:need:`SWS_CM_10292`]:

.. sw_req:: Checks for a received SOME/IP serialized event message
   :id: SWS_CM_80027__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.someip`_ then 
   
   upon reception of a SOME/IP serialized event message the following checks shall be conducted:
   
   - Verify that the Protocol Version (see [PRS_SOMEIP_00052]) is set to 0x01.
   - Use the Length being larger than 8 in combination with the Message type (see [PRS_SOMEIP_00055]) being set to *NOTIFICATION* to determine that the received SOME/IP message is actually an event.
   - Use the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element in the Manifest to determine the right :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   - Verify that the Event ID (see [PRS_SOMEIP_00040]) matches the `SomeipEventDeployment.eventId`_ attribute of one of the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` which have the attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ set to `SerializationTechnologyEnum.someip`_.
   - Verify that the Client ID (see [PRS_SOMEIP_00702]) is set to 0x0000.
   - Verify that the Interface Version (see [PRS_SOMEIP_00053]) matches :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - Verify that the Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is set to *E_OK* (0x00).

   If any of the above checks fails the received SOME/IP serialized event message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00019`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00008`_, `RS_SOMEIP_00014`_, `RS_CM_00004`_)
   
   .. verify:: SOME/IP serialized event message is discarded if contents are incorrect
      :id: VC_SWS_CM_80027
      
      SOME/IP serialized event message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged. 
   
If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.signalBased`_ the signal-based event handling applies. As the message containing the signal-based payload is coming from the Classic platform (without the *SOME/IP Transformation*\ ) the header just contains the *Message Id* (i.e. *ServiceID* and *Event ID*\ ) (see [:need:`SWS_CM_80028`]).

.. sw_req:: Checks for a received signal-based serialized event message
   :id: SWS_CM_80028__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then 
   
   upon reception of a signal-based serialized event message the following checks shall be conducted:
   
   - Use the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element in the Manifest to determine the right :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   - Verify that the Event ID (see [PRS_SOMEIP_00040]) matches the `SomeipEventDeployment.eventId`_ attribute of one of the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` which have the attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ set to `SerializationTechnologyEnum.signalBased`_.
   - Verify that the Length is larger than 0.

   If any of the above checks fails the received signal-based event message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00019`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00008`_, `RS_SOMEIP_00014`_, `RS_CM_00004`_)
   
   .. verify:: Signal-based serialized event message is discarded if contents are incorrect
      :id: VC_SWS_CM_80028
      
      Signal-based serialized event message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged. 
   
[:need:`SWS_CM_10293__SOMEIP`] applies.

Based on [:need:`SWS_CM_10379`]:

.. sw_req:: Silently discarding event messages for unsubscribed events
   :id: SWS_CM_80030__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB, SC_DSOMEIP_SD_LIB
   
   If the event identified according to [:need:`SWS_CM_10293__SOMEIP`] does not have an active subscription because the *Subscribe* method (see [:need:`SWS_CM_00141`]) of the specific *Event* class of the *ServiceProxy* class has not been called, or the *Unsubscribe* method (see [:need:`SWS_CM_00151`]) of the specific *Event* class of the *ServiceProxy* class has been called, or the TTL of the SOME/IP SubscribeEventgroup message (see [:need:`SWS_CM_00205`]) has expired, then the received event message shall be silently discarded (i.e., [:need:`SWS_CM_80032`], [:need:`SWS_CM_80033`], [:need:`SWS_CM_10295`], and [:need:`SWS_CM_10296`] shall *not* be performed).
   
   (`RS_CM_00204`_, `RS_CM_00203`_, `RS_SOMEIP_00004`_, `RS_CM_00004`_)
   
   .. verify:: Event messages for unsubscribed events are silently discarded correctly
      :id: VC_SWS_CM_80030
      
      Event message is silently discarded when no Subscribe is sent, Unsubscribe is sent, or when the TTL of the SOME/IP SubscribeEventgroup message has expired.
   
[:need:`SWS_CM_10296`] applies.

Based on [:need:`SWS_CM_10320`]:

.. sw_req:: Transport protocol for sending of an event message
   :id: SWS_CM_80064__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB
   
   The event message shall be transmitted using UDP if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]).
   
   The event message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.notifier`_.\ `SomeipEventDeployment.transportProtocol`_ in the Manifest if this threshold has not been reached (see [PRS_SOMEIPSD_00802]).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00010`_, `RS_CM_00004`_)

   .. note:: Field of Signal Based Network binding is not supported.
   
   .. verify:: Transport protocol used for sending event messages are correct
      :id: VC_SWS_CM_80064
      
      The transport protocol used for sending an event message is either UDP if the multicastThreshold of SomeipProvidedEventGroup has been reached or if not, the transport protocol defined by the attribute SomeipServiceInterfaceDeployment.fieldDeployment.notifier.transportProtocol.

Based on [:need:`SWS_CM_10380`]:

.. sw_req:: Silently discarding event messages for unsubscribed events
   :id: SWS_CM_80072__SOMEIP
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_LIB, SC_DSOMEIP_SD_LIB

   If the event identified according to [:need:`SWS_CM_10325__SOMEIP`] does not have an active subscription because the *Subscribe* method (see [:need:`SWS_CM_00141`]) of the specific *Field* class of the *ServiceProxy* class has not been called, or the *Unsubscribe* method (see [:need:`SWS_CM_00151`]) of the specific *Field* class of the *ServiceProxy* class has been called, or the TTL of the SOME/IP SubscribeEventgroup message (see [:need:`SWS_CM_00205`]) has expired, then the received event message shall be silently discarded (i.e., [:need:`SWS_CM_80074`], [:need:`SWS_CM_80101`], [:need:`SWS_CM_10327`], and [:need:`SWS_CM_10328`] shall *not* be performed).
   
   (`RS_CM_00204`_, `RS_CM_00203`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_CM_00004`_)

   .. note:: Field of Signal Based Network binding is not supported.

   .. verify:: Event messages for unsubscribed events are silently discarded correctly
      :id: VC_SWS_CM_80072
      
      Event message is silently discarded when no Subscribe is sent, Unsubscribe is sent, or when the TTL of the SOME/IP SubscribeEventgroup message has expired.
   
[:need:`SWS_CM_10328`] applies.
