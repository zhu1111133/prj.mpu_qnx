#########################################
COM Specification for the SOME-IP Binding
#########################################

.. sw_req:: FIFO semantics for SOME/IP bindings
   :id: SWS_CM_EXT_00098
   :status: new/changed
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :safety_level: QM
   
   The Communication Management shall provide buffering with FIFO semantics between sender and receiver of events for SOME/IP bindings.


.. sw_req:: Forwarding calls to Subscribe & Unsubscribe to the SOME/IP lib
   :id: SWS_CM_EXT_00101
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_BINDING_PIPC, SC_COM_SIPGW_GATEWAY
   :safety_level: QM
   :securityrelevant: False
   
   If *Subscribe* is called for one Event within a Proxy, it shall be checked whether the no. of subscribers to the event changes from zero to one. In that case the *subscribe* call of the SOME/IP library shall be invoked.

   If *Unsubscribe* is called for one Event within a Proxy, it shall be checked whether the no. of subscribers to the event changes from one to zero. In that case the *unsubscribe* call of the SOME/IP library shall be invoked.

   .. verify:: Subscribe and Unsubscribe calls are forwarded to the SOME/IP lib.
      :id: VC_SWS_CM_EXT_00101

      Calling the Proxy Event's Subscribe method will lead to a call of the SOME/IP lib's subscribe method,
      calling its Unsubscribe method will lead to a call of the SOME/IP lib's unsubscribe method.


.. sw_req:: Silently discarding SOME/IP event messages for unsubscribed events
   :id: SWS_CM_EXT_00102
   :status: rejected
   :reject_reason: Delegated to SOMEIP, as the logic when to discard a received event message is implemented there.
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :safety_level: QM
   :securityrelevant: False
   :tags: DELEGATED
   
   For a SOME/IP-deployed event a received event message shall be silently discarded, if the SOME/IP lib's respective subscribe method has not been called, or the unsubscribe method has been called, or the TTL of the SOME/IP SubscribeEventgroup message has expired.


.. sw_req:: Forwarding calls to Send to the SOME/IP lib
   :id: SWS_CM_EXT_00103
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_BINDING_PIPC, SC_COM_SIPGW_GATEWAY
   :safety_level: QM
   :securityrelevant: False
   
   If *Send* is called for one Event within a locally offered Skeleton, the *send_message* method of the SOME/IP lib shall be invoked with the event's deployment configuration and the event data.

   .. verify:: Send calls are forwarded to the SOME/IP lib.
      :id: VC_SWS_CM_EXT_00103

      Calling the Skeleton Event's Send method will lead to a call of the SOME/IP lib's send_message method, with the event's deployment configuration and the event data as method arguments.


.. sw_req:: Conditions for sending of a SOME/IP event message
   :id: SWS_CM_EXT_00104
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the send_message invocation is implemented there.
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   :tags: DELEGATED
   
   The sending of a SOME/IP event message shall be requested by invoking the *send_message* method of the SOME/IP lib if there is at least one active subscriber and the offer of the service containing the event has not been stopped (either because the TTL contained in the SOME/IP OfferService message has expired or because the *stop_offer_service* method has been called).


.. sw_req:: Forwarding Field Notifier updates to the SOME/IP lib
   :id: SWS_CM_EXT_00105
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_BINDING_PIPC, SC_COM_SIPGW_GATEWAY
   :safety_level: QM
   :securityrelevant: False
   
   If *Update* is called for one Field within a locally offered Skeleton or if the *Future* returned by the *SetHandler* registered with *RegisterSetHandler* becomes ready, the *send_message* method of the SOME/IP lib shall be invoked with the event's deployment configuration and the event data.

   .. verify:: Update calls are forwarded to the SOME/IP lib.
      :id: VC_SWS_CM_EXT_00105

      Calling the Skeleton Field's Update method will lead to a call of the SOME/IP lib's send_message method, with the event's deployment configuration and the event data as method arguments. 


.. sw_req:: Sending SOME/IP StopSubscribeEventgroup messages
   :id: SWS_CM_EXT_00106
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the logic when to send a StopSubscribeEventgroup message is implemented there.
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :safety_level: QM
   :securityrelevant: False
   :tags: DELEGATED
   
   Stopping the subscription of an *Event* of an *Eventgroup* by invoking the *unsubscribe* method of the SOME/IP lib shall *not* cause the sending of a SOME/IP StopSubscribeEventgroup message if there are still active subscriptions for other *Event*\ s of the same *Eventgroup*.
   
   Stopping the subscription of the *last* *Event* of an *Eventgroup* by invoking the *unsubscribe* method of the SOME/IP lib shall cause the sending of a SOME/IP StopSubscribeEventgroup message.


.. sw_req:: Forwarding calls to Set & Get to the SOME/IP lib
   :id: SWS_CM_EXT_00107
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_BINDING_PIPC, SC_COM_SIPGW_GATEWAY
   :safety_level: QM
   :securityrelevant: False
   
   If *Set* or *Get* is called for one Field within a Proxy, the service availability shall be checked by calling the SOME/IP lib's *is_available* method.
   If the service is available, the *send_message* method of the SOME/IP lib shall be invoked with the method's deployment configuration and the method data.

   .. verify:: SOME/IP lib's send_message is called when sending a field request message.
      :id: VC_SWS_CM_EXT_00107

      Calling the Proxy Field's Get or Set method will lead to a call of the SOME/IP lib's send_message method, with the method's deployment configuration and the method data.

.. sw_req:: Conditions for sending of a SOME/IP request message
   :id: SWS_CM_EXT_00108
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the send_message method invocation is implemented there.
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   :tags: DELEGATED
   
   The sending of a SOME/IP request message shall be requested by invoking the SOME/IP lib's *send_message* method with the respective method deployment config and method data if the providing service instance has not stopped offering the service (either because the TTL contained in the SOME/IP OfferService message has expired or the service has sent a SOME/IP StopOfferService message).

Service Discovery
-----------------

.. sw_req:: Service Discovery for SOME/IP bindings
   :id: SWS_CM_EXT_00110
   :status: verified
   :satisfied_by: SC_COM_SD
   :safety_level: QM
   :securityrelevant: False

   For service instances with deployment type set to DeploymentType::SOME_IP the SOME/IP Service Discovery Protocol shall be used.

   .. verify:: Check that the correct Service Discovery Protocol is used based on the deployment type.
      :id: VC_SWS_CM_EXT_00110

      Check that Service Discovery Callbacks from Proxies and Skeletons with deployment type set to DeploymentType::SOME_IP are handled by the SOME/IP Service Discovery Protocol.

API Reference
-------------

.. sw_req:: Someip skeleton initialization
   :id: SWS_CM_EXT_00500
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_CONFIG_CLIENT_FLATCFG
   :safety_level: ASIL-B
   :securityrelevant: False

   The Communication Management shall call ClientFlatConfig::getSomeipProvidedInstance() during Skeleton construction in case of DeploymentType::SOME_IP. The configuration returned by ClientFlatConfig::getSomeipProvidedInstance() shall be used to initialize the instance and all components within. If ClientFlatConfig::getSomeipProvidedInstance() returns nullptr, then the skeleton constructor shall throw an exception as mentioned in [SWS_CORE_00003].

   .. verify:: Someip configuration is used.
      :id: VC_SWS_CM_EXT_00500

      Verify that Someip configuration is used in case of DeploymentType::SOME_IP.

.. sw_req:: Someip proxy initialization
   :id: SWS_CM_EXT_00503
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_CONFIG_CLIENT_FLATCFG
   :safety_level: ASIL-B
   :securityrelevant: False

   The Communication Management shall call ClientFlatConfig::getSomeipRequiredInstance() during Proxy construction in case of DeploymentType::SOME_IP. The configuration returned by ClientFlatConfig::getSomeipRequiredInstance() shall be used to initialize the instance and all components within. If ClientFlatConfig::getSomeipRequiredInstance() returns nullptr, then the proxy constructor shall throw an exception as mentioned in [SWS_CORE_00003].

   .. verify:: Someip configuration is used.
      :id: VC_SWS_CM_EXT_00503

      Verify that Someip configuration is used in case of DeploymentType::SOME_IP.


SOME/IP Network binding
-----------------------

.. sw_req:: Header Byte order
   :id: SWS_CM_EXT_10013
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because of SOME/IP Header.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   All headers shall be encoded in network byte order Big Endian (MostSignificantByteFirst) [RFC 791].
   
   .. note:: This means that Length and Type fields shall be always in network byte order.

   .. verify:: SOME/IP Header is encoded correctly
      :id: VC_SWS_CM_EXT_10013
      
      SOME/IP Header is encoded in network byte order (most significant byte to least significant byte).
   

.. sw_req:: Payload Byte order definition
   :id: SWS_CM_EXT_10172_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The byte order of the parameters inside the payload shall be defined by `ApSomeipTransformationProps.byteOrder`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.
   
   .. verify:: Byte order of payload changeable by configuration
      :id: VC_SWS_CM_EXT_10172_1
      
      In case ApSomeipTransformationProps.byteOrder is set to mostSignificantByteFirst, the data chunk's most significant byte is located at the lowest memory address.
      In case ApSomeipTransformationProps.byteOrder is set to mostSignificantByteLast, the data chunk's most significant byte is located at the highest memory address.
      In case ApSomeipTransformationProps.byteOrder is set to opaque, the default configuration of the machine is applied.

  
.. sw_req:: Session handling state
   :id: SWS_CM_EXT_10240
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_CONFIG_CLIENT_FLATCFG, SC_COM_SIPGW_GATEWAY
   :securityrelevant: False
   
   If :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.sessionHandling`_ is present and set to value :ref:`SOMEIPTransformerSessionHandlingEnum<ARMetaClass_SOMEIPTransformerSessionHandlingEnum>`.\ `SOMEIPTransformerSessionHandlingEnum.sessionHandlingActive`_, the Session handling shall be Active. If :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.sessionHandling`_ is present and set to value :ref:`SOMEIPTransformerSessionHandlingEnum<ARMetaClass_SOMEIPTransformerSessionHandlingEnum>`.\ `SOMEIPTransformerSessionHandlingEnum.sessionHandlingInactive`_, the Session handling shall be Inactive.
   
   .. verify:: Configure Events and Fields sessionHandling and check session handling flag.
      :id: VC_SWS_CM_EXT_10240

      In case Events and Fields sessionHandling is configured and set to value sessionHandlingActive, the session handling flag is true.
      In case Events and Fields sessionHandling is not configured or if the value is sessionHandlingInactive, the session handling flag is false.   
      

Service Discovery
^^^^^^^^^^^^^^^^^

The different phases of SOME/IP Service Discovery on the Server side are configured in the Manifest in the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` element. The configuration is described in more detail in TPS_ManifestSpecification by

- [TPS_MANI_03012] (Initial Wait Phase),
- [TPS_MANI_03013] (Repetition Wait Phase),
- [TPS_MANI_03014] (Main Phase).

The corresponding timing parameters for these phases are configured via :ref:`InitialSdDelayConfig<ARMetaClass_InitialSdDelayConfig>` and :ref:`RequestResponseDelay<ARMetaClass_RequestResponseDelay>`. The sharing of timers is described in [TPS_MANI_03230].

.. sw_req:: Start of service discovery protocol on Server side
   :id: SWS_CM_ARA_EXT_00201
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the Service Discovery on the Server configuration is done by ProvidedSomeipServiceInstance which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :securityrelevant: False
   
   The registration of a new offered service which is bound to SOME/IP shall trigger the start of the initial wait phase of the SOME/IP service discovery protocol.


.. sw_req:: Start of service discovery protocol on Client side
   :id: SWS_CM_ARA_EXT_00209
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the Service Discovery on the Client configuration is done by RequiredSomeipServiceInstance which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The search for a new service which is bound to SOME/IP shall trigger the start of the initial wait phase.
   

.. sw_req:: SOME/IP FindService message
   :id: SWS_CM_ARA_EXT_00202
   :status: rejected
   :reject_reason: FindService message is the responsibility of SOMEIP
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The entries in the SOME/IP FindService message shall be as follows:
   
   - The entry type shall be set to FindService (see [PRS_SOMEIPSD_00268] for numerical value).
   - The Service ID shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Instance ID shall be derived from the Manifest where the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` element defines the `RequiredSomeipServiceInstance.requiredServiceInstanceId`_ for the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` that is referenced by the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` in the role `AdaptivePlatformServiceInstance.serviceInterfaceDeployment`_. If the `RequiredSomeipServiceInstance.requiredServiceInstanceId`_ is set to "ALL" then 0xFFFF shall be used.
   - Major Version of the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` that is searched shall be derived from the Manifest where the :ref:`SomeipServiceVersion<ARMetaClass_SomeipServiceVersion>` element that is aggregated by the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` in the role `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_ defines the `SomeipServiceVersion.majorVersion`_.
   - Minor Version of the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` that is searched shall be derived from the Manifest from the `RequiredSomeipServiceInstance.requiredMinorVersion`_ attribute in the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>`.

     if `RequiredSomeipServiceInstance.versionDrivenFindBehavior`_ is set to `ServiceVersionAcceptanceKindEnum.minimumMinorVersion`_ then the `SomeipServiceVersion.minorVersion`_ shall be set to 0xFFFF FFFF and all found services with a minor version smaller than the `RequiredSomeipServiceInstance.requiredMinorVersion`_ shall not be considered for service discovery. if `RequiredSomeipServiceInstance.versionDrivenFindBehavior`_ is set to `ServiceVersionAcceptanceKindEnum.exactOrAnyMinorVersion`_ then the `SomeipServiceVersion.minorVersion`_ shall be set with the `RequiredSomeipServiceInstance.requiredMinorVersion`_. If the `SomeipServiceVersion.minorVersion`_ is set to "ALL", then 0xFFFF FFFF shall be used.
   - TTL shall be derived from the Manifest where the :ref:`SomeipSdClientServiceInstanceConfig<ARMetaClass_SomeipSdClientServiceInstanceConfig>` element that is referenced by the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` in the role `RequiredSomeipServiceInstance.sdClientConfig`_ defines the `SomeipSdClientServiceInstanceConfig.serviceFindTimeToLive`_.
   - Configuration Option shall be used in the find message if at least one `RequiredSomeipServiceInstance.capabilityRecord`_ is defined in the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` element. The content of the Configuration Option shall be derived from the key/value pairs defined in each `RequiredSomeipServiceInstance.capabilityRecord`_.


   .. note:: The following are not yet supported:
   
      -  Configuration Option

   .. verify:: Contents of the FindService message are correct
      :id: VC_SWS_CM_ARA_EXT_00202
      
      The contents of the FindService message are correct as specified in this requirement.
   

.. sw_req:: Version blacklist
   :id: SWS_CM_EXT_10202_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERVICE_IF
   :securityrelevant: False
   
   The service connection of a :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` with a certain :ref:`SomeipServiceVersion<ARMetaClass_SomeipServiceVersion>` shall not be considered for service discovery for this instance if this :ref:`SomeipServiceVersion<ARMetaClass_SomeipServiceVersion>` is listed inside a :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>`.\ `RequiredSomeipServiceInstance.blacklistedVersion`_.
   
   .. verify:: The handles are not returned from FindService when minor versions of found service are as same as minor versions of blacklist
      :id: VC_SWS_CM_EXT_10202_1
      
      The handles are not returned from FindService when minor versions of found service are as same as minor versions of RequiredSomeipServiceInstance.blacklistedVersion.
   

.. sw_req:: SOME/IP OfferService message
   :id: SWS_CM_ARA_EXT_00203
   :status: rejected
   :reject_reason: OfferService message is the responsibility of SOMEIP
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The entries in the SOME/IP OfferService message shall be as follows:
   
   - The entry type shall be set to OfferService (see [PRS_SOMEIPSD_00268] for numerical value).
   - The Service ID shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Instance ID shall be derived from the Manifest where the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` element defines the `ProvidedSomeipServiceInstance.serviceInstanceId`_ for the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` that is referenced by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `AdaptivePlatformServiceInstance.serviceInterfaceDeployment`_.
   - Major Version of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` that is offered shall be derived from the Manifest where the :ref:`SomeipServiceVersion<ARMetaClass_SomeipServiceVersion>` element that is aggregated by the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` in the role `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_ defines the `SomeipServiceVersion.majorVersion`_.
   - Minor Version of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` that is offered shall be derived from the Manifest where the :ref:`SomeipServiceVersion<ARMetaClass_SomeipServiceVersion>` element that is aggregated by the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` in the role `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_ defines the `SomeipServiceVersion.minorVersion`_.
   - TTL shall be derived from the Manifest where the :ref:`SomeipSdServerServiceInstanceConfig<ARMetaClass_SomeipSdServerServiceInstanceConfig>` element that is referenced by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `ProvidedSomeipServiceInstance.sdServerConfig`_ defines the `SomeipSdServerServiceInstanceConfig.serviceOfferTimeToLive`_.
   - IPv4 Endpoint Option shall be used if the :ref:`Machine<ARMetaClass_Machine>` to which the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` is mapped with the :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` provides an :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` that refers to a :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>` in the role `EthernetCommunicationConnector.unicastNetworkEndpoint`_ where an IPv4 Address is configured in the\ :ref:`Ipv4Configuration<ARMetaClass_Ipv4Configuration>` element.
   - IPv6 Endpoint Option shall be used if the :ref:`Machine<ARMetaClass_Machine>` to which the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` is mapped with the :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` provides an :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` that refers to a :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>` in the role `EthernetCommunicationConnector.unicastNetworkEndpoint`_ where an IPv6 Address is configured in the\ :ref:`Ipv6Configuration<ARMetaClass_Ipv6Configuration>` element.
   - The Transport Layer Protocol used in the IPv4 Endpoint option and/or IPv6 Endpoint option shall be derived from the Manifest where the :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>` element that maps the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` to an :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` of a :ref:`Machine<ARMetaClass_Machine>` defines the transport protocol and the port number.

     - UDP shall be used if :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.udpPort`_ is configured.
     - TCP shall be used if :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.tcpPort`_ is configured.


     In case the port number (\ :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.udpPort`_ or :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.tcpPort`_\ ) is configured to 0, an *ephemeral* port shall be used. If the port number is configured to a value different from 0 exactly that value shall be used.
   - Configuration Option shall be used in the offer message if at least one `ProvidedSomeipServiceInstance.capabilityRecord`_ is defined for the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>`. The content of the Configuration Option shall be derived from the key/value pairs defined in each `ProvidedSomeipServiceInstance.capabilityRecord`_.

  
   .. note:: The following are not yet supported:
   
      -  IPv6 Endpoint Option(PRS_SOMEIPSD_00359)
      -  Configuration Option
      -  Use of an ephemeral port if SomeipServiceInstanceToMachineMapping.udpPort is configured to 0
      -  Use of an ephemeral port if SomeipServiceInstanceToMachineMapping.tcpPort is configured to 0

   .. verify:: Contents of the OfferService message are correct
      :id: VC_SWS_CM_ARA_EXT_00203
      
      The contents of the OfferService message are correct as specified in this requirement.
   

.. sw_req:: SOME/IP StopOffer message
   :id: SWS_CM_ARA_EXT_00204
   :status: rejected
   :reject_reason: StopOffer message is the responsibility of SOMEIP
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The entries in the SOME/IP StopOffer message shall be as follows:
   
   - The entry type shall be set to StopOfferService (see [PRS_SOMEIPSD_00268] for numerical value).
   - ServiceId shall be set to the same value as in the OfferService message.
   - InstanceId shall be set to the same value as in the OfferService message.
   - Major Version shall be set to the same value as in the OfferService message.
   - Minor Version shall be set to the same value as in the OfferService message.
   - TTL shall be set to 0x000000 value.
   - IPv4 Endpoint Option shall be set to the same value as in the OfferService message.
   - IPv6 Endpoint Option shall be set to the same value as in the OfferService message.
   - Configuration Option shall be set to the same value as in the OfferService message.

   .. note:: The following are not yet supported:
   
      -  IPv6 Endpoint Option(PRS_SOMEIPSD_00359)
      -  Configuration Option

   .. verify:: Contents of the StopOffer message are correct
      :id: VC_SWS_CM_ARA_EXT_00204
      
      The contents of the StopOffer message are correct as specified in this requirement.
   

.. sw_req:: Sending SOME/IP SubscribeEventgroup messages - initial
   :id: SWS_CM_EXT_10377
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The subscription to *at least one* *Event* (\ :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.event`_\ ) of an *Eventgroup* (\ :ref:`SomeipEventGroup<ARMetaClass_SomeipEventGroup>`\ ) by invoking the *Subscribe* method (see [:need:`SWS_CM_EXT_00141_1`]) of the specific *Event* class of the *ServiceProxy* class shall cause the sending of a SOME/IP SubscribeEventgroup messages in case there is no active subscription for the particular *Eventgroup* (either because there was no previous subscription to this particular *Eventgroup* or the TTL of every received SubscribeGroupAck message (see [:need:`SWS_CM_ARA_EXT_00206`]) for the particular *Eventgroup* has already expired).
   
   The subscription to *at least one* *Event* of an *Eventgroup* by invoking the *Subscribe* method (see [:need:`SWS_CM_EXT_00141_1`]) of the specific *Event* class of the *ServiceProxy* class shall *not* cause the sending of a SOME/IP SubscribeEventgroup messages in case there is an active subscription for the particular *Eventgroup* (because there was some previous subscription to this particular *Eventgroup* and the TTL of at least one received SubscribeGroupAck message (see [:need:`SWS_CM_ARA_EXT_00206`]) for the particular *Eventgroup* has not yet expired).
   
   .. verify:: Create two Events Ev_1 and Ev_2 using the same EventGroupID.
      :id: VC_SWS_CM_EXT_10377
      
      - Create two Events Ev_1 and Ev_2 using the same EventGroupID.
      - Set the TTL to infinite
      - First subscribe for Ev_1 and then for Ev_2
      - Check that the SubscribeEventGroup message is sent only once
   

.. sw_req:: Sending SOME/IP SubscribeEventgroup messages - renewal
   :id: SWS_CM_EXT_10381
   :status: rejected
   :reject_reason: TTL is responsibility of SOMEIP
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   If the TTL of an active subscription for a particular *Eventgroup* is about to expire and there is *at least one* active subscription for an *Event* of this *Eventgroup*, a SubscribeEventgroup message shall be sent to refresh the active subscription to the particular *Eventgroup*.
   
   .. verify:: SubscribeEventgroup message is sent for every OfferService message
      :id: VC_SWS_CM_EXT_10381
      
      SubscribeEventgroup message is sent every time an OfferService message is received even if the TTL of the subscription has already expired
   

.. sw_req:: Content of SOME/IP SubscribeEventgroup message
   :id: SWS_CM_ARA_EXT_00205
   :status: rejected
   :reject_reason: SubscribeEventgroup message is the responsibility of SOMEIP
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The entries in the SOME/IP SubscribeEventgroup message shall be as follows:
   
   - The entry type shall be set to SubscribeEventgroup (see [PRS_SOMEIPSD_00270] for numerical value).
   - The Service ID shall be taken from the offer message.
   - The Instance ID shall be taken from the offer message.
   - Major Version shall be derived from the offer message.
   - Eventgroup ID shall be derived from Manifest where the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` element aggregates the :ref:`SomeipRequiredEventGroup<ARMetaClass_SomeipRequiredEventGroup>` in the role `RequiredSomeipServiceInstance.requiredEventGroup`_. The :ref:`SomeipRequiredEventGroup<ARMetaClass_SomeipRequiredEventGroup>` contains the `SomeipRequiredEventGroup.eventGroup`_ reference to the :ref:`SomeipEventGroup<ARMetaClass_SomeipEventGroup>` where the `SomeipEventGroup.eventGroupId`_ is defined.
   - TTL shall be derived from Manifest where the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` element aggregates the :ref:`SomeipRequiredEventGroup<ARMetaClass_SomeipRequiredEventGroup>` in the role `RequiredSomeipServiceInstance.requiredEventGroup`_. The :ref:`SomeipRequiredEventGroup<ARMetaClass_SomeipRequiredEventGroup>` aggregates the `SomeipRequiredEventGroup.sdClientEventGroupTimingConfig`_ where the `SomeipSdClientEventGroupTimingConfig.timeToLive`_ is defined.
   - IPv4 Endpoint Option shall be sent if the offer message contains an IPv4 Endpoint Option. In this case the IPv4 Address sent in the IPv4 Endpoint Option of the SubscribeEventgroup message is configured in the Manifest where the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` element is mapped with the :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` to an :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` of a :ref:`Machine<ARMetaClass_Machine>`. The :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` refers to a :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>` in the role `EthernetCommunicationConnector.unicastNetworkEndpoint`_ where an IPv4 Address is configured in the\ :ref:`Ipv4Configuration<ARMetaClass_Ipv4Configuration>` element.
   - IPv6 Endpoint Option shall be sent if the offer message contains an IPv6 Endpoint Option. In this case the IPv6 Address sent in the IPv6 Endpoint Option of the SubscribeEventgroup message is configured in the Manifest where the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` element is mapped with the :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` to an :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` of a :ref:`Machine<ARMetaClass_Machine>`. The :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` refers to a :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>` in the role `EthernetCommunicationConnector.unicastNetworkEndpoint`_ where an IPv6 Address is configured in the\ :ref:`Ipv6Configuration<ARMetaClass_Ipv6Configuration>` element.
   - The Transport Layer Protocol used in the IPv4 Endpoint option and/or IPv6 Endpoint option shall be derived from the Manifest where the :ref:`SomeipEventGroup<ARMetaClass_SomeipEventGroup>` points either to :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`\ s where the `SomeipEventDeployment.transportProtocol`_ is set to `TransportLayerProtocolEnum.udp`_ or to `TransportLayerProtocolEnum.tcp`_. The :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>` element that maps the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` to an :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` of a :ref:`Machine<ARMetaClass_Machine>` the transport protocol and the port number.

     - UDP shall be used if :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.udpPort`_ is configured and the :ref:`SomeipEventGroup<ARMetaClass_SomeipEventGroup>` contains :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`\ s where the `SomeipEventDeployment.transportProtocol`_ is set to `TransportLayerProtocolEnum.udp`_. The UDP port shall be derived from :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.udpPort`_. In case the port number (\ :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.udpPort`_\ ) is configured to 0, an *ephemeral* port shall be used. If the port number is configured to a value different from 0 exactly that value shall be used.
     - TCP shall be used if :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.tcpPort`_ is configured and the :ref:`SomeipEventGroup<ARMetaClass_SomeipEventGroup>` contains :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`\ s where the `SomeipEventDeployment.transportProtocol`_ is set to `TransportLayerProtocolEnum.tcp`_. The TCP port shall be derived from :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.tcpPort`_. In case the port number (\ :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.tcpPort`_\ ) is configured to 0, an *ephemeral* port shall be used. If the port number is configured to a value different from 0 exactly that value shall be used.
  
   .. note:: The following are not yet supported:
   
      -  IPv6 Endpoint Option
      -  Use of an ephemeral port if SomeipServiceInstanceToMachineMapping.udpPort is configured to 0
      -  Use of an ephemeral port if SomeipServiceInstanceToMachineMapping.tcpPort is configured to 0
      -  PRS_SOMEIPSD_00810/PRS_SOMEIPSD_00392/PRS_SOMEIPSD_00394/PRS_SOMEIPSD_00846/PRS_SOMEIPSD_00566

   .. verify:: Contents of the SubscribeEventgroup message are correct
      :id: VC_SWS_CM_ARA_EXT_00205

      The contents of the SubscribeEventgroup message are correct as specified in this requirement.
   

.. sw_req:: SOME/IP SubscribeEventgroupAck message
   :id: SWS_CM_ARA_EXT_00206
   :status: rejected
   :reject_reason: SubscribeEventgroupAck message is the responsibility of SOMEIP
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The entries in the SOME/IP SubscribeEventgroupAck message shall be as follows:
   
   - The entry type shall be set to SubscribeEventgroupAck (see [PRS_SOMEIPSD_00270] for numerical value).
   - ServiceId shall be set to the same value as in the SubscribeEventgroup message that is answered by this SubscribeEventgroupAck message.
   - InstanceId shall be set to the same value as in the SubscribeEventgroup message that is answered by this SubscribeEventgroupAck message.
   - Major Version shall be set to the same value as in the SubscribeEventgroup message that is answered by this SubscribeEventgroupAck message.
   - Eventgroup ID shall be set to the same value as in the SubscribeEventgroup message that is answered by this SubscribeEventgroupAck message.
   - TTL shall be set to the same value as in the SubscribeEventgroup message that is answered by this SubscribeEventgroupAck message.
   - IPv4 Multicast Option shall be derived from the Manifest if a `SomeipProvidedEventGroup.multicastThreshold`_ with a value greater 0 is defined for the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` and a `SomeipProvidedEventGroup.ipv4MulticastIpAddress`_ is defined for the same :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>`.
   - IPv6 Multicast Option shall be derived from the Manifest if a `SomeipProvidedEventGroup.multicastThreshold`_ with a value greater 0 is defined for the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` and a `SomeipProvidedEventGroup.ipv6MulticastIpAddress`_ is defined for the same :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>`.
   - The Transport Layer Protocol shall be set to UDP. Only UDP is supported as transport layer protocol in the IPv4 Multicast Option and/or IPv6 Multicast Option.
   - The UDP Port shall be derived from the the Manifest where the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` that aggregates the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` has the `SomeipProvidedEventGroup.eventMulticastUdpPort`_ defined.
  
   .. note:: The following are not yet supported:
   
      -  IPv6 Multicast Option
      -  PRS_SOMEIPSD_00810/PRS_SOMEIPSD_00392/PRS_SOMEIPSD_00394/PRS_SOMEIPSD_00846/PRS_SOMEIPSD_00566

   .. verify:: Contents of the SubscribeEventgroupAck message are correct
      :id: VC_SWS_CM_ARA_EXT_00206
      
      The contents of the SubscribeEventgroupAck message are correct are correct as specified in this requirement.
   

.. sw_req:: SOME/IP SubscribeEventgroupNack message
   :id: SWS_CM_ARA_EXT_00208
   :status: rejected
   :reject_reason: SubscribeEventgroupNack message is the responsibility of SOMEIP
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The entries in the SOME/IP SubscribeEventgroupNack message shall be as follows:
   
   - The entry type shall be set to SubscribeEventgroupNack (see [PRS_SOMEIPSD_00270] for numerical value).
   - ServiceId shall be set to the same value as in the SubscribeEventgroup message that is answered by this SubscribeEventgroupNack message.
   - InstanceId shall be set to the same value as in the SubscribeEventgroup message that is answered by this SubscribeEventgroupNack message.
   - Major Version shall be set to the same value as in the SubscribeEventgroup message that is answered by this SubscribeEventgroupNack message.
   - Eventgroup ID shall be set to the same value as in the SubscribeEventgroup message that is answered by this SubscribeEventgroupNack message.
   - TTL shall be set to the 0x000000 value.

   .. note:: The following are not yet supported:
   
      -  PRS_SOMEIPSD_00810/PRS_SOMEIPSD_00392/PRS_SOMEIPSD_00394/PRS_SOMEIPSD_00846/PRS_SOMEIPSD_00566

   .. verify:: Contents of the SubscribeEventgroupNack message are correct
      :id: VC_SWS_CM_ARA_EXT_00208
      
      The contents of the SubscribeEventgroupNack message are correct are correct as specified in this requirement.
 

.. sw_req:: Content of SOME/IP StopSubscribeEventgroup message
   :id: SWS_CM_ARA_EXT_00207
   :status: rejected
   :reject_reason: StopSubscribeEventgroup message is the responsibility of SOMEIP
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The entries in the SOME/IP StopSubscribeEventgroup message shall be as follows:
   
   - The entry type shall be set to StopSubscribeEventgroup (see [PRS_SOMEIPSD_00270] for numerical value).
   - ServiceId shall be set to the same value as in the SubscribeEventgroup message.
   - InstanceId shall be set to the same value as in the SubscribeEventgroup message.
   - Major Version shall be set to the same value as in the SubscribeEventgroup message.
   - Eventgroup ID shall be set to the same value as in the SubscribeEventgroup message.
   - TTL shall be set to the 0x000000 value.
   - IPv4 Endpoint Option shall be set to the same value as in the SubscribeEventgroup message.
   - IPv6 Endpoint Option shall be set to the same value as in the SubscribeEventgroup message.
   
   .. note:: The following are not yet supported:
   
      -  IPv6 Endpoint Option
      -  PRS_SOMEIPSD_00810/PRS_SOMEIPSD_00392/PRS_SOMEIPSD_00394/PRS_SOMEIPSD_00846/PRS_SOMEIPSD_00566

   .. verify:: Contents of the StopSubscribeEventgroup message are correct
      :id: VC_SWS_CM_ARA_EXT_00207
      
      The contents of the StopSubscribeEventgroup message are correct are correct as specified in this requirement.


Accumulation of SOME/IP messages
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: Data accumulation for UDP data transmission
   :id: SWS_CM_EXT_10387
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because event, method request and method response configuration belong to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   To allow for the transmission of multiple SOME/IP event, method request and method response messages within a single UDP datagram, data accumulation for UDP data transmission shall be supported.
      

.. sw_req:: Enabling of data accumulation for UDP data transmission
   :id: SWS_CM_EXT_10388
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because event, method request and method response configuration belong to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   Data accumulation for UDP data transmission over the `SomeipServiceInstanceToMachineMapping.udpPort`_ and `EthernetCommunicationConnector.unicastNetworkEndpoint`_ defined on the :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` that is referenced by a :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>` shall be enabled if the attribute :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold`_ is set to a value. In this case all event and method messages that are configured for data accumulation shall be aggregated in a buffer until a transmission trigger (see [:need:`SWS_CM_EXT_10389`] and [:need:`SWS_CM_EXT_10390`]) arrives and the data transmission starts.
   
   .. verify:: Enabling of data accumulation for UDP data transmission
      :id: VC_SWS_CM_EXT_10388

      All event and method messages that are configured for data accumulation are sent in a single packet when SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold is set to a value and the transmission trigger arrives.
   

.. sw_req:: Configuration of a data accumulation on a ProvidedSomeipServiceInstance for transmission over UDP
   :id: SWS_CM_EXT_10389
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because event, method request and method response configuration belong to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   For a :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` all `SomeipMethodProps.method`_ responses and `SomeipEventProps.event`_\ s for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.never`_ shall be aggregated in a buffer until a trigger arrives that starts the data transmission.
   
   The following trigger options shall be supported:
   
   - a SOME/IP message needs to be transmitted for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.always`_.
   - the `SomeipCollectionProps.udpCollectionBufferTimeout`_ is reached for one of the SOME/IP message already aggregated in the buffer.
   - the buffer size defined by the attribute `SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold`_ is reached.
   - adding the `SomeipMethodProps.method`_ response or `SomeipEventProps.event`_ to the buffer would lead to a message larger than the maximum possible size (e.g. MTU size). In this case the actual buffer shall be triggered before handling the new event or method response.
  
   .. verify:: Data accumulation on a ProvidedSomeipServiceInstance
      :id: VC_SWS_CM_EXT_10389

      Contents of the buffer for a ProvidedSomeipServiceInstance is sent based on the triggers mentioned in this requirement.
   

.. sw_req:: Configuration of a data accumulation on a RequiredSomeipServiceInstance for transmission over UDP
   :id: SWS_CM_EXT_10390
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because event, method request and method response configuration belong to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   For a :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` all `SomeipMethodProps.method`_ requests for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.never`_ shall be aggregated in a buffer until a trigger arrives that starts the data transmission.
   
   The following trigger options shall be supported:
   
   - a SOME/IP message needs to be transmitted for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.always`_.
   - the `SomeipCollectionProps.udpCollectionBufferTimeout`_ is reached for one of the SOME/IP message already aggregated in the buffer.
   - the buffer size defined by the attribute `SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold`_ is reached.
   - adding the `SomeipMethodProps.method`_ request or `SomeipEventProps.event`_ to the buffer would lead to a message larger than the maximum possible size (e.g. MTU size). In this case the actual buffer shall be triggered before handling the new event or method response.
   
   .. verify:: Data accumulation on a RequiredSomeipServiceInstance
      :id: VC_SWS_CM_EXT_10390

      Contents of the buffer for a RequiredSomeipServiceInstance is sent based on the triggers mentioned in this requirement.
   

Handling Events
^^^^^^^^^^^^^^^
   
.. sw_req:: Transport protocol for sending of a SOME/IP event message
   :id: SWS_CM_EXT_10288
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the event message configuration is done by SomeipProvidedEventGroup which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The SOME/IP event message shall be transmitted using UDP if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]). The SOME/IP event message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.transportProtocol`_ in the Manifest if this threshold has not been reached (see [PRS_SOMEIPSD_00802]).
   
   .. verify:: Transport protocol used for sending SOME/IP event messages are correct
      :id: VC_SWS_CM_EXT_10288

      The transport protocol used for sending a SOME/IP event message is either UDP if the multicastThreshold of SomeipProvidedEventGroup has been reached or if not, the transport protocol defined by the attribute SomeipServiceInterfaceDeployment.eventDeployment.transportProtocol.
   

.. sw_req:: Source of a SOME/IP event message
   :id: SWS_CM_EXT_10289
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the event message configuration is done by SomeipProvidedEventGroup which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The SOME/IP event message shall use the unicast IP address and port taken from the IPv4/v6 Endpoint Option (see [PRS_SOMEIPSD_00304]) of the SOME/IP OfferService message ([:need:`SWS_CM_ARA_EXT_00203`]) as source address and source port for the transmission.
   
   .. note:: The following are not yet supported:
   
      -  IPv6 Endpoint Option

   .. verify:: Source address and port for the transmission of a SOME/IP event message are correct
      :id: VC_SWS_CM_EXT_10289

      The source address and port used for the transmission of a SOME/IP event message are correct as specified in this requirement.
   

.. sw_req:: Destination of a SOME/IP event message
   :id: SWS_CM_EXT_10290
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the event message configuration is done by SomeipProvidedEventGroup which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The SOME/IP event message shall use the multicast IP address and the port taken from the IPv4/v6 Multicast Option (see [PRS_SOMEIPSD_00322]) of the SOME/IP SubscribeEventgroupAck message (see [:need:`SWS_CM_ARA_EXT_00206`]) as destination address and destination port for the transmission if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]). The SOME/IP event message shall use the unicast IP address and the port taken from the IPv4/v6 Endpoint Option (see [PRS_SOMEIPSD_00304]) of the SOME/IP SubscribeEventgroup message ([:need:`SWS_CM_ARA_EXT_00205`]) as destination address and destination port for the transmission if this threshold has not been reached (see [PRS_SOMEIPSD_00134]). In case multiple Endpoint Options have been contained in the SOME/IP SubscribeEventgroup message, the one matching the selected transport protocol (see [:need:`SWS_CM_EXT_10289`]) shall be used.
      
   .. note:: The following are not yet supported:
   
      - Sending SOME/IP event message to an IPv6 endpoint
      - Sending SOME/IP event message to an IPv6 multicast endpoint


   .. verify:: Destination address and port for the transmission of a SOME/IP event message are correct
      :id: VC_SWS_CM_EXT_10290

      The destination address and port used for the transmission of a SOME/IP event message are correct as specified in this requirement.
   

.. sw_req:: Content of the SOME/IP event message
   :id: SWS_CM_EXT_10291_1
   :status: verified
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP, SC_COM_SIPGW_GATEWAY, SC_COM_BINDING
   :securityrelevant: False
   
   The entries in the SOME/IP event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) is unused for event messages (according to [PRS_SOMEIP_00702]) and thus shall be set to 0x0000.
   - In case of inactive Session Handling, see [:need:`SWS_CM_EXT_10240`], the Session ID (see [PRS_SOMEIP_00703]) is unused for event messages and thus shall be set to 0x0000 (see [PRS_SOMEIP_00932]) and [PRS_SOMEIP_00925]). In case of active Session Handling, see [:need:`SWS_CM_EXT_10240`], the Session ID is used for event messages and thus shall be incremented (with proper wrap around) upon every transmission of an event message (see [PRS_SOMEIP_00933], [PRS_SOMEIP_00934], [PRS_SOMEIP_00521], and [PRS_SOMEIP_00925]).

     The information whether the Session Handling is activated or deactivated for an event can be derived from the `ApSomeipTransformationProps.sessionHandling`_ attribute contained in the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` that is referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` that in turn points to the event.
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *NOTIFICATION* (0x02).
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for event messages and thus (according to [PRS_SOMEIP_00925]) shall be set to *E_OK* (0x00).
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.event`_\ ) according to the SOME/IP serialization rules.
      
   .. verify:: Contents of the SOME/IP event message are correct
      :id: VC_SWS_CM_EXT_10291_1

      The contents of the SOME/IP event message are correct as specified in this requirement.
   
The serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.


.. sw_req:: Checks for a received SOME/IP event message
   :id: SWS_CM_EXT_10292
   :status: rejected
   :reject_reason: Check of SOME/IP event message is the responsibility of SOMEIP
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
      
   Upon reception of a SOME/IP event message the following checks shall be conducted:
   
   - Verify that the Protocol Version (see [PRS_SOMEIP_00052]) is set to 0x01.
   - Use the Length (see [PRS_SOMEIP_00042]) being larger than 8 in combination with the Message type (see [PRS_SOMEIP_00055]) being set to *NOTIFICATION* to determine that the received SOME/IP message is actually an event.
   - Use the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element in the Manifest to determine the right :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   - Verify that the Event ID (see [PRS_SOMEIP_00040]) matches the `SomeipEventDeployment.eventId`_ attribute of one of the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.
   - Verify that the Client ID (see [PRS_SOMEIP_00702]) is set to 0x0000.
   - Verify that the Interface Version (see [PRS_SOMEIP_00053]) matches :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - Verify that the Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is set to *E_OK* (0x00).

   If any of the above checks fails the received SOME/IP event message shall be discarded and and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   .. note:: This status can be changed to "implemented" after the [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191] is changed to "implemented"

   .. verify:: SOME/IP event message is discarded if contents are incorrect
      :id: VC_SWS_CM_EXT_10292
   
      SOME/IP event message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged.    
   

.. sw_req:: Identifying the right event
   :id: SWS_CM_EXT_10293_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Event ID (see [PRS_SOMEIP_00040]) and the `SomeipEventDeployment.eventId`_ attribute of the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right event shall be identified.
   
   .. verify:: Event's data published is the same as the received data.
      :id: VC_SWS_CM_EXT_10293_1
      
      In case of establishing communication between the service publisher (which publishes an Event) and the subscriber, the Event's data received by the subscriber matches the data transmitted by the publisher, for a given EventID and ServiceID.


.. sw_req:: Invoke receive handler
   :id: SWS_CM_EXT_10296_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   In case a receive handler was registered using the *SetReceiveHandler* method (see [:need:`SWS_CM_EXT_00181`]) of the respective *Event* class for the event determined according to [:need:`SWS_CM_EXT_10293_1`] this registered receive handler shall be invoked.
   
   .. verify:: Register a receive handler and check that it is invoked.
      :id: VC_SWS_CM_EXT_10296_1
      
      In case a ReceiveHandler was registered for a Proxy Event, receiving a new event leads to the invocation of the ReceiveHandler.
   

.. sw_req:: Deserializing the payload
   :id: SWS_CM_EXT_10294_1
   :status: verified
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :safety_level: QM
   :securityrelevant: False
   
   Based on the event determined according to [:need:`SWS_CM_EXT_10293_1`] the Payload of the SOME/IP event message (i.e., the serialized :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.event`_\ ) shall be deserialized according to the SOME/IP serialization rules.
   
   .. verify:: Payload shall be deserialized according to the SOME/IP serialization rules
      :id: VC_SWS_CM_EXT_10294_1
      
      Payload shall be deserialized according to the SOME/IP serialization rules
   
The serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.


.. sw_req:: Providing the received event data
   :id: SWS_CM_EXT_10295_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   The deserialized payload containing the event data shall be provided via the *GetNewSamples* (see [:need:`SWS_CM_EXT_00701_1`]) method of the respective *Event* class for the event determined according to [:need:`SWS_CM_EXT_10293_1`].
   
   .. verify:: The Event's data sent and received is the same.
      :id: VC_SWS_CM_EXT_10295_1
      
      In case *GetNewSamples* is called, the Event's data that is received at the subscriber’s end, is the same as the data transmitted by the publisher.
   

.. sw_req:: Failures in sending a SOME/IP event message
   :id: SWS_CM_EXT_10360
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   If the sending of the *SOME/IP* event message fails locally (due to a network error which is notified to the *ara::com* implementation), the *ara::com* implementation shall return an error indicating "network binding failure" in the Result of the *Send()* method of the respective Event class (see [:need:`SWS_CM_EXT_00162`] and [:need:`SWS_CM_EXT_90437_1`]).
   
   .. verify:: Error is returned in case of local failure.
      :id: VC_SWS_CM_EXT_10360
      
      *Send()* returns a *ComErrc::kCommunicationStackError* in case the sending of the event message fails locally.


Handling Method Calls
^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: Conditions for sending of a SOME/IP request message
   :id: SWS_CM_EXT_10297_1
   :status: verified
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP, SC_COM_BINDING
   :securityrelevant: False
   
   The sending of a SOME/IP request message shall be requested by invoking the function call operator (\ *operator()*\ ) of the respective *Method* class (see [:need:`SWS_CM_EXT_00196_1`]) if the providing service instance has not stopped offering the service (either because the TTL contained in the SOME/IP OfferService message (see [:need:`SWS_CM_ARA_EXT_00203`]) has expired or because the *StopOfferService* method (see [:need:`SWS_CM_EXT_00111_1`]) of the *ServiceSkeleton* class has been called).
   
   .. verify:: SOME/IP request message are sent correctly
      :id: VC_SWS_CM_EXT_10297_1

      SOME/IP request message is sent if the providing service instance has not stopped offering the service or if the TTL contained in SOME/IP OfferService message of the service instance has not yet expired.
   

.. sw_req:: Failures in sending of a SOME/IP request message
   :id: SWS_CM_EXT_10441
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   If the sending of the SOME/IP request message fails locally (in a way which is notified to the *ara::com* implementation), the *ara::com* implementation shall make the *Future* returned by the function call operator (\ *operator()*\ ) of the respective *Method* class (see [:need:`SWS_CM_EXT_00196_1`]) ready according to [:need:`SWS_CM_EXT_10440`].
  
   .. verify:: If the sending of the SOME/IP request message fails with operator(), return value of Future will be returned with SWS_CM_EXT_10440 conformance.
      :id: VC_SWS_CM_EXT_10441
      
      If the sending of the SOME/IP request message fails with operator(), return value of Future will be returned with SWS_CM_EXT_10440 conformance.
   

.. sw_req:: Transport protocol for sending of a SOME/IP request message
   :id: SWS_CM_EXT_10298_1
   :status: rejected
   :reject_reason: Transport protocol is responsibility of SOMEIP.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP, SC_COM_SIPGW_GATEWAY
   :securityrelevant: False
   
   The SOME/IP request message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.methodDeployment`_.\ `SomeipMethodDeployment.transportProtocol`_ in the Manifest.
    
   .. note:: The required behavior is performed in BT_Methods, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Transport protocol for sending of SOME/IP request message is correct
      :id: VC_SWS_CM_EXT_10298_1
      
      SOME/IP request message is sent using the transport protocol defined by SomeipServiceInterfaceDeployment.methodDeployment.transportProtocol. 
   

.. sw_req:: Source of a SOME/IP request message
   :id: SWS_CM_EXT_10299
   :status: rejected
   :reject_reason: Source (port) is responsibility of SOMEIP.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The SOME/IP request message shall use the unicast IP address defined in the Manifest by the :ref:`Ipv4Configuration<ARMetaClass_Ipv4Configuration>`/:ref:`Ipv6Configuration<ARMetaClass_Ipv6Configuration>` attribute of the :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>` that is referenced (in role `EthernetCommunicationConnector.unicastNetworkEndpoint`_\ ) by the :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` of a :ref:`Machine<ARMetaClass_Machine>` which in turn is mapped to the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` by means of a :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>` as source address for the transmission. The port number configured via `SomeipServiceInstanceToMachineMapping.udpPort`_ shall be used to derive the source port for the transmission in case the selected transport protocol (see [:need:`SWS_CM_EXT_10298_1`]) is UDP. If this port number is configured to 0, an *ephemeral* port shall be used. If the port number is configured to a value different from 0 exactly that port shall be used. The port number configured via `SomeipServiceInstanceToMachineMapping.tcpPort`_ shall be used to derive the source port for the transmission in case the selected transport protocol (see [:need:`SWS_CM_EXT_10298_1`]) is TCP. If this port number is configured to 0, an *ephemeral* port shall be used. If the port number is configured to a value different from 0 exactly that port shall be used.
      
   .. note:: The following are not yet supported:
      
      -  Sending SOME/IP request message via IPv6
      -  Sending SOME/IP request message using an ephemeral port if port number of the selected transport protocol is configured to 0

   .. verify:: Source address and port of SOME/IP request message is correct
      :id: VC_SWS_CM_EXT_10299
      
      The source address and port of SOME/IP request message is correct as specified in this requirement.
   

.. sw_req:: Destination of a SOME/IP request message
   :id: SWS_CM_EXT_10300
   :status: rejected
   :reject_reason: Destination (port) is responsibility of SOMEIP.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The SOME/IP request message shall use the unicast IP address and port taken from the IPv4/v6 Endpoint Option (see [PRS_SOMEIPSD_00304]) of the SOME/IP OfferService message ([:need:`SWS_CM_ARA_EXT_00203`]) as destination address and destination port for the transmission. In case multiple Endpoint Options have been contained in the SOME/IP OfferService message, the one matching the selected transport protocol (see [:need:`SWS_CM_EXT_10298_1`]) shall be used.
   
  
   .. note:: The following is not yet supported:
      
      -  Sending SOME/IP request message to IPv6 endpoint

   .. verify:: Destination address and port of SOME/IP request message is correct
      :id: VC_SWS_CM_EXT_10300
      
      The destination address and port of SOME/IP request message is correct as specified in this requirement.
   

.. sw_req:: Content of the SOME/IP request message
   :id: SWS_CM_EXT_10301
   :status: accepted
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The entries in the SOME/IP request message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00038]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Method ID (see [PRS_SOMEIP_00038]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.methodDeployment`_.\ `SomeipMethodDeployment.methodId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) shall be set to a value that uniquely identifies the client within a :ref:`Machine<ARMetaClass_Machine>`. - This may be achieved by dynamically generating unique client IDs upon construction of the *ServiceProxy*.
   - The Session ID (see [PRS_SOMEIP_00703]) shall be set to 0x0001 for the first call of a particular method by a given client and shall be incremented by 1 after each call performed by this client for the respective method (see [PRS_SOMEIP_00533]). Once the Session ID reaches 0xFFFF, it shall wrap around and start with 0x0001 again (see [PRS_SOMEIP_00521]).
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *REQUEST_NO_RETURN* (0x01) in case the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` referenced by `ServiceInterfaceDeployment.methodDeployment`_.\ `ServiceMethodDeployment.method`_ contains a `ClientServerOperation.fireAndForget`_ attribute which is set to *true*. The Message Type shall be set to *REQUEST* (0x00) otherwise.
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for request messages and thus (according to [PRS_SOMEIP_00920]) shall be set to *E_OK* (0x00).
   - The Payload shall contain the serialized payload (i.e., the :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>`\ s of the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` with `ArgumentDataPrototype.direction`_ set to `ArgumentDirectionEnum.in`_ and `ArgumentDirectionEnum.inout`_ serialized according to their order) according to the SOME/IP serialization rules.
   
   .. note:: PRS_SOMEIP_00058 and PRS_SOMEIP_00191 are not yet implemented. The required behavior is performed in BT_Methods, but to satisfy VC it is needed to check the packet. 
   
   .. verify:: Contents of the SOME/IP request message are correct
      :id: VC_SWS_CM_EXT_10301
      
      The contents of the SOME/IP request message are correct as specified in this requirement.
   
The SOME/IP serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.


.. sw_req:: Checks for a received SOME/IP request message
   :id: SWS_CM_EXT_10302
   :status: rejected
   :reject_reason: Check of SOME/IP request message is the responsibility of SOMEIP.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
      
   Upon reception of a SOME/IP request message the following checks shall be conducted:
   
   - Verify that the Protocol Version (see [PRS_SOMEIP_00052]) is set to 0x01.
   - Verify that the Length (see [PRS_SOMEIP_00042]) is larger than 7.
   - Use the Message Type (see [PRS_SOMEIP_00055]) which is set to either *REQUEST_NO_RETURN* (0x01) or *REQUEST* (0x00) to determine that the received SOME/IP message is actually a SOME/IP request message.
   - Use the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element in the Manifest to determine the right :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   - Verify that the Method ID (see [PRS_SOMEIP_00038]) matches the `SomeipMethodDeployment.methodId`_ attribute of one of the :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.
   - Verify that the Message Type (see [PRS_SOMEIP_00055]) is set to *REQUEST_NO_RETURN* (0x01) in case the the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` referenced by `ServiceInterfaceDeployment.methodDeployment`_.\ `ServiceMethodDeployment.method`_ of the :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>` with matching `SomeipMethodDeployment.methodId`_ attribute contains a `ClientServerOperation.fireAndForget`_ attribute which is set to *true*. Verify that the Message Type is set to *REQUEST* (0x00) otherwise.
   - Verify that the Interface Version (see [PRS_SOMEIP_00053]) matches :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - Verify that the Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is set to *E_OK* (0x00).

   If any of the above checks fails the received SOME/IP request message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   .. note:: This status can be changed to "implemented" after the [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191] is changed to "implemented"

   .. verify:: SOME/IP request message is discarded if contents are incorrect
      :id: VC_SWS_CM_EXT_10302
      
      SOME/IP request message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged. 
   

.. sw_req:: Identifying the right method
   :id: SWS_CM_EXT_10303_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Method ID (see [PRS_SOMEIP_00038]) and the `SomeipMethodDeployment.methodId`_ attribute of the :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right method shall be identified.
     
   .. note:: The required behavior is performed in BT_Methods, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Check (by executing the communication between the service publisher and the subscriber) if the subscription message contains the same ServiceID and MethodID as the one configured for this SomeIpServiceInterfaceDeployment and SomeIpMethodDeployment
      :id: VC_SWS_CM_EXT_10303_1
      
      Check (by executing the communication between the service publisher and the subscriber) if the subscription message contains the same ServiceID and MethodID as the one configured for this SomeIpServiceInterfaceDeployment and SomeIpMethodDeployment
   

.. sw_req:: Deserializing the payload
   :id: SWS_CM_EXT_10304_1
   :status: verified
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :safety_level: QM 
   :securityrelevant: False
   
   Based on the method determined according to [:need:`SWS_CM_EXT_10303_1`] the Payload of the SOME/IP request message shall be deserialized according to the SOME/IP serialization rules.
   
   .. verify:: Payload shall be deserialized according to the SOME/IP serialization rules
      :id: VC_SWS_CM_EXT_10304_1
      
      Payload shall be deserialized according to the SOME/IP serialization rules
   
The SOME/IP serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.


.. sw_req:: Invoke the method - event driven
   :id: SWS_CM_EXT_10306_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   In case a *MethodCallProcessingMode* of either *kEvent* or *kEventSingleThread* has been passed to the constructor of the *ServiceSkeleton* (see [:need:`SWS_CM_EXT_00130_1`]), the deserialized payload containing the method data (i.e., method ID and input arguments) shall be used to invoke the service method (see [:need:`SWS_CM_EXT_00191_1`]) identified according to [:need:`SWS_CM_EXT_10303_1`] of the *ServiceSkeleton* class as a consequence to the reception of the SOME/IP request message.
   
   .. verify:: Communication is possible with the constructor of ServiceSkeleton that specifies either kEvent or kEventSingleThread of MethodCallProcessingMode
      :id: VC_SWS_CM_EXT_10306_1
      
      - Communication is possible with the constructor of ServiceSkeleton that specifies either kEvent or kEventSingleThread of MethodCallProcessingMode. Method implementation from skeleton will be called asynchronously upon receiving a call from a proxy.
      - In case of kEvent the behaviour of method calls will be concurrent.
      - In case of kEventSingleThread the method calls will be sequential.
   

.. sw_req:: Invoke the method - polling
   :id: SWS_CM_EXT_10307_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   In case a *MethodCallProcessingMode* of *kPoll* has been passed to the constructor of the *ServiceSkeleton* (see [:need:`SWS_CM_EXT_00130_1`]), the deserialized payload containing the method data (i.e., method ID and input arguments) shall be used to invoke the service method (see [:need:`SWS_CM_EXT_00191_1`]) identified according to [:need:`SWS_CM_EXT_10303_1`] of the *ServiceSkeleton* class upon a call to the *ProcessNextMethodCall* method (see [:need:`SWS_CM_EXT_00199_1`]) of the *ServiceSkeleton* class.
   
   .. verify:: Communication is possible with the constructor of ServiceSkeleton that specifies kPoll of MethodCallProcessingMode
      :id: VC_SWS_CM_EXT_10307_1
      
      Communication is possible with the constructor of ServiceSkeleton that specifies kPoll of MethodCallProcessingMode. Method implementation from skeleton will be called when using ProcessNextMethodCall() if there was a receiving call from a proxy.
   

.. sw_req:: Dealing with unmodelled ApApplicationErrors
   :id: SWS_CM_EXT_10447_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERVICE_IF
   :securityrelevant: False
   
   If the service method (see [:need:`SWS_CM_EXT_00191_1`]) returns an :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` different from the modeled ones (i.e., different from the ones referenced by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` in role `ClientServerOperation.possibleApError`_ or in role `ClientServerOperation.possibleApErrorSet`_.\ `ApApplicationErrorSet.apApplicationError`_\ ),treating this as a violation according to [SWS_CORE_00003]. No message shall be sent back to the client.
   
   .. verify:: In case of Unmodelled ApplicationError, do not send the message back to the client.
      :id: VC_SWS_CM_EXT_10447_1
      
      - In case of Unmodelled ApplicationError, do not send the message back to the client.
      - In case of Unmodelled ApplicationError, make a violation according to [SWS_CORE_00003].


.. sw_req:: SOME/IP response message result.
   :id: SWS_CM_EXT_10308_2
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_SIPGW_GATEWAY
   :securityrelevant: False
   
   The result of the response message must comply with [:need:`SWS_CM_EXT_10308_1`] in case the message type of the SOME/IP request message was set to *REQUEST* (0x00).
   
   .. verify:: Verify SOME/IP response message result
      :id: VC_SWS_CM_EXT_10308_2

      Ensure that the SOME/IP response message *ara::core::Future* contains one of the following results:

      - a valid value or
      - an *ara::core::ErrorCode*
      
      In case of containing an *ara::core::ErrorCode*, check this error matches one of the possible :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s of the service method.


.. sw_req:: Transport protocol for sending of a SOME/IP response message
   :id: SWS_CM_EXT_10309_1
   :status: rejected
   :reject_reason: Transport protocol is responsibility of SOMEIP.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP, SC_COM_SIPGW_GATEWAY
   :securityrelevant: False
   
   The SOME/IP response message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.methodDeployment`_.\ `SomeipMethodDeployment.transportProtocol`_ in the Manifest.
   
   .. note:: The required behavior is performed in BT_Methods, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Transport protocol used for sending SOME/IP response message is correct
      :id: VC_SWS_CM_EXT_10309_1

      SOME/IP response message is sent using the transport protocol defined by SomeipServiceInterfaceDeployment.methodDeployment.transportProtocol.
   

.. sw_req:: Source of a SOME/IP response message
   :id: SWS_CM_EXT_10310
   :status: rejected
   :reject_reason: Source (port) is responsibility of SOMEIP.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The SOME/IP response message shall use the unicast IP address defined in the Manifest by the :ref:`Ipv4Configuration<ARMetaClass_Ipv4Configuration>`/:ref:`Ipv6Configuration<ARMetaClass_Ipv6Configuration>` attribute of the :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>` that is referenced (in role `EthernetCommunicationConnector.unicastNetworkEndpoint`_\ ) by the :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` of a :ref:`Machine<ARMetaClass_Machine>` which in turn is mapped to the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` by means of a :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>` as source address for the transmission. The port number configured via `SomeipServiceInstanceToMachineMapping.udpPort`_ shall be used to derive the source port for the transmission in case the selected transport protocol (see [:need:`SWS_CM_EXT_10309_1`]) is UDP. If this port number is configured to 0, an *ephemeral* port shall be used. If the port number is configured to a value different from 0 exactly that port shall be used. The port number configured via `SomeipServiceInstanceToMachineMapping.tcpPort`_ shall be used to derive the source port for the transmission in case the selected transport protocol (see [:need:`SWS_CM_EXT_10309_1`]) is TCP. If this port number is configured to 0, an *ephemeral* port shall be used. If the port number is configured to a value different from 0 exactly that port shall be used.
   
   .. note:: The following are not yet supported:

      - Sending SOME/IP response message via IPv6 
      - Sending SOME/IP response message using an ephemeral port if port number of the selected transport protocol is configured to 0

   .. verify:: Source address and port of SOME/IP response message is correct
      :id: VC_SWS_CM_EXT_10310

      The source address and port of SOME/IP response message is correct as specified in this requirement.
   

.. sw_req:: Destination of a SOME/IP response message
   :id: SWS_CM_EXT_10311_1
   :status: rejected
   :reject_reason: Destination (port) is responsibility of SOMEIP.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP, SC_COM_SIPGW_GATEWAY
   :securityrelevant: False
   
   The SOME/IP response message shall use the unicast source IP address and the source port of the corresponding received SOME/IP request message (see [:need:`SWS_CM_EXT_10299`]) as destination address and destination port for the transmission.
   
   .. verify:: Check if the Destination IP-Address and the Destination Port of the response message is the same as the Source IP-Address and the Source Port of the request message
      :id: VC_SWS_CM_EXT_10311_1
      
      - Check if the Destination IP-Address and the Destination Port of the response message is the same as the Source IP-Address and the Source Port of the request message.
      - Check that the response message is received on the socket used to send the request message.


.. sw_req:: Content of the SOME/IP response message
   :id: SWS_CM_EXT_10312_1
   :status: verified
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP, SC_COM_SIPGW_GATEWAY, SC_COM_BINDING
   :securityrelevant: False
   
   The entries in the SOME/IP response message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00038]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Method ID (see [PRS_SOMEIP_00038]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.methodDeployment`_.\ `SomeipMethodDeployment.methodId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) shall be copied from the corresponding SOME/IP request message (see [:need:`SWS_CM_EXT_10301`]).
   - The Session ID (see [PRS_SOMEIP_00703]) shall be copied from the corresponding SOME/IP request message (see [:need:`SWS_CM_EXT_10301`]).
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *ERROR* (0x81) in case the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` returned one of the possible :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s referenced by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` in role `ClientServerOperation.possibleApError`_ or in role `ClientServerOperation.possibleApErrorSet`_.\ `ApApplicationErrorSet.apApplicationError`_\ \ [#d1e31066]_. The Message Type shall be set to *RESPONSE* (0x80) otherwise.
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) shall be set to *E_NOT_OK* (0x01) in case the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` raised one of the possible :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s referenced by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` in role `ClientServerOperation.possibleApError`_ or in role `ClientServerOperation.possibleApErrorSet`_.\ `ApApplicationErrorSet.apApplicationError`_. The Return Code shall be set to *E_OK* (0x00) otherwise.
   - The Payload shall contain the serialized payload according to the SOME/IP serialization rules. In case of NO raised :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`, the :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>`\ s of the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` with `ArgumentDataPrototype.direction`_ set to `ArgumentDirectionEnum.inout`_ and `ArgumentDirectionEnum.out`_ shall be serialized according to their order. -- otherwise in case of a raised :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`, which is represented as an *ara::core::ErrorCode* contained in the *ara::core::Result*, the payload shall contain the serialized application error according to [:need:`SWS_CM_EXT_10428_1`].
   
   .. verify:: Contents of SOME/IP response message are correct
      :id: VC_SWS_CM_EXT_10312_1

      The contents of the SOME/IP response message are correct as specified in this requirement.
   

.. sw_req:: payload representing application error
   :id: SWS_CM_EXT_10428_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_BINDING_PIPC, SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   A raised application error shall be represented by a SOME/IP union: The type field of the union shall be set to 0x01. The element of the union with type field set to 0x01 shall be a SOME/IP struct with the following elements in depicted order:
   
   - an *uint64* representing the :ref:`ApApplicationErrorDomain<ARMetaClass_ApApplicationErrorDomain>`.\ `ApApplicationErrorDomain.value`_, to which the raised :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` belongs (\ :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorDomain`_\ ).
   - an *int32* representing the :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorCode`_, which is represented on binding level as *ara::core::ErrorCode::Value()*.

   Additionally, following SOME/IP Transformation property values for the :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` are hard coded:
   
   - `ApSomeipTransformationProps.sizeOfUnionLengthField`_/=\ *32bit*
   - `ApSomeipTransformationProps.sizeOfUnionTypeSelectorField`_/=\ *8bit*
   - `ApSomeipTransformationProps.sizeOfStructLengthField`_/=\ *16bit*
   - `ApSomeipTransformationProps.sizeOfStringLengthField`_/=\ *16bit*
   - byte-Order=\ *network-byte-order(big endian)*
   - TLV for struct=no
   - alignment=no
   - String encoding=\ *UTF-8*
   - String BOM=\ *true*
   - String null-termination=\ *true*
  
   .. verify:: Check that the serialization layout of application errors is according to the requirement
      :id: VC_SWS_CM_EXT_10428_1
      
      Check that the serialization layout of application errors is according to the requirement.
   

.. sw_req:: Checks for a received SOME/IP response message
   :id: SWS_CM_EXT_10313
   :status: rejected
   :reject_reason: Check of SOME/IP response message is the responsibility of SOMEIP.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   Upon reception of a SOME/IP response message the following checks shall be conducted:
   
   - Verify that the Protocol Version (see [PRS_SOMEIP_00052]) is set to 0x01.
   - Verify that the Length (see [PRS_SOMEIP_00042]) is larger than 7.
   - Use the Message Type (see [PRS_SOMEIP_00055]) which is set to either *RESPONSE* (0x80) or *ERROR* (0x81) to determine that the received SOME/IP message is actually a SOME/IP response message or error response message.
   - Use the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element in the Manifest to determine the right :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   - Verify that the Method ID (see [PRS_SOMEIP_00038]) matches the `SomeipMethodDeployment.methodId`_ attribute of one of the :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.
   - Verify that the Interface Version (see [PRS_SOMEIP_00053]) matches :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - Verify that the Client ID (see [PRS_SOMEIP_00702]) matches the client from the corresponding SOME/IP request message (see [:need:`SWS_CM_EXT_10301`]).
   - The Session ID (see [PRS_SOMEIP_00703]) matches the client from the corresponding SOME/IP request message (see [:need:`SWS_CM_EXT_10301`]).

   If any of the above checks fails the received SOME/IP response message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   .. note:: The message type 0x80 (ERROR) is not implemented.
   
   .. verify:: SOME/IP response message is discarded if contents are incorrect
      :id: VC_SWS_CM_EXT_10313
      
      SOME/IP response message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged.
   

.. sw_req:: Identifying the right method
   :id: SWS_CM_EXT_10314
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Method ID (see [PRS_SOMEIP_00038]) and the `SomeipMethodDeployment.methodId`_ attribute of the :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right method shall be identified.
    
   .. note:: It is duplication of :need:`SWS_CM_EXT_10303_1`.
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_EXT_10314
      
      <Verification criteria text>


.. sw_req:: Discarding orphaned responses
   :id: SWS_CM_EXT_10315
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   In case the method call has been canceled according to [:need:`STK_CM_00194`] in the mean time, the received response/error messages of the canceled methods shall be ignored.

   .. note:: If :need:`STK_CM_00194` is implemented, this requirement can be changed from "accepted" to "implemented".  
     
   .. verify:: Orphaned responses are discarded
      :id: VC_SWS_CM_EXT_10315

     Response/error message of canceled calls shall be ignored. 
    

.. sw_req:: Distinguishing errors from normal responses
   :id: SWS_CM_EXT_10357_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_SIPGW_GATEWAY
   :securityrelevant: False
   
   The Message Type (see [PRS_SOMEIP_00055]) and the Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) of the SOME/IP message shall be used to determine whether the received SOME/IP message is a normal response (Message Type set to *RESPONSE* (0x80) **and** Return Code set to 0x0) or an error response (Message Type set to *ERROR* (0x81) **or** Return Code set to a value different from 0x0)\ [#d1e31738]_ w.r.t. the further processing according to [:need:`SWS_CM_EXT_10316_1`], [:need:`SWS_CM_EXT_10358`], [:need:`SWS_CM_EXT_10429_1`], [:need:`SWS_CM_EXT_10430`] and [:need:`SWS_CM_EXT_10317_1`].
   
   .. verify:: Based on the Message Type and Return Code, the SOME/IP message shall be either processed as a normal message or an application error
      :id: VC_SWS_CM_EXT_10357_1

      Based on the Message Type and Return Code, the SOME/IP message shall be either processed as a normal message or an application error
   

.. sw_req:: Deserializing the payload - normal response messages
   :id: SWS_CM_EXT_10316_1
   :status: verified
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :safety_level: QM
   :securityrelevant: False
   
   Based on the method determined according to [:need:`SWS_CM_EXT_10314`] the Payload of the response message shall be deserialized according to the SOME/IP serialization rules. -- Therefore the :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>`\ s with `ArgumentDataPrototype.direction`_ set to `ArgumentDirectionEnum.inout`_ and `ArgumentDirectionEnum.out`_ shall be deserialized according to their order.
   
   .. verify:: Payload shall be deserialized according to the SOME/IP serialization rules
      :id: VC_SWS_CM_EXT_10316_1
      
      Payload shall be deserialized according to the SOME/IP serialization rules
   

.. sw_req:: Identifying the right application error in a message with Message Type set to RESPONSE (0x80)
   :id: SWS_CM_EXT_10358
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING_PIPC, SC_COM_SIPGW_GATEWAY
   :securityrelevant: False
   
   If the Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) contains a value larger than 0x1F the corresponding value of the :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorCode`_ attribute shall be determined by subtracting 0x1F from the Return Code value. Using this computed :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorCode`_ attribute value and the :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorCode`_ attribute of all :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s referenced in role `ClientServerOperation.possibleApError`_ by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` corresponding to the method determined according to [:need:`SWS_CM_EXT_10314`], the right application error shall be identified.
   
   If this computed :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorCode`_ attribute value does not match any of the :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorCode`_ attributes of all :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s referenced in role `ClientServerOperation.possibleApError`_ or in role `ClientServerOperation.possibleApErrorSet`_.\ `ApApplicationErrorSet.apApplicationError`_ by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`, the error response message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation), and the *Future* returned by the function call operator (\ *operator()*\ ) of the respective *Method* class (see [:need:`SWS_CM_EXT_00196_1`]) shall be made ready according to [:need:`SWS_CM_EXT_10440`].
   
   If this computed :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApplicationError.errorCode`_ attribute value does match more than one of the :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApplicationError.errorCode`_ attributes of all :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s referenced in role `ClientServerOperation.possibleApError`_ or in role `ClientServerOperation.possibleApErrorSet`_.\ `ApApplicationErrorSet.apApplicationError`_ by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`, the error response message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation), and the *Future* returned by the function call operator (\ *operator()*\ ) of the respective *Method* class (see [:need:`SWS_CM_EXT_00196_1`]) shall be made ready according to [:need:`SWS_CM_EXT_10440`].
   
   .. verify:: If the Return Code contains a value larger than 0x1F, the SOMEIP message shall be interpreted as application error.
      :id: VC_SWS_CM_EXT_10358
      
      If the Return Code contains a value larger than 0x1F, the SOMEIP message shall be interpreted as application error.
   
Note: This is for backward compatibility to old servers using *RESPONSE* (0x80) even in case of application errors.


.. sw_req:: Identifying the right application error in a message with Message Type set to ERROR (0x81)
   :id: SWS_CM_EXT_10429_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   If the Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) contains a value equal to 0x01 (E_NOT_OK) then the corresponding :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` shall be identified by deserializing the Payload of the message according to the error payload format described in [:need:`SWS_CM_EXT_10428_1`].
   
   .. verify:: If the Return Code contains 0x01, the SOMEIP message shall be interpreted as application error.
      :id: VC_SWS_CM_EXT_10429_1
      
      If the Return Code contains 0x01, the SOMEIP message shall be interpreted as application error.


.. sw_req:: Handling invalid messages with Message Type set to ERROR (0x81)
   :id: SWS_CM_EXT_10430_2
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_SIPGW_GATEWAY
   :securityrelevant: False
   
   If the Return Code contains a value NOT equal to 0x01 or the value is equal to 0x01, but either the contained payload does NOT comply with [:need:`SWS_CM_EXT_10428_1`] or the application error identified by the deserialized :ref:`ApApplicationErrorDomain<ARMetaClass_ApApplicationErrorDomain>`.\ `ApApplicationErrorDomain.value`_ and the application error is not referenced as in [:need:`SWS_CM_EXT_10308_1`], the error response message shall be discarded and the incident shall be logged.
   The *Future* returned by the function operator() of the method class shall comply to [:need:`STK_CM_10440`].
   
   .. verify:: Verify discarding an invalid SOME/IP message
      :id: VC_SWS_CM_EXT_10430_2

      Verify that the SOME/IP message is discarded if any of the following conditions are met:
      - The return code contains a value NOT equal to 0x01.
      - The return code contains a value equal to 0x01 and the contained payload does NOT comply with [:need:`SWS_CM_EXT_10428_1`].
      - The return code contains a value equal to 0x01 and the application error is not referenced as in [:need:`SWS_CM_EXT_10308_1`].

      If the SOME/IP message is discarded, the following is checked:
      - The incident shall be logged.
      - The *Future* returned by the function operator() of the method class shall comply to [:need:`STK_CM_10440`].


.. sw_req:: Making the Future ready
   :id: SWS_CM_EXT_10317_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   In order to make the *Future* returned by the function call operator (\ *operator()*\ ) of the respective *Method* class (see [:need:`SWS_CM_EXT_00196_1`]) ready, depending on the type or received message (see [:need:`SWS_CM_EXT_10357_1`]) either the *set_value* operation (see [SWS_CORE_00345] and [SWS_CORE_00346]) or the *SetError* (see [SWS_CORE_00347]) operation of the *Promise* corresponding to this *Future* shall be invoked. This will unblock any blocking *get*, *wait*, *wait_for*, and *wait_until* calls that have been performed on this *Future*. -- The *set_value* operation shall be invoked in case of a received normal response message using the deserialized payload according to [:need:`SWS_CM_EXT_10316_1`] as an argument. The *SetError* operation shall be invoked in case of a received error response message using the determined application error according to [:need:`SWS_CM_EXT_10358`] and [:need:`SWS_CM_EXT_10429_1`] of type *ara::core::ErrorCode* as an argument.
   
   .. verify:: Future shall be made ready by either calling set_value or SetError
      :id: VC_SWS_CM_EXT_10317_1
      
       Future shall be made ready by either calling set_value or SetError.


Handling Fields
^^^^^^^^^^^^^^^

.. sw_req:: Transport protocol for sending of a SOME/IP event message
   :id: SWS_CM_EXT_10320
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the event message configuration is done by SomeipProvidedEventGroup which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The SOME/IP event message shall be transmitted using UDP if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]). The SOME/IP event message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.notifier`_.\ `SomeipEventDeployment.transportProtocol`_ in the Manifest if this threshold has not been reached (see [PRS_SOMEIPSD_00802]).
   
   .. verify:: Transport protocol used for sending SOME/IP event messages are correct
      :id: VC_SWS_CM_EXT_10320
      
      The transport protocol used for sending a SOME/IP event message is either UDP if the multicastThreshold of SomeipProvidedEventGroup has been reached or if not, the transport protocol defined by the attribute SomeipServiceInterfaceDeployment.fieldDeployment.notifier.transportProtocol.
   

.. sw_req:: Source of a SOME/IP event message
   :id: SWS_CM_EXT_10321
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the event message configuration is done by SomeipProvidedEventGroup which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The source address and the source port of the SOME/IP event message shall set according to [:need:`SWS_CM_EXT_10289`].
   
   .. verify:: Source address and port of SOME/IP event message are correct
      :id: VC_SWS_CM_EXT_10321
      
      Source address and port of SOME/IP event message are correct based on [SWS_CM_EXT_10289].
   

.. sw_req:: Destination of a SOME/IP event message
   :id: SWS_CM_EXT_10322
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the event message configuration is done by SomeipProvidedEventGroup which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The destination address and the destination port of the SOME/IP event message shall be set according to [:need:`SWS_CM_EXT_10290`].
   
   .. verify:: Destination address and port of SOME/IP event message are correct
      :id: VC_SWS_CM_EXT_10322
      
      Destination address and port of SOME/IP event message are correct based on [SWS_CM_EXT_10290].
    

.. sw_req:: Content of the SOME/IP event message
   :id: SWS_CM_EXT_10323_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The entries in the SOME/IP event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.notifier`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) is unused for event messages (according to [PRS_SOMEIP_00702]) and thus shall be set to 0x0000.
   - In case of inactive Session Handling, see [:need:`SWS_CM_EXT_10240`], the Session ID (see [PRS_SOMEIP_00703]) is unused for event messages and thus shall be set to 0x0000 (see [PRS_SOMEIP_00932]) and [PRS_SOMEIP_00925]). In case of active Session Handling, see [:need:`SWS_CM_EXT_10240`], the Session ID is used for event messages and thus shall be incremented (with proper wrap around) upon every transmission of an event message (see [PRS_SOMEIP_00933], [PRS_SOMEIP_00934], [PRS_SOMEIP_00521], and [PRS_SOMEIP_00925]).

     The information whether the Session Handling is activated or deactivated for an event can be derived from the `ApSomeipTransformationProps.sessionHandling`_ attribute contained in the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` that is referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` that in turn points to the event.
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *NOTIFICATION* (0x02).
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for event messages and thus (according to [PRS_SOMEIP_00925]) shall be set to *E_OK* (0x00).
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`Field<ARMetaClass_Field>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.field`_\ ) according to the SOME/IP serialization rules.
  
   .. verify:: Contents of the SOME/IP event message are correct
      :id: VC_SWS_CM_EXT_10323_1
      
      The contents of the SOME/IP event message are correct as specified in this requirement.
   
The SOME/IP serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.


.. sw_req:: Checks for a received SOME/IP event message
   :id: SWS_CM_EXT_10324
   :status: rejected
   :reject_reason: Check of SOME/IP event message is the responsibility of SOMEIP.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   Upon reception of a SOME/IP event message the checks defined in [:need:`SWS_CM_EXT_10292`] shall be conducted. If any of the above checks fails the received SOME/IP event message shall be discarded and and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   .. note:: This status can be changed to "implemented" after the [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191] is changed to "implemented"
   
   .. verify:: SOME/IP event message is discarded if contents are incorrect
      :id: VC_SWS_CM_EXT_10324
      
      SOME/IP event message is discarded if any of the checks mentioned in [SWS_CM_EXT_10292] fails. If logging is enabled, the incident should be logged.
   

.. sw_req:: Identifying the right event
   :id: SWS_CM_EXT_10325_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Event ID (see [PRS_SOMEIP_00040]) and the `SomeipEventDeployment.eventId`_ attribute of the :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>`.\ `SomeipFieldDeployment.notifier`_\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right event shall be identified.

   .. verify:: Event's data published is the same as the received data.
      :id: VC_SWS_CM_EXT_10325_1
      
      In case of establishing communication between the service publisher (which publishes a Field) and the subscriber, the Field Event's data received by the subscriber matches the data transmitted by the publisher, for a given EventID and ServiceID.
  

.. sw_req:: Invoke receive handler
   :id: SWS_CM_EXT_10328_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   In case a *ReceiveHandler* was registered using the *SetReceiveHandler* method (see [:need:`SWS_CM_EXT_00120`]) of the respective *Field* class for the event determined according to [:need:`SWS_CM_EXT_10325_1`] this registered receive handler shall be invoked.
   
   .. verify:: On the Subscriber side implement a ReceiveHandler function and register it using the function SetReceiveHandler. When an available event is subscribed, call the function SetReceiveHandler and check if the ReceiveHandler is invoked on event reception.
      :id: VC_SWS_CM_EXT_10328_1
      
      On the Subscriber side implement a ReceiveHandler function and register it using the function SetReceiveHandler. When an available event is subscribed, call the function SetReceiveHandler and check if the ReceiveHandler is invoked on event reception.
   

.. sw_req:: Deserializing the payload
   :id: SWS_CM_EXT_10326_1
   :status: verified
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :safety_level: QM
   :securityrelevant: False
   
   Based on the event determined according to [:need:`SWS_CM_EXT_10325_1`] the Payload of the SOME/IP event message (i.e., the serialized :ref:`Field<ARMetaClass_Field>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.field`_\ ) shall be deserialized according to the SOME/IP serialization rules.
   
   .. verify:: Payload shall be deserialized according to the SOME/IP serialization rules
      :id: VC_SWS_CM_EXT_10326_1
      
      Payload shall be deserialized according to the SOME/IP serialization rules
   

.. sw_req:: Providing the received event data
   :id: SWS_CM_EXT_10327_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   The deserialized payload containing the event data shall be provided via the *GetNewSamples* (see [:need:`SWS_CM_EXT_00701_1`]) method of the respective *Field* class for the event determined according to [:need:`SWS_CM_EXT_10325_1`].
   
   .. verify:: The field's data sent and received is the same.
      :id: VC_SWS_CM_EXT_10327_1
      
      In case *GetNewSamples* is called, the Field Event's data that is received at the subscriber’s end, is the same as the data transmitted by the publisher.

  
.. sw_req:: Transport protocol for sending of a SOME/IP request message
   :id: SWS_CM_EXT_10330
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the request message configuration is done by SomeipServiceInterfaceDeployment which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The SOME/IP request message for the *Set* method shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.set`_.\ `SomeipMethodDeployment.transportProtocol`_ in the Manifest. The SOME/IP request message for the *Get* method shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.get`_.\ `SomeipMethodDeployment.transportProtocol`_ respectively.
   
   
.. sw_req:: Source of a SOME/IP request message
   :id: SWS_CM_EXT_10331
   :status: rejected
   :reject_reason: Source (port) is responsibility of SOMEIP.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The source address and the source port of the SOME/IP request message shall be set according to [:need:`SWS_CM_EXT_10299`].
   
   .. note:: IPv6 and ephemeral port are not supported.
   
   .. verify:: Source address and port of SOME/IP request message is correct
      :id: VC_SWS_CM_EXT_10331
      
      Source address and port of SOME/IP request message is correct based on [SWS_CM_EXT_10299].
   

.. sw_req:: Destination of a SOME/IP request message
   :id: SWS_CM_EXT_10332
   :status: rejected
   :reject_reason: Destination (port) is responsibility of SOMEIP.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The destination address and the destination port of the SOME/IP request message shall be set according to [:need:`SWS_CM_EXT_10300`].
   
   .. note:: IPv6 is not supported.
   
   .. verify:: Destination address and port of SOME/IP request message is correct
      :id: VC_SWS_CM_EXT_10332
      
      Destination address and port of SOME/IP request message is correct based on [SWS_CM_EXT_10300].
   

.. sw_req:: Content of the SOME/IP request message - Field Set/Get
   :id: SWS_CM_EXT_10333_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The entries in the SOME/IP request message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00038]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Method ID (see [PRS_SOMEIP_00038]) for the *Set* method shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.set`_.\ `SomeipMethodDeployment.methodId`_. The Method ID for the *Get* method shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.get`_.\ `SomeipMethodDeployment.methodId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *REQUEST* (0x00).
   - The Payload for the request message for the *Set* method shall contain the serialized payload (i.e., the serialized :ref:`Field<ARMetaClass_Field>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.field`_\ ) according to the SOME/IP serialization rules. The Payload for the request message for the *Get* method will be empty.
   
   .. verify:: Contents of SOME/IP request message are correct
      :id: VC_SWS_CM_EXT_10333_1
      
      The contents of the SOME/IP request message are correct as specified in this requirement.


.. sw_req:: Client and Session ID of the SOME/IP request message
   :id: SWS_CM_EXT_10333_2
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The SOME/IP request message shall contain the following 2 entries:
   
   - The Client ID (see [PRS_SOMEIP_00702]) shall be set to a value that uniquely identifies the client within a :ref:`Machine<ARMetaClass_Machine>`. -- This may be achieved by dynamically generating unique client IDs upon construction of the *ServiceProxy*.
   - The Session ID (see [PRS_SOMEIP_00703]) shall be set to 0x0001 for the first call of the particular method by a given client and shall be incremented by 1 after each call performed by this client for the respective method (see [PRS_SOMEIP_00533]). Once the Session ID reaches 0xFFFF, it shall wrap around and start with 0x0001 again (see [PRS_SOMEIP_00521]).
   
   .. verify:: Contents of SOME/IP request message are correct
      :id: VC_SWS_CM_EXT_10333_2
      
      The Client and Session ID of the SOME/IP request message are correct as specified in this requirement.


.. sw_req:: Protocol Version and Return Code of the SOME/IP request message
   :id: SWS_CM_EXT_10333_3
   :status: rejected
   :reject_reason: Setting Protocol Version and Return Code for request messages is the responsibility of the SOMEIP library.
   :tags: DELEGATED
   
   The SOME/IP request message shall contain the following 2 entries:
   
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for request messages and thus (according to [PRS_SOMEIP_00920]) shall be set to *E_OK* (0x00).
   

.. sw_req:: Checks for a received SOME/IP request message
   :id: SWS_CM_EXT_10334
   :status: rejected
   :reject_reason: Check of SOME/IP request message is the responsibility of SOMEIP.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   Upon reception of a SOME/IP request message the following checks shall be conducted:
   
   - Verify that the Protocol Version (see [PRS_SOMEIP_00052]) is set to 0x01.
   - Verify that the Length (see [PRS_SOMEIP_00042]) is larger than 7.
   - Use the Message Type (see [PRS_SOMEIP_00055]) which is set to *REQUEST* (0x00) to determine that the received SOME/IP message is actually a SOME/IP request message.
   - Use the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element in the Manifest to determine the right :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   - Verify that the Method ID (see [PRS_SOMEIP_00038]) matches the `SomeipMethodDeployment.methodId`_ attribute of one of the :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.
   - Verify that the Message Type (see [PRS_SOMEIP_00055]) is set to *REQUEST* (0x00).
   - Verify that the Interface Version (see [PRS_SOMEIP_00053]) matches :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - Verify that the Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is set to *E_OK* (0x00).

   If any of the above checks fails the received SOME/IP request message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   .. note:: This status can be changed to "implemented" after the [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191] is changed to "implemented"

   .. verify:: SOME/IP request message is discarded if contents are incorrect
      :id: VC_SWS_CM_EXT_10334
      
      SOME/IP request message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged.
   

.. sw_req:: Identifying the right method
   :id: SWS_CM_EXT_10335_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Method ID (see [PRS_SOMEIP_00038]) and the `SomeipMethodDeployment.methodId`_ attribute of the :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>`.\ `SomeipFieldDeployment.set`_\ s and :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>`.\ `SomeipFieldDeployment.get`_\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right method shall be identified.
   
   .. verify:: Call Proxy Field's Set/Get methods and check the Proxy's future.
      :id: VC_SWS_CM_EXT_10335_1
      
      - Proxy calls Field's Get() method, the return value of the Skeleton's GetHandler is set in the Proxy's future.
      - Proxy calls Field's Set() method, the return value of the Skeleton's SetHandler is set in the Proxy's future.
      

.. sw_req:: Deserializing the payload
   :id: SWS_CM_EXT_10336_1
   :status: verified
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :safety_level: QM
   :securityrelevant: False
   
   Based on the method determined according to [:need:`SWS_CM_EXT_10335_1`] the Payload of the SOME/IP request message shall be deserialized according to the SOME/IP serialization rules.
   
   .. verify:: Payload shall be deserialized according to the SOME/IP serialization rules
      :id: VC_SWS_CM_EXT_10336_1
      
      Payload shall be deserialized according to the SOME/IP serialization rules
   

.. sw_req:: Invoke the registered set/get handlers - event driven
   :id: SWS_CM_EXT_10338_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   In case a *MethodCallProcessingMode* of either *kEvent* or *kEventSingleThread* has been passed to the constructor of the *ServiceSkeleton* (see [:need:`SWS_CM_EXT_00130_1`]), the deserialized payload containing the method data (i.e., method ID and input arguments) shall be used to invoke a registered *SetHandler* resp. *GetHandler* (see [:need:`SWS_CM_EXT_00114_1`] and [:need:`SWS_CM_EXT_00116_1`]) of the *Field* class as a consequence to the reception of the SOME/IP request message.
   
   .. verify:: Communication is possible for field set/get handlers with the constructor of ServiceSkeleton that specifies kEvent or kEventSingleThread of MethodCallProcessingMode
      :id: VC_SWS_CM_EXT_10338_1
      
      Communication is possible for field set/get handlers with the constructor of ServiceSkeleton that specifies kEvent or kEventSingleThread of MethodCallProcessingMode. Set/Get handler implementation from skeleton will be called asynchronously upon receiving a call from a proxy.
      In case of kEvent the behaviour of handler calls will be concurrent.
      In case of kEventSingleThread the handler calls will be sequential.
   

.. sw_req:: Invoke the registered set/get handlers - polling
   :id: SWS_CM_EXT_10339_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   In case a *MethodCallProcessingMode* of *kPoll* has been passed to the constructor of the *ServiceSkeleton* (see [:need:`SWS_CM_EXT_00130_1`]), the deserialized payload containing the method data (i.e., method ID and input arguments) shall be used to invoke a registered *SetHandler* resp. *GetHandler* (see [:need:`SWS_CM_EXT_00114_1`] and [:need:`SWS_CM_EXT_00116_1`]) of the *Field* class upon a call to the *ProcessNextMethodCall* method (see [:need:`SWS_CM_EXT_00199_1`]) of the *ServiceSkeleton* class.
   
   .. verify:: Communication is possible for field set/get handlers with the constructor of ServiceSkeleton that specifies kPoll of MethodCallProcessingMode
      :id: VC_SWS_CM_EXT_10339_1
      
      Communication is possible for field set/get handlers with the constructor of ServiceSkeleton that specifies kPoll of MethodCallProcessingMode. Set/Get handler implementation from skeleton will be called when using ProcessNextMethodCall() if there was a receiving call from a proxy.
   

.. sw_req:: Conditions for sending of a SOME/IP response message
   :id: SWS_CM_EXT_10340_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   The sending of a SOME/IP response message shall be requested upon the return of a registered *SetHandler* resp. *GetHandler* (see [:need:`SWS_CM_EXT_00114_1`] and [:need:`SWS_CM_EXT_00116_1`]).
   
   .. verify:: Call Proxy Field's Set/Get methods and check the Proxy's future.
      :id: VC_SWS_CM_EXT_10340_1
      
      - Proxy calls Field's Get() method, the return value of the Skeleton's GetHandler is set in the Proxy's future.
      - Proxy calls Field's Set() method, the return value of the Skeleton's SetHandler is set in the Proxy's future.


.. sw_req:: Transport protocol for sending of a SOME/IP response message
   :id: SWS_CM_EXT_10341
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the response message configuration is done by SomeipServiceInterfaceDeployment which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The SOME/IP response message for the *Set* method shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.set`_.\ `SomeipMethodDeployment.transportProtocol`_ in the Manifest. The SOME/IP response message for the *Get* method shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.get`_.\ `SomeipMethodDeployment.transportProtocol`_ respectively.
   

.. sw_req:: Source of a SOME/IP response message
   :id: SWS_CM_EXT_10342
   :status: rejected
   :reject_reason: Source (port) is responsibility of SOMEIP.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The source address and the source port of the SOME/IP response message shall be set according to [:need:`SWS_CM_EXT_10310`].
   
   .. note:: IPv6 and ephemeral port are not supported.
  
   .. verify:: Source address and port of SOME/IP response message is correct
      :id: VC_SWS_CM_EXT_10342
      
      Source address and port of SOME/IP response message is correct based on [SWS_CM_EXT_10310].
   

.. sw_req:: Destination of a SOME/IP response message
   :id: SWS_CM_EXT_10343
   :status: rejected
   :reject_reason: Destination (port) is responsibility of SOMEIP.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The destination address and the destination port of the SOME/IP response message shall be set according to [:need:`SWS_CM_EXT_10311_1`].
   
   .. note:: IPv6 and ephemeral port are not supported.
   
   .. verify:: Destination address and port of SOME/IP response message is correct
      :id: VC_SWS_CM_EXT_10343
      
      Destination address and port of SOME/IP response message is correct based on [SWS_CM_EXT_10311_1].
   

.. sw_req:: Content of the SOME/IP response message - Field Set/Get
   :id: SWS_CM_EXT_10344_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False

   The entries in the SOME/IP response message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00038]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Method ID (see [PRS_SOMEIP_00038]) for the *Set* method shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.set`_.\ `SomeipMethodDeployment.methodId`_. The Method ID for the *Get* method shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.get`_.\ `SomeipMethodDeployment.methodId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *REQUEST* (0x00).
   - The Payload for the request message for the *Set* method shall contain the serialized payload (i.e., the serialized :ref:`Field<ARMetaClass_Field>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.field`_\ ) according to the SOME/IP serialization rules.
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) shall be set to *E_OK* (0x00).

   .. verify:: Contents of SOME/IP response message are correct
      :id: VC_SWS_CM_EXT_10344_1
      
      The contents of the SOME/IP response message are correct as specified in this requirement.


.. sw_req:: Client and Session ID of the SOME/IP response message
   :id: SWS_CM_EXT_10344_2
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False

   The SOME/IP response message shall contain the following two entries:
   
   - The Client ID (see [PRS_SOMEIP_00702]) shall be set to a value that uniquely identifies the client within a :ref:`Machine<ARMetaClass_Machine>`. -- This may be achieved by dynamically generating unique client IDs upon construction of the *ServiceProxy*.
   - The Session ID (see [PRS_SOMEIP_00703]) shall be set to 0x0001 for the first call of the particular method by a given client and shall be incremented by 1 after each call performed by this client for the respective method (see [PRS_SOMEIP_00533]). Once the Session ID reaches 0xFFFF, it shall wrap around and start with 0x0001 again (see [PRS_SOMEIP_00521]).

   .. verify:: Client and Session ID of the SOME/IP response message are correct
      :id: VC_SWS_CM_EXT_10344_2
      
      The Client and Session ID of the SOME/IP response message are correct as specified in this requirement.


.. sw_req:: Protocol Version and Return Code of the SOME/IP response message
   :id: SWS_CM_EXT_10344_3
   :status: rejected
   :reject_reason: Setting Protocol Version and Return Code for response messages is the responsibility of the SOMEIP library.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The SOME/IP response message shall contain the following 2 entries:
   
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.


.. sw_req:: Checks for a received SOME/IP response message
   :id: SWS_CM_EXT_10345
   :status: rejected
   :reject_reason: Check of SOME/IP response message is the responsibility of SOMEIP.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   Upon reception of a SOME/IP response message the checks defined in [:need:`SWS_CM_EXT_10313`] shall be conducted. If any of the above checks fails the received SOME/IP event message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).

   .. note:: The message type 0x80 (ERROR) is not implemented.
   
   .. verify:: SOME/IP response message is discarded if contents are incorrect
      :id: VC_SWS_CM_EXT_10345
      
      SOME/IP response message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged.
   

.. sw_req:: Identifying the right method
   :id: SWS_CM_EXT_10346
   :status: in clarification
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Method ID (see [PRS_SOMEIP_00038]) and the `SomeipMethodDeployment.methodId`_ attribute of the :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>`.\ `SomeipFieldDeployment.set`_\ s and :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>`.\ `SomeipFieldDeployment.get`_\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right method shall be identified.
   
   .. note:: It is duplication of :need:`SWS_CM_EXT_10335_1`.
    
   .. verify:: Check (by executing the communication between the service publisher and the subscriber) if a subscribed field contains the same ServiceID and MethodID (for Getter and Setter) as the one configured for this field via the parameters SomeIpServiceInterfaceDeployment and SomeIpFieldDeployment
      :id: VC_SWS_CM_EXT_10346
      
      Check (by executing the communication between the service publisher and the subscriber) if a subscribed field contains the same ServiceID and MethodID (for Getter and Setter) as the one configured for this field via the parameters SomeIpServiceInterfaceDeployment and SomeIpFieldDeployment
   

.. sw_req:: Deserializing the payload
   :id: SWS_CM_EXT_10348_1
   :status: verified
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :safety_level: QM
   :securityrelevant: False

   Based on the method determined according to [:need:`SWS_CM_EXT_10346`] the Payload of the SOME/IP response message shall be deserialized according to the SOME/IP serialization rules.
   
   .. verify:: Payload shall be deserialized according to the SOME/IP serialization rules
      :id: VC_SWS_CM_EXT_10348_1
      
      Payload shall be deserialized according to the SOME/IP serialization rules


.. sw_req:: Failures in sending a SOME/IP event message
   :id: SWS_CM_EXT_10363
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   If the sending of the *SOME/IP* event message generated by a field update fails locally (due to a network error which is notified to the ara::com implementation), the *ara::com* implementation shall return an error indicating "network binding failure" in the Result of the *Update()* method of the respective Field class (see [:need:`STK_CM_00119`]).
   
   .. verify:: Return an error, if Send() method fails.
      :id: VC_SWS_CM_EXT_10363
      
      *Update()* should return the appropriate error code in case of *Send()* method failure.
   

Serialization of Payload
^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: Serialization of Payload
   :id: SWS_CM_EXT_10034
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The serialization of the payload shall be based on the definition of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` of the data.
   
   .. verify:: Check in the code if the payload to be serialized represents an AutosarDataPrototype used in a ServiceInterfaceElement
      :id: VC_SWS_CM_EXT_10034
      
      Check in the code if the payload to be serialized represents an AutosarDataPrototype used in a ServiceInterfaceElement
   

.. sw_req:: Missing parameters
   :id: SWS_CM_EXT_10169
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   To allow migration the deserialization shall ignore parameters attached to the end of previously known parameter list.
   
   .. verify:: Create a Service containing a Method with a specific number of parameter
      :id: VC_SWS_CM_EXT_10169
      
      - Create a Service containing a Method with a specific number of parameter
      - Generate the Serializer for this method
      - Add a new parameter X in the parameter list of the configured method and generate its Deserializer
      - Run a test using the first generated Serializer-Function and the second generated Deserializer-Function
      - Check that the parameter X is ignored
   
This means: Parameters that were not defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` used to generate or parametrize the deserialization code but exist at the end of the serialized data will be ignored by the deserialization.


.. sw_req:: Serialization Padding
   :id: SWS_CM_EXT_10259
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   After the serialized data of a variable data length :ref:`DataPrototype<ARMetaClass_DataPrototype>` a padding for alignment purposes shall be added for the configured alignment (see [:need:`SWS_CM_EXT_10260`]) if the variable data length :ref:`DataPrototype<ARMetaClass_DataPrototype>` is not the last element in the serialized data stream.
   
   .. verify:: After the serialized a padding for alignment purposes shall be added for the configured alignment
      :id: VC_SWS_CM_EXT_10259
      
      After the serialized a padding for alignment purposes shall be added for the configured alignment
   
This requirement does not apply for the serialization of extensible structs and methods (see chapter :ref:`Structured Data Types (structs)<chap_3a_StructuredDataTypes>`\ ).


.. sw_req:: Setting the alignment for a variable data length data element
   :id: SWS_CM_EXT_10260
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_. `ApSomeipTransformationProps.alignment`_ is set for a variable data length data element, the value of :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.alignment`_ shall define the alignment. This requirement does not apply for the serialization of extensible structs and methods.
   
   .. verify:: requirement itself
      :id: VC_SWS_CM_EXT_10260
      
      requirement itself


.. sw_req:: Missing alignment for a variable data length data element
   :id: SWS_CM_EXT_11262
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.alignment`_ is not set for a variable data length data element, the value of :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.alignment`_ shall define the alignment. This requirement does not apply for the serialization of extensible structs and methods.
   
   .. verify:: requirement itself
      :id: VC_SWS_CM_EXT_11262
      
      requirement itself
   

.. sw_req:: SWS_CM_EXT_11263
   :id: SWS_CM_EXT_11263
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.alignment`_ and :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.alignment`_ are both not set for a variable data length data element, no alignment shall be applied.
   
   .. verify:: Ensure that the parameter alignment is not configured (at both places) and check if the serializer does not uses alignment
      :id: VC_SWS_CM_EXT_11263
      
      Ensure that the parameter alignment is not configured (at both places) and check if the serializer does not uses alignment


.. sw_req:: Padding for a fixed length data element - COM
   :id: SWS_CM_EXT_10263_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   After serialized fixed data length data elements, the SOME/IP network binding shall never add automatically a padding for alignment on COM side. 
   
   .. note:: Padding is not supported.

   .. verify:: Create a data element with a fixed data length and calculate its size. After serialized (without length field) this data element calculate its new size using computeSerializedSize. Check if the new and old size are identical
      :id: VC_SWS_CM_EXT_10263_1
      
      Create a data element with a fixed data length and calculate its size. After serialized (without length field) this data element calculate its new size using computeSerializedSize. Check if the new and old size are identical

.. sw_req:: Padding for a fixed length data element - SOMEIP
   :id: SWS_CM_EXT_10263_2
   :status: rejected
   :reject_reason: Responsibility of SOMEIP.
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   :tags: DELEGATED
   
   After serialized fixed data length data elements, the SOME/IP network binding shall never add automatically a padding for alignment on SOMEIP side.
   
Note: If the following data element shall be aligned, a padding element of according size needs to be explicitly inserted into the :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>`.

.. sw_req:: Alignment calculation
   :id: SWS_CM_EXT_10037
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   Alignment shall always be calculated from start of SOME/IP message.
   
   .. verify:: requirement itself
      :id: VC_SWS_CM_EXT_10037
      
      requirement itself
   
This attribute defines the memory alignment. The SOME/IP network binding does not try to automatically align parameters but aligns as specified. The alignment is currently constraint to multiple of 1 Byte to simplify code generators.

SOME/IP payload should be placed in memory so that the SOME/IP payload is suitable aligned. For infotainment ECUs an alignment of 8 Bytes (i.e. 64 bits) should be achieved, for all ECU at least an alignment of 4 Bytes should be achieved. An efficient alignment is highly hardware dependent.


.. sw_req:: Deserializing of exceeded unexpected data
   :id: SWS_CM_EXT_10016
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If more data than expected shall be deserialized, the unexpected data shall be discarded. The known fraction shall be considered.
   
   .. verify:: Create a Service containing a data of DataType T
      :id: VC_SWS_CM_EXT_10016
      
      - Create a Service containing a data of DataType T
      - Generate the Serializer for this data
      - Extend the T by an element X and generate its Deserializer
      - Run a test using the first generated Serializer-Function and a second generated Deserializer-Function
      - Check that the T is discarded
  

Basic Data Types
""""""""""""""""

.. sw_req:: Serialization of supported StdCppImplementationDataTypes
   :id: SWS_CM_EXT_10036_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The primitive :ref:`StdCppImplementationDataType<ARMetaClass_StdCppImplementationDataType>`\ s defined in `DOC_SWS_2d_PlatformTypes`_ which shall be supported for serialization are listed in Table `tab_3a_baseTypes`_.
   
   .. verify:: Check if the serialize function can take as in arguments of the mentioned DataType (virtual function)
      :id: VC_SWS_CM_EXT_10036_1
      
      Check if the serialize function can take as in arguments of the mentioned DataType (virtual function)
   
.. _tab_3a_baseTypes:
   
   +---------------+-----------------------+----------------+--------------------------------------+
   | **Type**      | **Description**       | **Size [bit]** | **Remark**                           |
   +---------------+-----------------------+----------------+--------------------------------------+
   | boolean       | TRUE/FALSE value      | 8              | FALSE (0), TRUE (1)                  |
   +---------------+-----------------------+----------------+--------------------------------------+
   | std::uint8_t  | unsigned Integer      | 8              |                                      |
   +---------------+-----------------------+----------------+--------------------------------------+
   | std::uint16_t | unsigned Integer      | 16             |                                      |
   +---------------+-----------------------+----------------+--------------------------------------+
   | std::uint32_t | unsigned Integer      | 32             |                                      |
   +---------------+-----------------------+----------------+--------------------------------------+
   | std::uint64_t | unsigned Integer      | 64             |                                      |
   +---------------+-----------------------+----------------+--------------------------------------+
   | std::int8_t   | signed Integer        | 8              |                                      |
   +---------------+-----------------------+----------------+--------------------------------------+
   | std::int16_t  | signed Integer        | 16             |                                      |
   +---------------+-----------------------+----------------+--------------------------------------+
   | std::int32_t  | signed Integer        | 32             |                                      |
   +---------------+-----------------------+----------------+--------------------------------------+
   | std::int64_t  | signed Integer        | 64             |                                      |
   +---------------+-----------------------+----------------+--------------------------------------+
   | float         | floating point number | 32             | IEEE 754 binary32 (Single Precision) |
   +---------------+-----------------------+----------------+--------------------------------------+
   | double        | floating point number | 64             | IEEE 754 binary64 (Double Precision) |
   +---------------+-----------------------+----------------+--------------------------------------+

The Byte Order is specified common for all parameters by `ApSomeipTransformationProps.byteOrder`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.


Enumeration Data Types
""""""""""""""""""""""

.. sw_req:: Serializing Enumeration Data Type
   :id: SWS_CM_EXT_10361_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   *Enumeration Data Type* shall be serialized according to [:need:`SWS_CM_EXT_10036_1`] based on their underlying primitive :ref:`StdCppImplementationDataType<ARMetaClass_StdCppImplementationDataType>` (i.e., the *Primitive Cpp Implementation Data Type* that is defined as the underlying type of the enumeration as defined in [SWS_LBAP_00027].
   
   .. verify:: Check if the generated Serializer function for an Enumeration DataTypes take as arguments its underlying primitive StdCppImplementationDataType
      :id: VC_SWS_CM_EXT_10361_1
      
      Check if the generated Serializer function for an Enumeration DataTypes take as arguments its underlying primitive StdCppImplementationDataType
      Check the serialized data with Enumeration DataTypes are sent correctly
   

Structured Data Types (structs)
"""""""""""""""""""""""""""""""

.. sw_req:: Serializing a struct Data Type
   :id: SWS_CM_EXT_10042_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   A *Structure Cpp Implementation Data Type* shall be serialized in order of depth-first traversal.
   
   .. verify:: Create a Structure DataType T which containing as first element a Structure DataType T1 and as second element a primitive DataType T2
      :id: VC_SWS_CM_EXT_10042_1
      
      - Create a Structure DataType T which containing as first element a Structure DataType T1 and as second element a primitive DataType T2
      - Create an object of type T and serialize it
   
The SOME/IP network binding doesn't automatically align parameters of a struct.

Insert reserved/padding elements into the AUTOSAR data type if needed for alignment, since the SOME/IP network binding shall not automatically add such padding.

So if for example a struct includes a std::uint8_t and a std::uint32_t, they are just written sequentially into the buffer. This means that there is no padding between the uint8 and the first byte of the std::uint32_t; therefore, the std::uint32_t might not be aligned. So the system designer has to consider to add padding elements to the data type to achieve the required alignment or set it globally.

Warning about unaligned structs or similar shall not be done in the SOME/IP network binding but only in the tool chain used to generate the SOME/IP network binding.

The SOME/IP network binding does not automatically insert dummy/padding elements.

SOME/IP allows to add a length field of 8, 16 or 32 bit in front of structs. The length field of a struct describes the number of bytes of the struct. This allows for extensible structs which allow better migration of interfaces.


.. sw_req:: Missing size of length field for structs
   :id: SWS_CM_EXT_00252
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ is set to a value equal to 0, no length field shall be inserted in front of the serialized struct for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   .. verify:: Configure a ServiceInterface containing elements using Structure as DataType
      :id: VC_SWS_CM_EXT_00252
      
      - Configure a ServiceInterface containing elements using Structure as DataType
      - Set the value of the parameter sizeOfStructLengthField (SomeipDataPrototypeTransformationProps) to 0
      - Check (with the function computeSerializedSize) if the SerializedSize is the same as the sum of the size of all elements in the structures
 

.. sw_req:: Setting the size length field for structs
   :id: SWS_CM_EXT_10268
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is set this attribute shall define the byte order for the length field that shall be inserted in front of the serialized struct for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   .. verify:: Configure a ServiceInterface containing elements to be serialized
      :id: VC_SWS_CM_EXT_10268
      
      - Configure a ServiceInterface containing elements to be serialized
      - Set the LengthField to a value bigger than 1
      - Set the value of the parameter byOrder
      - Check in the serialized data if the byte ordering in the LengthField correspond to the one configured one
      - Different byOrder value shall be used
   

.. sw_req:: Default size of length field for structs
   :id: SWS_CM_EXT_00253_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ is set to a value equal to 0 and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ is not set, no length field shall be inserted in front of the serialized struct for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   .. note:: SomeipDataPrototypeTransformationProps is not supporting correctly .

   .. verify:: Configure a ServiceInterface containing elements using Structure as DataType
      :id: VC_SWS_CM_EXT_00253_1
      
      - Configure a ServiceInterface containing elements using Structure as DataType
      - Configure the parameter sizeOfStructLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value equal to 0
      - Ensure that the parameter sizeOfStructLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if no length field inserted in front of the serialized data (check the packet)
   

.. sw_req:: Precedence when setting size of length field for structs
   :id: SWS_CM_EXT_00254_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ is set to a value greater 0 and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ is not set, a length field shall be inserted in front of the serialized struct for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   .. note:: SomeipDataPrototypeTransformationProps is not supporting correctly .
   
   .. verify:: Configure a ServiceInterface containing elements using Structure as DataType
      :id: VC_SWS_CM_EXT_00254_1
      
      - Configure a ServiceInterface containing elements using Structure as DataType
      - Consider S1 the size of the struct
      - Configure the parameter sizeOfStructLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfStructLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   

.. sw_req:: Setting the byte order of the length field for structs
   :id: SWS_CM_EXT_10269_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, the attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ shall define the byte order for the length field that shall be inserted in front of the serialized struct for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   .. note:: SomeipDataPrototypeTransformationProps is not supporting correctly .

   .. verify:: SWS_CM_EXT_10311_1, Byte order of Length Field changeable by configuration
      :id: VC_SWS_CM_EXT_10269_1
      
       We can observe a change in the byte order of Length Field when we change the value of `ApSomeipTransformationProps.byteOrder`_.
   

.. sw_req:: Default size of length field for structs
   :id: SWS_CM_EXT_00255_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ is not set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ is not set, no length field shall be inserted in front of the serialized struct.

   .. note:: SomeipDataPrototypeTransformationProps is not supporting correctly.
   
   .. verify:: Configure a ServiceInterface containing elements using Structure as DataType
      :id: VC_SWS_CM_EXT_00255_1
      
      - Configure a ServiceInterface containing elements using Structure as DataType
      - Ensure that the parameter sizeOfStructLengthField (in TransformationPropsToServiceInterfaceElementMapping) is not configured
      - Ensure that the parameter sizeOfStructLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if no length field inserted in front of the serialized data (check the packet)
   

.. sw_req:: Default byte order for the length field of structs
   :id: SWS_CM_EXT_10270_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, a byte order of `ByteOrderEnum.mostSignificantByteFirst`_ (i.e., big endian) shall be used for the length field that shall be inserted in front of the serialized associative struct.
   
   .. note:: SomeipDataPrototypeTransformationProps is not supporting correctly.

   .. verify:: Byte order of Length Field changeable by configuration
      :id: VC_SWS_CM_EXT_10270_1
      
      We can observe a change in the byte order of Length Field when we change the value of `ApSomeipTransformationProps.byteOrder`_.
   

.. sw_req:: Default data type for the length field of structs
   :id: SWS_CM_EXT_10253
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ defines the data type for the length field of a struct, the data shall be:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfStructLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfStructLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfStructLengthField`_ equals 4

   .. verify:: requirement itself
      :id: VC_SWS_CM_EXT_10253
      
      requirement itself
   

.. sw_req:: Default data type for the length field of structs
   :id: SWS_CM_EXT_00256_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ defines the the data type for the length field of a struct, the data shall be:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfStructLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfStructLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfStructLengthField`_ equals 4
 
   .. verify:: Configure a ServiceInterface containing elements using Structure as DataType
      :id: VC_SWS_CM_EXT_00256_1
      
      - Configure a ServiceInterface containing elements using Structure as DataType
      - Consider S1 the size of the struct
      - Configure the parameter sizeOfStructLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfStructLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   

.. sw_req:: Scope of length field value for structs
   :id: SWS_CM_EXT_10218_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The serializing SOME/IP network binding shall write the size (in bytes) of the serialized struct (without the size of the length field) into the length field of the struct.
   
   .. verify:: Configure a ServiceInterface containing elements using Structure as DataType
      :id: VC_SWS_CM_EXT_10218_1
      
      - Configure a ServiceInterface containing elements using Structure as DataType
      - Consider S1 the size of the struct
      - Configure the parameter sizeOfStructLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfStructLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   

.. sw_req:: Length greater than expected struct length
   :id: SWS_CM_EXT_10219
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If the length is greater than the expected length of a struct (as specified in the data type definition) a deserializing SOME/IP network binding shall only interpret the expected data and skip the unexpected.
   
   .. verify:: requirement itself
      :id: VC_SWS_CM_EXT_10219
      
      requirement itself

.. sw_req:: Definition of TransformationPropsToServiceInterfaceElementMapping.tlvDataIdDefinition
   :id: SWS_CM_ARA_01046_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False


   Regarding the definition of `TransformationPropsToServiceInterfaceElementMapping.tlvDataIdDefinition`_ see [TPS_MANI_01097] and [constr_1594] for details.

   .. verify:: Verify that the TLV Data ID gets appended for Struct member when TlvDataIdDefinition is configured for the corresponding member in a Service Interface
      :id: VC_SWS_CM_ARA_01046_1

      - Configure a ServiceInterface containing elements using Struct as datatype
      - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
      - Ensure TLV Data ID is configured for every Struct member with unique id at the same level of the Struct datatype
      - Configure ApSomeipTransformationProps with sizeOfStructLengthField and sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping)
      - Ensure that the parameter sizeOfStructLengthField and sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is configured with value greater than zero
      - Check if the TLV Data ID along with wire type (2 bytes) gets appended for every Struct member and also length field gets added for any complex data member before the payload value in the serialized data


Structured Datatypes and Arguments with Identifier and Optional Members
"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""
To achieve enhanced forward and backward compatibility, an additional Data ID can be added in front of struct members or method arguments. The receiver then can skip unknown members/arguments, i.e. where the Data ID is unknown. New members/arguments can be added at arbitrary positions when Data IDs are transferred in the serialized byte stream.
Structs are modeled in the Manifest using :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` of category ``STRUCTURE`` and members are represented by :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>`\ s. Method arguments are represented by ArgumentDataPrototypes.
The assignment of Data IDs is modeled in the Manifest in the context of :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`. Refer to `DOC_TPS_2d_ManifestSpecification`_ for more details.
Moreover, the usage of Data IDs allows describing structs with optional members. Whether a member is optional or not, is defined in the Manifest using the attribute :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>`.\ `CppImplementationDataTypeElement.isOptional`_.
Whether an optional member is actually present in the struct or not, is to be determined during runtime. This is realized in the Adaptive Platform using the *ara::core::Optional* class template (see `Optional Data Types`_ Optional Data Types).
In addition to the Data ID, a wire type encodes the datatype of the following member. Data ID and wire type are encoded in a so-called tag.
For more details, please refer to `DOC_PRS_2d_SOMEIPProtocol`_.

.. sw_req:: Wire type for non-dynamic datatypes
   :id: SWS_CM_ARA_90443_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False


   If :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.isDynamicLengthFieldSize`_ is set to false or is not defined, the serializer shall use wire type 4 for serializing complex types and shall use the fixed size length fields. The size is defined in :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_, `ApSomeipTransformationProps.sizeOfArrayLengthField`_ or `ApSomeipTransformationProps.sizeOfStringLengthField`_.
  
   .. verify:: Verify that wire type is set as 4 for non-dynamic data types and length field for complex data members is fixed size taken from configuration
      :id: VC_SWS_CM_ARA_90443_1

      - Configure a ServiceInterface containing elements using Struct as datatype
      - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
      - Ensure TLV Data ID is configured for every Struct member with unique id at the same level of the Struct datatype
      - Ensure that the required length field parameters like sizeOfArrayLengthField, sizeOfStringLengthField, sizeOfStructLengthField, sizeOfUnionLengthField (in TransformationPropsToServiceInterfaceElementMapping) are configured based on the datatype of the data members with value greater than zero and the values are identical
      - Configure ApSomeipTransformationProps with isDynamicLengthFieldSize as False
      - Check if the TLV Data ID  along with wire type (2 bytes) gets appended for every Struct member and also length field gets added for any complex data member before the payload value in the serialized data
      - Check that the wire type (part of TlvDataId) value is set as 4 in the serialized data for complex data members and the size of the length field is the fixed length configured as part of sizeOfArrayLengthField, sizeOfStringLengthField, sizeOfStructLengthField, sizeOfUnionLengthField

.. sw_req:: Wire type for dynamic datatypes
   :id: SWS_CM_ARA_90444_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False

   
   If :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.isDynamicLengthFieldSize`_ is set to true, the transformer shall use wire types 5,6,7 for serializing complex types and shall chose the size of the length field according to this wire type.
   
   .. verify:: Wire type and length field selection for dynamic datatypes in TLVDataId.
      :id: VC_SWS_CM_ARA_90444_1

      - Configure a ServiceInterface containing elements using Struct as datatype.
      - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface.
      - Ensure TLV Data ID is configured for every Struct member with unique id at the same level of the Struct datatype.
      - Configure ApSomeipTransformationProps with isDynamicLengthFieldSize as True.
      - Check if the TLV Data ID  along with wire type (2 bytes) gets appended for every struture member and also length field gets added for all complex data member before the payload value in the serialized data.
      - Check that the wire type (part of TlvDataId) value is set as 5 in the serialized data for complex data member with variable data of size between 0 to 255 bytes. wire type is set as 6 in the serialized data for complex data member with variable data of size between 256 to 65535 bytes. wire type is set as 7 for variable data of size 65536 to 0 to 4294967295 bytes.
      - Check that the length field shall be available in 1 byte when wire type is set as 5, 2 byte when wire type is set as 6 and 4 bytes when wire type is set as 7 as described above.

.. sw_req:: A deserializer shall always be able to handle the wire types 4, 5, 6 and 7
   :id: SWS_CM_ARA_90445_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False


   A deserializer shall always be able to handle the wire types 4, 5, 6 and 7 independent of the setting of :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.isDynamicLengthFieldSize`_.
  
   .. verify:: Verify the proper handling of wire types 4, 5, 6, and 7 in the Deserializer
      :id: VC_SWS_CM_ARA_90445_1

      - Configure a ServiceInterface containing elements using Struct as datatype.
      - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface.
      - Ensure TLV Data ID  is configured for every Struct member with unique id at the same level of the Struct datatype.
      - Check if in the deserialized data, for the known non optional member, TLV ID configured in the receiver ECU is received.
      - Check if the wire type received is 0, 1, 2 or 3 for primitive data members uint8, uint16, uint32, uint64 respectively.
      - Check if the data received after the TLV Data ID  (2 bytes) is equal to the payload value as passed from the sender for the primitive data members.
      - Check that when the wire type received is 4. A length field shall be passed after the TLV Id equal to the configured size of length field (sizeOfArrayLengthField, sizeOfStringLengthField, sizeOfStructLengthField, sizeOfUnionLengthField).
      - Check that when the wire type received is 5, 6 or 7. A length field shall be passed after the TLV Id equal to 1, 2 or 4 respectively for complex data members.
      - Check that after the length field, further the payload value received is equal to the number of bytes specified in the length field and value is equal to the values passed from the bus.
      - Check if an unknown TLV id is recieved from the bus, the deserializer shall skip the unknown data member.

.. sw_req:: Data ID
   :id: SWS_CM_ARA_90446_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False

   If a Data ID is defined for an :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>` or :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` by means of :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`.\ `TlvDataIdDefinition.id`_, a tag shall be inserted in the serialized byte stream.

   .. verify:: TLV Data ID  is added for every argument of a method when TlvDataIdDefinition is configured
      :id: VC_SWS_CM_ARA_90446_1

      - Configure a ServiceInterface containing the method
      - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping, which refers to the ServiceInterface
      - Ensure that TLV Data ID  is configured for every argument of the method, and the TLVDataIds are unique for each argument
      - Check in the serialized data if a TLV Data ID  (along with wire type) of 2 bytes is appended for every argument of primitive type
      - Check in the serialized data if a TLV Data ID  (along with wire type) of 2 bytes, followed by a length field and then the payload value, is appended for every argument of complex datatype

      .. note:: Regarding existence of Data IDs, refer to `DOC_TPS_2d_ManifestSpecification`_.
      .. note:: Regarding existence of length field, refer to `DOC_PRS_2d_SOMEIPProtocol`_.

      Rationale: The length field is required to skip unknown members/arguments during deserialization.


Strings
"""""""

.. sw_req:: Strings encoding
   :id: SWS_CM_EXT_10053_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   Strings shall be encoded using Unicode and terminated with a "\0"-character.
   
   .. verify:: String is terminated with "\0"
      :id: VC_SWS_CM_EXT_10053_1
      
      String is terminated with "\0"


.. sw_req:: Responsibility of proper string encoding
   :id: SWS_CM_EXT_10285
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   The application provides the string always in the UTF-8 encoding. The SOME/IP binding has to re-encode the data to the on-the-wire encoding that is configured by :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.stringEncoding`_.
   
   .. verify:: the string always in the UTF-8 encoding. The SOME/IP binding has to re-encode the data to the on-the-wire encoding
      :id: VC_SWS_CM_EXT_10285
      
       the string always in the UTF-8 encoding. The SOME/IP binding has to re-encode the data to the on-the-wire encoding
     

.. sw_req:: String start byte(BOM)
   :id: SWS_CM_EXT_10058_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   All strings shall always start with a Byte Order Mark (BOM).
   
   .. verify:: String starts with BOM
      :id: VC_SWS_CM_EXT_10058_1
      
      String starts with BOM
   
For the specification of BOM, see `DOC_RFC_2d_3629`_ and `DOC_RFC_2d_2781`_. Please note that the BOM is used in the serialized strings to achieve compatibility with Unicode.
  

.. sw_req:: BOM checking by SOME/IP network binding implementation
   :id: SWS_CM_EXT_10059
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   The receiving SOME/IP network binding implementation shall check the BOM and handle a missing BOM or a malformed BOM as an error by discarding the complete payload and logging the incident (if logging is enabled for the ara::com implementation).
   
   .. verify:: Create a Service containing a data of type String
      :id: VC_SWS_CM_EXT_10059
      
      - Create a Service containing a data of type String
      - Generate the Serializer-Function and the Deserializer-Function for this data
      - In the generated Serializer-Function change the utf-8 BOM configuration by for instance change the value of the variable targetbuffer
      - Run a test and check that the Deserializer report an error and discard the payload
   

.. sw_req:: BOM addition
   :id: SWS_CM_EXT_10060_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The BOM shall be added by the SOME/IP sending network binding implementation.
   
   .. verify:: The serialized string starts with the BOM
      :id: VC_SWS_CM_EXT_10060_1
      
      The serialized string starts with the BOM
  
According to SOME/IP serialized strings start with a length field of 8, 16 or 32 bit which precedes the actual string data. The value of this length field holds the length of the string including the BOM and any string termination in units of bytes.


.. sw_req:: Default size of length field for strings
   :id: SWS_CM_EXT_10271
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStringLengthField`_ is set to a value greater 0, a length field shall be inserted in front of the serialized string for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   .. verify:: Configure a ServiceInterface containing an element using a String as DataType
      :id: VC_SWS_CM_EXT_10271
      
      - Configure a ServiceInterface containing an element using a String as DataType
      - Consider S1 the size of the string
      - Configure the parameter sizeOfStringLengthField with a value X greater than 0
      - Check if the first X-Bytes of the serialized data contains the value of S1
 

.. sw_req:: Size of length field for strings
   :id: SWS_CM_EXT_10273_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStringLengthField`_ is set to a value greater 0 and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStringLengthField`_ is not set, a length field shall be inserted in front of the serialized struct for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   .. verify:: Configure a ServiceInterface containing an element using a String as DataType
      :id: VC_SWS_CM_EXT_10273_1
      
      - Configure a ServiceInterface containing an element using a String as DataType
      - Consider S1 the size of the string
      - Configure the parameter sizeOfStringLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfStringLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   

.. sw_req:: Setting byte order for the length field of strings
   :id: SWS_CM_EXT_10274_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, the attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ shall define the byte order for the length field that shall be inserted in front of the serialized string for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.

   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Byte order of Length Field changeable by configuration
      :id: VC_SWS_CM_EXT_10274_1
      
      We can observe a change in the byte order of Length Field when we change the value of `ApSomeipTransformationProps.byteOrder`_.
   

.. sw_req:: Default size of length field for strings
   :id: SWS_CM_EXT_10275_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStringLengthField`_ is not set or set a value of 0 and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStringLengthField`_ is not set or set to a value of 0, a length field of 4 bytes with the data type *uint32* shall be inserted in front of the serialized string.
   
   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.
   
   .. verify:: Configure a ServiceInterface containing an element using a String as DataType
      :id: VC_SWS_CM_EXT_10275_1
      
      - Configure a ServiceInterface containing an element using a String as DataType
      - Consider S1 the size of the string
      - Ensure that the parameter sizeOfStringLengthField (in TransformationPropsToServiceInterfaceElementMapping) is not configured
      - Ensure that the parameter sizeOfStringLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first 4-Bytes of the serialized data contains the value of S1 (check the packet)


.. sw_req:: Default byte order for the length field of strings
   :id: SWS_CM_EXT_10276_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, a byte order of `ByteOrderEnum.mostSignificantByteFirst`_ (i.e., big endian) shall be used for the length field that shall be inserted in front of the serialized string.   
   
   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Byte order of Length Field changeable by configuration
      :id: VC_SWS_CM_EXT_10276_1
      
      We can observe a change in the byte order of Length Field when we change the value of `ApSomeipTransformationProps.byteOrder`_.      


.. sw_req:: Data type of the length field for strings
   :id: SWS_CM_EXT_10278_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStringLengthField`_ defines the the data type for the length field of a string, the data shall be:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfStringLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfStringLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfStringLengthField`_ equals 4
   
   .. verify:: Configure a ServiceInterface containing an element using a String as DataType
      :id: VC_SWS_CM_EXT_10278_1
      
      - Configure a ServiceInterface containing an element using a String as DataType
      - Consider S1 the size of the string
      - Configure the parameter sizeOfStringLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfStringLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)


.. sw_req:: Deserialization of strings
   :id: SWS_CM_EXT_10247
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   Deserialization of strings shall consist of the following steps:
   
   #. Check whether the string starts with a BOM. If not, the complete payload shall be discarded and the incident shall be logged (if logging is enabled for the ara::com implementation).
   #. Check whether BOM has the same value as :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.byteOrder`_. If not, the complete payload shall be discarded and the incident shall be logged.
   #. Remove the BOM
   #. Silently discard the last byte of the string in case of an UTF-16 string with odd length (in bytes)
   #. Check whether the string terminates with ``0x00``  (UTF-8) or ``0x0000``  (UTF-16). If not, the complete payload shall be discarded and the incident shall be logged.
   #. Perform the re-encoding from UTF-16 to UTF-8 if the on-the-wire encoding is configured as UTF-16 by :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.stringEncoding`_. The re-encoding from UTF-16BE to UTF-8 shall be done if the configured :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.byteOrder`_ is set to `ByteOrderEnum.mostSignificantByteFirst`_. The re-encoding from UTF-16LE to UTF-8 shall be done if the configured :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.byteOrder`_ is set to `ByteOrderEnum.mostSignificantByteLast`_.
   #. Copy the string data (i.e., everything but the BOM and any string termination added during serialization).
  
   .. verify:: requirement itself
      :id: VC_SWS_CM_EXT_10247
      
      requirement itself
   

Vectors and arrays
""""""""""""""""""

SOME/IP supports arrays with static and dynamic length but there is no definition of vectors on this abstraction level. Therefore, vectors are mapped to arrays with dynamic length. The SOME/IP specification requires to add a length field of 8, 16 or 32 bit in front of data structures with dynamic length. The length field of arrays describes the total number of bytes. Note that this section uses only the term array which can also be used to realize vectors.

.. sw_req:: Missing size of array length field
   :id: SWS_CM_EXT_00257
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is set to a value equal to 0, no length field shall be inserted in front of the serialized array for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_. -- Note that omitting the length field by setting `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ to 0 is only allowed for arrays with static length (i.e., fixed length arrays) though (see also [constr_3447]).
   
   .. verify:: Configure a ServiceInterface containing an element using an Array as DataType
      :id: VC_SWS_CM_EXT_00257
      
      - Configure a ServiceInterface containing an element using an Array as DataType
      - Consider S1 the size of the Array
      - Configure the parameter sizeOfArrayLengthField (via SomeipTransformationProps) with a value equal to 0
      - Check (with the function computeSerializedSize) if the SerializedSize is equal S1


.. sw_req:: Default size of the length field for arrays
   :id: SWS_CM_EXT_00258_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is set to a value equal to 0 and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is not set, no length field shall be inserted in front of the serialized array for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_. -- Note that omitting the length field by setting `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ to 0 is only allowed for arrays with static length (i.e., fixed length arrays) though (see also [constr_3447]).
   
   .. verify:: Configure a ServiceInterface containing an element using an Array as DataType
      :id: VC_SWS_CM_EXT_00258_1
      
      - Configure a ServiceInterface containing an element using an Array as DataType
      - Configure the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value equal to 0
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if no length field inserted in front of the serialized data (check the packet)
   

.. sw_req:: Setting size of the length field for arrays
   :id: SWS_CM_EXT_00259_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is set to a value greater 0 and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is not set, a length field shall be inserted in front of the serialized array for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.
   
   .. verify:: Configure a ServiceInterface containing an element using an Array as DataType
      :id: VC_SWS_CM_EXT_00259_1
      
      - Configure a ServiceInterface containing an element using an Array as DataType
      - Consider S1 the size of the array
      - Configure the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   

.. sw_req:: Setting the byte order for size of length field for arrays
   :id: SWS_CM_EXT_10280_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, the attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ shall define the byte order for the length field that shall be inserted in front of the serialized array for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
    
   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Byte order of Length Field changeable by configuration
      :id: VC_SWS_CM_EXT_10280_1
      
      We can observe a change in the byte order of Length Field when we change the value of `ApSomeipTransformationProps.byteOrder`_.

   
.. sw_req:: Default size of the length field for arrays
   :id: SWS_CM_EXT_10258_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is not set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is not set, a length field of 4 bytes with the data type *uint32* shall be inserted in front of the serialized array.
   
   ... note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.
   
   .. verify:: Configure a ServiceInterface containing an element using an Array as DataType
      :id: VC_SWS_CM_EXT_10258_1
      
      - Configure a ServiceInterface containing an element using an Array as DataType
      - Consider S1 the size of the array
      - Configure a ServiceInterface containing an element using a Vector as DataType
      - Consider S2 the size of the vector
      - Ensure that the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) is not configured
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first 4-Bytes of the serialized data contains the value of S1 (check the packet)
      - Check if the first 4-Bytes of the serialized data contains the value of S2 (check the packet)
  
 
.. sw_req:: Default byte order of length field for arrays
   :id: SWS_CM_EXT_10281_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, a byte order of `ByteOrderEnum.mostSignificantByteFirst`_ (i.e., big endian) shall be used for the length field that shall be inserted in front of the serialized array.

   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Byte order of Length Field changeable by configuration
      :id: VC_SWS_CM_EXT_10281_1
      
      Check that the byte order is automatically set to big endian when attributes `ApSomeipTransformationProps.byteOrder`_ are not set.  
   

.. sw_req:: Datatype for the length field of arrays
   :id: SWS_CM_EXT_00260_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ defines the the data type for the length field of a array, the data shall be:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 4

   .. verify:: Configure a ServiceInterface containing an element using an Array as DataType
      :id: VC_SWS_CM_EXT_00260_1
      
      - Configure a ServiceInterface containing an element using an Array as DataType
      - Consider S1 the size of the array
      - Configure the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   

.. sw_req:: Serializing arrays
   :id: SWS_CM_EXT_10076_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   A array shall be serialized as the concatenation of the following elements:
   
   - the length indicator which holds the length (in bytes) of the following array
   - the array which contains the serialized elements of the array

   where the size of the length field shall be determined as specified by :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ which applies to the array.
   
   .. verify:: The serialized array contains a length field and elements of the serialized array
      :id: VC_SWS_CM_EXT_10076_1
      
      The serialized array contains a length field and elements of the serialized array
   

.. sw_req:: Vector representation
   :id: SWS_CM_EXT_10234_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   A vector is represented in adaptive platform by a :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` with the category ``VECTOR`` . The payload is defined by a `CppImplementationDataType.templateArgument`_ that points with the `CppTemplateArgument.templateType`_ reference to the data type of elements that are contained in the vector. Note that vectors are realized with dynamic sized arrays on SOME/IP level.
   
   .. verify:: Configure a ServiceInterface containing an element using a CppImplementationDataType of a category VECTOR
      :id: VC_SWS_CM_EXT_10234_1
      
      - Configure a ServiceInterface containing an element using a CppImplementationDataType of a category VECTOR
      - Check in the generated ImplementationType header file if a vector type (ara::core::Vector<size>) is generated
      - Check if SOME/IP event message of vector type is transmitted/received correctly
   

.. sw_req:: Array representation
   :id: SWS_CM_EXT_10235_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   An array is represented in adaptive platform by an :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` with the category ``ARRAY`` . The payload is defined by a `CppImplementationDataType.templateArgument`_ that points with the `CppTemplateArgument.templateType`_ reference to the data type of elements that are contained in the array. Note that :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` with the category ``ARRAY``  are realized with fixed length arrays on SOME/IP level.
   
   .. verify:: Configure a ServiceInterface containing an element using a CppImplementationDataType of a category ARRAY
      :id: VC_SWS_CM_EXT_10235_1
      
      - Configure a ServiceInterface containing an element using a CppImplementationDataType of a category ARRAY
      - Check in the generated ImplementationType header file if a vector type (ara::core::array<...>) is generated
      - Check if SOME/IP event message of array type is transmitted/received correctly
   
In case of nested arrays, the same scheme applies.


.. sw_req:: Setting the size of the length field for arrays
   :id: SWS_CM_EXT_10222_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The serializing SOME/IP network binding shall write the size (in bytes) of the serialized array (without the size of the length field) into the length field.
   
   .. verify:: Configure a ServiceInterface containing an element using an Array as DataType
      :id: VC_SWS_CM_EXT_10222_1
      
      - Configure a ServiceInterface containing an element using an Array as DataType
      - Consider S1 the size of the array
      - Configure the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   
The layout of arrays with dynamic length is shown in  `One-dimensional arrays (Example)`_ and Figure `Multi-dimensional arrays (Example)`_ where ``L_1``  and ``L_2``  denote the length in bytes. The serialization of one- and multi-dimensional dynamic length arrays is described in the next two subchapters.

   
.. sw_req:: Serializing one-dimensional array
   :id: SWS_CM_EXT_10070_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   A one-dimensional array shall be serialized by concatenating the arrays elements in order.
   
   .. verify:: Configure a ServiceInterface containing an element using an One-dimensional Array of “N” elements as DataType
      :id: VC_SWS_CM_EXT_10070_1
      
      - Configure a ServiceInterface containing an element using an One-dimensional Array of “N” elements as DataType
      - Consider K the number of byte of the DataType of the array-element
      - Configure the parameter sizeOfArrayLengthField with a value equal to X
      - Check in the serialized data if the contains of the byte (X+N to X+N+K) correspond to the N-th element of the array
   

.. sw_req:: Serializing multi-dimensional array
   :id: SWS_CM_EXT_10072
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   The serialization of multi-dimensional arrays shall happen in depth-first order.
   
   .. verify:: Create a Multi-Dimensional Array DataType
      :id: VC_SWS_CM_EXT_10072
      
      - Create a Multi-Dimensional Array DataType
      - Create an object of type T and serialize it
      - Check in the serialized data if the values of the array at index n of T are before the values of the array at index n+1


Associative Maps
""""""""""""""""

Associative map is modeled as :ref:`StdCppImplementationDataType<ARMetaClass_StdCppImplementationDataType>` with `Identifiable.category`_ ASSOCIATIVE_MAP in the Manifest. As stated in the AUTOSAR Manifest Specification `DOC_TPS_2d_ManifestSpecification`_ the \`\`natural'' language binding in C++ for an associative map is *ara::core::Map<key_type,value_type>* where *key_type* is the data type used for the key of a map element and *value_type* is the data type for the value of a map element. Hereby *key_type* and *value_type* are derived from defined :ref:`CppTemplateArgument<ARMetaClass_CppTemplateArgument>`\ s aggregated by the *Associative Map Cpp Implementation Data Type*. Please see [SWS_LBAP_00023] for more details.

.. sw_req:: Serialization of an associative map
   :id: SWS_CM_EXT_10261_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   As far as serialization is concerned the serialized representation of an associative map shall consist of the following parts without any intermediate padding:
   
   - **Length field:** A length field describing the size of the associative map excluding the length field itself in units of bytes.
   - **Elements:** The individual map elements themselves

   .. verify:: Check that ASSOCIATIVE_MAP can be used in Manifest and that it's bound to C++ ara::core::Map<key_type,value_type>
      :id: VC_SWS_CM_EXT_10261_1

      Create Manifest which contains ASSOCIATIVE_MAP and check that it's bound to C++ ara::core::Map<key_type,value_type>
   

.. sw_req:: Insertion of an associative map length field
   :id: SWS_CM_EXT_10262_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is set to a value greater 0, a length field shall be inserted in front of the serialized associative map for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_. -- Note that omitting the length field by setting `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ to 0 is only allowed for arrays with static length (i.e., fixed length arrays) though (see also [constr_3447]).
   
   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Check that serialized associated map contains length field in front if sizeOfArrayLengthField value is greater than 0
      :id: VC_SWS_CM_EXT_10262_1

      After configuration of SomeipDataPrototypeTransformationProps.someipTransformationProps.sizeOfArrayLengthField with a value greater than 0, the serialized associated map must contain a length field in front
   

.. sw_req:: Setting the byte order for size of the length field for associative maps
   :id: SWS_CM_EXT_10282
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is set this attribute shall define the byte order for the length field that shall be inserted in front of the serialized associative map for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   .. verify:: Check that the length field is using the byte order defined by SomeipDataPrototypeTransformationProps.someipTransformationProps.byteOrder
      :id: VC_SWS_CM_EXT_10282

      Check that the length field is using the byte order defined by SomeipDataPrototypeTransformationProps.someipTransformationProps.byteOrder 
   

.. sw_req:: Setting the size of the length field for associative maps
   :id: SWS_CM_EXT_00264_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is set to a value greater 0 and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is not set, a length field shall be inserted in front of the serialized associative map for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_. -- Note that omitting the length field by setting `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ to 0 is only allowed for arrays with static length (i.e., fixed length arrays) though (see also [constr_3447]).
   
   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.
   
   .. verify:: Configure a ServiceInterface containing an element using a Map as DataType
      :id: VC_SWS_CM_EXT_00264_1
      
      - Configure a ServiceInterface containing an element using a Map as DataType
      - Consider S1 the size of the map
      - Configure the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   

.. sw_req:: Setting the byte order for size of the length field for associative maps
   :id: SWS_CM_EXT_10283_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, the attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ shall define the byte order for the length field that shall be inserted in front of the serialized associative map for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Byte order of Length Field changeable by configuration
      :id: VC_SWS_CM_EXT_10283_1
      
      We can observe a change in the byte order of Length Field when we change the value of `ApSomeipTransformationProps.byteOrder`_.
   

.. sw_req:: Insertion of an associative map length field
   :id: SWS_CM_EXT_10267_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is not set, a length field of 4 bytes with the data type *uint32* shall be inserted in front of the serialized associative map.
      
   .. verify:: Configure a ServiceInterface containing an element using a Map as DataType
      :id: VC_SWS_CM_EXT_10267_1
      
      - Configure a ServiceInterface containing an element using a Map as DataType
      - Consider S1 the size of the map
      - Ensure that the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) is not configured
      - Check if the first 4-Bytes of the serialized data contains the value of S1 (check the packet)


.. sw_req:: Insertion of an associative map length field
   :id: SWS_CM_EXT_10267_2
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is not set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is not set, a length field of 4 bytes with the data type *uint32* shall be inserted in front of the serialized associative map.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)

   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.
   
   .. verify:: Configure a ServiceInterface containing an element using a Map as DataType
      :id: VC_SWS_CM_EXT_10267_2
      
      - Configure a ServiceInterface containing an element using a Map as DataType
      - Consider S1 the size of the map
      - Ensure that the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) is not configured
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first 4-Bytes of the serialized data contains the value of S1 (check the packet)   
   
.. sw_req:: Default byte order for size of the length field for associative maps
   :id: SWS_CM_EXT_10284_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, a byte order of `ByteOrderEnum.mostSignificantByteFirst`_ (i.e., big endian) shall be used for the length field that shall be inserted in front of the serialized associative map.
   
   .. verify:: Byte order of Length Field changeable by configuration
      :id: VC_SWS_CM_EXT_10284_1
      
      We can observe a change in the byte order of Length Field when we change the value of `ApSomeipTransformationProps.byteOrder`_ in TransformationPropsToServiceInterfaceElementMapping.


.. sw_req:: Default byte order for size of the length field for associative maps
   :id: SWS_CM_EXT_10284_2
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False

   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, a byte order of `ByteOrderEnum.mostSignificantByteFirst`_ (i.e., big endian) shall be used for the length field that shall be inserted in front of the serialized associative map.

   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Byte order of Length Field changeable by configuration
      :id: VC_SWS_CM_EXT_10284_2
      
      We can observe a change in the byte order of Length Field when we change the value of `ApSomeipTransformationProps.byteOrder`_ in TransformationPropsToServiceInterfaceElementMapping and in SomeipDataPrototypeTransformationProps.    
   

.. sw_req:: Size of the associative map length field
   :id: SWS_CM_EXT_10264
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ defines the the data type for the length field of an associative map, the data shall be:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 4

   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Check the size of length field is according with the values defined for SomeipDataPrototypeTransformationProps.someipTransformationProps.sizeOfArrayLengthField
      :id: VC_SWS_CM_EXT_10264

      After configuration of SomeipDataPrototypeTransformationProps.someipTransformationProps.sizeOfArrayLengthField, check that the size of length field is according to the values defined
   

.. sw_req:: Datatype for the length field of associative maps
   :id: SWS_CM_EXT_00265_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ defines the the data type for the length field of an associative map, the data shall be:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 4
 
   .. verify:: Configure a ServiceInterface containing an element using a Map as DataType
      :id: VC_SWS_CM_EXT_00265_1
      
      - Configure a ServiceInterface containing an element using a Map as DataType
      - Consider S1 the size of the map
      - Configure the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   

.. sw_req:: Serialization of associative map elements
   :id: SWS_CM_EXT_10265_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The individual elements of the associative map shall be serialized as a sequence of key-value pairs without any *additional* intermediate padding. Hereby the *key* attribute of an element shall be serialized first followed by the *value* attribute of this element.
   
   .. verify:: Check that the associative map is serialized in the correct sequence. Key attribute first followed by Value attribute.
      :id: VC_SWS_CM_EXT_10265_1

      The serialized payload of associative map should have the following structure {[Length Field] [Key1] [Value1] [Key2] [Value2] ... }
   

Variants
""""""""

A Variant (type-safe union) can contain different types of elements. For example, if one defines a Variant of type uint8 and type uint16, the Variant shall carry an element of uint8 or uint16. When using different types of elements the alignment of subsequent parameters may be distorted. To resolve this, padding might be needed.

.. sw_req:: Serialization layout of Variants with length field
   :id: SWS_CM_EXT_10088_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The default serialization layout of Variants are specified by the union data type in SOME/IP which is shown in Table `tab_3a_serLayoutUnion`_, with the length field present.

   .. verify:: Check that the serialization layout of Variant is the same as specified for union data type in SOME/IP
      :id: VC_SWS_CM_EXT_10088_1

      - Set sizeOfUnionLengthField to a value greater than 0 and check that the length field is present
      - Check that the rest of the serialization layout of Variant is the same as specified for union data type in SOME/IP

.. _tab_3a_serLayoutUnion:
   
   +------------------------------------------------------------------------+
   | Length field (optional)                                                |
   +------------------------------------------------------------------------+
   | Type field                                                             |
   +------------------------------------------------------------------------+
   | Element including padding [sizeof(padding) = length - sizeof(element)] |
   +------------------------------------------------------------------------+

SOME/IP allows to add a length field of 8, 16 or 32 bit in front of unions (Variants). The length field of a union (Variant) describes the number of bytes in the union (Variant).

This allows the deserializing network binding to quickly calculate the position where the data after the union (Variant) begin in the serialized data stream. This gets necessary if the union (Variant) contains data which are larger than expected, for example if a struct was extended with appended new members and only the first "old" members are deserialized by the SOME/IP network binding.


.. sw_req:: Serialization layout of Variants without length field
   :id: SWS_CM_EXT_10088_2
   :status: new/changed
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The default serialization layout of Variants are specified by the union data type in SOME/IP which is shown in Table `tab_3a_serLayoutUnion`_.
   If the `ApSomeipTransformationProps.sizeOfUnionLengthField`_ equals 0, then no length field shall be inserted in front of the serialized Variant for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined.

   .. verify:: Check that the serialization layout of Variant is the same as specified for union data type in SOME/IP
      :id: VC_SWS_CM_EXT_10088_2

      - Set sizeOfUnionLengthField to 0 and check that the length field is not present
      - Check that the rest of the serialization layout of Variant is the same as specified for union data type in SOME/IP


.. sw_req:: Serialization layout of Variants with padding
   :id: SWS_CM_EXT_10088_3
   :status: in clarification
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The default serialization layout of Variants are specified by the union data type in SOME/IP which is shown in Table `tab_3a_serLayoutUnion`_.
   If the fields following the variant need to fulfill alignment requirements[:need:`SWS_CM_EXT_10037`], the length of the variant field shall be increased to fulfill these alignment requirements and the padding bytes shall be set to 0x00

   .. note:: Padding is not yet supported

   .. verify:: Check that the serialization layout of Variant is the same as specified for union data type in SOME/IP
      :id: VC_SWS_CM_EXT_10088_3

      - Check if the elements of the serialized data are aligned with the values configured in the alignment parameter (check the packet)


.. sw_req:: Variant length field
   :id: SWS_CM_EXT_10254_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If attribute `ApSomeipTransformationProps.sizeOfUnionLengthField`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is set to a value greater 0, a length field shall be inserted in front of the serialized Variant for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined.
   
   .. verify:: Configure a ServiceInterface containing elements using a Variant as DataType
      :id: VC_SWS_CM_EXT_10254_1

      - Configure a ServiceInterface containing elements using a Variant as DataType
      - Consider S1 the size of the variant
      - Configure the parameter sizeOfUnionLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfUnionLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   

.. sw_req:: Variant length field data type
   :id: SWS_CM_EXT_10255_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.sizeOfUnionLengthField`_ is present for a Variant specified the data type of the length field for the Variant shall be determined by the value of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.sizeOfUnionLengthField`_:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfUnionLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfUnionLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfUnionLengthField`_ equals 4

   .. verify:: Configure a ServiceInterface containing elements using a Variant as DataType
      :id: VC_SWS_CM_EXT_10255_1

      - Configure a ServiceInterface containing elements using a Variant as DataType
      - Consider S1 the size of the variant
      - Configure the parameter sizeOfUnionLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfUnionLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   

.. sw_req:: Serialized Variant size
   :id: SWS_CM_EXT_10226_1
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The serializing SOME/IP network binding shall write the size (in bytes) of the serialized Variant, but without the size of the length field and type field, into the length field of the Variant. This requirement does not apply to the serialization of extensible structs and methods.
   
   .. verify:: Check that value from the length field is equal with the size of the serialized Variant 
      :id: VC_SWS_CM_EXT_10226_1

      Check that value from the length field is equal with the size of the serialized Variant 
   

   .. note:: Padding is not supported.
   
   .. verify:: Check that value from the length field is equal with the size of the serialized Variant 
      :id: VC_SWS_CM_EXT_10226_2

      Check that value from the length field is equal with the size of the serialized Variant 
   
(see chapter :ref:`Structured Data Types (structs)<chap_3a_StructuredDataTypes>`\ )

.. sw_req:: Length greater than expected Variant length
   :id: SWS_CM_EXT_10227_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If the length is greater than the expected length of a Variant a deserializing SOME/IP network binding shall only interpret the expected data and skip the unexpected.
   
   .. verify:: Check that deserializing SOME/IP network binding is only interpreting the expected data
      :id: VC_SWS_CM_EXT_10227_1

      Check that deserializing SOME/IP network binding is only interpreting the expected data
   
To determine the start of the next expected data following the skipped unexpected part, the SOME/IP network binding can use the supplied length information.

The type field describes the type of the element. The length of the type field can be 32, 16, 8 or 0 bits.


.. sw_req:: Value of the variant type field
   :id: SWS_CM_EXT_10251_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The value of the type field shall be set to the value which is returned by the *ara::core::Variant::index()* member function and incremented by 1. 
   
   Note: The *ara::core::Variant::index()* member function returns a zero-based index of the element hold in the Variant. A negative index represents a valueless Variant.
   
   .. verify:: Check that the serialization/deserialization is done based on ara::core::Variant::index()
      :id: VC_SWS_CM_EXT_10251_1

      Check that the serialization/deserialization is done based on ara::core::Variant::index()
   

.. sw_req:: Possible values of the variant type field
   :id: SWS_CM_EXT_10098_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   Possible values of the type field are defined by the elements of the Variant. The types are encoded in ascending order starting with 1 reusing the index encoding format of the Variant incremented by 1.

   .. verify:: Check that the type field value is according to the type of Variant serialized
      :id: VC_SWS_CM_EXT_10098_1

      Check that the type field value is according to the type of Variant serialized

.. sw_req:: Valueless variant type field
   :id: SWS_CM_EXT_10098_2
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The encoded value 0 is reserved for the NULL type - i.e. a valueless (empty) Variant.

   .. note:: Valueless Variant is not supported.

   .. verify:: Check that the type field value is according to the type of Variant serialized
      :id: VC_SWS_CM_EXT_10098_2

      Check that the type field value for an empty Variant is set accordingly
 
.. sw_req:: Data type for size of union field
   :id: SWS_CM_EXT_10230_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.sizeOfUnionTypeSelectorField`_ is present for a specified Variant, the data type of the type selector field for the Variant shall be determined by the value of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.sizeOfUnionTypeSelectorField`_:
   
   - uint8 if `ApSomeipTransformationProps.sizeOfUnionTypeSelectorField`_ equals 1
   - uint16 if `ApSomeipTransformationProps.sizeOfUnionTypeSelectorField`_ equals 2
   - uint32 if `ApSomeipTransformationProps.sizeOfUnionTypeSelectorField`_ equals 4

   .. verify:: Configure a ServiceInterface containing elements using a Variant as DataType
      :id: VC_SWS_CM_EXT_10230_1
      
      - Configure a ServiceInterface containing elements using a Variant as datatype
      - Configure the parameter sizeOfUnionTypeSelectorField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfUnionTypeSelectorField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if length of type field of the serialized data is equal to the value of X (check the packet)


Segmentation of SOME/IP messages
""""""""""""""""""""""""""""""""

.. sw_req:: event message segmentation
   :id: SWS_CM_EXT_10454
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the event message configuration is done by SomeipProvidedEventGroup which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   If the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>` aggregates :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.maximumSegmentLength`_ *the SOME/IP event message* shall be transmitted/received using segmentation as described in [PRS_SOMEIP_00720] and following. If a :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.separationTime`_ is provided, it shall be considered on sender side.
   
   .. verify:: SOME/IP event message is transmitted/received correctly
      :id: VC_SWS_CM_EXT_10454
      
      SOME/IP event message is transmitted/received correctly. The separationTime is considered on the sender side if it is provided. 
   

.. sw_req:: method request message segmentation
   :id: SWS_CM_EXT_10455
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the request message configuration is done by SomeipServiceInterfaceDeployment which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   If the :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>` aggregates :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`.\ `SomeipMethodDeployment.maximumSegmentLengthRequest`_ *the SOME/IP request message* shall be transmitted/received using segmentation as described in [PRS_SOMEIP_00720] and following. If a :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`.\ `SomeipMethodDeployment.separationTimeRequest`_ is provided, it shall be considered on sender side.
   
   .. verify:: SOME/IP request message is transmitted/received correctly
      :id: VC_SWS_CM_EXT_10455
      
      SOME/IP request message is transmitted/received correctly. The separationTimeRequest is considered on the sender side if it is provided. 
    

.. sw_req:: Small messages segmentation
   :id: SWS_CM_EXT_10457
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the event message configuration is done by SomeipProvidedEventGroup which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   For messages that would fit into one segment no segmentation (i.e. no *TP-Header*\ ) shall be applied.
   
   .. verify:: Messages that fits into one segment has no segmentation
      :id: VC_SWS_CM_EXT_10457
      
      Messages that fits into one segment has no segmentation.


Marker Interface
^^^^^^^^^^^^^^^^

.. sw_req:: Handling of an ServiceInterface that does not contain any events, methods, or fields
   :id: SWS_CM_EXT_10458_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   If a :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` is defined for a ServiceInterface that does not contain any events, methods, or fields and a :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` is defined in the *ServiceInstanceManifest* that points to the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` in the role `ServiceInterface`_  then:
   
   - the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` shall be offered over SOME/IP as defined by [:need:`SWS_CM_ARA_EXT_00203`] which means that the Endpoint Option shall include the IP-Address, Port Number and Protocol as defined by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>`

   .. verify:: ServiceInterface that does not contain any events, methods, or fields is handled correctly
      :id: VC_SWS_CM_EXT_10458_1

      ServiceInterface that does not contain any events, methods, or fields can be offered and is defined by the following conditions:
      -  The Endpoint Option includes the IP-Address, Port Number and Protocol as defined by the ProvidedSomeipServiceInstance


.. sw_req:: Handling of an ServiceInterface that does not contain any events, methods, or fields with no socket creation
   :id: SWS_CM_EXT_10458_2
   :status: rejected
   :reject_reason: Delegated to SOMEIP, as the creation of TCP/UDP sockets is the responsability of SOMEIP.
   :tags: DELEGATED
   
   If a :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` is defined for a ServiceInterface that does not contain any events, methods, or fields and a :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` is defined in the *ServiceInstanceManifest* that points to the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` in the role serviceInterface then:
   
   - the Server shall not create a UDP/TCP socket and shall not bind any socket to the configured server address   


Accumulation of messages
""""""""""""""""""""""""

Based on [:need:`SWS_CM_EXT_10387`]:

.. sw_req:: Data accumulation for UDP data transmission
   :id: SWS_CM_EXT_80017
   :status: rejected
   :reject_reason: Data accumulation is responsibility of SOMEIP
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   To allow for the transmission of multiple messages (SOME/IP event, SOME/IP method request, SOME/IP method response, signal-based event, and signal-based field notifier) within a single UDP datagram, data accumulation for UDP data transmission shall be supported.
   
   .. verify:: Data accumulation for UDP data transmission
      :id: VC_SWS_CM_EXT_80017

      Data accumulation for UDP data transmission is supported based on SWS_CM_EXT_80019 and SWS_CM_EXT_80020
   
[:need:`SWS_CM_EXT_10388`] applies.

Based on [:need:`SWS_CM_EXT_10389`]:


.. sw_req:: Configuration of a data accumulation on a ProvidedSomeipServiceInstance for transmission over UDP
   :id: SWS_CM_EXT_80019
   :status: rejected
   :reject_reason: Data accumulation is responsibility of SOMEIP
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   For a :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` all `SomeipMethodProps.method`_ responses and `SomeipEventProps.event`_\ s for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.never`_ shall be aggregated in a buffer until a trigger arrives that starts the data transmission.
   
   The following trigger options shall be supported:
   
   - a message needs to be transmitted for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.always`_.
   - the `SomeipCollectionProps.udpCollectionBufferTimeout`_ is reached for one of the message already aggregated in the buffer.
   - the buffer size defined by the attribute `SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold`_ is reached.
   - adding the `SomeipMethodProps.method`_ response or `SomeipEventProps.event`_ to the buffer would lead to a message larger than the maximum possible size (e.g. MTU size). In this case the actual buffer shall be triggered before handling the new event or method response.
  
   .. verify:: Data accumulation on a ProvidedSomeipServiceInstance
      :id: VC_SWS_CM_EXT_80019

      Contents of the buffer for a ProvidedSomeipServiceInstance is sent based on the triggers mentioned in this requirement.
   
Based on [:need:`SWS_CM_EXT_10390`]:


.. sw_req:: Configuration of a data accumulation on a RequiredSomeipServiceInstance for transmission over UDP
   :id: SWS_CM_EXT_80020
   :status: rejected
   :reject_reason: Data accumulation is responsibility of SOMEIP
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   For a :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` all `SomeipMethodProps.method`_ requests for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.never`_ shall be aggregated in a buffer until a trigger arrives that starts the data transmission.
   
   The following trigger options shall be supported:
   
   - a message needs to be transmitted for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.always`_.
   - the `SomeipCollectionProps.udpCollectionBufferTimeout`_ is reached for one of the message already aggregated in the buffer.
   - the buffer size defined by the attribute `SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold`_ is reached.
   - adding the `SomeipMethodProps.method`_ request or `SomeipEventProps.event`_ to the buffer would lead to a message larger than the maximum possible size (e.g. MTU size). In this case the actual buffer shall be triggered before handling the new event or method response.
 
   .. verify:: Data accumulation on a RequiredSomeipServiceInstance
      :id: VC_SWS_CM_EXT_80020

      Contents of the buffer for a RequiredSomeipServiceInstance is sent based on the triggers mentioned in this requirement.
   

Handling Events
"""""""""""""""

.. sw_req:: Transport protocol for sending of an event message
   :id: SWS_CM_EXT_80022
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the event message configuration is done by SomeipProvidedEventGroup which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The event message shall be transmitted using UDP if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]).
   
   The event message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.transportProtocol`_ in the Manifest if this threshold has not been reached (see [PRS_SOMEIPSD_00802]).
   
   .. verify:: Transport protocol used for sending event messages are correct
      :id: VC_SWS_CM_EXT_80022
   
      The transport protocol used for sending of an event message is either UDP if the multicastThreshold of SomeipProvidedEventGroup has been reached or if not, the transport protocol defined by the attribute SomeipServiceInterfaceDeployment.eventDeployment.transportProtocol.
 

.. sw_req:: Source of an event message
   :id: SWS_CM_EXT_80023
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the event message configuration is done by SomeipProvidedEventGroup which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The event message shall use the unicast IP address and port taken from the IPv4/v6 Endpoint Option (see [PRS_SOMEIPSD_00304]) of the SOME/IP OfferService message ([:need:`SWS_CM_ARA_EXT_00203`]) as source address and source port for the transmission.
     
   .. note:: The following are not yet supported:

      - IPv6 Endpoint Option

   .. verify:: Source address and port for the transmission of an event message are correct
      :id: VC_SWS_CM_EXT_80023

      The source address and port used for the transmission of an event message are correct as specified in this requirement.
   

.. sw_req:: Destination of an event message
   :id: SWS_CM_EXT_80024
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the event message configuration is done by SomeipProvidedEventGroup which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The event message shall use the multicast IP address and the port taken from the IPv4/v6 Multicast Option (see [PRS_SOMEIPSD_00322]) of the SOME/IP SubscribeEventgroupAck message (see [:need:`SWS_CM_ARA_EXT_00206`]) as destination address and destination port for the transmission if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]). The event message shall use the unicast IP address and the port taken from the IPv4/v6 Endpoint Option (see [PRS_SOMEIPSD_00304]) of the SOME/IP SubscribeEventgroup message ([:need:`SWS_CM_ARA_EXT_00205`]) as destination address and destination port for the transmission if this threshold has not been reached (see [PRS_SOMEIPSD_00134]). In case multiple Endpoint Options have been contained in the SOME/IP SubscribeEventgroup message, the one matching the selected transport protocol (see [:need:`SWS_CM_EXT_80023`]) shall be used.
   
   .. note:: The following are not yet supported:

      - Sending SOME/IP event message to an IPv6 endpoint
      - Sending SOME/IP event message to an IPv6 multicast endpoint

      
   .. verify:: Destination address and port of event message is correct
      :id: VC_SWS_CM_EXT_80024

      The destination address and port used for the transmission of a event message are correct as specified in this requirement.
   
Based on [:need:`SWS_CM_EXT_10291_1`]:


.. sw_req:: Content of the SOME/IP serialized event message
   :id: SWS_CM_EXT_80025_1
   :status: verified
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP, SC_COM_BINDING, SC_COM_SIPGW_GATEWAY
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.someip`_ then 
   
   the entries in the SOME/IP serialized event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) is unused for event messages (according to [PRS_SOMEIP_00702]) and thus shall be set to 0x0000.
   - In case of inactive Session Handling, see [SWS_CM_EXT_80240], the Session ID (see [PRS_SOMEIP_00703]) is unused for event messages and thus shall be set to 0x0000 (see [PRS_SOMEIP_00932]) and [PRS_SOMEIP_00925]).

     In case of active Session Handling, see [SWS_CM_EXT_80240], the Session ID is used for event messages and thus shall be incremented (with proper wrap around) upon every transmission of an event message (see [PRS_SOMEIP_00933], [PRS_SOMEIP_00934], [PRS_SOMEIP_00521], and [PRS_SOMEIP_00925]).

     The information whether the Session Handling is activated or deactivated for an event can be derived from the `ApSomeipTransformationProps.sessionHandling`_ attribute contained in the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` that is referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` that in turn points to the event.
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *NOTIFICATION* (0x02).
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for event messages and thus (according to [PRS_SOMEIP_00925]) shall be set to *E_OK* (0x00).
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.event`_\ ) according to the SOME/IP serialization rules.

   .. verify:: Contents of the SOME/IP serialized event message are correct
      :id: VC_SWS_CM_EXT_80025_1
      
      The contents of the SOME/IP serialized event message are correct as specified in this requirement.
   
If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.signalBased`_ the signal-based event handling applies. As the message containing the signal-based payload is going to be routed to the Classic platform (without the *SOME/IP Transformation*\ ) the header just contains the *Message Id* (i.e. *ServiceID* and *Event ID*\ ) (see [:need:`SWS_CM_EXT_80026_1`]).


.. sw_req:: Content of the signal-based serialized event message
   :id: SWS_CM_EXT_80026_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, SC_COM_SIPGW_GATEWAY, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then 
   
   the entries in the signal-based event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.event`_\ ) according to the signal-service-translation serialization rules defined in TPS-ManifestSpecification `DOC_TPS_2d_ManifestSpecification`_.
   
   .. note:: The required behavior is performed in IT_S2S, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Contents of the signal-based serialized event message are correct
      :id: VC_SWS_CM_EXT_80026_1
         
      The contents of the signal-based serialized event message are correct as specified in this requirement.
   
If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.someip`_ `SomeipEventDeployment.serializer`_ the SOME/IP event handling applies.
 

.. sw_req:: Checks for a received SOME/IP serialized event message
   :id: SWS_CM_EXT_80027
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the event message configuration is done by SomeipProvidedEventGroup which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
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
   
   .. verify:: SOME/IP serialized event message is discarded if contents are incorrect
      :id: VC_SWS_CM_EXT_80027
      
      SOME/IP serialized event message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged. 

 
.. sw_req:: Checks for a received signal-based serialized event message
   :id: SWS_CM_EXT_80028
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the event message configuration is done by SomeipProvidedEventGroup which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then 
   
   upon reception of a signal-based serialized event message the following checks shall be conducted:
   
   - Use the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element in the Manifest to determine the right :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   - Verify that the Event ID (see [PRS_SOMEIP_00040]) matches the `SomeipEventDeployment.eventId`_ attribute of one of the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` which have the attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ set to `SerializationTechnologyEnum.signalBased`_.
   - Verify that the Length is larger than 0.

   If any of the above checks fails the received signal-based event message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   .. verify:: Signal-based serialized event message is discarded if contents are incorrect
      :id: VC_SWS_CM_EXT_80028
      
      Signal-based serialized event message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged. 
   

.. sw_req:: Silently discarding event messages for unsubscribed events
   :id: SWS_CM_EXT_80030
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the TTL of the SubscribeEventgroup belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   If the event identified according to [:need:`SWS_CM_EXT_10293_1`] does not have an active subscription because the *Subscribe* method (see [:need:`SWS_CM_EXT_00141_1`]) of the specific *Event* class of the *ServiceProxy* class has not been called, or the *Unsubscribe* method (see [:need:`SWS_CM_EXT_00151`]) of the specific *Event* class of the *ServiceProxy* class has been called, or the TTL of the SOME/IP SubscribeEventgroup message (see [:need:`SWS_CM_ARA_EXT_00205`]) has expired, then the received event message shall be silently discarded (i.e., [:need:`STK_CM_80032`], [:need:`STK_CM_80033`], [:need:`SWS_CM_EXT_10295_1`], and [:need:`SWS_CM_EXT_10296_1`] shall *not* be performed).
   
   .. verify:: Event messages for unsubscribed events are silently discarded correctly
      :id: VC_SWS_CM_EXT_80030
      
      Event message is silently discarded when no Subscribe is sent, Unsubscribe is sent, or when the TTL of the SOME/IP SubscribeEventgroup message has expired.
    

Handling Fields
"""""""""""""""

.. sw_req:: Transport protocol for sending of an event message
   :id: SWS_CM_EXT_80064
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the event message configuration is done by SomeipProvidedEventGroup which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The event message shall be transmitted using UDP if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]).
   
   The event message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.notifier`_.\ `SomeipEventDeployment.transportProtocol`_ in the Manifest if this threshold has not been reached (see [PRS_SOMEIPSD_00802]).  

   .. note:: Field of Signal Based Network binding is not supported.
   
   .. verify:: Transport protocol used for sending event messages are correct
      :id: VC_SWS_CM_EXT_80064
      
      The transport protocol used for sending an event message is either UDP if the multicastThreshold of SomeipProvidedEventGroup has been reached or if not, the transport protocol defined by the attribute SomeipServiceInterfaceDeployment.fieldDeployment.notifier.transportProtocol.


.. sw_req:: Content of the SOME/IP serialized event message
   :id: SWS_CM_EXT_80067
   :status: accepted
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.someip`_ then 
   
   the entries in the SOME/IP serialized event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.notifier`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) is unused for event messages (according to [PRS_SOMEIP_00702]) and thus shall be set to 0x0000.
   - In case of inactive Session Handling the Session ID (see [SWS_CM_EXT10240]) the Session ID (see [PRS_SOMEIP_00703]) is unused for event messages and thus shall be set to 0x0000 (see [PRS_SOMEIP_00932]) and [PRS_SOMEIP_00925]).

     In case of active Session Handling, see [:need:`SWS_CM_EXT_10240`], the Session ID is used for event messages and thus shall be incremented (with proper wrap around) upon every transmission of an event message (see [PRS_SOMEIP_00933], [PRS_SOMEIP_00934], [PRS_SOMEIP_00521], and [PRS_SOMEIP_00925]).

     The information whether the Session Handling is activated or deactivated for an event can be derived from the `ApSomeipTransformationProps.sessionHandling`_ attribute contained in the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` that is referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` that in turn points to the event.
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *NOTIFICATION* (0x02).
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for event messages and thus (according to [PRS_SOMEIP_00925]) shall be set to *E_OK* (0x00).
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`Field<ARMetaClass_Field>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.field`_\ ) according to the SOME/IP serialization rules.

   .. note:: Field of Signal Based Network binding is not supported.
   
   .. verify:: Contents of the SOME/IP serialized event message are correct
      :id: VC_SWS_CM_EXT_80067
      
      The contents of the SOME/IP serialized event message are correct as specified in this requirement.
 

.. sw_req:: Content of the signal-based serialized event message
   :id: SWS_CM_EXT_80068
   :status: accepted
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then 
   
   the entries in the signal-based serialized event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.event`_\ ) according to the signal-service-translation serialization rules defined in TPS-ManifestSpecification.

   .. note:: Field of Signal Based Network binding is not supported.
   
   .. verify:: Contents of the signal-based serialized event message are correct
      :id: VC_SWS_CM_EXT_80068
         
      The contents of the signal-based serialized event message are correct as specified in this requirement.


.. sw_req:: Checks for a received SOME/IP serialized event message
   :id: SWS_CM_EXT_80069
   :status: rejected
   :reject_reason: Relates to SWS_CM_80027 which is delegated to SOMEIP
   :tags: DELEGATED
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.someip`_ then 
   
   upon reception of a SOME/IP serialized event message the checks defined in [:need:`SWS_CM_EXT_80027`] shall be conducted.
   
   If any of the above checks fails the received SOME/IP serialized event message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   .. note:: Field of Signal Based Network binding is not supported.
   
   .. verify:: SOME/IP serialized event message is discarded if contents are incorrect
      :id: VC_SWS_CM_EXT_80069
      
      SOME/IP serialized event message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged.
 

.. sw_req:: Checks for a received signal-based event message
   :id: SWS_CM_EXT_80070
   :status: rejected
   :reject_reason: Relates to SWS_CM_80028 which is delegated to SOMEIP
   :tags: DELEGATED
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then 
   
   upon reception of a signal-based event message the checks defined in [:need:`SWS_CM_EXT_80028`] shall be conducted.
   
   If any of the above checks fails the received signal-based event message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   .. verify:: Signal-based event message is discarded if contents are incorrect
      :id: VC_SWS_CM_EXT_80070
      
      Signal-based event message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged. 


.. sw_req:: Silently discarding event messages for unsubscribed events
   :id: SWS_CM_EXT_80072
   :status: rejected
   :reject_reason: Delegated to SOMEIP, because the event message configuration is done by SomeipProvidedEventGroup which belongs to the SOMEIP component.
   :tags: DELEGATED
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   If the event identified according to [:need:`SWS_CM_EXT_10325_1`] does not have an active subscription because the *Subscribe* method (see [:need:`SWS_CM_EXT_00141_1`]) of the specific *Field* class of the *ServiceProxy* class has not been called, or the *Unsubscribe* method (see [:need:`SWS_CM_EXT_00151`]) of the specific *Field* class of the *ServiceProxy* class has been called, or the TTL of the SOME/IP SubscribeEventgroup message (see [:need:`SWS_CM_ARA_EXT_00205`]) has expired, then the received event message shall be silently discarded (i.e., [:need:`STK_CM_80074`], [:need:`STK_CM_80101`], [:need:`SWS_CM_EXT_10327_1`], and [:need:`SWS_CM_EXT_10328_1`] shall *not* be performed).
   
   .. note:: Field of Signal Based Network binding is not supported.

   .. verify:: Event messages for unsubscribed events are silently discarded correctly
      :id: VC_SWS_CM_EXT_80072
      
      Event message is silently discarded when no Subscribe is sent, Unsubscribe is sent, or when the TTL of the SOME/IP SubscribeEventgroup message has expired.
   
