Network binding
===============

The following chapters describe the requirements according to specific network protocol bindings.

Since the selection of a particular network protocol binding is an integrator driven deployment decision, any change in the selection of a particular network protocol binding or changes in the various attributes and parameters of a particular network protocol binding shall be possible without requiring a re-compilation of the involved adaptive applications. The required changes to the involved adaptive application shall be limited to a re-linking (either static or dynamic) of the involved adaptive application.

.. stake_req:: Change of Service Interface Deployment
   :id: STK_CM_10384
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10384_1
   :securityrelevant: False
   
   A change of the service interface deployment shall be possible without re-compiling the involved adaptive applications. -- This means that the following changes in the service interface deployment shall be possible without the need for a re-compilation of the adaptive applications:
   
   - changes to the concrete type of :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>` and the composed :ref:`ServiceMethodDeployment<ARMetaClass_ServiceMethodDeployment>`, :ref:`ServiceFieldDeployment<ARMetaClass_ServiceFieldDeployment>`, and :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>` (e.g., changing a :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` to a :ref:`UserDefinedServiceInterfaceDeployment<ARMetaClass_UserDefinedServiceInterfaceDeployment>`\ )
   - changes to one or more attributes of meta-classes derived from :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>`, :ref:`ServiceMethodDeployment<ARMetaClass_ServiceMethodDeployment>`, :ref:`ServiceFieldDeployment<ARMetaClass_ServiceFieldDeployment>`, and :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>` (e.g., changing the value of :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.separationTime`_\ )
   - backwards-compatible changes to the technology specific service version number of the :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>`.

   (`RS_CM_00315`_)
   
   .. verify:: After change of the Service Interface deployment, the Apps are still functional without a re-compilation
      :id: VC_STK_CM_10384
      
      After change of the Service Interface deployment, including Service Event, Method, and Field deployments, the Apps are still functional without a re-compilation.
   
Note that changes to :ref:`SomeipServiceVersion<ARMetaClass_SomeipServiceVersion>`.\ `SomeipServiceVersion.majorVersion`_ are an exception here, since any change to :ref:`SomeipServiceVersion<ARMetaClass_SomeipServiceVersion>`.\ `SomeipServiceVersion.majorVersion`_ indicates an incompatible change of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` and thus affects the involved adaptive applications mandating a re-compilation of the involved adaptive applications.

.. stake_req:: Change of Service Instance Deployment
   :id: STK_CM_10385
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10385_1
   :securityrelevant: False
   
   A change of the service instance deployment shall be possible without re-compiling the involved adaptive applications. -- This means that the following changes in the service instance deployment shall be possible without the need for a re-compilation of the adaptive applications:
   
   - changes to the concrete type of :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` and/or :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` (e.g., changing a :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` to a :ref:`ProvidedUserDefinedServiceInstance<ARMetaClass_ProvidedUserDefinedServiceInstance>` and a :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` to a :ref:`RequiredUserDefinedServiceInstance<ARMetaClass_RequiredUserDefinedServiceInstance>`\ )
   - changes to one or more attributes of meta-class derived from :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` and/or :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` (e.g., changing the value of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>`.\ `SomeipProvidedEventGroup.multicastThreshold`_ or the :ref:`SomeipSdServerServiceInstanceConfig<ARMetaClass_SomeipSdServerServiceInstanceConfig>`.\ `SomeipSdServerServiceInstanceConfig.serviceOfferTimeToLive`_\ ).
   - backwards-compatible changes to the technology specific service version number of the :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>`.

   (`RS_CM_00315`_)
   
   .. verify:: After change of the Service Instance deployment, the Apps are still functional without a re-compilation
      :id: VC_STK_CM_10385
      
      After change of the Service Instance deployment, the Apps are still functional without a re-compilation.
   
Note that changes to :ref:`SomeipServiceVersion<ARMetaClass_SomeipServiceVersion>`.\ `SomeipServiceVersion.majorVersion`_ are an exception here, since any change to :ref:`SomeipServiceVersion<ARMetaClass_SomeipServiceVersion>`.\ `SomeipServiceVersion.majorVersion`_ indicates an incompatible change of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` and thus affects the involved adaptive applications mandating a re-compilation of the involved adaptive applications.

.. stake_req:: Change of Network Configuration
   :id: STK_CM_10386
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10386_1
   :securityrelevant: False
   
   A change of the network configuration shall be possible without re-compiling the involved adaptive applications. -- This means that the following changes in the network configuration shall be possible without the need for a re-compilation of the adaptive applications:
   
   - changes to one or more attributes of a concrete :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` (e.g., changing the value of the :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.udpPort`_ or the :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.tcpPort`_.

   (`RS_CM_00315`_)
   
   .. verify:: after change of network configuration, the involved adaptive applications work properly without a re-compiling
      :id: VC_STK_CM_10386
      
      Check the applications work properly without a re-compiling after change of tcpPort, udpCollectionBufferSizeThreshold and udpPort of SomeipServiceInstanceToMachineMapping as a safety net for verification.
   
Abstract network protocol bindings for service ports shall be specified inside the service instance manifest to deploy network bindings of service instances.

.. stake_req:: Abstract Network Protocol Binding
   :id: STK_CM_10590
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10590_1
   :securityrelevant: False
   
   The usage of abstract network protocol binding for :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` and :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` shall be supported to deploy network bindings of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s. An abstract network protocol binding shall cover *SOME/IP*, *DDS* and *UserDefined* protocols and is specified inside the service instance manifest. It is used with an *InstanceSpecifier* and shall be specified as followed: 
   
   ``<port context>::<port name>`` , where:
   
   - ``<port context>``  specifies the instantiation context of the port which might be an instantiation path or any other unique identifiable information.
   - ``<port name>``  specifies the port name.

   Note: it is possible to specify multiple technology bindings for a port (Multi-Binding).
   
   (`RS_CM_00200`_, `RS_AP_00137`_)
   
   .. note:: The current implementation does not yet support multi-binding.
   
   .. verify:: Check if it is able to specify abstract network protocol bindings by port context and port name which is specified in the service instance manifest
      :id: VC_STK_CM_10590
      
      - In case ResolveInstanceIDs is called with an instance specifier constructed with the string <port context>/<port name>", it returns the InstanceIdentifiers mapped to the RPortPrototype, after the related service's proxy API has been used at least once.
      - In case ResolveInstanceIDs is called, during the construction of the service's skeleton, with an instance specifier constructed with the string <port context>/<port name>", it returns the InstanceIdentifiers mapped to the PPortPrototype.
   
.. stake_req:: Reception of a malformed message
   :id: STK_CM_10416
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10416_1
   :securityrelevant: False
   
   In case any network binding does receive a message, which it identifies as malformed, the message shall be discarded and the error shall not be propagated to the application.
   
   .. verify:: Received malformed messages are discarded
      :id: VC_STK_CM_10416
      
      Received malformed message are discarded.
   
Note: The incident should also be logged if logging is configured and the corresponding network binding supports it.


.. _nwbinding_3a_someip:

SOME/IP Network binding
-----------------------

SOME/IP supports different kind of bindings:

**SOME/IP Events:**

- uni-cast is one-to-one communication
- multi-cast is one-to-many communication

In case the active subscriptions will reach the multi-cast-threshold the communication paradigm will be switched from uni-cast to multi-cast to gain a better network utilization. Below the multi-cast-threshold *SOME/IP* is maintaining for a subscription a single uni-cast communication.

**SOME/IP Events:**

- many-to-one communication using multiple uni-cast communications

.. stake_req:: SOME/IP Compliance
   :id: STK_CM_10000
   :status: rejected
   :reject_reason: The implementation of the SOME/IP network binding for the SOME/IP Protocol and the SOME/IP Service Discovery Protocol is addressed by requirements mentioned in the protocol.
   :tags: INFO
   :safety_level: QM
   :securityrelevant: False
   
   The SOME/IP network binding shall implement the SOME/IP Protocol and the SOME/IP Service Discovery Protocol defined in `DOC_PRS_2d_SOMEIPProtocol`_ and `DOC_PRS_2d_SOMEIPServiceDiscoveryProtocol`_.
   
   (`RS_CM_00204`_, `RS_CM_00205`_)
    
.. stake_req:: Header Byte order
   :id: STK_CM_10013
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10013
   :securityrelevant: False
   
   All headers shall be encoded in network byte order Big Endian (MostSignificantByteFirst) [RFC 791].
   
   (`RS_CM_00204`_, `RS_SOMEIP_00026`_)
   
   .. verify:: SOME/IP Header is encoded correctly
      :id: VC_STK_CM_10013
      
      SOME/IP Header is encoded in network byte order (most significant byte to least significant byte).
   
   .. note:: This means that Length and Type fields shall be always in network byte order.
   
.. stake_req:: Payload Byte order definition
   :id: STK_CM_10172
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10172_1
   :securityrelevant: False
   
   The byte order of the parameters inside the payload shall be defined by `ApSomeipTransformationProps.byteOrder`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.
   
   (`RS_CM_00204`_, `RS_SOMEIP_00026`_)
   
   .. verify:: Byte order of payload changeable by configuration
      :id: VC_STK_CM_10172
      
      In case ApSomeipTransformationProps.byteOrder is set to mostSignificantByteFirst, the data chunk's most significant byte is located at the lowest memory address.
      In case ApSomeipTransformationProps.byteOrder is set to mostSignificantByteLast, the data chunk's most significant byte is located at the highest memory address.
      In case ApSomeipTransformationProps.byteOrder is set to opaque, the default configuration of the machine is applied.
   
.. stake_req:: Session handling state
   :id: STK_CM_10240
   :status: implemented
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10240
   :securityrelevant: False
   
   If :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.sessionHandling`_ is present and set to value :ref:`SOMEIPTransformerSessionHandlingEnum<ARMetaClass_SOMEIPTransformerSessionHandlingEnum>`.\ `SOMEIPTransformerSessionHandlingEnum.sessionHandlingActive`_, the Session handling shall be Active. If :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.sessionHandling`_ is present and set to value :ref:`SOMEIPTransformerSessionHandlingEnum<ARMetaClass_SOMEIPTransformerSessionHandlingEnum>`.\ `SOMEIPTransformerSessionHandlingEnum.sessionHandlingInactive`_, the Session handling shall be Inactive.
   
   (`RS_CM_00204`_, `RS_SOMEIP_00012`_)
    
   .. verify:: Configure Events and Fields sessionHandling and check session handling flag.
      :id: VC_STK_CM_10240
      
      In case Events and Fields sessionHandling is configured and set to value sessionHandlingActive, the session handling flag is true.
      In case Events and Fields sessionHandling is not configured or if the value is sessionHandlingInactive, the session handling flag is false.
      
      
   

.. _chap_3a_someipServiceDiscovery:

Service Discovery
^^^^^^^^^^^^^^^^^

.. stake_req:: Start of service discovery protocol on Server side
   :id: STK_CM_00201
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_ARA_EXT_00201
   :securityrelevant: False
   
   The registration of a new offered service which is bound to SOME/IP shall trigger the start of the initial wait phase of the SOME/IP service discovery protocol.
   
   (`RS_CM_00204`_, `RS_CM_00101`_, `RS_SOMEIPSD_00024`_, `RS_SOMEIPSD_00013`_)

   .. verify:: The initial wait phase of the SOME/IP service discovery protocol is started when a new offered service is registered
      :id: VC_STK_CM_00201
      
      The initial wait phase of the SOME/IP service discovery protocol is started when a new offered service is registered.
 
   
The different phases of SOME/IP Service Discovery on the Server side are configured in the Manifest in the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` element. The configuration is described in more detail in TPS_ManifestSpecification by

- [TPS_MANI_03012] (Initial Wait Phase),
- [TPS_MANI_03013] (Repetition Wait Phase),
- [TPS_MANI_03014] (Main Phase).

The corresponding timing parameters for these phases are configured via :ref:`InitialSdDelayConfig<ARMetaClass_InitialSdDelayConfig>` and :ref:`RequestResponseDelay<ARMetaClass_RequestResponseDelay>`. The sharing of timers is described in [TPS_MANI_03230].

.. stake_req:: Start of service discovery protocol on Client side
   :id: STK_CM_00209
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_ARA_EXT_00209
   :securityrelevant: False
   
   The search for a new service which is bound to SOME/IP shall trigger the start of the initial wait phase.

   .. verify:: The search for a new service starts a initial wait phase
      :id: VC_STK_CM_00209
      
      The search for a new service starts a initial wait phase.
 
   
(See also [PRS_SOMEIPSD_00395], [PRS_SOMEIPSD_00397], [PRS_SOMEIPSD_00399], [PRS_SOMEIPSD_00416], [PRS_SOMEIPSD_00435], [PRS_SOMEIPSD_00752] and [PRS_SOMEIPSD_00133])

The different phases of SOME/IP Service Discovery on the Client side are configured in the Manifest in the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` element. The configuration is described in more detail in TPS_ManifestSpecification by

- [TPS_MANI_03026] (Initial Wait Phase),
- [TPS_MANI_03027] (Repetition Wait Phase).

The corresponding timing parameters for these phases are configured via :ref:`InitialSdDelayConfig<ARMetaClass_InitialSdDelayConfig>` and :ref:`RequestResponseDelay<ARMetaClass_RequestResponseDelay>`. The sharing of timers is described in [TPS_MANI_03231]. TTL for Find Service Entries is described in [TPS_MANI_03028].

.. stake_req:: SOME/IP FindService message
   :id: STK_CM_00202
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_ARA_EXT_00202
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

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00102`_, `RS_SOMEIPSD_00006`_, `RS_SOMEIPSD_00005`_, `RS_SOMEIPSD_00008`_, `RS_SOMEIPSD_00010`_)
   
   .. note:: The following are not yet supported:
   
      -  Configuration Option


   .. verify:: Contents of the FindService message are correct
      :id: VC_STK_CM_00202
      
      The contents of the FindService message are correct as specified in this requirement.
   
.. stake_req:: Version blacklist
   :id: STK_CM_10202
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10202_1
   :securityrelevant: False
   
   The service connection of a :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` with a certain :ref:`SomeipServiceVersion<ARMetaClass_SomeipServiceVersion>` shall not be considered for service discovery for this instance if this :ref:`SomeipServiceVersion<ARMetaClass_SomeipServiceVersion>` is listed inside a :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>`.\ `RequiredSomeipServiceInstance.blacklistedVersion`_.
   
   (`RS_CM_00701`_)
   
   .. verify:: The handles are not returned from FindService when minor versions of found service are as same as minor versions of blacklist
      :id: VC_STK_CM_10202
      
      The handles are not returned from FindService when minor versions of found service are as same as minor versions of RequiredSomeipServiceInstance.blacklistedVersion.
   
.. stake_req:: SOME/IP OfferService message
   :id: STK_CM_00203
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_ARA_EXT_00203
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

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_, `RS_SOMEIPSD_00006`_, `RS_SOMEIPSD_00005`_, `RS_SOMEIPSD_00010`_, `RS_SOMEIPSD_00013`_, `RS_SOMEIPSD_00025`_)
   
   .. note:: The following are not yet supported:
   
      -  IPv6 Endpoint Option(PRS_SOMEIPSD_00359)
      -  Configuration Option
      -  Use of an ephemeral port if SomeipServiceInstanceToMachineMapping.udpPort is configured to 0
      -  Use of an ephemeral port if SomeipServiceInstanceToMachineMapping.tcpPort is configured to 0


   .. verify:: Contents of the OfferService message are correct
      :id: VC_STK_CM_00203
      
      The contents of the OfferService message are correct as specified in this requirement.
   
.. stake_req:: SOME/IP StopOffer message
   :id: STK_CM_00204
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_ARA_EXT_00204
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

   (`RS_CM_00204`_, `RS_CM_00105`_, `RS_SOMEIPSD_00006`_, `RS_SOMEIPSD_00005`_, `RS_SOMEIPSD_00010`_, `RS_SOMEIPSD_00014`_)
   
   .. note:: The following are not yet supported:
   
      -  IPv6 Endpoint Option(PRS_SOMEIPSD_00359)
      -  Configuration Option


   .. verify:: Contents of the StopOffer message are correct
      :id: VC_STK_CM_00204
      
      The contents of the StopOffer message are correct as specified in this requirement.
   
.. stake_req:: Sending SOME/IP SubscribeEventgroup messages - initial
   :id: STK_CM_10377
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10377
   :securityrelevant: False
   
   The subscription to *at least one* *Event* (\ :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.event`_\ ) of an *Eventgroup* (\ :ref:`SomeipEventGroup<ARMetaClass_SomeipEventGroup>`\ ) by invoking the *Subscribe* method (see [:need:`STK_CM_00141`]) of the specific *Event* class of the *ServiceProxy* class shall cause the sending of a SOME/IP SubscribeEventgroup messages in case there is no active subscription for the particular *Eventgroup* (either because there was no previous subscription to this particular *Eventgroup* or the TTL of every received SubscribeGroupAck message (see [:need:`STK_CM_00206`]) for the particular *Eventgroup* has already expired).
   
   The subscription to *at least one* *Event* of an *Eventgroup* by invoking the *Subscribe* method (see [:need:`STK_CM_00141`]) of the specific *Event* class of the *ServiceProxy* class shall *not* cause the sending of a SOME/IP SubscribeEventgroup messages in case there is an active subscription for the particular *Eventgroup* (because there was some previous subscription to this particular *Eventgroup* and the TTL of at least one received SubscribeGroupAck message (see [:need:`STK_CM_00206`]) for the particular *Eventgroup* has not yet expired).
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00103`_, `RS_SOMEIPSD_00006`_, `RS_SOMEIPSD_00015`_)
   
   .. verify:: Create two Events Ev_1 and Ev_2 using the same EventGroupID.
      :id: VC_STK_CM_10377
      
      - Create two Events Ev_1 and Ev_2 using the same EventGroupID.
      - Set the TTL to infinite
      - First subscribe for Ev_1 and then for Ev_2
      - Check that the SubscribeEventGroup message is sent only once
   
.. stake_req:: Sending SOME/IP SubscribeEventgroup messages - renewal
   :id: STK_CM_10381
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10381
   :securityrelevant: False
   
   If the TTL of an active subscription for a particular *Eventgroup* is about to expire and there is *at least one* active subscription for an *Event* of this *Eventgroup*, a SubscribeEventgroup message shall be sent to refresh the active subscription to the particular *Eventgroup*.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00103`_, `RS_SOMEIPSD_00006`_, `RS_SOMEIPSD_00015`_)
   
   .. verify:: SubscribeEventgroup message is sent for every OfferService message
      :id: VC_STK_CM_10381
      
      SubscribeEventgroup message is sent every time an OfferService message is received even if the TTL of the subscription has already expired
   
.. stake_req:: Content of SOME/IP SubscribeEventgroup message
   :id: STK_CM_00205
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_ARA_EXT_00205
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


   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00103`_, `RS_SOMEIPSD_00006`_, `RS_SOMEIPSD_00005`_, `RS_SOMEIPSD_00015`_)
   
   .. note:: The following are not yet supported:
   
      -  IPv6 Endpoint Option
      -  Use of an ephemeral port if SomeipServiceInstanceToMachineMapping.udpPort is configured to 0
      -  Use of an ephemeral port if SomeipServiceInstanceToMachineMapping.tcpPort is configured to 0
      -  PRS_SOMEIPSD_00810/PRS_SOMEIPSD_00392/PRS_SOMEIPSD_00394/PRS_SOMEIPSD_00846/PRS_SOMEIPSD_00566


   .. verify:: Contents of the SubscribeEventgroup message are correct
      :id: VC_STK_CM_00205

      The contents of the SubscribeEventgroup message are correct as specified in this requirement.
   
.. stake_req:: SOME/IP SubscribeEventgroupAck message
   :id: STK_CM_00206
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_ARA_EXT_00206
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

   (`RS_CM_00204`_, `RS_SOMEIPSD_00015`_, `RS_SOMEIPSD_00006`_, `RS_SOMEIPSD_00002`_, `RS_SOMEIPSD_00003`_, `RS_SOMEIPSD_00005`_)
   
   .. note:: The following are not yet supported:
   
      -  IPv6 Multicast Option
      -  PRS_SOMEIPSD_00810/PRS_SOMEIPSD_00392/PRS_SOMEIPSD_00394/PRS_SOMEIPSD_00846/PRS_SOMEIPSD_00566

   .. verify:: Contents of the SubscribeEventgroupAck message are correct
      :id: VC_STK_CM_00206
      
      The contents of the SubscribeEventgroupAck message are correct are correct as specified in this requirement.
   
.. stake_req:: SOME/IP SubscribeEventgroupNack message
   :id: STK_CM_00208
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_ARA_EXT_00208
   :securityrelevant: False
   
   The entries in the SOME/IP SubscribeEventgroupNack message shall be as follows:
   
   - The entry type shall be set to SubscribeEventgroupNack (see [PRS_SOMEIPSD_00270] for numerical value).
   - ServiceId shall be set to the same value as in the SubscribeEventgroup message that is answered by this SubscribeEventgroupNack message.
   - InstanceId shall be set to the same value as in the SubscribeEventgroup message that is answered by this SubscribeEventgroupNack message.
   - Major Version shall be set to the same value as in the SubscribeEventgroup message that is answered by this SubscribeEventgroupNack message.
   - Eventgroup ID shall be set to the same value as in the SubscribeEventgroup message that is answered by this SubscribeEventgroupNack message.
   - TTL shall be set to the 0x000000 value.

   (`RS_CM_00204`_, `RS_SOMEIPSD_00016`_, `RS_SOMEIPSD_00006`_, `RS_SOMEIPSD_00005`_)
   
   .. note:: The following are not yet supported:
   
      -  PRS_SOMEIPSD_00810/PRS_SOMEIPSD_00392/PRS_SOMEIPSD_00394/PRS_SOMEIPSD_00846/PRS_SOMEIPSD_00566

   .. verify:: Contents of the SubscribeEventgroupNack message are correct
      :id: VC_STK_CM_00208
      
      The contents of the SubscribeEventgroupNack message are correct are correct as specified in this requirement.
   
.. stake_req:: Sending SOME/IP StopSubscribeEventgroup messages
   :id: STK_CM_10378
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00101, SWS_CM_EXT_00106
   :securityrelevant: False
   
   Stopping the subscription of an *Event* (\ :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.event`_\ ) of an *Eventgroup* (\ :ref:`SomeipEventGroup<ARMetaClass_SomeipEventGroup>`\ ) by invoking the *Unsubscribe* method (see [:need:`STK_CM_00151`]) of the specific *Event* class of the *ServiceProxy* class shall *not* cause the sending of a SOME/IP StopSubscribeEventgroup message if there are still active subscriptions for other *Event*\ s of the same *Eventgroup*.
   
   Stopping the subscription of the *last* *Event* of an *Eventgroup* by invoking the *Unsubscribe* method (see [:need:`STK_CM_00151`]) of the specific *Event* class of the *ServiceProxy* class shall cause the sending of a SOME/IP StopSubscribeEventgroup message.
   
   (`RS_CM_00204`_, `RS_CM_00104`_, `RS_SOMEIPSD_00006`_, `RS_SOMEIPSD_00005`_, `RS_SOMEIPSD_00017`_)

   .. verify:: Verified by satisfied requirements.
      :id: VC_STK_CM_10378

      The requirement is verified, if the split requirements are verified.
   
.. stake_req:: Content of SOME/IP StopSubscribeEventgroup message
   :id: STK_CM_00207
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_ARA_EXT_00207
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

   (`RS_CM_00204`_, `RS_CM_00104`_, `RS_SOMEIPSD_00006`_, `RS_SOMEIPSD_00005`_, `RS_SOMEIPSD_00017`_)
   
   .. note:: The following are not yet supported:
   
      -  IPv6 Endpoint Option
      -  PRS_SOMEIPSD_00810/PRS_SOMEIPSD_00392/PRS_SOMEIPSD_00394/PRS_SOMEIPSD_00846/PRS_SOMEIPSD_00566

   .. verify:: Contents of the StopSubscribeEventgroup message are correct
      :id: VC_STK_CM_00207
      
      The contents of the StopSubscribeEventgroup message are correct are correct as specified in this requirement.
   

Accumulation of SOME/IP messages
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. stake_req:: Data accumulation for UDP data transmission
   :id: STK_CM_10387
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10387
   :securityrelevant: False
   
   To allow for the transmission of multiple SOME/IP event, method request and method response messages within a single UDP datagram, data accumulation for UDP data transmission shall be supported.
   
   (`RS_CM_00204`_)
   
   .. verify:: Data accumulation for UDP data transmission
      :id: VC_STK_CM_10387

      Data accumulation for UDP data transmission is supported based on STK_CM_10388, STK_CM_10389 and STK_CM_10390
   
.. stake_req:: Enabling of data accumulation for UDP data transmission
   :id: STK_CM_10388
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10388
   :securityrelevant: False
   
   Data accumulation for UDP data transmission over the `SomeipServiceInstanceToMachineMapping.udpPort`_ and `EthernetCommunicationConnector.unicastNetworkEndpoint`_ defined on the :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` that is referenced by a :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>` shall be enabled if the attribute :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold`_ is set to a value. In this case all event and method messages that are configured for data accumulation shall be aggregated in a buffer until a transmission trigger (see [:need:`STK_CM_10389`] and [:need:`STK_CM_10390`]) arrives and the data transmission starts.
   
   (`RS_CM_00204`_)
   
   .. verify:: Enabling of data accumulation for UDP data transmission
      :id: VC_STK_CM_10388

      All event and method messages that are configured for data accumulation are sent in a single packet when SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold is set to a value and the transmission trigger arrives.
   
.. stake_req:: Configuration of a data accumulation on a ProvidedSomeipServiceInstance for transmission over UDP
   :id: STK_CM_10389
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10389
   :securityrelevant: False
   
   For a :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` all `SomeipMethodProps.method`_ responses and `SomeipEventProps.event`_\ s for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.never`_ shall be aggregated in a buffer until a trigger arrives that starts the data transmission.
   
   The following trigger options shall be supported:
   
   - a SOME/IP message needs to be transmitted for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.always`_.
   - the `SomeipCollectionProps.udpCollectionBufferTimeout`_ is reached for one of the SOME/IP message already aggregated in the buffer.
   - the buffer size defined by the attribute `SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold`_ is reached.
   - adding the `SomeipMethodProps.method`_ response or `SomeipEventProps.event`_ to the buffer would lead to a message larger than the maximum possible size (e.g. MTU size). In this case the actual buffer shall be triggered before handling the new event or method response.

   (`RS_CM_00204`_)
   
   .. verify:: Data accumulation on a ProvidedSomeipServiceInstance
      :id: VC_STK_CM_10389

      Contents of the buffer for a ProvidedSomeipServiceInstance is sent based on the triggers mentioned in this requirement.
   
.. stake_req:: Configuration of a data accumulation on a RequiredSomeipServiceInstance for transmission over UDP
   :id: STK_CM_10390
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10390
   :securityrelevant: False
   
   For a :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` all `SomeipMethodProps.method`_ requests for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.never`_ shall be aggregated in a buffer until a trigger arrives that starts the data transmission.
   
   The following trigger options shall be supported:
   
   - a SOME/IP message needs to be transmitted for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.always`_.
   - the `SomeipCollectionProps.udpCollectionBufferTimeout`_ is reached for one of the SOME/IP message already aggregated in the buffer.
   - the buffer size defined by the attribute `SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold`_ is reached.
   - adding the `SomeipMethodProps.method`_ request or `SomeipEventProps.event`_ to the buffer would lead to a message larger than the maximum possible size (e.g. MTU size). In this case the actual buffer shall be triggered before handling the new event or method response.

   (`RS_CM_00204`_)
   
   .. verify:: Data accumulation on a RequiredSomeipServiceInstance
      :id: VC_STK_CM_10390

      Contents of the buffer for a RequiredSomeipServiceInstance is sent based on the triggers mentioned in this requirement.
   
In the following sections the term "sending of a SOME/IP message shall be requested" will be used to describe the fact that the sending of the message is requested but may be deferred due to data accumulation for UDP data transmission according to [:need:`STK_CM_10388`], [:need:`STK_CM_10389`], and [:need:`STK_CM_10390`].


.. _chap_3a_someiprxexecutioncontext:

Execution context of message reception actions
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

In the following sections the term "upon reception" will be used to describe the fact that certain actions (e.g, the deserialization of the payload according to [:need:`STK_CM_10294`]) will be performed at a point in time between the actual reception of a message and the call of the corresponding API (e.g., the *GetNewSamples* (see [:need:`STK_CM_00701`]) method of the respective *Event* class). This specification deliberately does not explicitly state whether these actions will be performed in the context of message reception, in the context of the API call, or in a completely separate execution context to leave room for potential optimizations of a concrete ara::com implementation.

The only restriction imposed here refers to the execution context of the *EventReceiveHandler* (see [:need:`STK_CM_00309`]). -- Executing the *EventReceiveHandler* in the context of the *GetNewSamples* (see [:need:`STK_CM_00701`]) method is not allowed, since according to [:need:`STK_CM_00181`] the *EventReceiveHandler*\ shall use the *GetNewSamples* method to access the retrieved event data.

.. stake_req:: Selecting elements of the ServiceInterface for SecOC transmission
   :id: STK_CM_11270
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   It is possible to define which elements of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` of the particular :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` shall be secured by SecOC. The selection of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` elements is done by the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>`\ that is aggregated by :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>`.
   
   The following configuration in the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` is applicable:
   
   - **Methods**
     
     The roles `ServiceInterfaceElementSecureComConfig.methodCall`_ and `ServiceInterfaceElementSecureComConfig.methodReturn`_ identify the *method(s)* that shall be protected by SecOC with the configuration settings that are available in the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` element.
   - **Events**
     
     The role `ServiceInterfaceElementSecureComConfig.event`_ identifies the *event(s)* that shall be protected by SecOC with the configuration settings that are available in the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` element.
   - **Fields**
     
     The roles `ServiceInterfaceElementSecureComConfig.fieldNotifier`_, `ServiceInterfaceElementSecureComConfig.getterCall`_, `ServiceInterfaceElementSecureComConfig.getterReturn`_, `ServiceInterfaceElementSecureComConfig.setterCall`_ and `ServiceInterfaceElementSecureComConfig.setterReturn`_ identify the *field* content that shall be protected by SecOC with the configuration settings that are available in the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` element.

   (`RS_SEC_04001`_, `RS_SEC_04003`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11270
      
      <Verification criteria text>
   

.. _chap_3a_someipevents:

Handling Events
^^^^^^^^^^^^^^^

.. stake_req:: Conditions for sending of a SOME/IP event message
   :id: STK_CM_10287
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00103, SWS_CM_EXT_00104
   :securityrelevant: False
   
   The sending of a SOME/IP event message shall be requested by invoking the *Send* method of the respective *Event* class (see [:need:`STK_CM_00162`] and [:need:`STK_CM_90437`]) if there is at least one active subscriber and the offer of the service containing the event has not been stopped (either because the TTL contained in the SOME/IP OfferService message (see [:need:`STK_CM_00203`]) has expired or because the *StopOfferService* method (see [:need:`STK_CM_00111`]) of the *ServiceSkeleton* class has been called). An active subscriber is an adaptive application that has invoked the *Subscribe* method of the respective *Event* class (see [:need:`STK_CM_00141`]) and has not canceled the subscription by invoking the *Unsubscribe* method of the respective *Event* class (see [:need:`STK_CM_00151`]) and where the subscription has not yet expired since the TTL contained in the SOME/IP SubscribeEventgroup message (see [:need:`STK_CM_00205`]) has been exceeded.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00005`_, `RS_SOMEIP_00017`_)

   .. verify:: Verified by satisfied requirements.
      :id: VC_STK_CM_10287

      The requirement is verified, if the split requirements are verified.
   
.. stake_req:: Transport protocol for sending of a SOME/IP event message
   :id: STK_CM_10288
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10288
   :securityrelevant: False
   
   The SOME/IP event message shall be transmitted using UDP if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]). The SOME/IP event message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.transportProtocol`_ in the Manifest if this threshold has not been reached (see [PRS_SOMEIPSD_00802]).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00010`_)
   
   .. verify:: Transport protocol used for sending SOME/IP event messages are correct
      :id: VC_STK_CM_10288

      The transport protocol used for sending a SOME/IP event message is either UDP if the multicastThreshold of SomeipProvidedEventGroup has been reached or if not, the transport protocol defined by the attribute SomeipServiceInterfaceDeployment.eventDeployment.transportProtocol.
   
.. stake_req:: Source of a SOME/IP event message
   :id: STK_CM_10289
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10289
   :securityrelevant: False
   
   The SOME/IP event message shall use the unicast IP address and port taken from the IPv4/v6 Endpoint Option (see [PRS_SOMEIPSD_00304]) of the SOME/IP OfferService message ([:need:`STK_CM_00203`]) as source address and source port for the transmission.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00042`_)
   
   .. note:: The following are not yet supported:
   
      -  IPv6 Endpoint Option

   
   .. verify:: Source address and port for the transmission of a SOME/IP event message are correct
      :id: VC_STK_CM_10289

      The source address and port used for the transmission of a SOME/IP event message are correct as specified in this requirement.
   
.. stake_req:: Destination of a SOME/IP event message
   :id: STK_CM_10290
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10290
   :securityrelevant: False
   
   The SOME/IP event message shall use the multicast IP address and the port taken from the IPv4/v6 Multicast Option (see [PRS_SOMEIPSD_00322]) of the SOME/IP SubscribeEventgroupAck message (see [:need:`STK_CM_00206`]) as destination address and destination port for the transmission if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]). The SOME/IP event message shall use the unicast IP address and the port taken from the IPv4/v6 Endpoint Option (see [PRS_SOMEIPSD_00304]) of the SOME/IP SubscribeEventgroup message ([:need:`STK_CM_00205`]) as destination address and destination port for the transmission if this threshold has not been reached (see [PRS_SOMEIPSD_00134]). In case multiple Endpoint Options have been contained in the SOME/IP SubscribeEventgroup message, the one matching the selected transport protocol (see [:need:`STK_CM_10289`]) shall be used.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00042`_)
   
   .. note:: The following are not yet supported:
   
      - Sending SOME/IP event message to an IPv6 endpoint
      - Sending SOME/IP event message to an IPv6 multicast endpoint

   
   .. verify:: Destination address and port for the transmission of a SOME/IP event message are correct
      :id: VC_STK_CM_10290

      The destination address and port used for the transmission of a SOME/IP event message are correct as specified in this requirement.
   
.. stake_req:: Content of the SOME/IP event message
   :id: STK_CM_10291
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10291_1
   :securityrelevant: False
   
   The entries in the SOME/IP event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) is unused for event messages (according to [PRS_SOMEIP_00702]) and thus shall be set to 0x0000.
   - In case of inactive Session Handling, see [:need:`STK_CM_10240`], the Session ID (see [PRS_SOMEIP_00703]) is unused for event messages and thus shall be set to 0x0000 (see [PRS_SOMEIP_00932]) and [PRS_SOMEIP_00925]). In case of active Session Handling, see [:need:`STK_CM_10240`], the Session ID is used for event messages and thus shall be incremented (with proper wrap around) upon every transmission of an event message (see [PRS_SOMEIP_00933], [PRS_SOMEIP_00934], [PRS_SOMEIP_00521], and [PRS_SOMEIP_00925]).

     The information whether the Session Handling is activated or deactivated for an event can be derived from the `ApSomeipTransformationProps.sessionHandling`_ attribute contained in the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` that is referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` that in turn points to the event.
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *NOTIFICATION* (0x02).
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for event messages and thus (according to [PRS_SOMEIP_00925]) shall be set to *E_OK* (0x00).
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.event`_\ ) according to the SOME/IP serialization rules.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_)
      
   .. verify:: Contents of the SOME/IP event message are correct
      :id: VC_STK_CM_10291

      The contents of the SOME/IP event message are correct as specified in this requirement.
   
The serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.

.. stake_req:: Checks for a received SOME/IP event message
   :id: STK_CM_10292
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10292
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
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00019`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00008`_, `RS_SOMEIP_00014`_)

   .. note:: This status can be changed to "implemented" after the [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191] is changed to "implemented"

   .. verify:: SOME/IP event message is discarded if contents are incorrect
      :id: VC_STK_CM_10292
   
      SOME/IP event message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged.    
   
.. stake_req:: Identifying the right event
   :id: STK_CM_10293
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10293_1
   :securityrelevant: False
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Event ID (see [PRS_SOMEIP_00040]) and the `SomeipEventDeployment.eventId`_ attribute of the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right event shall be identified.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00022`_)
   
   .. verify:: Event's data published is the same as the received data.
      :id: VC_STK_CM_10293
      
      In case of establishing communication between the service publisher (which publishes an Event) and the subscriber, the Event's data received by the subscriber matches the data transmitted by the publisher, for a given EventID and ServiceID.
   
.. stake_req:: Silently discarding SOME/IP event messages for unsubscribed events
   :id: STK_CM_10379
   :status: implemented
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00099, SWS_CM_EXT_00101, SWS_CM_EXT_00102
   :securityrelevant: False
   
   If the event identified according to [:need:`STK_CM_10293`] does not have an active subscription because the *Subscribe* method (see [:need:`STK_CM_00141`]) of the specific *Event* class of the *ServiceProxy* class has not been called, or the *Unsubscribe* method (see [:need:`STK_CM_00151`]) of the specific *Event* class of the *ServiceProxy* class has been called, or the TTL of the SOME/IP SubscribeEventgroup message (see [:need:`STK_CM_00205`]) has expired, the received SOME/IP event message shall be silently discarded (i.e., [:need:`STK_CM_10294`], [:need:`STK_CM_10295`], and [:need:`STK_CM_10296`] shall *not* be performed).
   
   (`RS_CM_00204`_, `RS_CM_00203`_, `RS_SOMEIP_00004`_)
   
   .. verify:: Verified by satisfied requirements.
      :id: VC_STK_CM_10379

      The requirement is verified, if the split requirements are verified.
   
.. stake_req:: Invoke receive handler
   :id: STK_CM_10296
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10296_1
   :securityrelevant: False
   
   In case a receive handler was registered using the *SetReceiveHandler* method (see [:need:`STK_CM_00181`]) of the respective *Event* class for the event determined according to [:need:`STK_CM_10293`] this registered receive handler shall be invoked.
   
   (`RS_CM_00204`_, `RS_CM_00203`_, `RS_SOMEIP_00004`_)
   
   .. verify:: Register a receive handler and check that it is invoked.
      :id: VC_STK_CM_10296
      
      In case a ReceiveHandler was registered for a Proxy Event, receiving a new event leads to the invocation of the ReceiveHandler.
   
.. stake_req:: Deserializing the payload
   :id: STK_CM_10294
   :status: verified
   :satisfied_by: SWS_CM_EXT_10294_1
   :safety_level: QM
   :securityrelevant: False
   
   Based on the event determined according to [:need:`STK_CM_10293`] the Payload of the SOME/IP event message (i.e., the serialized :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.event`_\ ) shall be deserialized according to the SOME/IP serialization rules.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00028`_)

   .. verify:: Payload shall be deserialized according to the SOME/IP serialization rules
      :id: VC_STK_CM_10294
      
      Payload shall be deserialized according to the SOME/IP serialization rules
   
The serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.

.. stake_req:: Providing the received event data
   :id: STK_CM_10295
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10295_1
   :securityrelevant: False
   
   The deserialized payload containing the event data shall be provided via the *GetNewSamples* (see [:need:`STK_CM_00701`]) method of the respective *Event* class for the event determined according to [:need:`STK_CM_10293`].
   
   (`RS_CM_00204`_, `RS_CM_00202`_, `RS_SOMEIP_00004`_)
   
   .. verify:: The Event's data sent and received is the same.
      :id: VC_STK_CM_10295
      
      In case *GetNewSamples* is called, the Event's data that is received at the subscriber’s end, is the same as the data transmitted by the publisher.
   
.. stake_req:: Failures in sending a SOME/IP event message
   :id: STK_CM_10360
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10360
   :securityrelevant: False
   
   If the sending of the *SOME/IP* event message fails locally (due to a network error which is notified to the *ara::com* implementation), the *ara::com* implementation shall return an error indicating "network binding failure" in the Result of the *Send()* method of the respective Event class (see [:need:`STK_CM_00162`] and [:need:`STK_CM_90437`]).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00005`_, `RS_CM_00004`_)
   
   .. verify:: Error is returned in case of local failure.
      :id: VC_STK_CM_10360
      
      *Send()* returns a *ComErrc::kCommunicationStackError* in case the sending of the event message fails locally.

.. _chap_3a_someiptriggers:

Handling Triggers
^^^^^^^^^^^^^^^^^

.. stake_req:: Conditions for sending of a SOME/IP trigger
   :id: STK_CM_10511
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The sending of a SOME/IP trigger shall be requested by invoking the *Send* method of the respective *Trigger* class (see [:need:`STK_CM_00721`]) if there is at least one active subscriber and the offer of the service containing the trigger has not been stopped (either because the TTL contained in the SOME/IP OfferService message (see [:need:`STK_CM_00203`]) has expired or because the *StopOfferService* method (see [:need:`STK_CM_00111`]) of the *ServiceSkeleton* class has been called). An active subscriber is an adaptive application that has invoked the *Subscribe* method of the respective *Trigger* class (see [:need:`STK_CM_00723`]) and has not canceled the subscription by invoking the *Unsubscribe* method of the respective *Trigger* class (see [:need:`STK_CM_00810`]) and where the subscription has not yet expired since the TTL contained in the SOME/IP SubscribeEventgroup message (see [:need:`STK_CM_00205`]) has been exceeded.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00005`_, `RS_SOMEIP_00017`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10511
      
      <Verification criteria text>
   
Please note that in the Manifest configuration the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.eventDeployment`_ is used to configure triggers in the same way as events. The only difference is that in case of a trigger the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>` will reference the :ref:`Trigger<ARMetaClass_Trigger>` in the role `ServiceEventDeployment.trigger`_. Therefore the following specification items described in chapter :ref:`Handling Events<chap_3a_someipevents>` are also valid for :ref:`Trigger<ARMetaClass_Trigger>`\ s since a trigger defines a special kind of an event.

- [:need:`STK_CM_10288`]
- [:need:`STK_CM_10289`]
- [:need:`STK_CM_10290`]

.. stake_req:: Content of the SOME/IP trigger
   :id: STK_CM_10512
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The entries in the SOME/IP trigger shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to 8
   - The Client ID (see [PRS_SOMEIP_00702]) is unused for triggers (according to [PRS_SOMEIP_00702]) and thus shall be set to 0x0000.
   - In case of inactive Session Handling, see [:need:`STK_CM_10240`], the Session ID (see [PRS_SOMEIP_00703]) is unused for triggers and thus shall be set to 0x0000 (see [PRS_SOMEIP_00932]) and [PRS_SOMEIP_00925]).

     In case of active Session Handling, see [:need:`STK_CM_10240`], the Session ID is used for triggers and thus shall be incremented (with proper wrap around) upon every transmission of an trigger (see [PRS_SOMEIP_00933], [PRS_SOMEIP_00934], [PRS_SOMEIP_00521], and [PRS_SOMEIP_00925]).

     The information whether the Session Handling is activated or deactivated for a trigger can be derived from the `ApSomeipTransformationProps.sessionHandling`_ attribute contained in the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` that is referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` that in turn points to the trigger.
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *NOTIFICATION* (0x02).
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for triggers and thus (according to [PRS_SOMEIP_00925]) shall be set to *E_OK* (0x00).

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10512
      
      <Verification criteria text>
   
.. stake_req:: Checks for a received SOME/IP trigger
   :id: STK_CM_10513
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Upon reception of a SOME/IP trigger the following checks shall be conducted:
   
   - Verify that the Protocol Version (see [PRS_SOMEIP_00052]) is set to 0x01.
   - Use the Length (see [PRS_SOMEIP_00042]) being equal to 8 in combination with the Message type (see [PRS_SOMEIP_00055]) being set to *NOTIFICATION* to determine that the received SOME/IP message is actually a trigger.
   - Use the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element in the Manifest to determine the right :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   - Verify that the Event ID (see [PRS_SOMEIP_00040]) matches the `SomeipEventDeployment.eventId`_ attribute of one of the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.
   - Verify that the Client ID (see [PRS_SOMEIP_00702]) is set to 0x0000.
   - Verify that the Interface Version (see [PRS_SOMEIP_00053]) matches :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - Verify that the Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is set to *E_OK* (0x00).

   If any of the above checks fails the received SOME/IP trigger shall be discarded and and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00019`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00008`_, `RS_SOMEIP_00014`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10513
      
      <Verification criteria text>
   
.. stake_req:: Identifying the right trigger
   :id: STK_CM_10514
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Event ID (see [PRS_SOMEIP_00040]) and the `SomeipEventDeployment.eventId`_ attribute of the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right trigger shall be identified.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00022`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10514
      
      <Verification criteria text>
   
.. stake_req:: Silently discarding SOME/IP triggers for unsubscribed triggers
   :id: STK_CM_10515
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If the trigger identified according to [:need:`STK_CM_10514`] does not have an active subscription because the *Subscribe* method (see [:need:`STK_CM_00723`]) of the specific *Trigger* class of the *ServiceProxy* class has not been called, or the *Unsubscribe* method (see [:need:`STK_CM_00810`]) of the specific *Trigger* class of the *ServiceProxy* class has been called, or the TTL of the SOME/IP SubscribeTriggergroup message (see [:need:`STK_CM_00205`]) has expired, the received SOME/IP trigger shall be silently discarded (i.e., [:need:`STK_CM_00226`], and [:need:`STK_CM_00249`] shall *not* be performed).
   
   (`RS_CM_00204`_, `RS_CM_00203`_, `RS_SOMEIP_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10515
      
      <Verification criteria text>
   
.. stake_req:: Invoke receive handler
   :id: STK_CM_10516
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   In case a receive handler was registered using the *SetReceiveHandler* method (see [:need:`STK_CM_00249`]) of the respective *Trigger* class for the trigger determined according to [:need:`STK_CM_10514`] this registered receive handler shall be invoked.
   
   (`RS_CM_00204`_, `RS_CM_00203`_, `RS_SOMEIP_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10516
      
      <Verification criteria text>
   
.. stake_req:: Failures in sending a SOME/IP trigger
   :id: STK_CM_10517
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If the sending of the *SOME/IP* trigger fails locally (due to a network error which is notified to the *ara::com* implementation), the *ara::com* implementation shall return an error indicating "network binding failure" in the Result of the *Send()* method of the respective Trigger class (see [:need:`STK_CM_00721`]).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00005`_, `RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10517
      
      <Verification criteria text>
   

.. _chap_3a_someipmethods:

Handling Method Calls
^^^^^^^^^^^^^^^^^^^^^

.. stake_req:: Conditions for sending of a SOME/IP request message
   :id: STK_CM_10297
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10297_1
   :securityrelevant: False
   
   The sending of a SOME/IP request message shall be requested by invoking the function call operator (\ *operator()*\ ) of the respective *Method* class (see [:need:`STK_CM_00196`]) if the providing service instance has not stopped offering the service (either because the TTL contained in the SOME/IP OfferService message (see [:need:`STK_CM_00203`]) has expired or because the *StopOfferService* method (see [:need:`STK_CM_00111`]) of the *ServiceSkeleton* class has been called).
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00006`_, `RS_SOMEIP_00007`_)
   
   .. verify:: SOME/IP request message are sent correctly
      :id: VC_STK_CM_10297

      SOME/IP request message is sent if the providing service instance has not stopped offering the service or if the TTL contained in SOME/IP OfferService message of the service instance has not yet expired.
   
.. stake_req:: Failures in sending of a SOME/IP request message
   :id: STK_CM_10441
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10441
   :securityrelevant: False
   
   If the sending of the SOME/IP request message fails locally (in a way which is notified to the *ara::com* implementation), the *ara::com* implementation shall make the *Future* returned by the function call operator (\ *operator()*\ ) of the respective *Method* class (see [:need:`STK_CM_00196`]) ready according to [:need:`STK_CM_10440`].
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00006`_, `RS_SOMEIP_00007`_)
   
   .. verify:: If the sending of the SOME/IP request message fails with operator(), return value of Future will be returned with STK_CM_10440 conformance.
      :id: VC_STK_CM_10441
      
      If the sending of the SOME/IP request message fails with operator(), return value of Future will be returned with STK_CM_10440 conformance.
   
.. stake_req:: Transport protocol for sending of a SOME/IP request message
   :id: STK_CM_10298
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10298_1
   :securityrelevant: False
   
   The SOME/IP request message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.methodDeployment`_.\ `SomeipMethodDeployment.transportProtocol`_ in the Manifest.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00006`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00010`_)
   
   .. note:: The required behavior is performed in BT_Methods, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Transport protocol for sending of SOME/IP request message is correct
      :id: VC_STK_CM_10298
      
      SOME/IP request message is sent using the transport protocol defined by SomeipServiceInterfaceDeployment.methodDeployment.transportProtocol. 
   
.. stake_req:: Source of a SOME/IP request message
   :id: STK_CM_10299
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10299
   :securityrelevant: False
   
   The SOME/IP request message shall use the unicast IP address defined in the Manifest by the :ref:`Ipv4Configuration<ARMetaClass_Ipv4Configuration>`/:ref:`Ipv6Configuration<ARMetaClass_Ipv6Configuration>` attribute of the :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>` that is referenced (in role `EthernetCommunicationConnector.unicastNetworkEndpoint`_\ ) by the :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` of a :ref:`Machine<ARMetaClass_Machine>` which in turn is mapped to the :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` by means of a :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>` as source address for the transmission. The port number configured via `SomeipServiceInstanceToMachineMapping.udpPort`_ shall be used to derive the source port for the transmission in case the selected transport protocol (see [:need:`STK_CM_10298`]) is UDP. If this port number is configured to 0, an *ephemeral* port shall be used. If the port number is configured to a value different from 0 exactly that port shall be used. The port number configured via `SomeipServiceInstanceToMachineMapping.tcpPort`_ shall be used to derive the source port for the transmission in case the selected transport protocol (see [:need:`STK_CM_10298`]) is TCP. If this port number is configured to 0, an *ephemeral* port shall be used. If the port number is configured to a value different from 0 exactly that port shall be used.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00010`_)
   
   .. note:: The following are not yet supported:
      
      -  Sending SOME/IP request message via IPv6
      -  Sending SOME/IP request message using an ephemeral port if port number of the selected transport protocol is configured to 0

   .. verify:: Source address and port of SOME/IP request message is correct
      :id: VC_STK_CM_10299
      
      The source address and port of SOME/IP request message is correct as specified in this requirement.
   
.. stake_req:: Destination of a SOME/IP request message
   :id: STK_CM_10300
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10300
   :securityrelevant: False
   
   The SOME/IP request message shall use the unicast IP address and port taken from the IPv4/v6 Endpoint Option (see [PRS_SOMEIPSD_00304]) of the SOME/IP OfferService message ([:need:`STK_CM_00203`]) as destination address and destination port for the transmission. In case multiple Endpoint Options have been contained in the SOME/IP OfferService message, the one matching the selected transport protocol (see [:need:`STK_CM_10298`]) shall be used.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00006`_, `RS_SOMEIP_00007`_)
   
   .. note:: The following is not yet supported:
      
      -  Sending SOME/IP request message to IPv6 endpoint


   .. verify:: Destination address and port of SOME/IP request message is correct
      :id: VC_STK_CM_10300
      
      The destination address and port of SOME/IP request message is correct as specified in this requirement.
   
.. stake_req:: Content of the SOME/IP request message
   :id: STK_CM_10301
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10301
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

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00006`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00012`_, `RS_SOMEIP_00021`_, `RS_SOMEIP_00025`_, `RS_SOMEIP_00041`_)
   
   .. note:: PRS_SOMEIP_00058 and PRS_SOMEIP_00191 are not yet implemented. The required behavior is performed in BT_Methods, but to satisfy VC it is needed to check the packet. 
   
   .. verify:: Contents of the SOME/IP request message are correct
      :id: VC_STK_CM_10301
      
      The contents of the SOME/IP request message are correct as specified in this requirement.
   
The SOME/IP serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.

.. stake_req:: Checks for a received SOME/IP request message
   :id: STK_CM_10302
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10302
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
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00006`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00019`_, `RS_SOMEIP_00021`_, `RS_SOMEIP_00008`_, `RS_SOMEIP_00014`_)

   .. note:: This status can be changed to "implemented" after the [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191] is changed to "implemented"

   .. verify:: SOME/IP request message is discarded if contents are incorrect
      :id: VC_STK_CM_10302
      
      SOME/IP request message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged. 
   
.. stake_req:: Identifying the right method
   :id: STK_CM_10303
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10303_1
   :securityrelevant: False
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Method ID (see [PRS_SOMEIP_00038]) and the `SomeipMethodDeployment.methodId`_ attribute of the :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right method shall be identified.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00006`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00021`_)
   
   .. note:: The required behavior is performed in BT_Methods, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Check (by executing the communication between the service publisher and the subscriber) if the subscription message contains the same ServiceID and MethodID as the one configured for this SomeIpServiceInterfaceDeployment and SomeIpMethodDeployment
      :id: VC_STK_CM_10303
      
      Check (by executing the communication between the service publisher and the subscriber) if the subscription message contains the same ServiceID and MethodID as the one configured for this SomeIpServiceInterfaceDeployment and SomeIpMethodDeployment
   
.. stake_req:: Deserializing the payload
   :id: STK_CM_10304
   :status: verified
   :satisfied_by: SWS_CM_EXT_10304_1
   :safety_level: QM 
   :securityrelevant: False
   
   Based on the method determined according to [:need:`STK_CM_10303`] the Payload of the SOME/IP request message shall be deserialized according to the SOME/IP serialization rules.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00006`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00028`_)
   
   .. verify:: Payload shall be deserialized according to the SOME/IP serialization rules
      :id: VC_STK_CM_10304
      
      Payload shall be deserialized according to the SOME/IP serialization rules
   
The SOME/IP serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.

.. stake_req:: Invoke the method - event driven
   :id: STK_CM_10306
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10306_1
   :securityrelevant: False
   
   In case a *MethodCallProcessingMode* of either *kEvent* or *kEventSingleThread* has been passed to the constructor of the *ServiceSkeleton* (see [:need:`STK_CM_00130`]), the deserialized payload containing the method data (i.e., method ID and input arguments) shall be used to invoke the service method (see [:need:`STK_CM_00191`]) identified according to [:need:`STK_CM_10303`] of the *ServiceSkeleton* class as a consequence to the reception of the SOME/IP request message.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00006`_, `RS_SOMEIP_00007`_)
   
   .. verify:: Communication is possible with the constructor of ServiceSkeleton that specifies either kEvent or kEventSingleThread of MethodCallProcessingMode
      :id: VC_STK_CM_10306
      
      - Communication is possible with the constructor of ServiceSkeleton that specifies either kEvent or kEventSingleThread of MethodCallProcessingMode. Method implementation from skeleton will be called asynchronously upon receiving a call from a proxy.
      - In case of kEvent the behaviour of method calls will be concurrent.
      - In case of kEventSingleThread the method calls will be sequential.
   
.. stake_req:: Invoke the method - polling
   :id: STK_CM_10307
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10307_1
   :securityrelevant: False
   
   In case a *MethodCallProcessingMode* of *kPoll* has been passed to the constructor of the *ServiceSkeleton* (see [:need:`STK_CM_00130`]), the deserialized payload containing the method data (i.e., method ID and input arguments) shall be used to invoke the service method (see [:need:`STK_CM_00191`]) identified according to [:need:`STK_CM_10303`] of the *ServiceSkeleton* class upon a call to the *ProcessNextMethodCall* method (see [:need:`STK_CM_00199`]) of the *ServiceSkeleton* class.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00006`_, `RS_SOMEIP_00007`_)
   
   .. verify:: Communication is possible with the constructor of ServiceSkeleton that specifies kPoll of MethodCallProcessingMode
      :id: VC_STK_CM_10307
      
      Communication is possible with the constructor of ServiceSkeleton that specifies kPoll of MethodCallProcessingMode. Method implementation from skeleton will be called when using ProcessNextMethodCall() if there was a receiving call from a proxy.
   
.. stake_req:: Dealing with unmodelled ApApplicationErrors
   :id: STK_CM_10447
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10447_1
   :securityrelevant: False
   
   If the service method (see [:need:`STK_CM_00191`]) returns an :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` different from the modeled ones (i.e., different from the ones referenced by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` in role `ClientServerOperation.possibleApError`_ or in role `ClientServerOperation.possibleApErrorSet`_.\ `ApApplicationErrorSet.apApplicationError`_\ ),treating this as a violation according to [SWS_CORE_00003]. No message shall be sent back to the client.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_)
   
   .. verify:: In case of Unmodelled ApplicationError, do not send the message back to the client.
      :id: VC_STK_CM_10447
      
      - In case of Unmodelled ApplicationError, do not send the message back to the client.
      - In case of Unmodelled ApplicationError, make a violation according to [SWS_CORE_00003].
   
.. stake_req:: Conditions for sending of a SOME/IP response message
   :id: STK_CM_10308
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10308_1, SWS_CM_EXT_10308_2
   :securityrelevant: False
   
   The sending of a SOME/IP response message shall be requested upon availability of a result of the *ara::core::Future*, which either contains a valid value or an *ara::core::ErrorCode* matching one of the possible :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s referenced by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` in the role `ClientServerOperation.possibleApError`_ or in role `ClientServerOperation.possibleApErrorSet`_.\ `ApApplicationErrorSet.apApplicationError`_ of the service method (see [:need:`STK_CM_10306`] and [:need:`STK_CM_10307`]) in case the Message Type of the corresponding SOME/IP request message was set to *REQUEST* (0x00).
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_)
   
   .. verify:: Communication with ApApplicationError of ClientServerOperation included in SOME/IP response message
      :id: VC_STK_CM_10308

      Communication with ApApplicationError of ClientServerOperation included in SOME/IP response message
   
.. stake_req:: Transport protocol for sending of a SOME/IP response message
   :id: STK_CM_10309
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10309_1
   :securityrelevant: False
   
   The SOME/IP response message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.methodDeployment`_.\ `SomeipMethodDeployment.transportProtocol`_ in the Manifest.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00010`_)
   
   .. note:: The required behavior is performed in BT_Methods, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Transport protocol used for sending SOME/IP response message is correct
      :id: VC_STK_CM_10309

      SOME/IP response message is sent using the transport protocol defined by SomeipServiceInterfaceDeployment.methodDeployment.transportProtocol.
   
.. stake_req:: Source of a SOME/IP response message
   :id: STK_CM_10310
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10310
   :securityrelevant: False
   
   The SOME/IP response message shall use the unicast IP address defined in the Manifest by the :ref:`Ipv4Configuration<ARMetaClass_Ipv4Configuration>`/:ref:`Ipv6Configuration<ARMetaClass_Ipv6Configuration>` attribute of the :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>` that is referenced (in role `EthernetCommunicationConnector.unicastNetworkEndpoint`_\ ) by the :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` of a :ref:`Machine<ARMetaClass_Machine>` which in turn is mapped to the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` by means of a :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>` as source address for the transmission. The port number configured via `SomeipServiceInstanceToMachineMapping.udpPort`_ shall be used to derive the source port for the transmission in case the selected transport protocol (see [:need:`STK_CM_10309`]) is UDP. If this port number is configured to 0, an *ephemeral* port shall be used. If the port number is configured to a value different from 0 exactly that port shall be used. The port number configured via `SomeipServiceInstanceToMachineMapping.tcpPort`_ shall be used to derive the source port for the transmission in case the selected transport protocol (see [:need:`STK_CM_10309`]) is TCP. If this port number is configured to 0, an *ephemeral* port shall be used. If the port number is configured to a value different from 0 exactly that port shall be used.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00010`_)
   
   .. note:: The following are not yet supported:

      - Sending SOME/IP response message via IPv6 
      - Sending SOME/IP response message using an ephemeral port if port number of the selected transport protocol is configured to 0


   .. verify:: Source address and port of SOME/IP response message is correct
      :id: VC_STK_CM_10310

      The source address and port of SOME/IP response message is correct as specified in this requirement.
   
.. stake_req:: Destination of a SOME/IP response message
   :id: STK_CM_10311
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10311_1
   :securityrelevant: False
   
   The SOME/IP response message shall use the unicast source IP address and the source port of the corresponding received SOME/IP request message (see [:need:`STK_CM_10299`]) as destination address and destination port for the transmission.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_)
   
   .. verify:: Check if the Destination IP-Address and the Destination Port of the response message is the same as the Source IP-Address and the Source Port of the request message
      :id: VC_STK_CM_10311
      
      - Check if the Destination IP-Address and the Destination Port of the response message is the same as the Source IP-Address and the Source Port of the request message.
      - Check that the response message is received on the socket used to send the request message.

.. stake_req:: Content of the SOME/IP response message
   :id: STK_CM_10312
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10312_1
   :securityrelevant: False
   
   The entries in the SOME/IP response message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00038]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Method ID (see [PRS_SOMEIP_00038]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.methodDeployment`_.\ `SomeipMethodDeployment.methodId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) shall be copied from the corresponding SOME/IP request message (see [:need:`STK_CM_10301`]).
   - The Session ID (see [PRS_SOMEIP_00703]) shall be copied from the corresponding SOME/IP request message (see [:need:`STK_CM_10301`]).
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *ERROR* (0x81) in case the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` returned one of the possible :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s referenced by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` in role `ClientServerOperation.possibleApError`_ or in role `ClientServerOperation.possibleApErrorSet`_.\ `ApApplicationErrorSet.apApplicationError`_\ \ [#d1e31066]_. The Message Type shall be set to *RESPONSE* (0x80) otherwise.
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) shall be set to *E_NOT_OK* (0x01) in case the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` raised one of the possible :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s referenced by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` in role `ClientServerOperation.possibleApError`_ or in role `ClientServerOperation.possibleApErrorSet`_.\ `ApApplicationErrorSet.apApplicationError`_. The Return Code shall be set to *E_OK* (0x00) otherwise.
   - The Payload shall contain the serialized payload according to the SOME/IP serialization rules. In case of NO raised :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`, the :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>`\ s of the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` with `ArgumentDataPrototype.direction`_ set to `ArgumentDirectionEnum.inout`_ and `ArgumentDirectionEnum.out`_ shall be serialized according to their order. -- otherwise in case of a raised :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`, which is represented as an *ara::core::ErrorCode* contained in the *ara::core::Result*, the payload shall contain the serialized application error according to [:need:`STK_CM_10428`].

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00012`_, `RS_SOMEIP_00021`_, `RS_SOMEIP_00025`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00008`_)
   
   .. verify:: Contents of SOME/IP response message are correct
      :id: VC_STK_CM_10312

      The contents of the SOME/IP response message are correct as specified in this requirement.
   
The SOME/IP serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.

.. stake_req:: payload representing application error
   :id: STK_CM_10428
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10428_1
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

   (`RS_SOMEIP_00014`_)
   
   .. verify:: Check that the serialization layout of application errors is according to the requirement
      :id: VC_STK_CM_10428
      
      Check that the serialization layout of application errors is according to the requirement.
   
.. stake_req:: Checks for a received SOME/IP response message
   :id: STK_CM_10313
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10313
   :securityrelevant: False
   
   Upon reception of a SOME/IP response message the following checks shall be conducted:
   
   - Verify that the Protocol Version (see [PRS_SOMEIP_00052]) is set to 0x01.
   - Verify that the Length (see [PRS_SOMEIP_00042]) is larger than 7.
   - Use the Message Type (see [PRS_SOMEIP_00055]) which is set to either *RESPONSE* (0x80) or *ERROR* (0x81) to determine that the received SOME/IP message is actually a SOME/IP response message or error response message.
   - Use the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element in the Manifest to determine the right :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   - Verify that the Method ID (see [PRS_SOMEIP_00038]) matches the `SomeipMethodDeployment.methodId`_ attribute of one of the :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.
   - Verify that the Interface Version (see [PRS_SOMEIP_00053]) matches :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - Verify that the Client ID (see [PRS_SOMEIP_00702]) matches the client from the corresponding SOME/IP request message (see [:need:`STK_CM_10301`]).
   - The Session ID (see [PRS_SOMEIP_00703]) matches the client from the corresponding SOME/IP request message (see [:need:`STK_CM_10301`]).

   If any of the above checks fails the received SOME/IP response message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00012`_, `RS_SOMEIP_00019`_, `RS_SOMEIP_00021`_, `RS_SOMEIP_00025`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00008`_, `RS_SOMEIP_00014`_)

   .. note:: The message type 0x80 (ERROR) is not implemented.
   
   .. verify:: SOME/IP response message is discarded if contents are incorrect
      :id: VC_STK_CM_10313
      
      SOME/IP response message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged.
   
.. stake_req:: Identifying the right method
   :id: STK_CM_10314
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Method ID (see [PRS_SOMEIP_00038]) and the `SomeipMethodDeployment.methodId`_ attribute of the :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right method shall be identified.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00006`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00021`_)
   
   .. note:: It is duplication of :need:`STK_CM_10303`.
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10314
      
      <Verification criteria text>
   
.. stake_req:: Discarding orphaned responses
   :id: STK_CM_10315
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10315
   :securityrelevant: False
   
   
   In case the method call has been canceled according to [:need:`STK_CM_00194`] in the mean time, the received response/error messages of the canceled methods shall be ignored.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. note:: If :need:`STK_CM_00194` is implemented, this requirement can be changed "accepted" to "implemented".  
   
   .. verify:: Orphaned responses are discarded
      :id: VC_STK_CM_10315
      
      Response/error message of canceled calls shall be ignored. 
   
.. stake_req:: Distinguishing errors from normal responses
   :id: STK_CM_10357
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10357_1
   :securityrelevant: False
   
   The Message Type (see [PRS_SOMEIP_00055]) and the Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) of the SOME/IP message shall be used to determine whether the received SOME/IP message is a normal response (Message Type set to *RESPONSE* (0x80) **and** Return Code set to 0x0) or an error response (Message Type set to *ERROR* (0x81) **or** Return Code set to a value different from 0x0)\ [#d1e31738]_ w.r.t. the further processing according to [:need:`STK_CM_10316`], [:need:`STK_CM_10358`], [:need:`STK_CM_10429`], [:need:`STK_CM_10430`] and [:need:`STK_CM_10317`].
   
   (`RS_CM_00204`_, `RS_SOMEIP_00008`_)
   
   .. verify:: Based on the Message Type and Return Code, the SOME/IP message shall be either processed as a normal message or an application error
      :id: VC_STK_CM_10357

      Based on the Message Type and Return Code, the SOME/IP message shall be either processed as a normal message or an application error
   
.. stake_req:: Deserializing the payload - normal response messages
   :id: STK_CM_10316
   :status: verified
   :satisfied_by: SWS_CM_EXT_10316_1
   :safety_level: QM
   :securityrelevant: False
   
   Based on the method determined according to [:need:`STK_CM_10314`] the Payload of the response message shall be deserialized according to the SOME/IP serialization rules. -- Therefore the :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>`\ s with `ArgumentDataPrototype.direction`_ set to `ArgumentDirectionEnum.inout`_ and `ArgumentDirectionEnum.out`_ shall be deserialized according to their order.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00028`_)
   
   .. verify:: Payload shall be deserialized according to the SOME/IP serialization rules
      :id: VC_STK_CM_10316
      
      Payload shall be deserialized according to the SOME/IP serialization rules
   
The SOME/IP serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.

.. stake_req:: Failures during deserialization of response messages
   :id: STK_CM_10442
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   In case of failures during deserialization of response messages, the *ara::com* implementation shall make the *Future* returned by the function call operator (\ *operator()*\ ) of the respective *Method* class (see [:need:`STK_CM_00196`]) ready according to [:need:`STK_CM_10440`].
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00028`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10442
      
      <Verification criteria text>
   
.. stake_req:: Identifying the right application error in a message with Message Type set to RESPONSE (0x80)
   :id: STK_CM_10358
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10358
   :securityrelevant: False
   
   If the Return Code see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) contains a value larger than 0x1F the corresponding value of the :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorCode`_ attribute shall be determined by subtracting 0x1F from the Return Code value. Using this computed :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorCode`_ attribute value and the :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorCode`_ attribute of all :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s referenced in role `ClientServerOperation.possibleApError`_ by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` corresponding to the method determined according to [:need:`STK_CM_10314`], the right application error shall be identified.
   
   If this computed :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorCode`_ attribute value does not match any of the :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorCode`_ attributes of all :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s referenced in role `ClientServerOperation.possibleApError`_ or in role `ClientServerOperation.possibleApErrorSet`_.\ `ApApplicationErrorSet.apApplicationError`_ by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`, the error response message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation), and the *Future* returned by the function call operator (\ *operator()*\ ) of the respective *Method* class (see [:need:`STK_CM_00196`]) shall be made ready according to [:need:`STK_CM_10440`].
   
   If this computed :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApplicationError.errorCode`_ attribute value does match more than one of the :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApplicationError.errorCode`_ attributes of all :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s referenced in role `ClientServerOperation.possibleApError`_ or in role `ClientServerOperation.possibleApErrorSet`_.\ `ApApplicationErrorSet.apApplicationError`_ by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`, the error response message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation), and the *Future* returned by the function call operator (\ *operator()*\ ) of the respective *Method* class (see [:need:`STK_CM_00196`]) shall be made ready according to [:need:`STK_CM_10440`].
   
   (`RS_CM_00204`_, `RS_SOMEIP_00008`_)
   
   .. verify:: If the Return Code contains a value larger than 0x1F, the SOMEIP message shall be interpreted as application error.
      :id: VC_STK_CM_10358
      
      If the Return Code contains a value larger than 0x1F, the SOMEIP message shall be interpreted as application error.
   
Note: This is for backward compatibility to old servers using *RESPONSE* (0x80) even in case of application errors.

.. stake_req:: Identifying the right application error in a message with Message Type set to ERROR (0x81)
   :id: STK_CM_10429
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10429_1
   :securityrelevant: False
   
   If the Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) contains a value equal to 0x01 (E_NOT_OK) then the corresponding :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` shall be identified by deserializing the Payload of the message according to the error payload format described in [:need:`STK_CM_10428`].
   
   (`RS_CM_00204`_, `RS_SOMEIP_00008`_)
   
   .. verify:: If the Return Code contains 0x01, the SOMEIP message shall be interpreted as application error.
      :id: VC_STK_CM_10429
      
      If the Return Code contains 0x01, the SOMEIP message shall be interpreted as application error.
   
.. stake_req:: Handling invalid messages with Message Type set to ERROR (0x81)
   :id: STK_CM_10430
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10430_1, SWS_CM_EXT_10430_2
   :securityrelevant: False
   
   If the Return Code see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191] contains a value NOT equal to 0x01 or the value is equal to 0x01, but either the contained payload does NOT comply with [:need:`STK_CM_10428`] or the application error identified by the deserialized :ref:`ApApplicationErrorDomain<ARMetaClass_ApApplicationErrorDomain>`.\ `ApApplicationErrorDomain.value`_ and :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorCode`_ is not referenced in role `ClientServerOperation.possibleApError`_ or in role `ClientServerOperation.possibleApErrorSet`_.\ `ApApplicationErrorSet.apApplicationError`_ by the related :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`, the error response message shall be discarded, the incident shall be logged (if logging is enabled for the *ara::com* implementation), and the *Future* returned by the function call operator (\ *operator()*\ ) of the respective *Method* class (see [:need:`STK_CM_00196`]) shall be made ready according to [:need:`STK_CM_10440`].
   
   (`RS_CM_00204`_, `RS_SOMEIP_00008`_)
   
   .. verify:: If the message does not correspond to an application error, then it should be discarded and STK_CM_10440 shall be applied
      :id: VC_STK_CM_10430

      If the message does not correspond to an application error, then it should be discarded and STK_CM_10440 shall be applied
   
.. stake_req:: Making the Future ready
   :id: STK_CM_10317
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10317_1
   :securityrelevant: False
   
   In order to make the *Future* returned by the function call operator (\ *operator()*\ ) of the respective *Method* class (see [:need:`STK_CM_00196`]) ready, depending on the type or received message (see [:need:`STK_CM_10357`]) either the *set_value* operation (see [SWS_CORE_00345] and [SWS_CORE_00346]) or the *SetError* (see [SWS_CORE_00347]) operation of the *Promise* corresponding to this *Future* shall be invoked. This will unblock any blocking *get*, *wait*, *wait_for*, and *wait_until* calls that have been performed on this *Future*. -- The *set_value* operation shall be invoked in case of a received normal response message using the deserialized payload according to [:need:`STK_CM_10316`] as an argument. The *SetError* operation shall be invoked in case of a received error response message using the determined application error according to [:need:`STK_CM_10358`] and [:need:`STK_CM_10429`] of type *ara::core::ErrorCode* as an argument.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00215`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00008`_)

   .. verify:: Future shall be made ready by either calling set_value or SetError
      :id: VC_STK_CM_10317
      
       Future shall be made ready by either calling set_value or SetError.
   
.. stake_req:: Invoke the notification function
   :id: STK_CM_10318
   :status: rejected
   :reject_reason: The requirement is redundant for two reasons: The functionality of COM is to make the future ready when the reply to the method call arrives or when some failure was detected. What follows from the future being set ready is not within the scope of COM but of CORE. Hence multiple requirements for future-functionalities resulting from the same effect (making the future ready) are redundant in COM. Furthermore, ara::core::Future is specified by the Adaptive Platform Core (see for example SWS_CORE_00331 for the then method).
   :safety_level: QM
   :securityrelevant: False
   
   If a notification function has been registered with the *Future*'s *then* method (see [:need:`STK_CM_00197`]), this notification function shall be invoked.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00215`_, `RS_SOMEIP_00007`_)   

.. _chap_3a_someipfields:

Handling Fields
^^^^^^^^^^^^^^^

.. stake_req:: Conditions for sending of a SOME/IP event message
   :id: STK_CM_10319
   :status: implemented
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00104, SWS_CM_EXT_00105
   :securityrelevant: False
   
   The sending of a SOME/IP event message shall be requested by invoking the *Update* method of the respective *Field* class (see [:need:`STK_CM_00119`]) or if the *Future* returned by the *SetHandler* registered with *RegisterSetHandler* (see [:need:`STK_CM_00116`]) becomes ready if there is at least one active subscriber and the offer of the service containing the event has not been stopped (either because the TTL contained in the SOME/IP OfferService message (see [:need:`STK_CM_00203`]) has expired or because the *StopOfferService* method (see [:need:`STK_CM_00111`]) of the *ServiceSkeleton* class has been called). An active subscriber is an adaptive application that has invoked the *Subscribe* method of the respective *Field* class (see [:need:`STK_CM_00120`]) and has not canceled the subscription by invoking the *Unsubscribe* method of the respective *Field* class (see [:need:`STK_CM_00120`]) and where the subscription has not yet expired since the TTL contained in the SOME/IP SubscribeEventgroup message (see [:need:`STK_CM_00205`]) has been exceeded.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00005`_, `RS_SOMEIP_00017`_, `RS_SOMEIP_00018`_)

   .. verify:: Verified by satisfied requirements.
      :id: VC_STK_CM_10319

      The requirement is verified, if the split requirements are verified.
   
.. stake_req:: Transport protocol for sending of a SOME/IP event message
   :id: STK_CM_10320
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10320
   :securityrelevant: False
   
   The SOME/IP event message shall be transmitted using UDP if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]). The SOME/IP event message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.notifier`_.\ `SomeipEventDeployment.transportProtocol`_ in the Manifest if this threshold has not been reached (see [PRS_SOMEIPSD_00802]).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00010`_)
   
   .. verify:: Transport protocol used for sending SOME/IP event messages are correct
      :id: VC_STK_CM_10320
      
      The transport protocol used for sending a SOME/IP event message is either UDP if the multicastThreshold of SomeipProvidedEventGroup has been reached or if not, the transport protocol defined by the attribute SomeipServiceInterfaceDeployment.fieldDeployment.notifier.transportProtocol.
   
.. stake_req:: Source of a SOME/IP event message
   :id: STK_CM_10321
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10321
   :securityrelevant: False
   
   The source address and the source port of the SOME/IP event message shall set according to [:need:`STK_CM_10289`].
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00042`_)
   
   .. verify:: Source address and port of SOME/IP event message are correct
      :id: VC_STK_CM_10321
      
      Source address and port of SOME/IP event message are correct based on [STK_CM_10289].
   
.. stake_req:: Destination of a SOME/IP event message
   :id: STK_CM_10322
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10322
   :securityrelevant: False
   
   The destination address and the destination port of the SOME/IP event message shall be set according to [:need:`STK_CM_10290`].
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00042`_)
   
   .. verify:: Destination address and port of SOME/IP event message are correct
      :id: VC_STK_CM_10322
      
      Destination address and port of SOME/IP event message are correct based on [STK_CM_10290].
   
.. stake_req:: Content of the SOME/IP event message
   :id: STK_CM_10323
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10323_1
   :securityrelevant: False
   
   The entries in the SOME/IP event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.notifier`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) is unused for event messages (according to [PRS_SOMEIP_00702]) and thus shall be set to 0x0000.
   - In case of inactive Session Handling, see [:need:`STK_CM_10240`], the Session ID (see [PRS_SOMEIP_00703]) is unused for event messages and thus shall be set to 0x0000 (see [PRS_SOMEIP_00932]) and [PRS_SOMEIP_00925]). In case of active Session Handling, see [:need:`STK_CM_10240`], the Session ID is used for event messages and thus shall be incremented (with proper wrap around) upon every transmission of an event message (see [PRS_SOMEIP_00933], [PRS_SOMEIP_00934], [PRS_SOMEIP_00521], and [PRS_SOMEIP_00925]).

     The information whether the Session Handling is activated or deactivated for an event can be derived from the `ApSomeipTransformationProps.sessionHandling`_ attribute contained in the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` that is referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` that in turn points to the event.
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *NOTIFICATION* (0x02).
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for event messages and thus (according to [PRS_SOMEIP_00925]) shall be set to *E_OK* (0x00).
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`Field<ARMetaClass_Field>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.field`_\ ) according to the SOME/IP serialization rules.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_)
   
   .. verify:: Contents of the SOME/IP event message are correct
      :id: VC_STK_CM_10323
      
      The contents of the SOME/IP event message are correct as specified in this requirement.
   
The SOME/IP serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.

.. stake_req:: Checks for a received SOME/IP event message
   :id: STK_CM_10324
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10324
   :securityrelevant: False
   
   Upon reception of a SOME/IP event message the checks defined in [:need:`STK_CM_10292`] shall be conducted. If any of the above checks fails the received SOME/IP event message shall be discarded and and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00019`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00014`_)

   .. note:: This status can be changed to "implemented" after the [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191] is changed to "implemented"
   
   .. verify:: SOME/IP event message is discarded if contents are incorrect
      :id: VC_STK_CM_10324
      
      SOME/IP event message is discarded if any of the checks mentioned in [STK_CM_10292] fails. If logging is enabled, the incident should be logged.
   
.. stake_req:: Identifying the right event
   :id: STK_CM_10325
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10325_1
   :securityrelevant: False
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Event ID (see [PRS_SOMEIP_00040]) and the `SomeipEventDeployment.eventId`_ attribute of the :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>`.\ `SomeipFieldDeployment.notifier`_\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right event shall be identified.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00022`_)
      
   .. verify:: Event's data published is the same as the received data.
      :id: VC_STK_CM_10325
      
      In case of establishing communication between the service publisher (which publishes a Field) and the subscriber, the Field Event's data received by the subscriber matches the data transmitted by the publisher, for a given EventID and ServiceID.
   
.. stake_req:: Silently discarding SOME/IP event messages for unsubscribed events
   :id: STK_CM_10380
   :status: implemented
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00099, SWS_CM_EXT_00101, SWS_CM_EXT_00102, SWS_CM_EXT_00109
   :securityrelevant: False
   
   If the event identified according to [:need:`STK_CM_10325`] does not have an active subscription because the *Subscribe* method (see [:need:`STK_CM_00141`]) of the specific *Field* class of the *ServiceProxy* class has not been called, or the *Unsubscribe* method (see [:need:`STK_CM_00151`]) of the specific *Field* class of the *ServiceProxy* class has been called, or the TTL of the SOME/IP SubscribeEventgroup message (see [:need:`STK_CM_00205`]) has expired, the received SOME/IP event message shall be silently discarded (i.e., [:need:`STK_CM_10326`], [:need:`STK_CM_10327`], and [:need:`STK_CM_10328`] shall *not* be performed).
   
   (`RS_CM_00204`_, `RS_CM_00203`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_)

   .. verify:: Verified by satisfied requirements.
      :id: VC_STK_CM_10380

      The requirement is verified, if the split requirements are verified.
   
.. stake_req:: Invoke receive handler
   :id: STK_CM_10328
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10328_1
   :securityrelevant: False
   
   In case a *ReceiveHandler* was registered using the *SetReceiveHandler* method (see [:need:`STK_CM_00120`]) of the respective *Field* class for the event determined according to [:need:`STK_CM_10325`] this registered receive handler shall be invoked.
   
   (`RS_CM_00204`_, `RS_CM_00203`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_)
   
   .. verify:: On the Subscriber side implement a ReceiveHandler function and register it using the function SetReceiveHandler. When an available event is subscribed, call the function SetReceiveHandler and check if the ReceiveHandler is invoked on event reception.
      :id: VC_STK_CM_10328
      
      On the Subscriber side implement a ReceiveHandler function and register it using the function SetReceiveHandler. When an available event is subscribed, call the function SetReceiveHandler and check if the ReceiveHandler is invoked on event reception.
   
.. stake_req:: Deserializing the payload
   :id: STK_CM_10326
   :status: verified
   :satisfied_by: SWS_CM_EXT_10326_1
   :safety_level: QM
   :securityrelevant: False
   
   
   Based on the event determined according to [:need:`STK_CM_10325`] the Payload of the SOME/IP event message (i.e., the serialized :ref:`Field<ARMetaClass_Field>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.field`_\ ) shall be deserialized according to the SOME/IP serialization rules.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00028`_)
   
   .. verify:: Payload shall be deserialized according to the SOME/IP serialization rules
      :id: VC_STK_CM_10326
      
      Payload shall be deserialized according to the SOME/IP serialization rules
   
The SOME/IP serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.

.. stake_req:: Providing the received event data
   :id: STK_CM_10327
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10327_1
   :securityrelevant: False
   
   The deserialized payload containing the event data shall be provided via the *GetNewSamples* (see [:need:`STK_CM_00701`]) method of the respective *Field* class for the event determined according to [:need:`STK_CM_10325`].
   
   (`RS_CM_00204`_, `RS_CM_00202`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_)
   
   .. verify:: The field's data sent and received is the same.
      :id: VC_STK_CM_10327
      
      In case *GetNewSamples* is called, the Field Event's data that is received at the subscriber’s end, is the same as the data transmitted by the publisher.
   
.. stake_req:: Conditions for sending of a SOME/IP request message
   :id: STK_CM_10329
   :status: implemented
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00107, SWS_CM_EXT_00108
   :securityrelevant: False
   
   The sending of a SOME/IP request message shall be requested by invoking the *Set* or *Get* method of the respective *Field* class (see [:need:`STK_CM_00112`] and [:need:`STK_CM_00113`]) if the providing service instance has not stopped offering the service (either because the TTL contained in the SOME/IP OfferService message (see [:need:`STK_CM_00203`]) has expired or because the *StopOfferService* method (see [:need:`STK_CM_00111`]) of the *ServiceSkeleton* class has been called).
   
   (`RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00217`_, `RS_CM_00218`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_)

   .. verify:: Verified by satisfied requirements.
      :id: VC_STK_CM_10329

      The requirement is verified, if the split requirements are verified.
   
.. stake_req:: Failures in sending of a SOME/IP request message
   :id: STK_CM_10443
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00100, SWS_CM_EXT_10441
   :securityrelevant: False
   
   If the sending of the SOME/IP request message fails locally (in a way which is notified to the *ara::com* implementation), the *ara::com* implementation shall make the *Future* returned by the *Set* or *Get* method of the respective *Field* class (see [:need:`STK_CM_00112`] and [:need:`STK_CM_00113`]) ready according to [:need:`STK_CM_10440`].
   
   (`RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00217`_, `RS_CM_00218`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_)
   
   .. verify:: Check if the returned Future has the appropriate error code when the SOME/IP request message sent by Set() and Get() fails
      :id: VC_STK_CM_10443
      
      The requirement is implicitly verified since the satisfied by parts are verified.
   
.. stake_req:: Transport protocol for sending of a SOME/IP request message
   :id: STK_CM_10330
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10330
   :securityrelevant: False
   
   The SOME/IP request message for the *Set* method shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.set`_.\ `SomeipMethodDeployment.transportProtocol`_ in the Manifest. The SOME/IP request message for the *Get* method shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.get`_.\ `SomeipMethodDeployment.transportProtocol`_ respectively.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00010`_)
   
.. stake_req:: Source of a SOME/IP request message
   :id: STK_CM_10331
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10331
   :securityrelevant: False
   
   The source address and the source port of the SOME/IP request message shall be set according to [:need:`STK_CM_10299`].
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00010`_)

   .. note:: IPv6 and ephemeral port are not supported.
   
   .. verify:: Source address and port of SOME/IP request message is correct
      :id: VC_STK_CM_10331
      
      Source address and port of SOME/IP request message is correct based on [STK_CM_10299].
   
.. stake_req:: Destination of a SOME/IP request message
   :id: STK_CM_10332
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10332
   :securityrelevant: False
   
   The destination address and the destination port of the SOME/IP request message shall be set according to [:need:`STK_CM_10300`].
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_)

   .. note:: IPv6 is not supported.
   
   .. verify:: Destination address and port of SOME/IP request message is correct
      :id: VC_STK_CM_10332
      
      Destination address and port of SOME/IP request message is correct based on [STK_CM_10300].
   
.. stake_req:: Content of the SOME/IP request message
   :id: STK_CM_10333
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10333_1, SWS_CM_EXT_10333_2, SWS_CM_EXT_10333_3
   :securityrelevant: False
   
   The entries in the SOME/IP request message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00038]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Method ID (see [PRS_SOMEIP_00038]) for the *Set* method shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.set`_.\ `SomeipMethodDeployment.methodId`_. The Method ID for the *Get* method shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.get`_.\ `SomeipMethodDeployment.methodId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) shall be set to a value that uniquely identifies the client within a :ref:`Machine<ARMetaClass_Machine>`. -- This may be achieved by dynamically generating unique client IDs upon construction of the *ServiceProxy*.
   - The Session ID (see [PRS_SOMEIP_00703]) shall be set to 0x0001 for the first call of the particular method by a given client and shall be incremented by 1 after each call performed by this client for the respective method (see [PRS_SOMEIP_00533]). Once the Session ID reaches 0xFFFF, it shall wrap around and start with 0x0001 again (see [PRS_SOMEIP_00521]).
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *REQUEST* (0x00).
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for request messages and thus (according to [PRS_SOMEIP_00920]) shall be set to *E_OK* (0x00).
   - The Payload for the request message for the *Set* method shall contain the serialized payload (i.e., the serialized :ref:`Field<ARMetaClass_Field>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.field`_\ ) according to the SOME/IP serialization rules. The Payload for the request message for the *Get* method will be empty.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_CM_00217`_, `RS_CM_00218`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00012`_, `RS_SOMEIP_00021`_, `RS_SOMEIP_00025`_, `RS_SOMEIP_00041`_)

   .. note:: PRS_SOMEIP_00058 and PRS_SOMEIP_00191 are not yet implemented. Testing of Session ID should be delegated to SOMEIP team, since they are setting this field.
   
   .. verify:: Contents of SOME/IP request message are correct
      :id: VC_STK_CM_10333
      
      The contents of the SOME/IP request message are correct as specified in this requirement.
   
The SOME/IP serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.

.. stake_req:: Checks for a received SOME/IP request message
   :id: STK_CM_10334
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10334_1, SWS_CM_EXT_10334_2, SWS_CM_EXT_10334_3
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
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00019`_, `RS_SOMEIP_00021`_, `RS_SOMEIP_00008`_, `RS_SOMEIP_00014`_)

    .. note:: This status can be changed to "implemented" after the [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191] is changed to "implemented"

    .. verify:: SOME/IP request message is discarded if contents are incorrect
      :id: VC_STK_CM_10334
      
      SOME/IP request message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged.
   
.. stake_req:: Identifying the right method
   :id: STK_CM_10335
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10335_1
   :securityrelevant: False
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Method ID (see [PRS_SOMEIP_00038]) and the `SomeipMethodDeployment.methodId`_ attribute of the :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>`.\ `SomeipFieldDeployment.set`_\ s and :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>`.\ `SomeipFieldDeployment.get`_\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right method shall be identified.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00217`_, `RS_CM_00218`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00021`_)
   
   .. verify:: Call Proxy Field's Set/Get methods and check the Proxy's future.
      :id: VC_STK_CM_10335
      
      - Proxy calls Field's Get() method, the return value of the Skeleton's GetHandler is set in the Proxy's future.
      - Proxy calls Field's Set() method, the return value of the Skeleton's SetHandler is set in the Proxy's future.
      
.. stake_req:: Deserializing the payload
   :id: STK_CM_10336
   :status: verified
   :satisfied_by: SWS_CM_EXT_10336_1
   :safety_level: QM
   :securityrelevant: False
   
   
   Based on the method determined according to [:need:`STK_CM_10335`] the Payload of the SOME/IP request message shall be deserialized according to the SOME/IP serialization rules.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00028`_)
   
   .. verify:: Payload shall be deserialized according to the SOME/IP serialization rules
      :id: VC_STK_CM_10336
      
      Payload shall be deserialized according to the SOME/IP serialization rules
   
The SOME/IP serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.

.. stake_req:: Invoke the registered set/get handlers - event driven
   :id: STK_CM_10338
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10338_1
   :securityrelevant: False
   
   In case a *MethodCallProcessingMode* of either *kEvent* or *kEventSingleThread* has been passed to the constructor of the *ServiceSkeleton* (see [:need:`STK_CM_00130`]), the deserialized payload containing the method data (i.e., method ID and input arguments) shall be used to invoke a registered *SetHandler* resp. *GetHandler* (see [:need:`STK_CM_00114`] and [:need:`STK_CM_00116`]) of the *Field* class as a consequence to the reception of the SOME/IP request message.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00220`_, `RS_CM_00221`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_)
   
   .. verify:: Communication is possible for field set/get handlers with the constructor of ServiceSkeleton that specifies kEvent or kEventSingleThread of MethodCallProcessingMode
      :id: VC_STK_CM_10338
      
      Communication is possible for field set/get handlers with the constructor of ServiceSkeleton that specifies kEvent or kEventSingleThread of MethodCallProcessingMode. Set/Get handler implementation from skeleton will be called asynchronously upon receiving a call from a proxy.
      In case of kEvent the behaviour of handler calls will be concurrent.
      In case of kEventSingleThread the handler calls will be sequential.
   
.. stake_req:: Invoke the registered set/get handlers - polling
   :id: STK_CM_10339
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10339_1
   :securityrelevant: False
   
   In case a *MethodCallProcessingMode* of *kPoll* has been passed to the constructor of the *ServiceSkeleton* (see [:need:`STK_CM_00130`]), the deserialized payload containing the method data (i.e., method ID and input arguments) shall be used to invoke a registered *SetHandler* resp. *GetHandler* (see [:need:`STK_CM_00114`] and [:need:`STK_CM_00116`]) of the *Field* class upon a call to the *ProcessNextMethodCall* method (see [:need:`STK_CM_00199`]) of the *ServiceSkeleton* class.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00220`_, `RS_CM_00221`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_)
   
   .. verify:: Communication is possible for field set/get handlers with the constructor of ServiceSkeleton that specifies kPoll of MethodCallProcessingMode
      :id: VC_STK_CM_10339
      
      Communication is possible for field set/get handlers with the constructor of ServiceSkeleton that specifies kPoll of MethodCallProcessingMode. Set/Get handler implementation from skeleton will be called when using ProcessNextMethodCall() if there was a receiving call from a proxy.
   
.. stake_req:: Conditions for sending of a SOME/IP response message
   :id: STK_CM_10340
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10340_1
   :securityrelevant: False
   
   The sending of a SOME/IP response message shall be requested upon the return of a registered *SetHandler* resp. *GetHandler* (see [:need:`STK_CM_00114`] and [:need:`STK_CM_00116`]).
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00220`_, `RS_CM_00221`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_)
   
   .. verify:: Call Proxy Field's Set/Get methods and check the Proxy's future.
      :id: VC_STK_CM_10340
      
      - Proxy calls Field's Get() method, the return value of the Skeleton's GetHandler is set in the Proxy's future.
      - Proxy calls Field's Set() method, the return value of the Skeleton's SetHandler is set in the Proxy's future.
      
.. stake_req:: Transport protocol for sending of a SOME/IP response message
   :id: STK_CM_10341
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10341
   :securityrelevant: False
   
   The SOME/IP response message for the *Set* method shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.set`_.\ `SomeipMethodDeployment.transportProtocol`_ in the Manifest. The SOME/IP response message for the *Get* method shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.get`_.\ `SomeipMethodDeployment.transportProtocol`_ respectively.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00010`_)

.. stake_req:: Source of a SOME/IP response message
   :id: STK_CM_10342
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10342
   :securityrelevant: False
   
   The source address and the source port of the SOME/IP response message shall be set according to [:need:`STK_CM_10310`].
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00010`_)
 
   .. note:: IPv6 and ephemeral port are not supported.
  
   .. verify:: Source address and port of SOME/IP response message is correct
      :id: VC_STK_CM_10342
      
      Source address and port of SOME/IP response message is correct based on [STK_CM_10310].
   
.. stake_req:: Destination of a SOME/IP response message
   :id: STK_CM_10343
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10343
   :securityrelevant: False
   
   The destination address and the destination port of the SOME/IP response message shall be set according to [:need:`STK_CM_10311`].
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_)

   .. note:: IPv6 and ephemeral port are not supported.
   
   .. verify:: Destination address and port of SOME/IP response message is correct
      :id: VC_STK_CM_10343
      
      Destination address and port of SOME/IP response message is correct based on [STK_CM_10311].
   
.. stake_req:: Content of the SOME/IP response message
   :id: STK_CM_10344
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10344_1, SWS_CM_EXT_10344_2
   :securityrelevant: False
   
   
   The entries in the SOME/IP response message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00038]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Method ID (see [PRS_SOMEIP_00038]) for the *Set* method shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.set`_.\ `SomeipMethodDeployment.methodId`_. The Method ID for the *Get* method shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.get`_.\ `SomeipMethodDeployment.methodId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) shall be copied from the corresponding SOME/IP request message (see [:need:`STK_CM_10301`]).
   - The Session ID (see [PRS_SOMEIP_00703]) shall be copied from the corresponding SOME/IP request message (see [:need:`STK_CM_10301`]).
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *RESPONSE* (0x80).
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) shall be set to *E_OK* (0x00).
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`Field<ARMetaClass_Field>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.field`_\ ) which has either been provided by the value of the *Future* returned by the registered *SetHandler* resp. *GetHandler* or obtained internally) according to the SOME/IP serialization rules.

   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00217`_, `RS_CM_00218`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00012`_, `RS_SOMEIP_00021`_, `RS_SOMEIP_00025`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00008`_)

   .. note:: This status can be changed to "implemented" after the [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191] is changed to "implemented"

   .. verify:: Contents of SOME/IP response message are correct
      :id: VC_STK_CM_10344
      
      The contents of the SOME/IP response message are correct as specified in this requirement.
   
The SOME/IP serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.

.. stake_req:: Checks for a received SOME/IP response message
   :id: STK_CM_10345
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10345
   :securityrelevant: False
   
   Upon reception of a SOME/IP response message the checks defined in [:need:`STK_CM_10313`] shall be conducted. If any of the above checks fails the received SOME/IP event message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00012`_, `RS_SOMEIP_00019`_, `RS_SOMEIP_00021`_, `RS_SOMEIP_00025`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00008`_, `RS_SOMEIP_00014`_)

   .. note:: The message type 0x80 (ERROR) is not implemented.
   
   .. verify:: SOME/IP response message is discarded if contents are incorrect
      :id: VC_STK_CM_10345
      
      SOME/IP response message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged.
   
.. stake_req:: Identifying the right method
   :id: STK_CM_10346
   :status: in clarification
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   
   Using the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element as well as the Method ID (see [PRS_SOMEIP_00038]) and the `SomeipMethodDeployment.methodId`_ attribute of the :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>`.\ `SomeipFieldDeployment.set`_\ s and :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>`.\ `SomeipFieldDeployment.get`_\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`, the right method shall be identified.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00217`_, `RS_CM_00218`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00021`_)
   
   .. note:: It is duplication of :need:`STK_CM_10335`.
    
   .. verify:: Check (by executing the communication between the service publisher and the subscriber) if a subscribed field contains the same ServiceID and MethodID (for Getter and Setter) as the one configured for this field via the parameters SomeIpServiceInterfaceDeployment and SomeIpFieldDeployment
      :id: VC_STK_CM_10346
      
      Check (by executing the communication between the service publisher and the subscriber) if a subscribed field contains the same ServiceID and MethodID (for Getter and Setter) as the one configured for this field via the parameters SomeIpServiceInterfaceDeployment and SomeIpFieldDeployment
   
.. stake_req:: Discarding orphaned responses
   :id: STK_CM_10347
   :status: new/changed
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   
   Orphaned responses shall be discarded according to [:need:`STK_CM_10315`].
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. note:: Like :need:`STK_CM_10315`, to change the status of this requirement to "implemented", we need to make sure that :need:`STK_CM_00194` is implemented.
   .. verify:: <VC Head>
      :id: VC_STK_CM_10347
      
      <Verification criteria text>
   
.. stake_req:: Deserializing the payload
   :id: STK_CM_10348
   :status: verified
   :satisfied_by: SWS_CM_EXT_10348_1
   :safety_level: QM
   :securityrelevant: False
   
   
   Based on the method determined according to [:need:`STK_CM_10346`] the Payload of the SOME/IP response message shall be deserialized according to the SOME/IP serialization rules.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00028`_)
   
   .. verify:: Payload shall be deserialized according to the SOME/IP serialization rules
      :id: VC_STK_CM_10348
      
      Payload shall be deserialized according to the SOME/IP serialization rules
   
The SOME/IP serialization rules are explained in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.

.. stake_req:: Failures during deserialization of response messages
   :id: STK_CM_10444
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10444
   :securityrelevant: False
   
   
   In case of failures during deserialization of response messages, the *ara::com* implementation shall make the *Future* returned by the *Set* or *Get* method of the respective *Field* class (see [:need:`STK_CM_00112`] and [:need:`STK_CM_00113`]) ready according to [:need:`STK_CM_10440`].
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00028`_)
   
   .. verify:: Failures during deserialization of response messages are reported via the respective ara::core::future
      :id: VC_STK_CM_10444
      
      Failures during deserialization of response messages are reported via the respective ara::core::Future according to [:need:`STK_CM_10440`]. The adaptive application can gather the error code
      by calling ara::core::Future::GetResult()/ara::core::Future::get(). 
   
.. stake_req:: Making the Future ready
   :id: STK_CM_10349
   :status: implemented
   :safety_level: QM
   :satisfied_by: 
   :relates_to: SWS_CM_EXT_00100, SWS_CM_EXT_00200
   :securityrelevant: False
   
   In order to make the *Future* returned by the *Set* or *Get* method of the respective *Field* class (see [:need:`STK_CM_00113`] and [:need:`STK_CM_00112`]) ready, the *set_value* operation (see [SWS_CORE_00345] and [SWS_CORE_00346]) of the *Promise* corresponding to this *Future* shall be invoked using the deserialized payload as an argument. This will unblock any blocking *get*, *wait*, *wait_for*, and *wait_until* calls that have been performed on this *Future*.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00215`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_)
   
.. stake_req:: Invoke the notification function
   :id: STK_CM_10350
   :status: rejected
   :reject_reason: The requirement is redundant for two reasons: The functionality of COM is to make the future ready when the reply to the method call arrives or when some failure was detected. What follows from the future being set ready is not within the scope of COM but of CORE. Hence multiple requirements for future-functionalities resulting from the same effect (making the future ready) are redundant in COM. Furthermore, ara::core::Future is specified by the Adaptive Platform Core (see for example SWS_CORE_00331 for the then method).
   :safety_level: QM
   :securityrelevant: False
   
   Any registered notification function shall be invoked according to [:need:`STK_CM_10318`].
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00215`_, `RS_SOMEIP_00007`_, `RS_SOMEIP_00009`_)
   
.. stake_req:: Failures in sending a SOME/IP event message
   :id: STK_CM_10363
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10363, SWS_CM_EXT_10360
   :securityrelevant: False
   
   If the sending of the *SOME/IP* event message generated by a field update fails locally (due to a network error which is notified to the ara::com implementation), the *ara::com* implementation shall return an error indicating "network binding failure" in the Result of the *Update()* method of the respective Field class (see [:need:`STK_CM_00119`]).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00005`_, `RS_CM_00004`_)
   
   .. verify:: Return an error, if Send() method fails.
      :id: VC_STK_CM_10363
      
      *Update()* should return the appropriate error code in case of *Send()* method failure.
   

.. _chap_3a_someipserialization:

Serialization of Payload
^^^^^^^^^^^^^^^^^^^^^^^^

.. stake_req:: Serialization of Payload
   :id: STK_CM_10034
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10034
   :securityrelevant: False
   
   The serialization of the payload shall be based on the definition of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` of the data.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00005`_, `RS_SOMEIP_00028`_)
   
   .. verify:: Check in the code if the payload to be serialized represents an AutosarDataPrototype used in a ServiceInterfaceElement
      :id: VC_STK_CM_10034
      
      Check in the code if the payload to be serialized represents an AutosarDataPrototype used in a ServiceInterfaceElement
   
.. stake_req:: Missing parameters
   :id: STK_CM_10169
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   To allow migration the deserialization shall ignore parameters attached to the end of previously known parameter list.
   
   (`RS_CM_00204`_, `RS_CM_00202`_)
   
   .. verify:: Create a Service containing a Method with a specific number of parameter
      :id: VC_STK_CM_10169
      
      - Create a Service containing a Method with a specific number of parameter
      - Generate the Serializer for this method
      - Add a new parameter X in the parameter list of the configured method and generate its Deserializer
      - Run a test using the first generated Serializer-Function and the second generated Deserializer-Function
      - Check that the parameter X is ignored
   
This means: Parameters that were not defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` used to generate or parametrize the deserialization code but exist at the end of the serialized data will be ignored by the deserialization.

.. stake_req:: Serialization Padding
   :id: STK_CM_10259
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   
   After the serialized data of a variable data length :ref:`DataPrototype<ARMetaClass_DataPrototype>` a padding for alignment purposes shall be added for the configured alignment (see [:need:`STK_CM_10260`]) if the variable data length :ref:`DataPrototype<ARMetaClass_DataPrototype>` is not the last element in the serialized data stream.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: After the serialized a padding for alignment purposes shall be added for the configured alignment
      :id: VC_STK_CM_10259
      
      After the serialized a padding for alignment purposes shall be added for the configured alignment
   
This requirement does not apply for the serialization of extensible structs and methods (see chapter :ref:`Structured Data Types (structs)<chap_3a_StructuredDataTypes>`\ ).

.. stake_req:: Setting the alignment for a variable data length data element
   :id: STK_CM_10260
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   
   If :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_. `ApSomeipTransformationProps.alignment`_ is set for a variable data length data element, the value of :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.alignment`_ shall define the alignment. This requirement does not apply for the serialization of extensible structs and methods.
   
   (`RS_CM_00204`_, `RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: requirement itself
      :id: VC_STK_CM_10260
      
      requirement itself
   
(see chapter :ref:`Structured Data Types (structs)<chap_3a_StructuredDataTypes>`\ )

.. stake_req:: Missing alignment for a variable data length data element
   :id: STK_CM_11262
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   
   If :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.alignment`_ is not set for a variable data length data element, the value of :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.alignment`_ shall define the alignment. This requirement does not apply for the serialization of extensible structs and methods.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: requirement itself
      :id: VC_STK_CM_11262
      
      requirement itself
   
(see chapter :ref:`Structured Data Types (structs)<chap_3a_StructuredDataTypes>`\ )

.. stake_req:: STK_CM_11263
   :id: STK_CM_11263
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.alignment`_ and :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.alignment`_ are both not set for a variable data length data element, no alignment shall be applied.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Ensure that the parameter alignment is not configured (at both places) and check if the serializer does not uses alignment
      :id: VC_STK_CM_11263
      
      Ensure that the parameter alignment is not configured (at both places) and check if the serializer does not uses alignment
   
.. stake_req:: Padding for a fixed length data element
   :id: STK_CM_10263
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10263_1, SWS_CM_EXT_10263_2
   :securityrelevant: False
   
   After serialized fixed data length data elements, the SOME/IP network binding shall never add automatically a padding for alignment.
   
   (`RS_CM_00201`_, `RS_CM_00211`_)
   
   .. note:: Padding is not supported.

   .. verify:: Create a data element with a fixed data length and calculate its size. After serialized (without length field) this data element calculate its new size using computeSerializedSize. Check if the new and old size are identical
      :id: VC_STK_CM_10263
      
      Create a data element with a fixed data length and calculate its size. After serialized (without length field) this data element calculate its new size using computeSerializedSize. Check if the new and old size are identical
   
Note:

If the following data element shall be aligned, a padding element of according size needs to be explicitly inserted into the :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>`.

.. stake_req:: Alignment calculation
   :id: STK_CM_10037
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   
   Alignment shall always be calculated from start of SOME/IP message.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: requirement itself
      :id: VC_STK_CM_10037
      
      requirement itself
   
This attribute defines the memory alignment. The SOME/IP network binding does not try to automatically align parameters but aligns as specified. The alignment is currently constraint to multiple of 1 Byte to simplify code generators.

SOME/IP payload should be placed in memory so that the SOME/IP payload is suitable aligned. For infotainment ECUs an alignment of 8 Bytes (i.e. 64 bits) should be achieved, for all ECU at least an alignment of 4 Bytes should be achieved. An efficient alignment is highly hardware dependent.

.. stake_req:: Deserializing of exceeded unexpected data
   :id: STK_CM_10016
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If more data than expected shall be deserialized, the unexpected data shall be discarded. The known fraction shall be considered.
   
   (`RS_CM_00204`_, `RS_CM_00202`_)
   
   .. verify:: Create a Service containing a data of DataType T
      :id: VC_STK_CM_10016
      
      - Create a Service containing a data of DataType T
      - Generate the Serializer for this data
      - Extend the T by an element X and generate its Deserializer
      - Run a test using the first generated Serializer-Function and a second generated Deserializer-Function
      - Check that the T is discarded
   
.. stake_req:: Deserializing incomplete data belonging to a field
   :id: STK_CM_10017
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If less data than expected shall be deserialized and the data to be deserialized belong to a :ref:`Field<ARMetaClass_Field>`, the `FieldSenderComSpec.initValue`_ should be used if it is defined. Otherwise the data shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   (`RS_CM_00204`_, `RS_CM_00202`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10017
      
      <Verification criteria text>
   
In the following the serialization of different parameters is specified.


.. _chap_3a_Basic_Data_Types__6844ddf1:

Basic Data Types
""""""""""""""""

.. stake_req:: Serialization of supported StdCppImplementationDataTypes
   :id: STK_CM_10036
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10036_1
   :securityrelevant: False
   
   The primitive :ref:`StdCppImplementationDataType<ARMetaClass_StdCppImplementationDataType>`\ s defined in `DOC_SWS_2d_PlatformTypes`_ which shall be supported for serialization are listed in Table `tab_3a_baseTypes`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Check if the serialize function can take as in arguments of the mentioned DataType (virtual function)
      :id: VC_STK_CM_10036
      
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


.. _chap_3a_Enuion_Data_Types__e8ee3510:

Enumeration Data Types
""""""""""""""""""""""

.. stake_req:: Serializing Enumeration Data Type
   :id: STK_CM_10361
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10361_1
   :securityrelevant: False
   
   *Enumeration Data Type* shall be serialized according to [:need:`STK_CM_10036`] based on their underlying primitive :ref:`StdCppImplementationDataType<ARMetaClass_StdCppImplementationDataType>` (i.e., the *Primitive Cpp Implementation Data Type* that is defined as the underlying type of the enumeration as defined in [SWS_LBAP_00027])
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Check if the generated Serializer function for an Enumeration DataTypes take as arguments its underlying primitive StdCppImplementationDataType
      :id: VC_STK_CM_10361
      
      Check if the generated Serializer function for an Enumeration DataTypes take as arguments its underlying primitive StdCppImplementationDataType
      Check the serialized data with Enumeration DataTypes are sent correctly
   
.. _chap_3a_Scale_Linear_And_Texble_Data_Types__24da7067:

Scale Linear And Texttable Data Types
"""""""""""""""""""""""""""""""""""""

.. stake_req:: Serializing Scale Linear And Texttable Data Type
   :id: STK_CM_10391
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   *Scale Linear And Texttable Data Type* shall be serialized according to [:need:`STK_CM_10361`] based on the *Enumeration Data Type* they were specified with (see [SWS_LBAP_00031]).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10391
      
      <Verification criteria text>
   

.. _chap_3a_StructuredDataTypes:

Structured Data Types (structs)
"""""""""""""""""""""""""""""""

.. stake_req:: Serializing a struct Data Type
   :id: STK_CM_10042
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10042_1
   :securityrelevant: False
   
   A *Structure Cpp Implementation Data Type* shall be serialized in order of depth-first traversal.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Create a Structure DataType T which containing as first element a Structure DataType T1 and as second element a primitive DataType T2
      :id: VC_STK_CM_10042
      
      - Create a Structure DataType T which containing as first element a Structure DataType T1 and as second element a primitive DataType T2
      - Create an object of type T and serialize it
   
The SOME/IP network binding doesn't automatically align parameters of a struct.

Insert reserved/padding elements into the AUTOSAR data type if needed for alignment, since the SOME/IP network binding shall not automatically add such padding.

So if for example a struct includes a std::uint8_t and a std::uint32_t, they are just written sequentially into the buffer. This means that there is no padding between the uint8 and the first byte of the std::uint32_t; therefore, the std::uint32_t might not be aligned. So the system designer has to consider to add padding elements to the data type to achieve the required alignment or set it globally.

Warning about unaligned structs or similar shall not be done in the SOME/IP network binding but only in the tool chain used to generate the SOME/IP network binding.

The SOME/IP network binding does not automatically insert dummy/padding elements.

SOME/IP allows to add a length field of 8, 16 or 32 bit in front of structs. The length field of a struct describes the number of bytes of the struct. This allows for extensible structs which allow better migration of interfaces.

.. stake_req:: Missing size of length field for structs
   :id: STK_CM_00252
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00252
   :securityrelevant: False
   
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ is set to a value equal to 0, no length field shall be inserted in front of the serialized struct for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing elements using Structure as DataType
      :id: VC_STK_CM_00252
      
      - Configure a ServiceInterface containing elements using Structure as DataType
      - Set the value of the parameter sizeOfStructLengthField (SomeipDataPrototypeTransformationProps) to 0
      - Check (with the function computeSerializedSize) if the SerializedSize is the same as the sum of the size of all elements in the structures
   
.. stake_req:: STK_CM_10252
   :id: STK_CM_10252
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ is set to a value greater 0, a length field shall be inserted in front of the serialized struct for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10252
      
      <Verification criteria text>
   
.. stake_req:: Setting the size length field for structs
   :id: STK_CM_10268
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is set this attribute shall define the byte order for the length field that shall be inserted in front of the serialized struct for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing elements to be serialized
      :id: VC_STK_CM_10268
      
      - Configure a ServiceInterface containing elements to be serialized
      - Set the LengthField to a value bigger than 1
      - Set the value of the parameter byOrder
      - Check in the serialized data if the byte ordering in the LengthField correspond to the one configured one
      - Different byOrder value shall be used
   
.. stake_req:: Default size of length field for structs
   :id: STK_CM_00253
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00253_1
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ is set to a value equal to 0 and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ is not set, no length field shall be inserted in front of the serialized struct for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)

   .. note:: SomeipDataPrototypeTransformationProps is not supporting correctly .

   
   .. verify:: Configure a ServiceInterface containing elements using Structure as DataType
      :id: VC_STK_CM_00253
      
      - Configure a ServiceInterface containing elements using Structure as DataType
      - Configure the parameter sizeOfStructLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value equal to 0
      - Ensure that the parameter sizeOfStructLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if no length field inserted in front of the serialized data (check the packet)
   
.. stake_req:: Precedence when setting size of length field for structs
   :id: STK_CM_00254
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00254_1
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ is set to a value greater 0 and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ is not set, a length field shall be inserted in front of the serialized struct for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)

   .. note:: SomeipDataPrototypeTransformationProps is not supporting correctly .
   
   .. verify:: Configure a ServiceInterface containing elements using Structure as DataType
      :id: VC_STK_CM_00254
      
      - Configure a ServiceInterface containing elements using Structure as DataType
      - Consider S1 the size of the struct
      - Configure the parameter sizeOfStructLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfStructLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. stake_req:: Setting the byte order of the length field for structs
   :id: STK_CM_10269
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10269_1
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, the attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ shall define the byte order for the length field that shall be inserted in front of the serialized struct for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)

   .. note:: SomeipDataPrototypeTransformationProps is not supporting correctly .

   .. verify:: STK_CM_10311, Byte order of Length Field changeable by configuration
      :id: VC_STK_CM_10269
      
       We can observe a change in the byte order of Length Field when we change the value of `ApSomeipTransformationProps.byteOrder`_.
   
.. stake_req:: Default size of length field for structs
   :id: STK_CM_00255
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00255_1
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ is not set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ is not set, no length field shall be inserted in front of the serialized struct.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)

   .. note:: SomeipDataPrototypeTransformationProps is not supporting correctly.
   
   .. verify:: Configure a ServiceInterface containing elements using Structure as DataType
      :id: VC_STK_CM_00255_1
      
      - Configure a ServiceInterface containing elements using Structure as DataType
      - Ensure that the parameter sizeOfStructLengthField (in TransformationPropsToServiceInterfaceElementMapping) is not configured
      - Ensure that the parameter sizeOfStructLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if no length field inserted in front of the serialized data (check the packet)
   
.. stake_req:: Default byte order for the length field of structs
   :id: STK_CM_10270
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10270_1
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, a byte order of `ByteOrderEnum.mostSignificantByteFirst`_ (i.e., big endian) shall be used for the length field that shall be inserted in front of the serialized associative struct.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. note:: SomeipDataPrototypeTransformationProps is not supporting correctly.

   .. verify:: Byte order of Length Field changeable by configuration
      :id: VC_STK_CM_10270
      
      We can observe a change in the byte order of Length Field when we change the value of `ApSomeipTransformationProps.byteOrder`_.
   
.. stake_req:: Default data type for the length field of structs
   :id: STK_CM_10253
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   
   If :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ defines the data type for the length field of a struct, the data shall be:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfStructLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfStructLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfStructLengthField`_ equals 4

   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: requirement itself
      :id: VC_STK_CM_10253
      
      requirement itself
   
.. stake_req:: Default data type for the length field of structs
   :id: STK_CM_00256
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00256_1
   :securityrelevant: False
   
   If :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_ defines the the data type for the length field of a struct, the data shall be:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfStructLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfStructLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfStructLengthField`_ equals 4

   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing elements using Structure as DataType
      :id: VC_STK_CM_00256
      
      - Configure a ServiceInterface containing elements using Structure as DataType
      - Consider S1 the size of the struct
      - Configure the parameter sizeOfStructLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfStructLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. stake_req:: Scope of length field value for structs
   :id: STK_CM_10218
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10218_1
   :securityrelevant: False
   
   The serializing SOME/IP network binding shall write the size (in bytes) of the serialized struct (without the size of the length field) into the length field of the struct.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing elements using Structure as DataType
      :id: VC_STK_CM_10218
      
      - Configure a ServiceInterface containing elements using Structure as DataType
      - Consider S1 the size of the struct
      - Configure the parameter sizeOfStructLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfStructLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. stake_req:: Length greater than expected struct length
   :id: STK_CM_10219
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   
   If the length is greater than the expected length of a struct (as specified in the data type definition) a deserializing SOME/IP network binding shall only interpret the expected data and skip the unexpected.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: requirement itself
      :id: VC_STK_CM_10219
      
      requirement itself
   
To determine the start of the next expected data following the skipped unexpected part, the SOME/IP network binding can use the supplied length information.

.. _`Serialization of Structs without Length Fields (Example)`:

.. figure:: img/SOME-IP-Serial-Structs.png
   
   Serialization of Structs without Length Fields (Example)
   
.. _`Serialization of Structs with Length Fields (Example)`:

.. figure:: img/SOME-IP-Serial-Structs-Length-Fields.png
   
   Serialization of Structs with Length Fields (Example)
   
.. stake_req:: Definition of TransformationPropsToServiceInterfaceElementMapping.tlvDataIdDefinition
   :id: STK_CM_01046
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_ARA_01046_1
   :securityrelevant: False
   
   
   Regarding the definition of `TransformationPropsToServiceInterfaceElementMapping.tlvDataIdDefinition`_ see [TPS_MANI_01097] and [constr_1594] for details.
   
   (`RS_CM_00204`_, `RS_CM_00205`_, `RS_SOMEIP_00050`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_01046
      
      <Verification criteria text>
   

Structured Datatypes and Arguments with Identifier and optional Members
"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

To achieve enhanced forward and backward compatibility, an additional Data ID can be added in front of struct members or method arguments. The receiver then can skip unknown members/arguments, i.e. where the Data ID is unknown. New members/arguments can be added at arbitrary positions when Data IDs are transferred in the serialized byte stream.

Structs are modeled in the Manifest using :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` of category ``STRUCTURE``  and members are represented by :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>`\ s. Method arguments are represented by ArgumentDataPrototypes.

The assignment of Data IDs is modeled in the Manifest in the context of :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`. Refer to `DOC_TPS_2d_ManifestSpecification`_ for more details.

Moreover, the usage of Data IDs allows describing structs with optional members. Whether a member is optional or not, is defined in the Manifest using the attribute :ref:`CppImplementationDataTypeElement<ARMetaClass_CppImplementationDataTypeElement>`.\ `CppImplementationDataTypeElement.isOptional`_.

Whether an optional member is actually present in the struct or not, is to be determined during runtime. This is realized in the Adaptive Platform using the *ara::core::Optional* class template (see `Optional Data Types`_ Optional Data Types).

In addition to the Data ID, a wire type encodes the datatype of the following member. Data ID and wire type are encoded in a so-called tag.

For more details, please refer to `DOC_PRS_2d_SOMEIPProtocol`_.

.. stake_req:: Wire type for non-dynamic data types
   :id: STK_CM_90443
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SWS_CM_ARA_90443_1
   :securityrelevant: False
   
   
   If :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.isDynamicLengthFieldSize`_ is set to false or is not defined, the serializer shall use wire type 4 for serializing complex types and shall use the fixed size length fields. The size is defined in :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStructLengthField`_, `ApSomeipTransformationProps.sizeOfArrayLengthField`_ or `ApSomeipTransformationProps.sizeOfStringLengthField`_.
   
   (`RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90443
      
      <Verification criteria text>
   
.. stake_req:: Wire type for dynamic data types
   :id: STK_CM_90444
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SWS_CM_ARA_90444_1
   :securityrelevant: False
   
   
   If :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.isDynamicLengthFieldSize`_ is set to true, the transformer shall use wire types 5,6,7 for serializing complex types and shall chose the size of the length field according to this wire type.
   
   (`RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90444

      <Verification criteria text>
   
.. stake_req:: A deserializer shall always be able to handle the wire types 4, 5, 6 and 7
   :id: STK_CM_90445
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SWS_CM_ARA_90445_1
   :securityrelevant: False
   
   
   A deserializer shall always be able to handle the wire types 4, 5, 6 and 7 independent of the setting of :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.isDynamicLengthFieldSize`_.
   
   (`RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90445

      <Verification criteria text>
   
.. stake_req:: Data ID
   :id: STK_CM_90446
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   
   If a Data ID is defined for an :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>` or :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` by means of :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ :ref:`TlvDataIdDefinition<ARMetaClass_TlvDataIdDefinition>`.\ `TlvDataIdDefinition.id`_, a tag shall be inserted in the serialized byte stream.
   
   (`RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90446
      
      <Verification criteria text>
   
Note: regarding existence of Data IDs, refer to `DOC_TPS_2d_ManifestSpecification`_.

Note: regarding existence of length field, refer to `DOC_PRS_2d_SOMEIPProtocol`_.

Rationale: The length field is required to skip unknown members/arguments during deserialization.

.. stake_req:: Byte order for the length field of serialized structs
   :id: STK_CM_90451
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ shall define the byte order for the length field.
   
   (`RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90451
      
      <Verification criteria text>
   
.. stake_req:: Default byte order for the length field of structs
   :id: STK_CM_90452
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not defined, a byte order of mostSignificantByteFirst shall be used for the length field.
   
   (`RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90452
      
      <Verification criteria text>
   
Regarding structure members and serialization examples, refer to `DOC_PRS_2d_SOMEIPProtocol`_.


.. _chap_3a_Strngs__94ccf438:

Strings
"""""""

.. stake_req:: Strings encoding
   :id: STK_CM_10053
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10053_1
   :securityrelevant: False
   
   Strings shall be encoded using Unicode and terminated with a "\0"-character.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: String is terminated with "\0"
      :id: VC_STK_CM_10053
      
      String is terminated with "\0"
   
.. stake_req:: Supported encoding
   :id: STK_CM_10054
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   Different Unicode encoding shall be supported including UTF-8, UTF-16BE, and UTF-16LE. Since these encoding have a dynamic length of bytes per character, the maximum length in bytes is up to three times the length of characters in UTF-8 plus 1 Byte for the termination with a "\0" or two times the length of the characters in UTF-16 plus 2 Bytes for a "\0". UTF-8 character can be up to 6 bytes and an UTF-16 character can be up to 4 bytes.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_, `RS_AP_00136`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10054
      
      <Verification criteria text>
   
.. stake_req:: Responsibility of proper string encoding
   :id: STK_CM_10285
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   
   The application provides the string always in the UTF-8 encoding. The SOME/IP binding has to re-encode the data to the on-the-wire encoding that is configured by :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.stringEncoding`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_, `RS_AP_00136`_)
   
   .. verify:: the string always in the UTF-8 encoding. The SOME/IP binding has to re-encode the data to the on-the-wire encoding
      :id: VC_STK_CM_10285
      
       the string always in the UTF-8 encoding. The SOME/IP binding has to re-encode the data to the on-the-wire encoding
   
.. stake_req:: UTF-16LE and UTF-16BE terminating bytes
   :id: STK_CM_10055
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   UTF-16LE and UTF-16BE strings shall be zero terminated with a "\0" character. This means they shall end with (at least) two 0x00 Bytes.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10055
      
      <Verification criteria text>
   
.. stake_req:: UTF-16LE and UTF-16BE strings length
   :id: STK_CM_10056
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   UTF-16LE and UTF-16BE strings shall have an even length.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10056
      
      <Verification criteria text>
   
.. stake_req:: Odd UTF-16LE and UTF-16BE string length
   :id: STK_CM_10057
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   For UTF-16LE and UTF-16BE strings having an odd length the last byte shall be silently removed by the receiving SOME/IP network binding.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10057
      
      <Verification criteria text>
   
.. stake_req:: Odd UTF-16LE and UTF-16BE string length
   :id: STK_CM_10248
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   In case of UTF-16LE and UTF-16BE strings having an odd length, after removal of the last byte, the two bytes before shall be 0x00 bytes (termination) for a string to be valid.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10248
      
      <Verification criteria text>
   
.. stake_req:: String start byte(BOM)
   :id: STK_CM_10058
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10058_1
   :securityrelevant: False
   
   All strings shall always start with a Byte Order Mark (BOM).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: String starts with BOM
      :id: VC_STK_CM_10058
      
      String starts with BOM
   
For the specification of BOM, see `DOC_RFC_2d_3629`_ and `DOC_RFC_2d_2781`_. Please note that the BOM is used in the serialized strings to achieve compatibility with Unicode.

.. stake_req:: Legacy string serialization
   :id: STK_CM_10459
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The legacy string serialization shall be triggered if a Unicode is detected and attribute :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.implementsLegacyStringSerialization`_ is true.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10459
      
      <Verification criteria text>
   
.. stake_req:: BOM checking by SOME/IP network binding implementation
   :id: STK_CM_10059
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   The receiving SOME/IP network binding implementation shall check the BOM and handle a missing BOM or a malformed BOM as an error by discarding the complete payload and logging the incident (if logging is enabled for the ara::com implementation).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Create a Service containing a data of type String
      :id: VC_STK_CM_10059
      
      - Create a Service containing a data of type String
      - Generate the Serializer-Function and the Deserializer-Function for this data
      - In the generated Serializer-Function change the utf-8 BOM configuration by for instance change the value of the variable targetbuffer
      - Run a test and check that the Deserializer report an error and discard the payload
   
.. stake_req:: BOM addition
   :id: STK_CM_10060
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10060_1
   :securityrelevant: False
   
   The BOM shall be added by the SOME/IP sending network binding implementation.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: The serialized string starts with the BOM
      :id: VC_STK_CM_10060
      
      The serialized string starts with the BOM
   
.. stake_req:: Model representation of UTF-8 Strings
   :id: STK_CM_10242
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   An UTF-8 String shall be represented by an :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>`
   
   - with `Identifiable.category`_ equal to ``STRING`` 
   - which may be mapped to an :ref:`ApplicationDataType<ARMetaClass_ApplicationDataType>` with `Identifiable.category`_ equal to ``STRING``  using a :ref:`DataTypeMap<ARMetaClass_DataTypeMap>`
   - with :ref:`ApplicationPrimitiveDataType<ARMetaClass_ApplicationPrimitiveDataType>`.\ `AutosarDataType.swDataDefProps`_.\ `SwDataDefProps.swTextProps`_.\ `SwTextProps.baseType`_.\ `BaseType.baseTypeDefinition`_.\ `BaseTypeDirectDefinition.baseTypeEncoding`_ set to ``UTF-8``  in case that the :ref:`DataTypeMap<ARMetaClass_DataTypeMap>` is defined.

   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_, `RS_AP_00136`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10242
      
      <Verification criteria text>
   
Please note that according to [1674] the only supported encoding of :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` with `Identifiable.category`_ equal to ``STRING``  is UTF-8.

According to SOME/IP serialized strings start with a length field of 8, 16 or 32 bit which preceeds the actual string data. The value of this length field holds the length of the string including the BOM and any string termination in units of bytes.

.. stake_req:: Default size of length field for strings
   :id: STK_CM_10271
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStringLengthField`_ is set to a value greater 0, a length field shall be inserted in front of the serialized string for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing an element using a String as DataType
      :id: VC_STK_CM_10271
      
      - Configure a ServiceInterface containing an element using a String as DataType
      - Consider S1 the size of the string
      - Configure the parameter sizeOfStringLengthField with a value X greater than 0
      - Check if the first X-Bytes of the serialized data contains the value of S1
   
.. stake_req:: Byte order of length field for strings
   :id: STK_CM_10272
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is set this attribute shall define the byte order for the length field that shall be inserted in front of the serialized string for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10272
      
      <Verification criteria text>
   
.. stake_req:: Size of length field for strings
   :id: STK_CM_10273
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10273_1
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStringLengthField`_ is set to a value greater 0 and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStringLengthField`_ is not set, a length field shall be inserted in front of the serialized struct for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing an element using a String as DataType
      :id: VC_STK_CM_10273
      
      - Configure a ServiceInterface containing an element using a String as DataType
      - Consider S1 the size of the string
      - Configure the parameter sizeOfStringLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfStringLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. stake_req:: Setting byte order for the length field of strings
   :id: STK_CM_10274
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10274_1
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, the attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ shall define the byte order for the length field that shall be inserted in front of the serialized string for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Byte order of Length Field changeable by configuration
      :id: VC_STK_CM_10274
      
      We can observe a change in the byte order of Length Field when we change the value of `ApSomeipTransformationProps.byteOrder`_.
   
.. stake_req:: Default size of length field for strings
   :id: STK_CM_10275
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10275_1
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStringLengthField`_ is not set or set a value of 0 and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStringLengthField`_ is not set or set to a value of 0, a length field of 4 bytes with the data type *uint32* shall be inserted in front of the serialized string.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)

   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.
   
   .. verify:: Configure a ServiceInterface containing an element using a String as DataType
      :id: VC_STK_CM_10275
      
      - Configure a ServiceInterface containing an element using a String as DataType
      - Consider S1 the size of the string
      - Ensure that the parameter sizeOfStringLengthField (in TransformationPropsToServiceInterfaceElementMapping) is not configured
      - Ensure that the parameter sizeOfStringLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first 4-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. stake_req:: Default byte order for the length field of strings
   :id: STK_CM_10276
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10276_1
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, a byte order of `ByteOrderEnum.mostSignificantByteFirst`_ (i.e., big endian) shall be used for the length field that shall be inserted in front of the serialized string.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Byte order of Length Field changeable by configuration
      :id: VC_STK_CM_10276
      
      We can observe a change in the byte order of Length Field when we change the value of `ApSomeipTransformationProps.byteOrder`_.
   
.. stake_req:: Data type of the length field for strings
   :id: STK_CM_10277
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfStringLengthField`_ defines the the data type for the length field of a string, the data shall be:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfStringLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfStringLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfStringLengthField`_ equals 4

   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10277
      
      <Verification criteria text>
   
.. stake_req:: Data type of the length field for strings
   :id: STK_CM_10278
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10278_1
   :securityrelevant: False
   
   If :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfStringLengthField`_ defines the the data type for the length field of a string, the data shall be:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfStringLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfStringLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfStringLengthField`_ equals 4

   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing an element using a String as DataType
      :id: VC_STK_CM_10278
      
      - Configure a ServiceInterface containing an element using a String as DataType
      - Consider S1 the size of the string
      - Configure the parameter sizeOfStringLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfStringLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)

.. stake_req:: Serialization of strings
   :id: STK_CM_10245
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Serialization of strings shall consist of the following steps:
   
   #. Add the Length Field - The value of the length field shall be filled with the number of bytes needed for the string (i.e., the result of *ara::core::String::length()*\ ), including the BOM and any string termination that needs to be added.
   #. Appending BOM right after the length field according to the configured :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.byteOrder`_, if BOM is not already available in the first 3 (UTF-8) bytes of the to be serialized array containing the string. If the BOM is already present, simply copy the BOM into the output buffer.
   #. Perform the re-encoding from UTF-8 to UTF-16 if the on-the-wire encoding is configured as UTF-16 by :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.stringEncoding`_. The re-encoding from UTF-8 to UTF-16BE shall be done if the configured :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.byteOrder`_ is set to `ByteOrderEnum.mostSignificantByteFirst`_. The re-encoding rom UTF-8 to to UTF-16LE shall be done if the configured :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.byteOrder`_ is set to `ByteOrderEnum.mostSignificantByteLast`_.
   #. Copying the string data into the output buffer.
   #. Termination of the string with ``0x00`` \ (UTF-8) or ``0x0000``  (UTF-16) if not terminated yet by appending ``0x00`` \ (UTF-8) or ``0x0000``  (UTF-16).

   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_, `RS_AP_00136`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10245
      
      <Verification criteria text>
   
.. stake_req:: Deserialization of strings
   :id: STK_CM_10247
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

   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_, `RS_AP_00136`_)
   
   .. verify:: requirement itself
      :id: VC_STK_CM_10247
      
      requirement itself
   

Vectors and arrays
""""""""""""""""""

SOME/IP supports arrays with static and dynamic length but there is no definition of vectors on this abstraction level. Therefore, vectors are mapped to arrays with dynamic length. The SOME/IP specification requires to add a length field of 8, 16 or 32 bit in front of data structures with dynamic length. The length field of arrays describes the total number of bytes. Note that this section uses only the term array which can also be used to realize vectors.

.. stake_req:: Missing size of array length field
   :id: STK_CM_00257
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00257
   :securityrelevant: False
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is set to a value equal to 0, no length field shall be inserted in front of the serialized array for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_. -- Note that omitting the length field by setting `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ to 0 is only allowed for arrays with static length (i.e., fixed length arrays) though (see also [constr_3447]).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing an element using an Array as DataType
      :id: VC_STK_CM_00257
      
      - Configure a ServiceInterface containing an element using an Array as DataType
      - Consider S1 the size of the Array
      - Configure the parameter sizeOfArrayLengthField (via SomeipTransformationProps) with a value equal to 0
      - Check (with the function computeSerializedSize) if the SerializedSize is equal S1
   
.. stake_req:: Size of the length field for arrays
   :id: STK_CM_10256
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is set to a value greater 0, a length field shall be inserted in front of the serialized array for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10256
      
      <Verification criteria text>
   
.. stake_req:: Setting byte order for the length field of strings
   :id: STK_CM_10279
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is set this attribute shall define the byte order for the length field that shall be inserted in front of the serialized array for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10279
      
      <Verification criteria text>
   
.. stake_req:: Default size of the length field for arrays
   :id: STK_CM_00258
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00258_1
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is set to a value equal to 0 and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is not set, no length field shall be inserted in front of the serialized array for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_. -- Note that omitting the length field by setting `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ to 0 is only allowed for arrays with static length (i.e., fixed length arrays) though (see also [constr_3447]).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing an element using an Array as DataType
      :id: VC_STK_CM_00258
      
      - Configure a ServiceInterface containing an element using an Array as DataType
      - Configure the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value equal to 0
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if no length field inserted in front of the serialized data (check the packet)
   
.. stake_req:: Setting size of the length field for arrays
   :id: STK_CM_00259
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00259_1
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is set to a value greater 0 and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is not set, a length field shall be inserted in front of the serialized array for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)

   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.
   
   .. verify:: Configure a ServiceInterface containing an element using an Array as DataType
      :id: VC_STK_CM_00259
      
      - Configure a ServiceInterface containing an element using an Array as DataType
      - Consider S1 the size of the array
      - Configure the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. stake_req:: Setting the byte order for size of length field for arrays
   :id: STK_CM_10280
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10280_1
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, the attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ shall define the byte order for the length field that shall be inserted in front of the serialized array for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Byte order of Length Field changeable by configuration
      :id: VC_STK_CM_10280
      
      We can observe a change in the byte order of Length Field when we change the value of `ApSomeipTransformationProps.byteOrder`_.
   
.. stake_req:: Default size of the length field for arrays
   :id: STK_CM_10258
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10258_1
   :securityrelevant: False
   
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is not set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is not set, a length field of 4 bytes with the data type *uint32* shall be inserted in front of the serialized array.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.
   
   .. verify:: Configure a ServiceInterface containing an element using an Array as DataType
      :id: VC_STK_CM_10258
      
      - Configure a ServiceInterface containing an element using an Array as DataType
      - Consider S1 the size of the array
      - Configure a ServiceInterface containing an element using a Vector as DataType
      - Consider S2 the size of the vector
      - Ensure that the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) is not configured
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first 4-Bytes of the serialized data contains the value of S1 (check the packet)
      - Check if the first 4-Bytes of the serialized data contains the value of S2 (check the packet)
   
.. stake_req:: Default byte order of length field for arrays
   :id: STK_CM_10281
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10281_1
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, a byte order of `ByteOrderEnum.mostSignificantByteFirst`_ (i.e., big endian) shall be used for the length field that shall be inserted in front of the serialized array.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)

   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Byte order of Length Field changeable by configuration
      :id: VC_STK_CM_10281
      
      Check that the byte order is automatically set to big endian when attributes `ApSomeipTransformationProps.byteOrder`_ are not set.
   
.. stake_req:: Datatype for the length field of arrays
   :id: STK_CM_10257
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ defines the the data type for the length field of a array, the data shall be:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 4

   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10257
      
      <Verification criteria text>
   
.. stake_req:: Datatype for the length field of arrays
   :id: STK_CM_00260
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00260_1
   :securityrelevant: False
   
   If :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ defines the the data type for the length field of a array, the data shall be:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 4

   (`RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing an element using an Array as DataType
      :id: VC_STK_CM_00260
      
      - Configure a ServiceInterface containing an element using an Array as DataType
      - Consider S1 the size of the array
      - Configure the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. stake_req:: Serializing arrays
   :id: STK_CM_10076
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10076_1
   :securityrelevant: False
   
   A array shall be serialized as the concatenation of the following elements:
   
   - the length indicator which holds the length (in bytes) of the following array
   - the array which contains the serialized elements of the array

   where the size of the length field shall be determined as specified by :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ which applies to the array
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: The serialized array contains a length field and elements of the serialized array
      :id: VC_STK_CM_10076
      
      The serialized array contains a length field and elements of the serialized array
   
.. stake_req:: Vector representation
   :id: STK_CM_10234
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10234_1
   :securityrelevant: False
   
   A vector is represented in adaptive platform by a :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` with the category ``VECTOR`` . The payload is defined by a `CppImplementationDataType.templateArgument`_ that points with the `CppTemplateArgument.templateType`_ reference to the data type of elements that are contained in the vector. Note that vectors are realized with dynamic sized arrays on SOME/IP level.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing an element using a CppImplementationDataType of a category VECTOR
      :id: VC_STK_CM_10234
      
      - Configure a ServiceInterface containing an element using a CppImplementationDataType of a category VECTOR
      - Check in the generated ImplementationType header file if a vector type (ara::core::Vector<size>) is generated
      - Check if SOME/IP event message of vector type is transmitted/received correctly
   
.. stake_req:: Array representation
   :id: STK_CM_10235
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10235_1
   :securityrelevant: False
   
   An array is represented in adaptive platform by an :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` with the category ``ARRAY`` . The payload is defined by a `CppImplementationDataType.templateArgument`_ that points with the `CppTemplateArgument.templateType`_ reference to the data type of elements that are contained in the array. Note that :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` with the category ``ARRAY``  are realized with fixed length arrays on SOME/IP level.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing an element using a CppImplementationDataType of a category ARRAY
      :id: VC_STK_CM_10235
      
      - Configure a ServiceInterface containing an element using a CppImplementationDataType of a category ARRAY
      - Check in the generated ImplementationType header file if a vector type (ara::core::array<...>) is generated
      - Check if SOME/IP event message of array type is transmitted/received correctly
   
In case of nested arrays, the same scheme applies.

.. stake_req:: Setting the size of the length field for arrays
   :id: STK_CM_10222
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10222_1
   :securityrelevant: False
   
   The serializing SOME/IP network binding shall write the size (in bytes) of the serialized array (without the size of the length field) into the length field.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing an element using an Array as DataType
      :id: VC_STK_CM_10222
      
      - Configure a ServiceInterface containing an element using an Array as DataType
      - Consider S1 the size of the array
      - Configure the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   
The layout of arrays with dynamic length is shown in  `One-dimensional arrays (Example)`_ and Figure `Multi-dimensional arrays (Example)`_ where ``L_1``  and ``L_2``  denote the length in bytes. The serialization of one- and multi-dimensional dynamic length arrays is described in the next two subchapters.


.. _One-dimensional:

**One-dimensional**

A one-dimensional array carries a number of elements of the same type.

.. _`One-dimensional arrays (Example)`:

.. figure:: img/SOME-IP-Serial-Array-dynamic-1dim.png
   
   One-dimensional arrays (Example)
   
.. stake_req:: Serializing one-dimensional array
   :id: STK_CM_10070
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10070_1
   :securityrelevant: False
   
   A one-dimensional array shall be serialized by concatenating the arrays elements in order.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing an element using an One-dimensional Array of “N” elements as DataType
      :id: VC_STK_CM_10070
      
      - Configure a ServiceInterface containing an element using an One-dimensional Array of “N” elements as DataType
      - Consider K the number of byte of the DataType of the array-element
      - Configure the parameter sizeOfArrayLengthField with a value equal to X
      - Check in the serialized data if the contains of the byte (X+N to X+N+K) correspond to the N-th element of the array
   

.. _Multi-dimensional:

**Multi-dimensional**

.. stake_req:: Serializing multi-dimensional array
   :id: STK_CM_10072
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   The serialization of multi-dimensional arrays shall happen in depth-first order.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Create a Multi-Dimensional Array DataType
      :id: VC_STK_CM_10072
      
      - Create a Multi-Dimensional Array DataType
      - Create an object of type T and serialize it
      - Check in the serialized data if the values of the array at index n of T are before the values of the array at index n+1
   
.. _`Multi-dimensional arrays (Example)`:

.. figure:: img/SOME-IP-Serial-Array-dynamic-2dim.png
   
   Multi-dimensional arrays (Example)
   
In case of multi-dimensional dynamic length arrays, each array (serialized as SOME/IP array) needs to have its own length field. See ``L_1``  and ``L_2``  in Figure `Multi-dimensional arrays (Example)`_.


.. _chap_3a_Assive_Maps__da49b447:

Associative Maps
""""""""""""""""

Associative map is modeled as :ref:`StdCppImplementationDataType<ARMetaClass_StdCppImplementationDataType>` with `Identifiable.category`_ ASSOCIATIVE_MAP in the Manifest. As stated in the AUTOSAR Manifest Specification `DOC_TPS_2d_ManifestSpecification`_ the \`\`natural'' language binding in C++ for an associative map is *ara::core::Map<key_type,value_type>* where *key_type* is the data type used for the key of a map element and *value_type* is the data type for the value of a map element. Hereby *key_type* and *value_type* are derived from defined :ref:`CppTemplateArgument<ARMetaClass_CppTemplateArgument>`\ s aggregated by the *Associative Map Cpp Implementation Data Type*. Please see [SWS_LBAP_00023] for more details.

.. stake_req:: Serialization of an associative map
   :id: STK_CM_10261
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10261_1
   :securityrelevant: False
   
   As far as serialization is concerned the serialized representation of an associative map shall consist of the following parts without any intermediate padding:
   
   - **Length field:** A length field describing the size of the associative map excluding the length field itself in units of bytes.
   - **Elements:** The individual map elements themselves

   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)

   .. verify:: Check that ASSOCIATIVE_MAP can be used in Manifest and that it's bound to C++ ara::core::Map<key_type,value_type>
      :id: VC_STK_CM_10261

      Create Manifest which contains ASSOCIATIVE_MAP and check that it's bound to C++ ara::core::Map<key_type,value_type>
   
.. stake_req:: Insertion of an associative map length field
   :id: STK_CM_10262
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10262_1
   :securityrelevant: False
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is set to a value greater 0, a length field shall be inserted in front of the serialized associative map for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_. -- Note that omitting the length field by setting `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ to 0 is only allowed for arrays with static length (i.e., fixed length arrays) though (see also [constr_3447]).
   
   (`RS_CM_00204`_, `RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Check that serialized associated map contains length field in front if sizeOfArrayLengthField value is greater than 0
      :id: VC_STK_CM_10262

      After configuration of SomeipDataPrototypeTransformationProps.someipTransformationProps.sizeOfArrayLengthField with a value greater than 0, the serialized associated map must contain a length field in front
   
.. stake_req:: Setting the byte order for size of the length field for associative maps
   :id: STK_CM_10282
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is set this attribute shall define the byte order for the length field that shall be inserted in front of the serialized associative map for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Check that the length field is using the byte order defined by SomeipDataPrototypeTransformationProps.someipTransformationProps.byteOrder
      :id: VC_STK_CM_10282

      Check that the length field is using the byte order defined by SomeipDataPrototypeTransformationProps.someipTransformationProps.byteOrder 
   
.. stake_req:: Setting the size of the length field for associative maps
   :id: STK_CM_00264
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00264_1
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is set to a value greater 0 and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is not set, a length field shall be inserted in front of the serialized associative map for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_. -- Note that omitting the length field by setting `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ to 0 is only allowed for arrays with static length (i.e., fixed length arrays) though (see also [constr_3447]).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)

   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.
   
   .. verify:: Configure a ServiceInterface containing an element using a Map as DataType
      :id: VC_STK_CM_00264
      
      - Configure a ServiceInterface containing an element using a Map as DataType
      - Consider S1 the size of the map
      - Configure the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. stake_req:: Setting the byte order for size of the length field for associative maps
   :id: STK_CM_10283
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10283_1
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, the attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ shall define the byte order for the length field that shall be inserted in front of the serialized associative map for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined via :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Byte order of Length Field changeable by configuration
      :id: VC_STK_CM_10283
      
      We can observe a change in the byte order of Length Field when we change the value of `ApSomeipTransformationProps.byteOrder`_.
   
.. stake_req:: Insertion of an associative map length field
   :id: STK_CM_10267
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10267_1, SWS_CM_EXT_10267_2
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is not set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is not set, a length field of 4 bytes with the data type *uint32* shall be inserted in front of the serialized associative map.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)

   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.
   
   .. verify:: Configure a ServiceInterface containing an element using a Map as DataType
      :id: VC_STK_CM_10267
      
      - Configure a ServiceInterface containing an element using a Map as DataType
      - Consider S1 the size of the map
      - Ensure that the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) is not configured
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first 4-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. stake_req:: Default byte order for size of the length field for associative maps
   :id: STK_CM_10284
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10284_1, SWS_CM_EXT_10284_2
   :securityrelevant: False
   
   If attribute :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set and attribute :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.byteOrder`_ is not set, a byte order of `ByteOrderEnum.mostSignificantByteFirst`_ (i.e., big endian) shall be used for the length field that shall be inserted in front of the serialized associative map.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Byte order of Length Field changeable by configuration
      :id: VC_STK_CM_10284
      
      We can observe a change in the byte order of Length Field when we change the value of `ApSomeipTransformationProps.byteOrder`_.
   
.. stake_req:: Size of the associative map length field
   :id: STK_CM_10264
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10264
   :securityrelevant: False
   
   If :ref:`SomeipDataPrototypeTransformationProps<ARMetaClass_SomeipDataPrototypeTransformationProps>`.\ `SomeipDataPrototypeTransformationProps.someipTransformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ defines the the data type for the length field of an associative map, the data shall be:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 4

   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. note:: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.

   .. verify:: Check the size of length field is according with the values defined for SomeipDataPrototypeTransformationProps.someipTransformationProps.sizeOfArrayLengthField
      :id: VC_STK_CM_10264

      After configuration of SomeipDataPrototypeTransformationProps.someipTransformationProps.sizeOfArrayLengthField, check that the size of length field is according to the values defined
   
.. stake_req:: Datatype for the length field of associative maps
   :id: STK_CM_00265
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00265_1
   :securityrelevant: False
   
   If :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>`.\ `TransformationPropsToServiceInterfaceElementMapping.transformationProps`_.\ `ApSomeipTransformationProps.sizeOfArrayLengthField`_ defines the the data type for the length field of an associative map, the data shall be:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfArrayLengthField`_ equals 4

   (`RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing an element using a Map as DataType
      :id: VC_STK_CM_00265
      
      - Configure a ServiceInterface containing an element using a Map as DataType
      - Consider S1 the size of the map
      - Configure the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. stake_req:: Serialization of associative map elements
   :id: STK_CM_10265
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10265_1
   :securityrelevant: False
   
   The individual elements of the associative map shall be serialized as a sequence of key-value pairs without any *additional* intermediate padding. Hereby the *key* attribute of an element shall be serialized first followed by the *value* attribute of this element.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Check that the associative map is serialized in the correct sequence. Key attribute first followed by Value attribute.
      :id: VC_STK_CM_10265

      The serialized payload of associative map should have the following structure {[Length Field] [Key1] [Value1] [Key2] [Value2] ... }
   
Table `table_3a_exampleMap`_ illustrates the serialized form of an example map consisting of 3 elements where each element consists of a key-value pair of type *uint16* each. The `ApSomeipTransformationProps.sizeOfArrayLengthField`_ is set to 4 bytes.


.. _table_3a_exampleMap:
   
   +------------------------+
   | length field = 4 Bytes |
   +---------------+--------+
   | key0          | value0 |
   +---------------+--------+
   | key1          | value1 |
   +---------------+--------+
   | key2          | value2 |
   +---------------+--------+

.. stake_req:: Applicability of mandatory padding after variable length data elements
   :id: STK_CM_10266
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Any mandatory padding (see [TPS_MANI_03107] and [TPS_MANI_03073]) after variable length data elements (see [[TPS_MANI_03103], [TPS_MANI_03104], [TPS_MANI_03117] and [TPS_MANI_03105]) shall be applied after the serialized *key* attribute as well as after the *value* attribute in case the respective attributes is typed by a variable length data type. This requirement does not apply for the serialization of extensible structs and methods.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10266
      
      <Verification criteria text>
   
(see chapter :ref:`Structured Data Types (structs)<chap_3a_StructuredDataTypes>`\ )

Note: Adhering to [:need:`STK_CM_10266`] is essential to ensure interoperability with the AUTOSAR classic platform where maps may be modelled as :ref:`ApplicationArrayDataType<ARMetaClass_ApplicationArrayDataType>` with a `ApplicationArrayDataType.dynamicArraySizeProfile`_ of *VSA_LINEAR* where each array element is an :ref:`ApplicationRecordDataType<ARMetaClass_ApplicationRecordDataType>` of variable length and thus [TPS_SYST_02126] applies to the individual :ref:`ApplicationRecordElement<ARMetaClass_ApplicationRecordElement>`\ s.


Variants
""""""""

A Variant (type-safe union) can contain different types of elements. For example, if one defines a Variant of type uint8 and type uint16, the Variant shall carry an element of uint8 or uint16. When using different types of elements the alignment of subsequent parameters may be distorted. To resolve this, padding might be needed.

.. stake_req:: Serialization layout of Variants
   :id: STK_CM_10088
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10088_1, SWS_CM_EXT_10088_2, SWS_CM_EXT_10088_3
   :securityrelevant: False
   
   The default serialization layout of Variants are specified by the union data type in SOME/IP which is shown in Table `tab_3a_serLayoutUnion`_.
   
   (`RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. note:: Padding is not yet supported

   .. verify:: Check that the serialization layout of Variant is the same as specified for union data type in SOME/IP
      :id: VC_STK_CM_10088

      - Check that the serialization layout of Variant is the same as specified for union data type in SOME/IP
      - Check if the elements of the serialized data are aligned with the values configured in the alignment parameter (check the packet)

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

.. stake_req:: Variant length field
   :id: STK_CM_10254
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10254_1
   :securityrelevant: False
   
   If attribute `ApSomeipTransformationProps.sizeOfUnionLengthField`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is set to a value greater 0, a length field shall be inserted in front of the serialized Variant for which the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` is defined.
   
   (`RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing elements using a Variant as DataType
      :id: VC_STK_CM_10254

      - Configure a ServiceInterface containing elements using a Variant as DataType
      - Consider S1 the size of the variant
      - Configure the parameter sizeOfUnionLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfUnionLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. stake_req:: Variant length field data type
   :id: STK_CM_10255
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10255_1
   :securityrelevant: False
   
   If :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.sizeOfUnionLengthField`_ is present for a Variant specified the data type of the length field for the Variant shall be determined by the value of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.sizeOfUnionLengthField`_:
   
   - *uint8* if `ApSomeipTransformationProps.sizeOfUnionLengthField`_ equals 1
   - *uint16* if `ApSomeipTransformationProps.sizeOfUnionLengthField`_ equals 2
   - *uint32* if `ApSomeipTransformationProps.sizeOfUnionLengthField`_ equals 4

   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing elements using a Variant as DataType
      :id: VC_STK_CM_10255

      - Configure a ServiceInterface containing elements using a Variant as DataType
      - Consider S1 the size of the variant
      - Configure the parameter sizeOfUnionLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfUnionLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. stake_req:: Serialized Variant size
   :id: STK_CM_10226
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10226_1, SWS_CM_EXT_10226_2
   :securityrelevant: False
   
   The serializing SOME/IP network binding shall write the size (in bytes) of the serialized Variant (including padding bytes but without the size of the length field and type field) into the length field of the Variant. This requirement does not apply for the serialization of extensible structs and methods.
   
   (`RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)

   .. note:: Padding is not supported.
   
   .. verify:: Check that value from the length field is equal with the size of the serialized Variant 
      :id: VC_STK_CM_10226

      Check that value from the length field is equal with the size of the serialized Variant 
   
(see chapter :ref:`Structured Data Types (structs)<chap_3a_StructuredDataTypes>`\ )

.. stake_req:: Length greater than expected Variant length
   :id: STK_CM_10227
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10227_1
   :securityrelevant: False
   
   If the length is greater than the expected length of a Variant a deserializing SOME/IP network binding shall only interpret the expected data and skip the unexpected.
   
   (`RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Check that deserializing SOME/IP network binding is only interpreting the expected data
      :id: VC_STK_CM_10227

      Check that deserializing SOME/IP network binding is only interpreting the expected data
   
To determine the start of the next expected data following the skipped unexpected part, the SOME/IP network binding can use the supplied length information.

The type field describes the type of the element. The length of the type field can be 32, 16, 8 or 0 bits.

.. stake_req:: Data type for the length field of variants
   :id: STK_CM_10250
   :status: in clarification
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The data type of the type field of a Variant shall be determined using the *ara::core::Variant::index()* member function. The Variant template class is specified in `DOC_SWS_2d_AdaptivePlatformCore`_.
   
   (`RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. note:: It is unclear why COM needs the datatype here. Also the heading and the content of the requirement do not fit.
   
.. stake_req:: Value of the variant type field
   :id: STK_CM_10251
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10251_1
   :securityrelevant: False
   
   The value of the type field shall be set to the value which is returned by the *ara::core::Variant::index()* member function and incremented by 1. 
   
   Note: The *ara::core::Variant::index()* member function returns a zero-based index of the element hold in the Variant. A negative index represents a valueless Variant.
   
   (`RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Check that the serialization/deserialization is done based on ara::core::Variant::index()
      :id: VC_STK_CM_10251

      Check that the serialization/deserialization is done based on ara::core::Variant::index()
   
.. stake_req:: Possible values of the variant type field
   :id: STK_CM_10098
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10098_1, SWS_CM_EXT_10098_2
   :securityrelevant: False
   
   Possible values of the type field are defined by the elements of the Variant. The types are encoded in ascending order starting with 1 reusing the index encoding format of the Variant incremented by 1. The encoded value 0 is reserved for the NULL type - i.e. a valueless (empty) Variant.
   
   (`RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. note:: Valueless Variant is not supported.

   .. verify:: Check that the type field value is according to the type of Variant serialized
      :id: VC_STK_CM_10098

      Check that the type field value is according to the type of Variant serialized
   
.. stake_req:: Serialization of variant types
   :id: STK_CM_10099
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The element is serialized depending on the type in the type field. This also defines the length of the data. All bytes behind the data that are covered by the length, are padding. The deserializer shall skip the padding bytes by calculating the required number according to the formula given in [:need:`STK_CM_10088`].
   
   (`RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10099
      
      <Verification criteria text>
   
.. stake_req:: Data type for size of union field
   :id: STK_CM_10230
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10230_1
   :securityrelevant: False
   
   If :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.sizeOfUnionTypeSelectorField`_ is present for a specified Variant, the data type of the type selector field for the Variant shall be determined by the value of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.\ `ApSomeipTransformationProps.sizeOfUnionTypeSelectorField`_:
   
   - uint8 if `ApSomeipTransformationProps.sizeOfUnionTypeSelectorField`_ equals 1
   - uint16 if `ApSomeipTransformationProps.sizeOfUnionTypeSelectorField`_ equals 2
   - uint32 if `ApSomeipTransformationProps.sizeOfUnionTypeSelectorField`_ equals 4

   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: Configure a ServiceInterface containing elements using a Variant as DataType
      :id: VC_STK_CM_10230
      
      - Configure a ServiceInterface containing elements using a Variant as DataType
      - Configure the parameter sizeOfUnionTypeSelectorField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      - Ensure that the parameter sizeOfUnionTypeSelectorField (in SomeipDataPrototypeTransformationProps) is not configured
      - Check if length of type field of the serialized data is equal to the value of X (check the packet)
   

Example: Variant of uint8/uint16 both padded to 32 bit
""""""""""""""""""""""""""""""""""""""""""""""""""""""

In this example a length of the length field is specified as 32 bits. The Variant shall support a uint8 and a uint16 as elements. Both are padded to the 32 bit boundary (length=4 Bytes).

A uint8 will be serialized like this:

   
   +----------------------------------------------------+
   | Length = 4 Bytes                                   |
   +----------------------------------------------------+
   | Type = 1                                           |
   +-------+--------------+--------------+--------------+
   | uint8 | Padding 0x00 | Padding 0x00 | Padding 0x00 |
   +-------+--------------+--------------+--------------+

A uint16 will be serialized like this:

   
   +--------------------------------------+
   | Length = 4 Bytes                     |
   +--------------------------------------+
   | Type = 2                             |
   +--------+--------------+--------------+
   | uint16 | Padding 0x00 | Padding 0x00 |
   +--------+--------------+--------------+


Segmentation of SOME/IP messages
""""""""""""""""""""""""""""""""

.. stake_req:: event message segmentation
   :id: STK_CM_10454
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10454
   :securityrelevant: False
   
   If the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>` aggregates :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.maximumSegmentLength`_ *the SOME/IP event message* shall be transmitted/received using segmentation as described in [PRS_SOMEIP_00720] and following. If a :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.separationTime`_ is provided, it shall be considered on sender side.
   
   (`RS_SOMEIP_00051`_)

   .. verify:: SOME/IP event message is transmitted/received correctly
      :id: VC_STK_CM_10454
      
      SOME/IP event message is transmitted/received correctly. The separationTime is considered on the sender side if it is provided. 
   
.. stake_req:: method request message segmentation
   :id: STK_CM_10455
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10455
   :securityrelevant: False
   
   If the :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>` aggregates :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`.\ `SomeipMethodDeployment.maximumSegmentLengthRequest`_ *the SOME/IP request message* shall be transmitted/received using segmentation as described in [PRS_SOMEIP_00720] and following. If a :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`.\ `SomeipMethodDeployment.separationTimeRequest`_ is provided, it shall be considered on sender side.
   
   (`RS_SOMEIP_00051`_)
 
   .. verify:: SOME/IP request message is transmitted/received correctly
      :id: VC_STK_CM_10455
      
      SOME/IP request message is transmitted/received correctly. The separationTimeRequest is considered on the sender side if it is provided. 
   
.. stake_req:: Message segmentation for the get and set methods of fields
   :id: STK_CM_10456
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   For the *get and set methods* aggregated by a :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>` [:need:`STK_CM_10455`] shall apply. For the *notifier* aggregated by a :ref:`SomeipFieldDeployment<ARMetaClass_SomeipFieldDeployment>` [:need:`STK_CM_10454`] shall apply.
   
   (`RS_SOMEIP_00051`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10456
      
      <Verification criteria text>
   
.. stake_req:: Small messages segmentation
   :id: STK_CM_10457
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10457
   :securityrelevant: False
   
   For messages that would fit into one segment no segmentation (i.e. no *TP-Header*\ ) shall be applied.
   
   (`RS_SOMEIP_00051`_)
   
   .. verify:: Messages that fits into one segment has no segmentation
      :id: VC_STK_CM_10457
      
      Messages that fits into one segment has no segmentation.

.. stake_req:: SomeIpBurstTransmission
   :id: STK_CM_10445
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If parameter :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.burstSize`_, :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`.\ `SomeipMethodDeployment.burstSizeRequest`_ or :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`.\ `SomeipMethodDeployment.burstSizeResponse`_ is set to a value > 1 and the corresponding message is segmented no separationTime shall be applied for this number of segments. If not configured, *SeparationTime* will be applied between all frames.
   
   (`RS_SOMEIP_00051`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10445
      
      <Verification criteria text>
   
Note: If *burstSize* is set on receiver side it can be used to optimize buffer handling for reception of bursts.


Marker Interface
^^^^^^^^^^^^^^^^

On the AUTOSAR adaptive platform there are use-cases for the utilization of a ServiceInterface that does not have any method, event, or field defined. In other words, the existence of a ServiceInterface by itself represents a valid semantics that has a value on its own.

A service instance that corresponds to such a ServiceInterface may be offered with the mere intention to signal that the ECU that provides the service instance is becoming ready for something. So the SOME/IP Service Discovery mechanism is used to indicate the readiness. But for the communication not SOME/IP but a different protocol will be used.

For example an ECU may indicate with a service offer that it is ready to being diagnosed. A tester could then take the existence of the offer as an indication to initiate a connection to the respective ECU.

.. stake_req:: Handling of an ServiceInterface that does not contain any events, methods, or fields
   :id: STK_CM_10458
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10458_1, SWS_CM_EXT_10458_2
   :securityrelevant: False
   
   If a :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` is defined for a ServiceInterface that does not contain any events, methods, or fields and a :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` is defined in the *ServiceInstanceManifest* that points to the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` in the role serviceInterface then:
   
   - the ServiceInterface shall be offered over SOME/IP as defined by [:need:`STK_CM_00203`] which means that the Endpoint Option shall include the IP-Address, Port Number and Protocol as defined by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>`
   - the Server shall not create a UDP/TCP socket and shall not bind any socket to the configured server address

   (`RS_CM_00101`_)
   
   .. note:: The following are not yet supported:

      - The Server shall not create a UDP/TCP socket and shall not bind any socket to the configured server address

   .. verify:: ServiceInterface that does not contain any events, methods, or fields is handled correctly
      :id: VC_STK_CM_10458

      ServiceInterface that does not contain any events, methods, or fields are defined by the following conditions:
      -  The Endpoint Option includes the IP-Address, Port Number and Protocol as defined by the ProvidedSomeipServiceInstance
      -  The Server shall not create a UDP/TCP socket and shall not bind any socket to the configured server address
   

Signal-Based Network binding
----------------------------

The applications on the adaptive platform communicate with each other in a service-oriented manner. When exchanging information with software components executed on an AUTOSAR classic platform which make use of signal-based communication, a conversion between this signal-based communication and the service-oriented communication needs to take place. Hereby the signals of a received signal-based communication is being made available as elements of a provided :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`. The signals of a sent signal-based communication are being made available as elements of a required :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`. The conversion between signal-based communication and service-oriented communication may be performed by a software component on an AUTOSAR classic platform gateway ECU or by an adaptive application on an AUTOSAR adaptive platform :ref:`Machine<ARMetaClass_Machine>`.

There are two approaches how the signal-based information is made available at the adaptive AUTOSAR :ref:`Machine<ARMetaClass_Machine>`:

- _`Signal-Based SOME/IP` Network binding (see section `Signal-Based SOME/IP Network binding`_\ )
- _`Signal-Based Static` Network binding (see section `nwbinding_3a_signalBasedStatic`_\ )


Signal-Based SOME/IP Network binding
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The `Signal-Based SOME/IP`_ network binding is currently a specialization of the *SOME/IP* network binding and many aspects of the *SOME/IP* network binding are re-used. Instead of replicating many specification items from the *SOME/IP* network binding the approach of this `Signal-Based SOME/IP`_ network binding chapter is to replicate the chapter structure. Specification items which are applicable to the `Signal-Based SOME/IP`_ network binding are just referenced, specification items which are NOT applicable to the `Signal-Based SOME/IP`_ network binding are explicitly excluded (via reference), and changed specification items are marked and the origin is referenced.

One major difference between the SOME/IP network binding and the `Signal-Based SOME/IP`_ network binding is the serialization technology. While the SOME/IP network binding only supports SOME/IP serialized payload the `Signal-Based SOME/IP`_ network binding supports the signal-based serialization of Classic platform COM-Stack as well as the SOME/IP serialization of payload (in order to support mixed use-cases).

.. stake_req:: Definition of serialization technology
   :id: STK_CM_11269
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   The serialization technology is defined by the attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_. If the attribute is set to `SerializationTechnologyEnum.signalBased`_ then the signal-service-translation is responsible for the handling of the serialization. If the attribute is set to `SerializationTechnologyEnum.someip`_ then the SOME/IP serializer is responsible for the handling of the serialization.
   
   (`RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11269
      
      <Verification criteria text>
   
See also chapter :ref:`Serialization of Payload<chap_3a_sstserialization>` and chapter :ref:`Serialization of Payload<chap_3a_someipserialization>`.

In figure `Example serialization settings`_ an example of a mixed serialized service is illustrated. The event *x* is defined to use `SerializationTechnologyEnum.someip`_ `SomeipEventDeployment.serializer`_ while event *y* is defined to use `SerializationTechnologyEnum.signalBased`_ `SomeipEventDeployment.serializer`_. Both are part of one service and share the service discovery and general event handling.

.. _`Example serialization settings`:

.. figure:: img/SignalBasedNetworkBinding.png
   
   Example serialization settings
   
The modeling of the signal-based communication and the mapping between the individual elements of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` to the corresponding :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>`\ s is defined in the chapter \`\`Signal-based communication'' in `DOC_TPS_2d_ManifestSpecification`_.

.. stake_req:: Mix of signal-based and SOME/IP communication
   :id: STK_CM_10174
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   A combination of signal-based network binding and SOME/IP network binding shall be possible in a way to support the reception of a mix of signal-based communication and SOME/IP communication within a single UDP datagram or a single TCP stream on one UDP/TCP socket. Such a mix can occur when using `DOC_SWS_2d_SocketAdaptor`_ with enabled PDU-header option on the sender side.
   
   (`RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10174
      
      <Verification criteria text>
   
This allows to define the transport of messages from several services on the same socket, regardless of the serialization setting. Thus messages using the pure SOME/IP network binding can be transported together with messages using the signal-based network binding on the same socket.

Also one service - which consists of events with different serialization technologies (i.e. `SerializationTechnologyEnum.someip`_ and `SerializationTechnologyEnum.signalBased`_\ ) - shall be able to be transported on the same socket (this is covered by the signal-based network binding).

Based on [:need:`STK_CM_10000`]:

.. stake_req:: STK_CM_80001
   :id: STK_CM_80001
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   The signal-based network binding shall implement the SOME/IP Service Discovery Protocol defined in `DOC_PRS_2d_SOMEIPServiceDiscoveryProtocol`_ and the SOME/IP Protocol defined in `DOC_PRS_2d_SOMEIPProtocol`_ (except for the serialization of signal-based payload).
   
   (`RS_CM_00204`_, `RS_CM_00205`_, `RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80001
      
      <Verification criteria text>
   
[:need:`STK_CM_10013`] applies.

This means that Length and Type fields shall be always in network byte order.

Based on [:need:`STK_CM_10172`]:

.. stake_req:: Byte order for signal-based network binding with SOME/IP serialization
   :id: STK_CM_80003
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.someip`_ then 
   
   the byte order of the parameters inside the payload shall be defined by `ApSomeipTransformationProps.byteOrder`_ of :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>`.
   
   (`RS_CM_00204`_, `RS_SOMEIP_00026`_, `RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80003
      
      <Verification criteria text>
   
.. stake_req:: Byte order for signal-based network binding with signal-based serialization
   :id: STK_CM_80004
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then 
   
   the byte order of the parameters inside the payload shall be defined by the respective `ISignalToIPduMapping.packingByteOrder`_ of :ref:`ISignalToIPduMapping<ARMetaClass_ISignalToIPduMapping>` and 
   
   by the `PduToFrameMapping.packingByteOrder`_ of :ref:`PduToFrameMapping<ARMetaClass_PduToFrameMapping>`.
   
   (`RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80004
      
      <Verification criteria text>
   
[:need:`STK_CM_10240`] applies.


.. _chap_3a_sstServiceDiscovery:

Service Discovery
"""""""""""""""""

The section :ref:`Service Discovery<chap_3a_someipServiceDiscovery>` is fully applicable to the signal-based network binding.


.. _chap_3a_sstDataAccumulation:

Accumulation of messages
""""""""""""""""""""""""

Based on [:need:`STK_CM_10387`]:

.. stake_req:: Data accumulation for UDP data transmission
   :id: STK_CM_80017
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80017
   :securityrelevant: False
   
   To allow for the transmission of multiple messages (SOME/IP event, SOME/IP method request, SOME/IP method response, signal-based event, and signal-based field notifier) within a single UDP datagram, data accumulation for UDP data transmission shall be supported.
   
   (`RS_CM_00204`_, `RS_CM_00004`_)
   
   .. verify:: Data accumulation for UDP data transmission
      :id: VC_STK_CM_80017

      Data accumulation for UDP data transmission is supported based on STK_CM_80019 and STK_CM_80020
   
[:need:`STK_CM_10388`] applies.

Based on [:need:`STK_CM_10389`]:

.. stake_req:: Configuration of a data accumulation on a ProvidedSomeipServiceInstance for transmission over UDP
   :id: STK_CM_80019
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80019
   :securityrelevant: False
   
   For a :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` all `SomeipMethodProps.method`_ responses and `SomeipEventProps.event`_\ s for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.never`_ shall be aggregated in a buffer until a trigger arrives that starts the data transmission.
   
   The following trigger options shall be supported:
   
   - a message needs to be transmitted for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.always`_.
   - the `SomeipCollectionProps.udpCollectionBufferTimeout`_ is reached for one of the message already aggregated in the buffer.
   - the buffer size defined by the attribute `SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold`_ is reached.
   - adding the `SomeipMethodProps.method`_ response or `SomeipEventProps.event`_ to the buffer would lead to a message larger than the maximum possible size (e.g. MTU size). In this case the actual buffer shall be triggered before handling the new event or method response.

   (`RS_CM_00204`_, `RS_CM_00004`_)
   
   .. verify:: Data accumulation on a ProvidedSomeipServiceInstance
      :id: VC_STK_CM_80019

      Contents of the buffer for a ProvidedSomeipServiceInstance is sent based on the triggers mentioned in this requirement.
   
Based on [:need:`STK_CM_10390`]:

.. stake_req:: Configuration of a data accumulation on a RequiredSomeipServiceInstance for transmission over UDP
   :id: STK_CM_80020
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80020
   :securityrelevant: False
   
   For a :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` all `SomeipMethodProps.method`_ requests for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.never`_ shall be aggregated in a buffer until a trigger arrives that starts the data transmission.
   
   The following trigger options shall be supported:
   
   - a message needs to be transmitted for which the `SomeipCollectionProps.udpCollectionTrigger`_ is set to `UdpCollectionTriggerEnum.always`_.
   - the `SomeipCollectionProps.udpCollectionBufferTimeout`_ is reached for one of the message already aggregated in the buffer.
   - the buffer size defined by the attribute `SomeipServiceInstanceToMachineMapping.udpCollectionBufferSizeThreshold`_ is reached.
   - adding the `SomeipMethodProps.method`_ request or `SomeipEventProps.event`_ to the buffer would lead to a message larger than the maximum possible size (e.g. MTU size). In this case the actual buffer shall be triggered before handling the new event or method response.

   (`RS_CM_00204`_, `RS_CM_00004`_)
   
   .. verify:: Data accumulation on a RequiredSomeipServiceInstance
      :id: VC_STK_CM_80020

      Contents of the buffer for a RequiredSomeipServiceInstance is sent based on the triggers mentioned in this requirement.
   
In the following sections the term "sending of a message shall be requested" will be used to describe the fact that the sending of the message is requested but may be deferred due to data accumulation for UDP data transmission according to [:need:`STK_CM_10388`], [:need:`STK_CM_80019`], and [:need:`STK_CM_80020`].


.. _chap_3a_sstRxExecutionContext:

Execution context of message reception actions
""""""""""""""""""""""""""""""""""""""""""""""

The section :ref:`Execution context of message reception actions<chap_3a_someiprxexecutioncontext>` is fully applicable to the signal-based network binding.


.. _chap_3a_sstHandlingEvents:

Handling Events
"""""""""""""""

Based on [:need:`STK_CM_10287`]:

.. stake_req:: Conditions for sending of an event message
   :id: STK_CM_80021
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   The sending of an event message shall be requested by invoking the *Send* method of the respective *Event* class (see [:need:`STK_CM_00162`] and [:need:`STK_CM_90437`]) if there is at least one active subscriber and the offer of the service containing the event has not been stopped (either because the TTL contained in the SOME/IP OfferService message (see [:need:`STK_CM_00203`]) has expired or because the *StopOfferService* method (see [:need:`STK_CM_00111`]) of the *ServiceSkeleton* class has been called). An active subscriber is an adaptive application that has invoked the *Subscribe* method of the respective *Event* class (see [:need:`STK_CM_00141`]) and has not canceled the subscription by invoking the *Unsubscribe* method of the respective *Event* class (see [:need:`STK_CM_00151`]) and where the subscription has not yet expired since the TTL contained in the SOME/IP SubscribeEventgroup message (see [:need:`STK_CM_00205`]) has been exceeded.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00005`_, `RS_SOMEIP_00017`_, `RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80021
      
      <Verification criteria text>
   
Based on [:need:`STK_CM_10288`]:

.. stake_req:: Transport protocol for sending of an event message
   :id: STK_CM_80022
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80022
   :securityrelevant: False
   
   The event message shall be transmitted using UDP if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]).
   
   The event message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.transportProtocol`_ in the Manifest if this threshold has not been reached (see [PRS_SOMEIPSD_00802]).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00010`_, `RS_CM_00004`_)
   
   .. verify:: Transport protocol used for sending event messages are correct
      :id: VC_STK_CM_80022
   
      The transport protocol used for sending of an event message is either UDP if the multicastThreshold of SomeipProvidedEventGroup has been reached or if not, the transport protocol defined by the attribute SomeipServiceInterfaceDeployment.eventDeployment.transportProtocol.
   
Based on [:need:`STK_CM_10289`]:

.. stake_req:: Source of an event message
   :id: STK_CM_80023
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80023
   :securityrelevant: False
   
   The event message shall use the unicast IP address and port taken from the IPv4/v6 Endpoint Option (see [PRS_SOMEIPSD_00304]) of the SOME/IP OfferService message ([:need:`STK_CM_00203`]) as source address and source port for the transmission.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00042`_, `RS_CM_00004`_)
   
   .. note:: The following are not yet supported:

      - IPv6 Endpoint Option

   .. verify:: Source address and port for the transmission of an event message are correct
      :id: VC_STK_CM_80023

      The source address and port used for the transmission of an event message are correct as specified in this requirement.
   
Based on [:need:`STK_CM_10290`]:

.. stake_req:: Destination of an event message
   :id: STK_CM_80024
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80024
   :securityrelevant: False
   
   The event message shall use the multicast IP address and the port taken from the IPv4/v6 Multicast Option (see [PRS_SOMEIPSD_00322]) of the SOME/IP SubscribeEventgroupAck message (see [:need:`STK_CM_00206`]) as destination address and destination port for the transmission if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]). The event message shall use the unicast IP address and the port taken from the IPv4/v6 Endpoint Option (see [PRS_SOMEIPSD_00304]) of the SOME/IP SubscribeEventgroup message ([:need:`STK_CM_00205`]) as destination address and destination port for the transmission if this threshold has not been reached (see [PRS_SOMEIPSD_00134]). In case multiple Endpoint Options have been contained in the SOME/IP SubscribeEventgroup message, the one matching the selected transport protocol (see [:need:`STK_CM_80023`]) shall be used.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00042`_, `RS_CM_00004`_)
   
   .. note:: The following are not yet supported:

      - Sending SOME/IP event message to an IPv6 endpoint
      - Sending SOME/IP event message to an IPv6 multicast endpoint

      
   .. verify:: Destination address and port of event message is correct
      :id: VC_STK_CM_80024

      The destination address and port used for the transmission of a event message are correct as specified in this requirement.
   
Based on the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ and `SomeipEventDeployment.eventId`_ the respective event is determined. If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.someip`_ `SomeipEventDeployment.serializer`_ the SOME/IP event handling applies.

Based on [:need:`STK_CM_10291`]:

.. stake_req:: Content of the SOME/IP serialized event message
   :id: STK_CM_80025
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80025_1
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.someip`_ then 
   
   the entries in the SOME/IP serialized event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) is unused for event messages (according to [PRS_SOMEIP_00702]) and thus shall be set to 0x0000.
   - In case of inactive Session Handling, see [STK_CM_80240], the Session ID (see [PRS_SOMEIP_00703]) is unused for event messages and thus shall be set to 0x0000 (see [PRS_SOMEIP_00932]) and [PRS_SOMEIP_00925]).

     In case of active Session Handling, see [STK_CM_80240], the Session ID is used for event messages and thus shall be incremented (with proper wrap around) upon every transmission of an event message (see [PRS_SOMEIP_00933], [PRS_SOMEIP_00934], [PRS_SOMEIP_00521], and [PRS_SOMEIP_00925]).

     The information whether the Session Handling is activated or deactivated for an event can be derived from the `ApSomeipTransformationProps.sessionHandling`_ attribute contained in the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` that is referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` that in turn points to the event.
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *NOTIFICATION* (0x02).
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for event messages and thus (according to [PRS_SOMEIP_00925]) shall be set to *E_OK* (0x00).
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.event`_\ ) according to the SOME/IP serialization rules.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_CM_00004`_)
   
   .. verify:: Contents of the SOME/IP serialized event message are correct
      :id: VC_STK_CM_80025
      
      The contents of the SOME/IP serialized event message are correct as specified in this requirement.
   
If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.signalBased`_ the signal-based event handling applies. As the message containing the signal-based payload is going to be routed to the Classic platform (without the *SOME/IP Transformation*\ ) the header just contains the *Message Id* (i.e. *ServiceID* and *Event ID*\ ) (see [:need:`STK_CM_80026`]).

.. stake_req:: Content of the signal-based serialized event message
   :id: STK_CM_80026
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80026_1
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then 
   
   the entries in the signal-based event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.event`_\ ) according to the signal-service-translation serialization rules defined in TPS-ManifestSpecification `DOC_TPS_2d_ManifestSpecification`_.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_CM_00004`_)
   
   .. note:: The required behavior is performed in IT_S2S, but to satisfy VC it is needed to check the packet.
   
   .. verify:: Contents of the signal-based serialized event message are correct
      :id: VC_STK_CM_80026
         
      The contents of the signal-based serialized event message are correct as specified in this requirement.
   
If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.someip`_ `SomeipEventDeployment.serializer`_ the SOME/IP event handling applies.

Based on [:need:`STK_CM_10292`]:

.. stake_req:: Checks for a received SOME/IP serialized event message
   :id: STK_CM_80027
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80027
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
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00019`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00008`_, `RS_SOMEIP_00014`_, `RS_CM_00004`_)
   
   .. verify:: SOME/IP serialized event message is discarded if contents are incorrect
      :id: VC_STK_CM_80027
      
      SOME/IP serialized event message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged. 
   
If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.signalBased`_ the signal-based event handling applies. As the message containing the signal-based payload is coming from the Classic platform (without the *SOME/IP Transformation*\ ) the header just contains the *Message Id* (i.e. *ServiceID* and *Event ID*\ ) (see [:need:`STK_CM_80028`]).

.. stake_req:: Checks for a received signal-based serialized event message
   :id: STK_CM_80028
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80028
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then 
   
   upon reception of a signal-based serialized event message the following checks shall be conducted:
   
   - Use the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element in the Manifest to determine the right :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   - Verify that the Event ID (see [PRS_SOMEIP_00040]) matches the `SomeipEventDeployment.eventId`_ attribute of one of the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` which have the attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ set to `SerializationTechnologyEnum.signalBased`_.
   - Verify that the Length is larger than 0.

   If any of the above checks fails the received signal-based event message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00019`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00008`_, `RS_SOMEIP_00014`_, `RS_CM_00004`_)
   
   .. verify:: Signal-based serialized event message is discarded if contents are incorrect
      :id: VC_STK_CM_80028
      
      Signal-based serialized event message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged. 
   
[:need:`STK_CM_10293`] applies.

Based on [:need:`STK_CM_10379`]:

.. stake_req:: Silently discarding event messages for unsubscribed events
   :id: STK_CM_80030
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80030
   :securityrelevant: False
   
   If the event identified according to [:need:`STK_CM_10293`] does not have an active subscription because the *Subscribe* method (see [:need:`STK_CM_00141`]) of the specific *Event* class of the *ServiceProxy* class has not been called, or the *Unsubscribe* method (see [:need:`STK_CM_00151`]) of the specific *Event* class of the *ServiceProxy* class has been called, or the TTL of the SOME/IP SubscribeEventgroup message (see [:need:`STK_CM_00205`]) has expired, then the received event message shall be silently discarded (i.e., [:need:`STK_CM_80032`], [:need:`STK_CM_80033`], [:need:`STK_CM_10295`], and [:need:`STK_CM_10296`] shall *not* be performed).
   
   (`RS_CM_00204`_, `RS_CM_00203`_, `RS_SOMEIP_00004`_, `RS_CM_00004`_)
   
   .. verify:: Event messages for unsubscribed events are silently discarded correctly
      :id: VC_STK_CM_80030
      
      Event message is silently discarded when no Subscribe is sent, Unsubscribe is sent, or when the TTL of the SOME/IP SubscribeEventgroup message has expired.
   
[:need:`STK_CM_10296`] applies.

Based on [:need:`STK_CM_10294`]:

.. stake_req:: Deserializing the SOME/IP serialized payload
   :id: STK_CM_80032
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.someip`_ then based on the event determined according to [:need:`STK_CM_10293`] the Payload of the SOME/IP serialized event message (i.e., the serialized :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.event`_\ ) shall be deserialized according to the SOME/IP serialization rules.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00028`_, `RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80032
      
      <Verification criteria text>
   
**Note:** [:need:`STK_CM_80032`] supports the mix of *signal-based* and *SOME/IP* communication use case defined in [:need:`STK_CM_10174`].

.. stake_req:: Deserializing the signal-based serialized payload
   :id: STK_CM_80033
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then based on the event determined according to [:need:`STK_CM_10293`] the Payload of the signal-based serialized event message (i.e., the serialized :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.event`_\ ) shall be deserialized according to the signal-service-translation serialization rules defined in TPS-ManifestSpecification `DOC_TPS_2d_ManifestSpecification`_.
   
   (`RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80033
      
      <Verification criteria text>
   
[:need:`STK_CM_10295`] applies.

[:need:`STK_CM_10360`] applies.


.. _chap_3a_sstHandlingTriggers:

Handling Triggers
"""""""""""""""""

.. stake_req:: Conditions for sending of a trigger
   :id: STK_CM_10518
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The sending of an trigger shall be requested by invoking the *Send* method of the respective *Trigger* class (see [:need:`STK_CM_00721`] if there is at least one active subscriber and the offer of the service containing the trigger has not been stopped (either because the TTL contained in the SOME/IP OfferService message (see [:need:`STK_CM_00203`]) has expired or because the *StopOfferService* method (see [:need:`STK_CM_00111`]) of the *ServiceSkeleton* class has been called). An active subscriber is an adaptive application that has invoked the *Subscribe* method of the respective *Trigger* class (see [:need:`STK_CM_00723`]) and has not canceled the subscription by invoking the *Unsubscribe* method of the respective *Trigger* class (see [:need:`STK_CM_00810`]) and where the subscription has not yet expired since the TTL contained in the SOME/IP SubscribeEventgroup message (see [:need:`STK_CM_00205`]) has been exceeded.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00005`_, `RS_SOMEIP_00017`_, `RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10518
      
      <Verification criteria text>
   
Please note that in the Manifest configuration the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.eventDeployment`_ is used to configure triggers in the same way as events. The only difference is that in case of a trigger the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>` will reference the :ref:`Trigger<ARMetaClass_Trigger>` in the role `ServiceEventDeployment.trigger`_. Therefore the following specification items described in chapter :ref:`Handling Events<chap_3a_sstHandlingEvents>` are also valid for :ref:`Trigger<ARMetaClass_Trigger>`\ s since a trigger defines a special kind of an event.

- [:need:`STK_CM_80022`]
- [:need:`STK_CM_80023`]
- [:need:`STK_CM_80024`]

Based on the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ and `SomeipEventDeployment.eventId`_ the respective trigger is determined. If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.someip`_ `SomeipEventDeployment.serializer`_ the SOME/IP trigger handling applies.

.. stake_req:: Content of the SOME/IP serialized trigger message
   :id: STK_CM_10519
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.someip`_ then 
   
   the entries in the SOME/IP serialized trigger message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.eventId`_.
   - The Length shall be set to 8
   - The Client ID (see [PRS_SOMEIP_00702]) is unused for trigger (according to [PRS_SOMEIP_00702]) and thus shall be set to 0x0000.
   - In case of inactive Session Handling, see [STK_CM_80240], the Session ID (see [PRS_SOMEIP_00703]) is unused for trigger and thus shall be set to 0x0000 (see [PRS_SOMEIP_00932]) and [PRS_SOMEIP_00925]).

     In case of active Session Handling, see [STK_CM_80240], the Session ID is used for trigger and thus shall be incremented (with proper wrap around) upon every transmission of an trigger (see [PRS_SOMEIP_00933], [PRS_SOMEIP_00934], [PRS_SOMEIP_00521], and [PRS_SOMEIP_00925]).

     The information whether the Session Handling is activated or deactivated for a trigger can be derived from the `ApSomeipTransformationProps.sessionHandling`_ attribute contained in the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` that is referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` that in turn points to the trigger.
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *NOTIFICATION* (0x02).
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for trigger messages and thus (according to [PRS_SOMEIP_00925]) shall be set to *E_OK* (0x00).

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10519
      
      <Verification criteria text>
   
If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.signalBased`_ the signal-based trigger handling applies. As the message containing the signal-based payload is going to be routed to the Classic platform (without the *SOME/IP Transformation*\ ) the header just contains the *Message Id* (i.e. *ServiceID* and *Event ID*\ ) (see [:need:`STK_CM_10520`]).

.. stake_req:: Content of the signal-based serialized trigger message
   :id: STK_CM_10520
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then 
   
   the entries in the signal-based trigger shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.eventId`_.
   - The Length shall be set to 0.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10520
      
      <Verification criteria text>
   
If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.someip`_ `SomeipEventDeployment.serializer`_ the SOME/IP trigger handling applies.

.. stake_req:: Checks for a received SOME/IP serialized trigger message
   :id: STK_CM_10521
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.someip`_ then 
   
   upon reception of a SOME/IP serialized trigger the following checks shall be conducted:
   
   - Verify that the Protocol Version (see [PRS_SOMEIP_00052]) is set to 0x01.
   - Use the Length being equal to 8 in combination with the Message type (see [PRS_SOMEIP_00055]) being set to *NOTIFICATION* to determine that the received SOME/IP message is actually a trigger.
   - Use the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element in the Manifest to determine the right :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   - Verify that the Event ID (see [PRS_SOMEIP_00040]) matches the `SomeipEventDeployment.eventId`_ attribute of one of the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` which have the attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ set to `SerializationTechnologyEnum.someip`_.
   - Verify that the Client ID (see [PRS_SOMEIP_00702]) is set to 0x0000.
   - Verify that the Interface Version (see [PRS_SOMEIP_00053]) matches :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - Verify that the Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is set to *E_OK* (0x00).

   If any of the above checks fails the received SOME/IP serialized trigger shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00019`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00008`_, `RS_SOMEIP_00014`_, `RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10521
      
      <Verification criteria text>
   
If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.signalBased`_ the signal-based trigger handling applies. As the message containing the signal-based payload is coming from the Classic platform (without the *SOME/IP Transformation*\ ) the header just contains the *Message Id* (i.e. *ServiceID* and *Event ID*\ ) (see [:need:`STK_CM_10520`]).

.. stake_req:: Checks for a received signal-based serialized trigger
   :id: STK_CM_10522
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then 
   
   upon reception of a signal-based serialized trigger the following checks shall be conducted:
   
   - Use the Service ID (see [PRS_SOMEIP_00040]) and the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ attribute of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element in the Manifest to determine the right :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   - Verify that the Event ID (see [PRS_SOMEIP_00040]) matches the `SomeipEventDeployment.eventId`_ attribute of one of the :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`\ s of the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` which have the attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ set to `SerializationTechnologyEnum.signalBased`_.
   - Verify that the Length is equal to 0.

   If any of the above checks fails the received signal-based trigger shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00019`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00008`_, `RS_SOMEIP_00014`_, `RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10522
      
      <Verification criteria text>
   
[:need:`STK_CM_10514`] applies.

.. stake_req:: Silently discarding trigger for unsubscribed triggers
   :id: STK_CM_10523
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If the trigger identified according to [:need:`STK_CM_10514`] does not have an active subscription because the *Subscribe* method (see [:need:`STK_CM_00723`]) of the specific *Trigger* class of the *ServiceProxy* class has not been called, or the *Unsubscribe* method (see [:need:`STK_CM_00810`]) of the specific *Trigger* class of the *ServiceProxy* class has been called, or the TTL of the SOME/IP SubscribeEventgroup message (see [:need:`STK_CM_00205`]) has expired, then the received trigger shall be silently discarded (i.e., [:need:`STK_CM_00226`], and [:need:`STK_CM_00249`] shall *not* be performed).
   
   (`RS_CM_00204`_, `RS_CM_00203`_, `RS_SOMEIP_00004`_, `RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10523
      
      <Verification criteria text>
   
[:need:`STK_CM_00249`] applies.


.. _chap_3a_sstMethods:

Handling Method Calls
"""""""""""""""""""""

As the signal service translation does not apply to methods the handling is identical to the SOME/IP method serialization, see chapter :ref:`Handling Method Calls<chap_3a_someipmethods>`.


.. _chap_3a_sstFields:

Handling Fields
"""""""""""""""

Based on [:need:`STK_CM_10319`]:

.. stake_req:: Conditions for sending of an event message
   :id: STK_CM_80063
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   The sending of an event message shall be requested by invoking the *Update* method of the respective *Field* class (see [:need:`STK_CM_00119`]) or if the *Future* returned by the *SetHandler* registered with *RegisterSetHandler* (see [:need:`STK_CM_00116`]) becomes ready if there is at least one active subscriber and the offer of the service containing the event has not been stopped (either because the TTL contained in the SOME/IP OfferService message (see [:need:`STK_CM_00203`]) has expired or because the *StopOfferService* method (see [:need:`STK_CM_00111`]) of the *ServiceSkeleton* class has been called). An active subscriber is an adaptive application that has invoked the *Subscribe* method of the respective *Field* class (see [:need:`STK_CM_00120`]) and has not canceled the subscription by invoking the *Unsubscribe* method of the respective *Field* class (see [:need:`STK_CM_00120`]) and where the subscription has not yet expired since the TTL contained in the SOME/IP SubscribeEventgroup message (see [:need:`STK_CM_00205`]) has been exceeded.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00005`_, `RS_SOMEIP_00017`_, `RS_SOMEIP_00018`_, `RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80063
      
      <Verification criteria text>
   
Based on [:need:`STK_CM_10320`]:

.. stake_req:: Transport protocol for sending of an event message
   :id: STK_CM_80064
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80064
   :securityrelevant: False
   
   The event message shall be transmitted using UDP if the threshold defined by the `SomeipProvidedEventGroup.multicastThreshold`_ attribute of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>` that is aggregated by the :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` in the role `SomeipProvidedEventGroup.eventGroup`_ in the Manifest has been reached (see [PRS_SOMEIPSD_00134]).
   
   The event message shall be transmitted using the transport protocol defined by the attribute :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>`.\ `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.notifier`_.\ `SomeipEventDeployment.transportProtocol`_ in the Manifest if this threshold has not been reached (see [PRS_SOMEIPSD_00802]).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00010`_, `RS_CM_00004`_)

   .. note:: Field of Signal Based Network binding is not supported.
   
   .. verify:: Transport protocol used for sending event messages are correct
      :id: VC_STK_CM_80064
      
      The transport protocol used for sending an event message is either UDP if the multicastThreshold of SomeipProvidedEventGroup has been reached or if not, the transport protocol defined by the attribute SomeipServiceInterfaceDeployment.fieldDeployment.notifier.transportProtocol.
   
Based on [:need:`STK_CM_10321`]:

.. stake_req:: Source of an event message
   :id: STK_CM_80065
   :status: new/changed
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The source address and the source port of the event message shall set according to [:need:`STK_CM_80023`].
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00042`_, `RS_CM_00004`_)
   
   .. verify:: Source address and port of event message are correct
      :id: VC_STK_CM_80065
      
      Source address and port of event message are correct based on [STK_CM_80023].
   
Based on [:need:`STK_CM_10322`]:

.. stake_req:: Destination of an event message
   :id: STK_CM_80066
   :status: new/changed
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   The destination address and the destination port of the event message shall be set according to [:need:`STK_CM_80024`].
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00042`_, `RS_CM_00004`_)
   
   .. verify:: Destination address and port of event message are correct
      :id: VC_STK_CM_80066
      
      Destination address and port of event message are correct based on [STK_CM_80024].
   
Based on the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_ and `SomeipEventDeployment.eventId`_ the respective field notifier is determined. If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.someip`_ `SomeipEventDeployment.serializer`_ the SOME/IP serialized event handling applies.

Based on [:need:`STK_CM_10323`]:

.. stake_req:: Content of the SOME/IP serialized event message
   :id: STK_CM_80067
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80067
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.someip`_ then 
   
   the entries in the SOME/IP serialized event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.fieldDeployment`_.\ `SomeipFieldDeployment.notifier`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes incremented by 8 (second part of the SOME/IP header that is covered by the Length)
   - The Client ID (see [PRS_SOMEIP_00702]) is unused for event messages (according to [PRS_SOMEIP_00702]) and thus shall be set to 0x0000.
   - In case of inactive Session Handling the Session ID (see [STK_CM_10240]) the Session ID (see [PRS_SOMEIP_00703]) is unused for event messages and thus shall be set to 0x0000 (see [PRS_SOMEIP_00932]) and [PRS_SOMEIP_00925]).

     In case of active Session Handling, see [:need:`STK_CM_10240`], the Session ID is used for event messages and thus shall be incremented (with proper wrap around) upon every transmission of an event message (see [PRS_SOMEIP_00933], [PRS_SOMEIP_00934], [PRS_SOMEIP_00521], and [PRS_SOMEIP_00925]).

     The information whether the Session Handling is activated or deactivated for an event can be derived from the `ApSomeipTransformationProps.sessionHandling`_ attribute contained in the :ref:`ApSomeipTransformationProps<ARMetaClass_ApSomeipTransformationProps>` that is referenced by the :ref:`TransformationPropsToServiceInterfaceElementMapping<ARMetaClass_TransformationPropsToServiceInterfaceElementMapping>` that in turn points to the event.
   - The Protocol Version (see [PRS_SOMEIP_00052]) shall be set to 0x01.
   - The Interface Version (see [PRS_SOMEIP_00053]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceVersion`_.\ `SomeipServiceVersion.majorVersion`_.
   - The Message Type (see [PRS_SOMEIP_00055]) shall be set to *NOTIFICATION* (0x02).
   - The Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) is unused for event messages and thus (according to [PRS_SOMEIP_00925]) shall be set to *E_OK* (0x00).
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`Field<ARMetaClass_Field>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.field`_\ ) according to the SOME/IP serialization rules.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_CM_00004`_)
   
   .. note:: Field of Signal Based Network binding is not supported.
   
   .. verify:: Contents of the SOME/IP serialized event message are correct
      :id: VC_STK_CM_80067
      
      The contents of the SOME/IP serialized event message are correct as specified in this requirement.
   
If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.signalBased`_ the signal-based event handling applies. As the message containing the signal-based payload is going to be routed to the Classic platform (without the *SOME/IP Transformation*\ ) the header just contains the *Message Id* (i.e. *ServiceID* and *Event ID*\ ) (see [:need:`STK_CM_80068`]).

.. stake_req:: Content of the signal-based serialized event message
   :id: STK_CM_80068
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80068
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then 
   
   the entries in the signal-based serialized event message shall be as follows:
   
   - The Service ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `SomeipServiceInterfaceDeployment.serviceInterfaceId`_.
   - The Event ID (see [PRS_SOMEIP_00040]) shall be derived from the Manifest where the :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` element defines the `ServiceInterfaceDeployment.eventDeployment`_.\ `SomeipEventDeployment.eventId`_.
   - The Length (see [PRS_SOMEIP_00042]) shall be set to the length of the serialized payload in units of bytes
   - The Payload shall contain the serialized payload (i.e., the serialized :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.event`_\ ) according to the signal-service-translation serialization rules defined in TPS-ManifestSpecification `DOC_TPS_2d_ManifestSpecification`_.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00201`_, `RS_SOMEIP_00041`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_CM_00004`_)

   .. note:: Field of Signal Based Network binding is not supported.
   
   .. verify:: Contents of the signal-based serialized event message are correct
      :id: VC_STK_CM_80068
         
      The contents of the signal-based serialized event message are correct as specified in this requirement.
   
If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.someip`_ `SomeipEventDeployment.serializer`_ the SOME/IP serialized event handling applies.

Based on [:need:`STK_CM_10324`]:

.. stake_req:: Checks for a received SOME/IP serialized event message
   :id: STK_CM_80069
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80069
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.someip`_ then 
   
   upon reception of a SOME/IP serialized event message the checks defined in [:need:`STK_CM_80027`] shall be conducted.
   
   If any of the above checks fails the received SOME/IP serialized event message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00019`_, `RS_SOMEIP_00022`_, `RS_SOMEIP_00003`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00014`_, `RS_CM_00004`_)

   .. note:: Field of Signal Based Network binding is not supported.
   
   .. verify:: SOME/IP serialized event message is discarded if contents are incorrect
      :id: VC_STK_CM_80069
      
      SOME/IP serialized event message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged.
   
If the `SomeipEventDeployment.serializer`_ is defined as `SerializationTechnologyEnum.signalBased`_ the signal-based event handling applies. As the message containing the signal-based payload is coming from the Classic platform (without the *SOME/IP Transformation*\ ) the header just contains the *Message Id* (i.e. *ServiceID* and *Event ID*\ ) (see [:need:`STK_CM_80070`]).

.. stake_req:: Checks for a received signal-based event message
   :id: STK_CM_80070
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80070
   :securityrelevant: False
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then 
   
   upon reception of a signal-based event message the checks defined in [:need:`STK_CM_80028`] shall be conducted.
   
   If any of the above checks fails the received signal-based event message shall be discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   (`RS_CM_00004`_)

   .. verify:: Signal-based event message is discarded if contents are incorrect
      :id: VC_STK_CM_80070
      
      Signal-based event message is discarded if any of the checks mentioned in this requirement fails. If logging is enabled, the incident should be logged. 

   
[:need:`STK_CM_10325`] applies.

Based on [:need:`STK_CM_10380`]:

.. stake_req:: Silently discarding event messages for unsubscribed events
   :id: STK_CM_80072
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_80072
   :securityrelevant: False
   
   If the event identified according to [:need:`STK_CM_10325`] does not have an active subscription because the *Subscribe* method (see [:need:`STK_CM_00141`]) of the specific *Field* class of the *ServiceProxy* class has not been called, or the *Unsubscribe* method (see [:need:`STK_CM_00151`]) of the specific *Field* class of the *ServiceProxy* class has been called, or the TTL of the SOME/IP SubscribeEventgroup message (see [:need:`STK_CM_00205`]) has expired, then the received event message shall be silently discarded (i.e., [:need:`STK_CM_80074`], [:need:`STK_CM_80101`], [:need:`STK_CM_10327`], and [:need:`STK_CM_10328`] shall *not* be performed).
   
   (`RS_CM_00204`_, `RS_CM_00203`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_CM_00004`_)

   .. note:: Field of Signal Based Network binding is not supported.

   .. verify:: Event messages for unsubscribed events are silently discarded correctly
      :id: VC_STK_CM_80072
      
      Event message is silently discarded when no Subscribe is sent, Unsubscribe is sent, or when the TTL of the SOME/IP SubscribeEventgroup message has expired.
   
[:need:`STK_CM_10328`] applies.

Based on [:need:`STK_CM_10326`]:

.. stake_req:: Deserializing the SOME/IP serialized payload
   :id: STK_CM_80074
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.someip`_ then 
   
   based on the event determined according to [:need:`STK_CM_10325`] the Payload of the SOME/IP serialized event message (i.e., the serialized :ref:`Field<ARMetaClass_Field>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.field`_\ ) shall be deserialized according to the SOME/IP serialization rules.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_SOMEIP_00004`_, `RS_SOMEIP_00009`_, `RS_SOMEIP_00028`_, `RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80074
      
      <Verification criteria text>
   
**Note:** [:need:`STK_CM_80074`] supports the mix of *signal-based* and *SOME/IP* communication use case defined in [:need:`STK_CM_10174`].

.. stake_req:: Deserializing the signal-based payload
   :id: STK_CM_80075
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then 
   
   based on the event determined according to [:need:`STK_CM_10325`] the Payload of the signal-based serialized event message (i.e., the serialized :ref:`Field<ARMetaClass_Field>` composed by the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in role `ServiceInterface.field`_\ ) shall be deserialized according to the signal-service-translation serialization rules defined in TPS-ManifestSpecification `DOC_TPS_2d_ManifestSpecification`_.
   
   (`RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80075
      
      <Verification criteria text>
   
[:need:`STK_CM_10327`] applies.

[:need:`STK_CM_10329`] applies.

[:need:`STK_CM_10443`] applies.

[:need:`STK_CM_10330`] applies.

[:need:`STK_CM_10331`] applies.

[:need:`STK_CM_10332`] applies.

[:need:`STK_CM_10333`] applies.

[:need:`STK_CM_10334`] applies.

[:need:`STK_CM_10335`] applies.

[:need:`STK_CM_10336`] applies.

[:need:`STK_CM_10338`] applies.

[:need:`STK_CM_10339`] applies.

[:need:`STK_CM_10340`] applies.

[:need:`STK_CM_10341`] applies.

[:need:`STK_CM_10342`] applies.

[:need:`STK_CM_10343`] applies.

[:need:`STK_CM_10344`] applies.

[:need:`STK_CM_10345`] applies.

[:need:`STK_CM_10346`] applies.

[:need:`STK_CM_10347`] applies.

[:need:`STK_CM_10348`] applies.

[:need:`STK_CM_10444`] applies.

[:need:`STK_CM_10349`] applies.

[:need:`STK_CM_10350`] applies.

[:need:`STK_CM_10363`] applies.


.. _chap_3a_sstserialization:

Serialization of Payload
""""""""""""""""""""""""

The serialization technology is defined by the attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_. If the attribute is set to `SerializationTechnologyEnum.signalBased`_ then the signal-service-translation is responsible for the handling of the serialization. If the attribute is set to `SerializationTechnologyEnum.someip`_ then the SOME/IP serializer (see section :ref:`Serialization of Payload<chap_3a_someipserialization>`\ ) is responsible for the handling of the serialization.

.. stake_req:: SOME/IP serialization of signal-based network binding
   :id: STK_CM_80100
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If the attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.someip`_ then 
   
   the serialization of the payload shall be based on the SOME/IP serialization rules.
   
   (`RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80100
      
      <Verification criteria text>
   
Note: SOME/IP serialization rules are defined in section :ref:`Serialization of Payload<chap_3a_someipserialization>`.

.. stake_req:: ServiceInstanceToSignalMapping input for serialization of signal-based network binding
   :id: STK_CM_80101
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If the attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ is set to `SerializationTechnologyEnum.signalBased`_ then 
   
   the serialization of the payload shall be based on the definition of the :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` defined for the signal-service-translation in TPS-ManifestSpecification `DOC_TPS_2d_ManifestSpecification`_.
   
   (`RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80101
      
      <Verification criteria text>
   
.. stake_req:: Ignoring not mapped elements
   :id: STK_CM_80102
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   To allow migration the deserialization shall ignore signals which are not subject to :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>`.
   
   (`RS_CM_00004`_, `RS_CM_00204`_, `RS_CM_00202`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80102
      
      <Verification criteria text>
   
.. stake_req:: Deserializing incomplete data belonging to a field
   :id: STK_CM_80103
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   
   If less data than expected shall be deserialized and the data to be deserialized belong to a :ref:`Field<ARMetaClass_Field>`, the `FieldSenderComSpec.initValue`_ shall be used if it is defined. Otherwise the data shall be completely discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   (`RS_CM_00004`_, `RS_CM_00204`_, `RS_CM_00202`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80103
      
      <Verification criteria text>
   

Signal-Based Static Network binding
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

_`nwbinding_3a_signalBasedStatic` The `Signal-Based Static`_ network binding is enabled when a :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>` refers to a :ref:`ProvidedUserDefinedServiceInstance<ARMetaClass_ProvidedUserDefinedServiceInstance>` or :ref:`RequiredUserDefinedServiceInstance<ARMetaClass_RequiredUserDefinedServiceInstance>` of `Identifiable.category`_ *SIGNALBASED_WITH_HEADER* or *SIGNALBASED_NO_HEADER*.

Please note that there is currently no static *ara::com* API optimization defined, thus it is expected that the adaptive application, which interacts with a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`, uses the same steps as in any other service oriented interaction (i.e. calling OfferService(), FindService(), Subscribe(), ...).

The general approach is:

For a :ref:`ProvidedUserDefinedServiceInstance<ARMetaClass_ProvidedUserDefinedServiceInstance>` the connection is established in a UDP / TCP Server role.

For a :ref:`RequiredUserDefinedServiceInstance<ARMetaClass_RequiredUserDefinedServiceInstance>` the connection is established in a UDP / TCP Client role.


.. _chap_3a_Serice_Disery__0240427d:

Service Discovery
"""""""""""""""""

.. stake_req:: Mapping of Offer Service (Signal-Based Static network binding)
   :id: STK_CM_80501
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   _`chap_3a_sstServiceDiscoveryStatic` When instructed to *offer* a service instance which is mapped to a :ref:`ProvidedUserDefinedServiceInstance<ARMetaClass_ProvidedUserDefinedServiceInstance>` of `Identifiable.category`_ *SIGNALBASED_WITH_HEADER* or *SIGNALBASED_NO_HEADER*, then the `Signal-Based Static`_ network binding shall create / use a socket for each entry in the *remotePeers* list. Each connection is defined by the *localUdpPortNumber* or *localTcpPortNumber* and one element out of the *remotePeers* list. If a connection with identical credentials already exists then this existing connection shall be used.
   
   If a *localUdpPortNumber* is defined then each connection is created using the UDP protocol and bound to the listed *remotePeers*.
   
   If a *localTcpPortNumber* is defined then each connection is created using the TCP protocol and is listening for client connections.
   
   (`RS_CM_00004`_, `RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80501
      
      <Verification criteria text>
   
.. stake_req:: Mapping of Stop Offer Service (Signal-Based Static network binding)
   :id: STK_CM_80512
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to *stop offering* a service instance which is mapped to a :ref:`ProvidedUserDefinedServiceInstance<ARMetaClass_ProvidedUserDefinedServiceInstance>` of `Identifiable.category`_ *SIGNALBASED_WITH_HEADER* or *SIGNALBASED_NO_HEADER*, then the `Signal-Based Static`_ network binding shall check:
   
   - If this is the last service instance which uses the respective connection then this connection shall be closed.
   - If there are still other service instance using this connection then the connection shall be kept open.

   (`RS_CM_00004`_, `RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80512
      
      <Verification criteria text>
   
.. stake_req:: Mapping of Find Service (Signal-Based Static network binding)
   :id: STK_CM_80502
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to *find* a service instance which is mapped to a :ref:`RequiredUserDefinedServiceInstance<ARMetaClass_RequiredUserDefinedServiceInstance>` of `Identifiable.category`_ *SIGNALBASED_WITH_HEADER* or *SIGNALBASED_NO_HEADER*, then the `Signal-Based Static`_ network binding shall immediately return a *ara::com::ServiceHandleContainer* with information about the static connection:
   
   - *localUdpPortNumber* or *localTcpPortNumber*
   - information about the :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` (VLAN) where the connection shall be applied to
   - a *multicastIpAddress* where the events will be consumed in case of multicast reception
   - *remotePeer* information of the remote sender of the data (IP-Address and Port number)

   (`RS_CM_00004`_, `RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80502
      
      <Verification criteria text>
   
.. stake_req:: Mapping of Subscribe Service (Signal-Based Static network binding)
   :id: STK_CM_80503
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to *subscribe* to an event which is part of a :ref:`RequiredUserDefinedServiceInstance<ARMetaClass_RequiredUserDefinedServiceInstance>` of `Identifiable.category`_ *SIGNALBASED_WITH_HEADER* or *SIGNALBASED_NO_HEADER*, then the `Signal-Based Static`_ network binding shall:
   
   If there is not already a socket connection established:
   
   - TCP: use the information from the *ara::com::ServiceHandleContainer* create the socket and connect to the server.
   - UDP: use the information from the *ara::com::ServiceHandleContainer* create the socket.

   If there is already a socket connection established: use this socket connection.
   
   (`RS_CM_00004`_, `RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80503
      
      <Verification criteria text>
   
.. stake_req:: Mapping of Unsubscribe Service (Signal-Based Static network binding)
   :id: STK_CM_80513
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to *un-subscribe* from an event which is part of a :ref:`RequiredUserDefinedServiceInstance<ARMetaClass_RequiredUserDefinedServiceInstance>` of `Identifiable.category`_ *SIGNALBASED_WITH_HEADER* or *SIGNALBASED_NO_HEADER*, then the `Signal-Based Static`_ network binding shall check:
   
   - If this is the last service instance which uses the respective connection then this connection shall be closed.
   - If there are still other service instance using this connection then the connection shall be kept open.

   (`RS_CM_00004`_, `RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80513
      
      <Verification criteria text>
   

.. _chap_3a_Accion_of_mesges__ea354565:

Accumulation of messages
""""""""""""""""""""""""

.. stake_req:: Data accumulation for UDP data transmission (Signal-Based Static network binding)
   :id: STK_CM_80505
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   _`chap_3a_sstDataAccumulationStatic` To allow for the transmission of multiple messages (signal-based events and signal-based field notifiers) within a single UDP datagram, data accumulation for UDP data transmission shall be supported.
   
   (`RS_CM_00004`_, `RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80505
      
      <Verification criteria text>
   
.. stake_req:: Configuration of a data accumulation on a RequiredUserDefinedServiceInstance for transmission over UDP (Signal-Based Static network binding)
   :id: STK_CM_80504
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   For a :ref:`ProvidedUserDefinedServiceInstance<ARMetaClass_ProvidedUserDefinedServiceInstance>` of `Identifiable.category`_ *SIGNALBASED_WITH_HEADER* which has a *udpCollectionBufferSizeThreshold* > 0 defined, the events and field notifiers where *udpCollectionTrigger* is set to *never* shall be aggregated in a buffer until a trigger arrives that starts the data transmission.
   
   The following trigger options shall be supported:
   
   - a message needs to be transmitted for which the *udpCollectionTrigger* is set to *always*.
   - the *udpCollectionBufferTimeout* is reached for one of the messages already aggregated in the buffer.
   - the buffer size defined by the attribute *udpCollectionBufferSizeThreshold* is reached.
   - adding the event of field notifier to the buffer would lead to a message larger than the maximum possible size (e.g. MTU size). In this case the actual buffer shall be triggered before handling the new event or field notifier.

   (`RS_CM_00004`_, `RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80504
      
      <Verification criteria text>
   

.. _chap_3a_Exeion_conex_of_meage_recion_actons__deb755b6:

Execution context of message reception actions
""""""""""""""""""""""""""""""""""""""""""""""

_`chap_3a_sstRxExecutionContextStatic` The section :ref:`Execution context of message reception actions<chap_3a_someiprxexecutioncontext>` is fully applicable to the `Signal-Based Static`_ network binding.


.. _chap_3a_Haning_Events__ecaa33b0:

Handling Events
"""""""""""""""

.. stake_req:: Arbitrary Message Header usage for Signal-Based Static network binding messages
   :id: STK_CM_80506
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   _`chap_3a_sstHandlingEventsStatic` If a :ref:`ProvidedUserDefinedServiceInstance<ARMetaClass_ProvidedUserDefinedServiceInstance>` or :ref:`RequiredUserDefinedServiceInstance<ARMetaClass_RequiredUserDefinedServiceInstance>` of `Identifiable.category`_ *SIGNALBASED_WITH_HEADER* is defined then each message shall have an *Arbitrary Message Header* (see [TPS_Manifest]) defined. This message header is composed of a 32 bit wide Message ID field and 32 bit wide Message Length field. Both encoded in big endian.
   
   The the signal based payload is appended (the Message Length field is used to determine how long the payload is in bytes).
   
   (`RS_CM_00004`_, `RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80506
      
      <Verification criteria text>
   
.. stake_req:: No header option for Signal-Based Static network binding messages
   :id: STK_CM_80507
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If a :ref:`ProvidedUserDefinedServiceInstance<ARMetaClass_ProvidedUserDefinedServiceInstance>` or :ref:`RequiredUserDefinedServiceInstance<ARMetaClass_RequiredUserDefinedServiceInstance>` of `Identifiable.category`_ *SIGNALBASED_NO_HEADER* is defined then there is no header information standardized and thus the signal based payload is the only content of the message.
   
   (`RS_CM_00004`_, `RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80507
      
      <Verification criteria text>
   

.. _chap_3a_Haning_Method_Calls__ce145725:

Handling Method Calls
"""""""""""""""""""""

.. stake_req:: No method support for Signal-Based Static network binding
   :id: STK_CM_80508
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   _`chap_3a_sstMethodsStatic` The `Signal-Based Static`_ network binding does not support methods.
   
   (`RS_CM_00004`_, `RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80508
      
      <Verification criteria text>
   

.. _chap_3a_Haning_Fields__9bb9ac89:

Handling Fields
"""""""""""""""

.. stake_req:: Only field notifier support for Signal-Based Static network binding
   :id: STK_CM_80509
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   _`chap_3a_sstFieldsStatic` The `Signal-Based Static`_ network binding only supports the field notifier. Getter or Setter methods are not supported.
   
   (`RS_CM_00004`_, `RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80509
      
      <Verification criteria text>
   

.. _chap_3a_Serion_of_Payoad__2d948a01:

Serialization of Payload
""""""""""""""""""""""""

_`chap_3a_sstserializationStatic` In case of the static signal-service-translation always the signal-service-translation is responsible for the handling of the serialization.

.. stake_req:: Ignoring not mapped elements
   :id: STK_CM_80510
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   To allow migration the deserialization shall ignore signals which are not subject to :ref:`ServiceInstanceToSignalMapping<ARMetaClass_ServiceInstanceToSignalMapping>`.
   
   (`RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80510
      
      <Verification criteria text>
   
.. stake_req:: Deserializing incomplete data belonging to a field
   :id: STK_CM_80511
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If less data than expected shall be deserialized and the data to be deserialized belong to a :ref:`Field<ARMetaClass_Field>`, the `FieldSenderComSpec.initValue`_ shall be used if it is defined. Otherwise the data shall be completely discarded and the incident shall be logged (if logging is enabled for the *ara::com* implementation).
   
   (`RS_CM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_80511
      
      <Verification criteria text>
   

DDS Network binding
-------------------

.. stake_req:: DDS Compliance
   :id: STK_CM_11000
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS network binding shall comply with the DDS Minimum Profile defined in `DOC_DDS`_, the DDS Wire Interoperability protocol (RTPS) defined in `DOC_DDS_2d_RTPS`_, and the DDS-XTYPES Minimal Programming Interface and Network Interoperability Profiles defined in `DOC_DDS_2d_XTYPES`_.
   
   (`RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11000
      
      <Verification criteria text>
   
.. stake_req:: Choice of Service Instance discovery protocol
   :id: STK_CM_90500
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>`\ s and :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`\ s provide a *discoveryType* attribute permitting the choice between two distinct discovery protocols. For a Service Interface Skeleton to be discoverable by a Service Interface Proxy, both shall be configured with the same *discoveryType* value.
   
   (`RS_CM_00101`_, `RS_CM_00102`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90500
      
      <Verification criteria text>
   
The *DomainParticipantUserDataQos* setting provides a discovery protocol that leverages the USER_DATA QoS policy of DDS Domain Participants, assigning a purpose-specific format string to it as described in `Service Discovery via Domain Participant USER_DATA QoS policy`_ below. This approach is fast and nimble, since no additional DDS Entities beyond Domain Participants need to be created to exercise discovery of Service Instances.

The *Topic* setting provides, as described in section `Service Discovery via Topic`_ below, a discovery protocol that employs a purpose-specific Topic of a well-defined type to distribute Service Instance announcements in a publish-subscribe, instance-based fashion. This protocol, although more resource-demanding (DDS entities down to a single DataWriter need to be created for Skeletons, same for a DataReader in Proxies), enhances interoperability and enables advanced DDS features such as persistence, routing and durability.

.. stake_req:: Topic naming for Domain Participant USER_DATA QoS - based Service Instances
   :id: STK_CM_90501
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When *DomainParticipantUserDataQos* is set in the *discoveryType* attribute for a specific :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>` or :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`, the de-facto Topic naming scheme for events, methods and fields is the one described for *SERVICE_INSTANCE_RESOURCE_PARTITION*.
   
   (`RS_CM_00201`_, `RS_CM_00211`_, `RS_CM_00216`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90501
      
      <Verification criteria text>
   

Service Discovery via Domain Participant USER_DATA QoS policy
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. stake_req:: Mapping of OfferService method
   :id: STK_CM_11001
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to offer a Service, the DDS Binding shall perform the following operations:
   
   - [:need:`STK_CM_11002`] It shall assign a DDS DomainParticipant to the Service Instance.
   - [:need:`STK_CM_11003`] It shall assign a DDS Topic and a DDS DataWriter to every :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterface.event`_.
   - [:need:`STK_CM_10550`] It shall assign a DDS Topic and a DDS DataWriter to every :ref:`Trigger<ARMetaClass_Trigger>` defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterface.trigger`_.
   - [:need:`STK_CM_11029`] It shall assign a DDS Request Topic and a DDS Reply Topic, and create their corresponding DDS DataWriter and DataReader, to provide access to all :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`\ s defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` the role `ServiceInterface.method`_.
   - [:need:`STK_CM_11030`] It shall assign a DDS Topic and a DDS DataWriter to every :ref:`Field<ARMetaClass_Field>` defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterface.field`_ with its `Field.hasNotifier`_ attribute set to *true*.
   - [:need:`STK_CM_11031`] It shall assign a DDS Request Topic and a DDS Reply Topic, and create their corresponding DDS DataWriter and DDS DataReader, to provide access to all the :ref:`Field<ARMetaClass_Field>`\ s defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterface.field`_ with `Field.hasGetter`_ and/or `Field.hasSetter`_ attributes set to *true* via getter/setter invocation.
   - [:need:`STK_CM_09004`] It shall add the Service ID, Service Instance IDs, and :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version to the DDS DomainParticipant's USER_DATA QoS Policy.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11001
      
      <Verification criteria text>
   
.. stake_req:: Assigning a DDS DomainParticipant to a Service Instance
   :id: STK_CM_11002
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS Binding shall assign a DDS DomainParticipant to every Service Instance. The configuration of the DomainParticipant is described in the TPS_ManifestSpecification:
   
   - The Domain ID of the DomainParticipant shall be derived from the Manifest, where the :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>` element defines the `DdsServiceInstanceProps.domainId`_.
   - The QoS Profile of the DomainParticipant shall be derived from the Manifest, where the :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>` element defines the `DdsQosProps.qosProfile`_.

   Before creating a new DomainParticipant, the DDS binding shall first look for existing DomainParticipants in the current process that match the configuration criteria specified above\ [#d1e48409]_. If the search is successful, the binding shall assign the DomainParticipant found to the Service\ [#d1e48412]_; otherwise, the binding shall create a new DomainParticipant according to the desired configuration and assign it to the Service.
   
   Once the DomainParticipant is available to the Service Instance, the binding implementation shall create a DDS Publisher and a DDS Subscriber to enclose all DataWriters and DataReaders associated with the Instance. The Partition QoS of both the DDS Publisher and DDS Subscriber shall contain the following partition name:
   
   
   .. code-block:: 
      
      "ara.com://services/<svcId>_<svcInId>"
      
   Where:
   
   - **<svcId>** 
         is the Service Id derived from the Manifest, where the :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>` element defines the `DdsServiceInterfaceDeployment.serviceInterfaceId`_.
         
   - **<svcInId>** 
         is the Instance Id derived from the Manifest, where the :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>` element defines the `DdsProvidedServiceInstance.serviceInstanceId`_.
         

   Publisher and Subscriber objects may be reused across events and other resources provided by the Service Instance; therefore, they shall not be removed until the enclosing DomainParticipant is destroyed.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11002
      
      <Verification criteria text>
   
.. stake_req:: Assigning a DDS Topic and a DDS DataWriter to every Event in the ServiceInterface
   :id: STK_CM_11003
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall assign a DDS Topic to every `ServiceInterface.event`_ in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` according to the mapping rules specified in [:need:`STK_CM_11015`]. Since these DDS Topics may already be available in the DomainParticipant assigned to the Service Instance (e.g., because a different Service Instance assigned to the same DomainParticipant may have created them), the service shall first look for existing Topics in the DomainParticipant matching the required criteria. If the search is unsuccessful, the DomainParticipant shall create a new DDS Topic to represent the `ServiceInterface.event`_ as defined in [:need:`STK_CM_11015`].
   
   Once all DDS Topics representing the `ServiceInterface.event`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` are ready for use, the DomainParticipant assigned to the Service Instance shall create one DDS DataWriter of the equivalent Topic per `ServiceInterface.event`_ using the DDS Publisher created in [:need:`STK_CM_11002`]. The DataWriter shall be configured according to the `DdsQosProps.qosProfile`_ specified in the associated :ref:`DdsEventQosProps<ARMetaClass_DdsEventQosProps>`.
   
   Topic objects may be reused across service instances; therefore, they shall not be removed until the enclosing DomainParticipant is destroyed.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11003
      
      <Verification criteria text>
   
.. stake_req:: Assigning a DDS Topic and a DDS DataWriter to every Trigger in the ServiceInterface
   :id: STK_CM_10550
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall assign a DDS Topic to every `ServiceInterface.trigger`_ in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` according to the mapping rules specified in [:need:`STK_CM_10524`]. Since these DDS Topics may already be available in the DomainParticipant assigned to the Service Instance (e.g., because a different Service Instance assigned to the same DomainParticipant may have created them), the service shall first look for existing Topics in the DomainParticipant matching the required criteria. If the search is unsuccessful, the DomainParticipant shall create a new DDS Topic to represent the `ServiceInterface.trigger`_ as defined in [:need:`STK_CM_10524`].
   
   Once all DDS Topics representing the `ServiceInterface.trigger`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` are ready for use, the DomainParticipant assigned to the Service Instance shall create one DDS DataWriter of the equivalent Topic per `ServiceInterface.trigger`_ using the DDS Publisher created in [:need:`STK_CM_11002`]. The DataWriter shall be configured according to the `DdsQosProps.qosProfile`_ specified in the associated :ref:`DdsEventQosProps<ARMetaClass_DdsEventQosProps>` that in turn refers via :ref:`DdsEventDeployment<ARMetaClass_DdsEventDeployment>` to the `ServiceInterface.trigger`_\ s.
   
   Topic objects may be reused across service instances; therefore, they shall not be removed until the enclosing DomainParticipant is destroyed.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10550
      
      <Verification criteria text>
   
.. stake_req:: Assigning a DDS Request and Reply Topic, and DataWriters and DataReaders, to the Methods in the ServiceInterface
   :id: STK_CM_11029
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall instantiate a DDS Service `DOC_DDS_2d_RPC`_ to handle requests to all the `ServiceInterface.method`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   
   In practice, this implies assigning a DDS Request Topic and a DDS Reply Topic to the DDS Service that handles those method calls according to the mapping rules specified in [:need:`STK_CM_11100`]. Since these DDS Topics may already be available in the DomainParticipant assigned to the Service Instance (e.g., because a different Service Instance assigned to the same DomainParticipant may have created them), the service shall first look for existing Topics in the DomainParticipant matching the required criteria. If the search is unsuccessful, the DomainParticipant shall create new DDS Request and Reply Topics to represent the DDS Service as specified in [:need:`STK_CM_11100`].
   
   Once the corresponding DDS Request and Reply Topics are ready for use, the DomainParticipant assigned to the Service Instance shall create:
   
   - [:need:`STK_CM_11106`] A DDS DataReader of the DDS Request Topic to handle requests using the DDS Subscriber created in [:need:`STK_CM_11002`].
   - [:need:`STK_CM_11107`] A DDS DataWriter of the DDS Reply Topic to handle replies using the DDS Publisher created in [:need:`STK_CM_11002`].

   Topic objects may be reused across service instances; therefore, they shall not be removed until the enclosing DomainParticipant is destroyed.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11029
      
      <Verification criteria text>
   
The handling of method calls with DDS is specified in :ref:`Handling Method Calls<chap_3a_dds_2d_method_2d_calls>`.

.. stake_req:: Assigning a DDS Topic and a DDS DataWriter to every Field in the ServiceInterface with its hasNotifier attribute equal to true
   :id: STK_CM_11030
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall assign a DDS Topic to every `ServiceInterface.field`_ in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` with its `Field.hasNotifier`_ attribute set to *true* according to the mapping rules specified in [:need:`STK_CM_11130`]. Since these DDS Topics may already be available in the DomainParticipant assigned to the Service Instance (e.g., because a different Service Instance assigned to the same DomainParticipant may have created them), the service shall first look for existing Topics in the DomainParticipant matching the required criteria. If the search is unsuccessful, the DomainParticipant shall create a new DDS Topic to represent the `ServiceInterface.field`_ as defined in [:need:`STK_CM_11130`].
   
   Once all DDS Topics representing the `ServiceInterface.field`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` are ready for use, the DomainParticipant assigned to the Service Instance shall create one DDS DataWriter of the equivalent Topic per `ServiceInterface.field`_ with the `Field.hasNotifier`_ attribute set to *true* using the DDS Publisher created in [:need:`STK_CM_11002`]. The DataWriter shall be configured according to the `DdsQosProps.qosProfile`_ specified in the associated :ref:`DdsFieldQosProps<ARMetaClass_DdsFieldQosProps>`.
   
   Topic objects may be reused across service instances; therefore, they shall not be removed until the enclosing DomainParticipant is destroyed.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11030
      
      <Verification criteria text>
   
.. stake_req:: Assigning a DDS Request and Reply Topic, and DataWriters and DataReaders, to the Field Getters/Setters in the ServiceInterface
   :id: STK_CM_11031
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall instantiate a DDS Service `DOC_DDS_2d_RPC`_ to handle get/set requests to all the `ServiceInterface.field`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` with `Field.hasGetter`_ and/or `Field.hasSetter`_ set to *true*.
   
   In practice, this implies assigning a DDS Request Topic and a DDS Reply Topic to the DDS Service according to the mapping rules specified in [:need:`STK_CM_11144`]. Since these DDS Topics may already be available in the DomainParticipant assigned to the Service Instance (e.g., because a different Service Instance assigned to the same DomainParticipant may have created them), the service shall first look for existing Topics in the DomainParticipant matching the required criteria. If the search is unsuccessful, the DomainParticipant shall create new DDS Request and Reply Topics to represent the DDS Service as specified in [:need:`STK_CM_11144`].
   
   Once the corresponding DDS Request and Reply Topics are ready for use, the DomainParticipant assigned to the Service Instance shall create:
   
   - [:need:`STK_CM_11149`] A DDS DataReader of the DDS Request Topic to handle requests using the DDS Subscriber created in [:need:`STK_CM_11002`].
   - [:need:`STK_CM_11150`] A DDS DataWriter of the DDS Reply Topic to handle replies using the DDS Publisher created in [:need:`STK_CM_11002`].

   Topic objects may be reused across service instances; therefore, they shall not be removed until the enclosing DomainParticipant is destroyed.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11031
      
      <Verification criteria text>
   
The handling of fields with DDS is specified in section :ref:`Handling Fields<chap_3a_dds_2d_fields>`.

.. stake_req:: Adding Service IDs, Service Instance IDs, and ServiceInterface Contract Versions to the DDS DomainParticipant's USER_DATA QoS Policy
   :id: STK_CM_09004
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The binding implementation shall configure the USER_DATA QoS Policy of the DDS DomainParticipant associated with the Service Instance to propagate Service IDs, Instance IDs, and :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract versions, using the native DDS discovery mechanisms defined in `DOC_DDS_2d_RTPS`_. The USER_DATA QoS Policy appends a user-defined value to the DomainParticipant's discovery messages. This information shall be used by ara::com Clients and DDS native applications to identify a DomainParticipant as an \`\`ara::com DomainParticipant'' that provides one or more Service Instances.
   
   Service IDs, Service Instance IDs, and :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract versions shall be encoded in the USER_DATA QoS Policy in string format according to the following pattern:
   
   
   .. code-block:: 
      
      "ara.com://services/<svcId>_<svcInId>-<svcMajVersion>.<svcMinVersion>
      [&<svcId>_<svcInId>-<svcMajVersion>.<svcMinVersion>]*"
      
   Where:
   
   - **<svcId>** 
         is the Service ID derived from the Manifest, where the :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>` element defines the `DdsServiceInterfaceDeployment.serviceInterfaceId`_.
         
   - **<svcInId>** 
         is the Instance ID derived from the Manifest, where the :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>` element defines the `DdsProvidedServiceInstance.serviceInstanceId`_.
         
   - **<svcMajVersion>** 
         is derived from the Manifest, where the `ServiceInterface.majorVersion`_ element of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` defines the contract's major version.
         
   - **<svcMinVersion>** 
         is derived from the Manifest, where the `ServiceInterface.minorVersion`_ element of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` defines the contract's minor version.
         

   Because a DomainParticipant may be associated with one or more Service Instances, the syntax specified above allows appending one or more *<svcId>_<svcInId>-<svcMajVersion>.<svcMinVersion>* pairs to the USER_DATA QoS:
   
   - If USER_DATA QoS is empty, the binding implementation shall set it to *"ara.com://services/<svcId>_<svcInId>-<svcMajVersion>.<svcMinVersion>"*.
   - Else, if USER_DATA QoS is not empty, the binding implementation shall append the Service ID and Instance to the current value preceded by an ampersand symbol (i.e., *"&<svcId>_<svcInId>-<svcMajVersion>.<svcMinVersion>"*\ ).

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_, `RS_CM_00500`_, `RS_CM_00501`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_09004
      
      <Verification criteria text>
    
.. stake_req:: Mapping of StopOfferService method
   :id: STK_CM_11005
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to stop offering a Service, the DDS Binding shall perform the following operations:
   
   - It shall remove the appropriate Service and Instance IDs from the USER_DATA QoS Policy of the DDS DomainParticipant assigned to the Service Instance.
   - It shall remove all DDS DataWriters associated with `ServiceInterface.event`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` created in previous calls to the *OfferService()* method.
   - It shall remove all DDS DataWriters associated with `ServiceInterface.trigger`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` created in previous calls to the *OfferService()* method.
   - It shall remove all DDS DataWriters and DataReaders associated with the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`\ s defined in the role `ServiceInterface.method`_ created in previous calls to the *OfferService()* method.
   - It shall remove all DDS DataWriters associated with `ServiceInterface.field`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` with their `Field.hasNotifier`_ attribute set to *true* created in previous calls to the *OfferService()* method.
   - It shall remove all DDS DataWriters and DataReaders associated with the `ServiceInterface.field`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` with `Field.hasGetter`_ and/or `Field.hasSetter`_ attributes set to *true* created in previous calls to the *OfferService()* method.

   (`RS_CM_00204`_, `RS_CM_00105`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11005
      
      <Verification criteria text>
   
.. stake_req:: Mapping of FindService method
   :id: STK_CM_11006
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to find remote Services, the DDS Binding shall perform the following operations:
   
   - [:need:`STK_CM_11007`] It shall look for an existing DDS DomainParticipant capable of finding remote Services Instances. If such DomainParticipant does not exist, the DDS binding shall create a new one as specified in [:need:`STK_CM_11008`].
   - [:need:`STK_CM_11009`] It shall iterate over the list of discovered remote DomainParticipants and look for those associated with Service Instances that: (1) match the filter criteria specified in the *FindService()* call, (2) have a compatible :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version, and (3) have a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version that is not part of a :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`.\ `DdsRequiredServiceInstance.blacklistedVersion`_.
   - It shall return a *HandleType* object for every Service Instance that: (1) matches the filter criteria, (2) has a compatible :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version, and (3) has a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version that is not part of a :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`.\ `DdsRequiredServiceInstance.blacklistedVersion`_. The Handle object shall contain a reference to both the DomainParticipant that was used in the discovery phase and the DDS Publisher and Subscriber created to match the partition of the remote service instance (see [:need:`STK_CM_11009`]), so that they can be used to create the appropriate DataWriters and DataReaders to handle remote communication.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00102`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11006
      
      <Verification criteria text>
   
.. stake_req:: Finding a DDS DomainParticipant suitable for performing client-side operations
   :id: STK_CM_11007
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall provide client-side methods with a DDS DomainParticipant capable of discovering and communicating with remote DDS DomainParticipants assigned to the requested Service Instance(s). The configuration of the DomainParticipant is described in the TPS_ManifestSpecification:
   
   - The Domain ID of the DomainParticipant shall be derived from the Manifest, where the :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>` element defines the `DdsServiceInstanceProps.domainId`_.
   - The QoS Profile of the DomainParticipant shall be derived from the Manifest, where the :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>` element defines the `DdsQosProps.qosProfile`_.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00102`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11007
      
      <Verification criteria text>
   
.. stake_req:: Creating a DDS DomainParticipant suitable for performing client-side operations
   :id: STK_CM_11008
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   To create a DomainParticipant capable of discovering and communicating with remote DDS DomainParticipants assigned to Service Instances, the binding implementation shall use the configuration parameters in the TPS_ManifestSpecification described in [:need:`STK_CM_11007`].
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00102`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11008
      
      <Verification criteria text>
   
.. stake_req:: Discovering remote Service Instances through DDS DomainParticipants
   :id: STK_CM_11009
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   DDS DomainParticipants created or retrieved in the context of Service Discovery are responsible for discovering remote DomainParticipants assigned to ara::com Service Instances.
   
   To retrieve the list of discovered Service Instances, the DDS binding shall iterate first the list of remote DomainParticipants the DomainParticipant has discovered so far. This shall be done by calling *read()* on the DomainParticipant's built-in DataReader for the *DCPSParticipant* Topic. *DCPSParticipant* is a standard DDS Topic defined in `DOC_DDS_2d_RTPS`_ that DomainParticipants use to inform other DomainParticipants of their presence in the network. Among other things, *DCPSParticipant* Topics propagate the DomainParticipant's USER_DATA QoS Policy; therefore, these messages provide all the necessary information to identify remote DomainParticipants associated with ara::com Service Instances.
   
   The DDS binding shall analyze the content of the USER_DATA QoS of each remote DomainParticipant and check whether they are associated with Service Instances matching the following criteria:
   
   If `DdsRequiredServiceInstance.requiredServiceInstanceId`_ is set to \`\`ALL'', the binding shall return a new handle for each service instance found in remote DomainParticipants' USER_DATA QoS according to the following pattern:
   
   
   .. code-block:: 
      
      "ara.com://services/.*<svcId>.*"
      
   Else, if `DdsRequiredServiceInstance.requiredServiceInstanceId`_ is set to any value other than \`\`ALL'', the binding shall return a new handle for every service instance found in remote DomainParticipants' USER_DATA QoS according to the following pattern:
   
   
   .. code-block:: 
      
      "ara.com://services/.*<svcId>_<reqSvcInId>.*"
      
   Where:
   
   - **<svcId>** 
         is the corresponding `DdsServiceInterfaceDeployment.serviceInterfaceId`_.
         
   - **<reqSvcInId>** 
         is the corresponding `DdsRequiredServiceInstance.requiredServiceInstanceId`_.
         

   In either case, before returning new handles the binding implementation shall evaluate the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version for the corresponding Service Instance in the content of the USER_DATA QoS. The binding shall return a new handle only if:
   
   #. The :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version of the discovered service instance is compatible with the `AdaptivePlatformServiceInstance.serviceInterfaceDeployment`_ version of the :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>` according to [`RS_CM_00501`_].
   #. The :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version is not part of any :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`.\ `DdsRequiredServiceInstance.blacklistedVersion`_, according to [`RS_CM_00701`_].

   Before returning new handles, the binding implementation shall ensure that the DomainParticipant used in the discovery phase has one DDS Publisher and one DDS Subscriber per service instance found matching the filter criteria\ [#d1e49706]_. The Partition QoS of both DDS Publisher and DDS Subscriber shall contain the following partition name to match the partition in which the DataReaders and DataWriters associated with the remote service instance are operating (in consonance with [:need:`STK_CM_11002`]):
   
   
   .. code-block:: 
      
      "ara.com://services/<svcId>_<reqSvcInId>"
      
   If the binding implementation does not find a DDS Publisher with the aforementioned requirements, it shall create a new one and configure the Publisher's Partition QoS with the partition name defined above. Likewise, if it does not find a DDS Subscriber with those requirements, it shall create a new one and configure it accordingly.
   
   Publisher and Subscriber objects may be reused across proxies associated with a remote service instance; therefore, they shall not be removed until the enclosing DomainParticipant is destroyed.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00102`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11009
      
      <Verification criteria text>
   
.. stake_req:: Mapping of StartFindService method
   :id: STK_CM_11010
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to start a continuous service search, the DDS Binding shall perform the following operations:
   
   - [:need:`STK_CM_11007`] It shall look for an existing DDS DomainParticipant capable of finding remote Service Instances. If such DomainParticipant does not exist, the DDS binding shall create it as specified in [:need:`STK_CM_11008`].
   - [:need:`STK_CM_11011`] It shall define a DDS BuiltinParticipantListener capable of calling the given *FindServiceHandler* upon the occurrence of any of the following events:

     #. A remote DomainParticipant assigned to a matching Service is discovered.
     #. A remote DomainParticipant assigned to a matching Service does not contain the service anymore (i.e., any time a remote DomainParticipant stopped offering a matching Service by removing it from its USER_DATA QoS).
     #. A remote DomainParticipant assigned to a matching Service ceases to exist (i.e., the instance state is either *NOT_ALIVE_DISPOSED* or *NOT_ALIVE_NO_WRITERS*\ ).

   - [:need:`STK_CM_11012`] It shall bind the defined BuiltinParticipantListener to the DomainParticipant.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00102`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11010
      
      <Verification criteria text>
   
.. stake_req:: Defining a DDS BuiltinParticipantListener
   :id: STK_CM_11011
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS Binding implementation shall define a *BuiltinParticipantListener* class to handle notifications whenever a remote DomainParticipant is discovered. This class shall derive from the standard *DataReaderListener* class `DOC_DDS`_, specifying that the data type of the samples to be handled is *ParticipantBuiltinTopicData*---the data type associated with the built-in DataReader for samples of *DCPSParticipant* Topic `DOC_DDS_2d_RTPS`_.
   
   *BuiltinParticipantListener* shall implement the following methods according to the specified instructions:
   
   - A Constructor that takes as a parameter references to a *FindServiceHandler* and a `DdsRequiredServiceInstance.requiredServiceInstanceId`_. These references shall be stored in member variables so that they can be used by subsequent executions of *on_data_available()*---which is the method the listener calls every time a new DomainParticipant is discovered.
   - An *on_data_available()* method that calls *FindServiceHandler* using the value of the member variable `DdsRequiredServiceInstance.requiredServiceInstanceId`_. If the returned `ServiceHandleContainer`_ contains more than one element, *on_data_available()* shall invoke *FindServiceHandler* and pass the container as a parameter; otherwise the method shall return and perform no further action.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00102`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11011
      
      <Verification criteria text>
   
.. stake_req:: Binding a BuiltinParticipantListener to a DDS DomainParticipant
   :id: STK_CM_11012
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   To bind a *BuiltinParticipantListener* to a DDS DomainParticipant, the DDS binding implementation shall create a new *BuiltinParticipantListener* object (see [STK_CM_11011]) passing *FindServiceHandler* and `DdsRequiredServiceInstance.requiredServiceInstanceId`_ to the listener's constructor. Then service shall then bind the newly created listener to the DomainParticipant using the *set_listener()* method with *StatusMask = DATA_AVAILABLE_STATUS*\ \ [#d1e50002]_.
   
   The BuiltinParticipantListener shall be removed when the enclosing DomainParticipant is destroyed.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00102`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11012
      
      <Verification criteria text>
   
.. stake_req:: Mapping of StopFindService method
   :id: STK_CM_11013
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to stop a continuous service search initiated by a previous call to *StartFindService()*, the DDS Binding shall perform the following operations:
   
   - [:need:`STK_CM_11007`] It shall look for an existing DDS DomainParticipant capable of finding remote Service Instances. If such DomainParticipant does not exist, *StopFindService()* shall return and perform no further action.
   - [:need:`STK_CM_11014`] It shall unbind the *BuiltinParticipantListener* from the retrieved DDS DomainParticipant\ [#d1e50085]_.

   (`RS_CM_00204`_, `RS_CM_00200`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11013
      
      <Verification criteria text>
   
.. stake_req:: Unbinding a BuiltinParticipantListener from a DDS DomainParticipant
   :id: STK_CM_11014
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to unbind a *BuiltinParticipantListener* from a DDS DomainParticipant, the DDS binding implementation service shall invoke the DomainParticipant's *set_listener()* method to disable the listener. In that case, *set_listener()* shall be called with *StatusMask = STATUS_MASK_NONE*.
   
   (`RS_CM_00204`_, `RS_CM_00200`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11014
      
      <Verification criteria text>
   

Service Discovery via Topic
^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. stake_req:: Mapping of OfferService method
   :id: STK_CM_90502
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to offer a Service, the DDS Binding shall perform the following operations:
   
   - [:need:`STK_CM_90503`] It shall assign a DDS DomainParticipant to the Service Instance.
   - [:need:`STK_CM_90504`] It shall assign a DDS Topic and a DDS DataWriter to every :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterface.event`_.
   - [:need:`STK_CM_90505`] It shall assign a DDS Request Topic and a DDS Reply Topic, and create their corresponding DDS DataWriter and DataReader, to provide access to all :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`\ s defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` the role `ServiceInterface.method`_.
   - [:need:`STK_CM_90506`] It shall assign a DDS Topic and a DDS DataWriter to every :ref:`Field<ARMetaClass_Field>` defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterface.field`_ with its `Field.hasNotifier`_ attribute set to *true*.
   - [:need:`STK_CM_90507`] It shall assign a DDS Request Topic and a DDS Reply Topic, and create their corresponding DDS DataWriter and DDS DataReader, to provide access to all the :ref:`Field<ARMetaClass_Field>`\ s defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterface.field`_ with `Field.hasGetter`_ and/or `Field.hasSetter`_ attributes set to *true* via getter/setter invocation.
   - [:need:`STK_CM_90508`] It shall advertise the Service Interface ID, Service Instance ID, and :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version via the *ara.com://services/discovery* DDS topic

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90502
      
      <Verification criteria text>
   
.. stake_req:: Assigning a DDS DomainParticipant to a Service Instance
   :id: STK_CM_90503
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS Binding shall assign a DDS DomainParticipant to every Service Instance. The configuration of the DomainParticipant is described in the TPS_ManifestSpecification:
   
   - The Domain ID of the DomainParticipant shall be derived from the Manifest, where the :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>` element defines the `DdsServiceInstanceProps.domainId`_.
   - The QoS Profile of the DomainParticipant shall be derived from the Manifest, where the :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>` element defines the `DdsQosProps.qosProfile`_.

   Before creating a new DomainParticipant, the DDS binding shall first look for existing DomainParticipants in the current process that match the configuration criteria specified above\ [#d1e50384]_. If the search is successful, the binding shall assign the DomainParticipant found to the Service\ [#d1e50387]_; otherwise, the binding shall create a new DomainParticipant according to the desired configuration and assign it to the Service.
   
   Once the DomainParticipant is available to the Service Instance, the binding implementation shall create a DDS Publisher and a DDS Subscriber to enclose all DataWriters and DataReaders associated with the Service Instance.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90503
      
      <Verification criteria text>
   
.. stake_req:: Assigning a DDS Topic and a DDS DataWriter to every Event in the ServiceInterface
   :id: STK_CM_90504
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall assign a DDS Topic to every `ServiceInterface.event`_ in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` according to the mapping rules specified in [:need:`STK_CM_11015`]. Since these DDS Topics may already be available in the DomainParticipant assigned to the Service Instance (e.g., because a different Service Instance assigned to the same DomainParticipant may have created them), the service shall first look for existing Topics in the DomainParticipant matching the required criteria. If the search is unsuccessful, the DomainParticipant shall create a new DDS Topic to represent the `ServiceInterface.event`_ as defined in [:need:`STK_CM_11015`].
   
   Once all DDS Topics representing the `ServiceInterface.event`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` are ready for use, the DomainParticipant assigned to the Service Instance shall create one DDS DataWriter of the equivalent Topic per `ServiceInterface.event`_ using the DDS Publisher created in [:need:`STK_CM_90503`]. The DataWriter shall be configured according to the `DdsQosProps.qosProfile`_ specified in the associated :ref:`DdsEventQosProps<ARMetaClass_DdsEventQosProps>`.
   
   Topic objects may be reused across service instances; therefore, they shall not be removed until the enclosing DomainParticipant is destroyed.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90504
      
      <Verification criteria text>
   
.. stake_req:: Assigning a DDS Request and Reply Topic, and DataWriters and DataReaders, to the Methods in the ServiceInterface
   :id: STK_CM_90505
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall instantiate a DDS Service `DOC_DDS_2d_RPC`_ to handle requests to all the `ServiceInterface.method`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   
   In practice, this implies assigning a DDS Request Topic and a DDS Reply Topic to the DDS Service that handles those method calls according to the mapping rules specified in [:need:`STK_CM_11100`]. Since these DDS Topics may already be available in the DomainParticipant assigned to the Service Instance (e.g., because a different Service Instance assigned to the same DomainParticipant may have created them), the service shall first look for existing Topics in the DomainParticipant matching the required criteria. If the search is unsuccessful, the DomainParticipant shall create new DDS Request and Reply Topics to represent the DDS Service as specified in [:need:`STK_CM_11100`].
   
   Once the corresponding DDS Request and Reply Topics are ready for use, the DomainParticipant assigned to the Service Instance shall create:
   
   - [:need:`STK_CM_11106`] A DDS DataReader of the DDS Request Topic to handle requests using the DDS Subscriber created in [:need:`STK_CM_90503`].
   - [:need:`STK_CM_11107`] A DDS DataWriter of the DDS Reply Topic to handle replies using the DDS Publisher created in [:need:`STK_CM_90503`].

   Topic objects may be reused across service instances; therefore, they shall not be removed until the enclosing DomainParticipant is destroyed.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90505
      
      <Verification criteria text>
   
The handling of method calls with DDS is specified in :ref:`Handling Method Calls<chap_3a_dds_2d_method_2d_calls>`.

.. stake_req:: Assigning a DDS Topic and a DDS DataWriter to every Field in the ServiceInterface with its hasNotifier attribute equal to true
   :id: STK_CM_90506
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall assign a DDS Topic to every `ServiceInterface.field`_ in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` with its `Field.hasNotifier`_ attribute set to *true* according to the mapping rules specified in [:need:`STK_CM_11130`]. Since these DDS Topics may already be available in the DomainParticipant assigned to the Service Instance (e.g., because a different Service Instance assigned to the same DomainParticipant may have created them), the service shall first look for existing Topics in the DomainParticipant matching the required criteria. If the search is unsuccessful, the DomainParticipant shall create a new DDS Topic to represent the `ServiceInterface.field`_ as defined in [:need:`STK_CM_11130`].
   
   Once all DDS Topics representing the `ServiceInterface.field`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` are ready for use, the DomainParticipant assigned to the Service Instance shall create one DDS DataWriter of the equivalent Topic per `ServiceInterface.field`_ with the `Field.hasNotifier`_ attribute set to *true* using the DDS Publisher created in [:need:`STK_CM_90503`]. The DataWriter shall be configured according to the `DdsQosProps.qosProfile`_ specified in the associated :ref:`DdsFieldQosProps<ARMetaClass_DdsFieldQosProps>`.
   
   Topic objects may be reused across service instances; therefore, they shall not be removed until the enclosing DomainParticipant is destroyed.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90506
      
      <Verification criteria text>
   
.. stake_req:: Assigning a DDS Request and Reply Topic, and DataWriters and DataReaders, to the Field Getters/Setters in the ServiceInterface
   :id: STK_CM_90507
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall instantiate a DDS Service `DOC_DDS_2d_RPC`_ to handle get/set requests to all the `ServiceInterface.field`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` with `Field.hasGetter`_ and/or `Field.hasSetter`_ set to *true*.
   
   In practice, this implies assigning a DDS Request Topic and a DDS Reply Topic to the DDS Service according to the mapping rules specified in [:need:`STK_CM_11144`]. Since these DDS Topics may already be available in the DomainParticipant assigned to the Service Instance (e.g., because a different Service Instance assigned to the same DomainParticipant may have created them), the service shall first look for existing Topics in the DomainParticipant matching the required criteria. If the search is unsuccessful, the DomainParticipant shall create new DDS Request and Reply Topics to represent the DDS Service as specified in [:need:`STK_CM_11144`].
   
   Once the corresponding DDS Request and Reply Topics are ready for use, the DomainParticipant assigned to the Service Instance shall create:
   
   - [:need:`STK_CM_11149`] A DDS DataReader of the DDS Request Topic to handle requests using the DDS Subscriber created in [:need:`STK_CM_90503`].
   - [:need:`STK_CM_11150`] A DDS DataWriter of the DDS Reply Topic to handle replies using the DDS Publisher created in [:need:`STK_CM_90503`].

   Topic objects may be reused across service instances; therefore, they shall not be removed until the enclosing DomainParticipant is destroyed.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90507
      
      <Verification criteria text>
   
The handling of fields with DDS is specified in section :ref:`Handling Fields<chap_3a_dds_2d_fields>`.

.. stake_req:: Advertising Service IDs, Service Instance IDs, and ServiceInterface Contract Versions over the ara.com://services/discovery topic
   :id: STK_CM_90508
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The binding implementation shall configure DDS Topic, Publisher and DataWriter objects supporting the publication of announcement messages over the *ara.com://services/discovery* topic, whose type is *ServiceAnnouncementMessage* and is defined as follows\ [#d1e50837]_:
   
   
   .. code-block:: 
      
      module dds {
      module ara {
      module com {
      
      enum ServiceInstanceResourceIdentifierType {
            SERVICE_INSTANCE_RESOURCE_PARTITION,
            SERVICE_INSTANCE_RESOURCE_TOPIC_PREFIX,
            SERVICE_INSTANCE_RESOURCE_INSTANCE_ID
      };
      
      struct ServiceVersion {
            uint32 major_version;
            uint32 minor_version;
      };
      
      struct ServiceAnnouncementMessage {
            @key string<256> interface_id;
            @key uint16 instance_id;
            ServiceVersion version;
            ServiceInstanceResourceIdentifierType identifier_type;
      };
      
      }; // module com
      }; // module ara
      }; // module dds
      
   Where:
   
   - **interface_id** 
         is the Service Instance ID derived from the Manifest, where the :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>` defines the `DdsServiceInterfaceDeployment.serviceInterfaceId`_. The value of this field contributes to the topic instance key
         
   - **instance_id** 
         is the Service Instance ID derived from the Manifest, where the :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>` element defines the `DdsServiceInterfaceDeployment.serviceInterfaceId`_. The value of this field contributes to the topic instance key
         
   - **version** 
         is derived from the Manifest, where the `ServiceInterface.majorVersion`_ element of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` defines the contract major version, and the `ServiceInterface.minorVersion`_ element of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` defines the contract minor version
         
   - **identifier_type** 
         defines the protocol used by consumers of the Service Instance to bind themselves with it. This choice will determine topic naming, usage of partitions and the relevance of in-band instance identifiers in the following requirements: [:need:`STK_CM_11015`], [:need:`STK_CM_11100`], [:need:`STK_CM_11130`], [:need:`STK_CM_11144`] and [:need:`STK_CM_10524`].
         

   In order to guarantee reception of *ServiceAnnouncementMessage* samples by all Service Interface consumers, including those joining after the Service Instance has been advertised, the following DataWriter QoS policies shall be set for the *ara.com://services/discovery* topic:
   
   - *RELIABILITY* set to *RELIABLE*
   - *HISTORY* set to *KEEP_LAST* with *DEPTH* set to 1
   - *DURABILITY* set to *TRANSIENT_LOCAL*

   Once the *ara.com://services/discovery* topic DataWriter is properly set up and ready to use, the offering Service Instance shall:
   
   #. Instantiate a *ServiceAnnouncementMessage* sample, update it with the proper values uniquely identifying the Service Instance, and use it to register via *register_instance()* a unique instance (keyed by *interface_id* and *instance_id*\ )
   #. Use the Instance Handle returned by the previous step to publish the sample via *write()*
   #. Keep a copy the sample and the Instance Handle for use upon Service Instance tear down (see [:need:`STK_CM_11005`])

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00101`_, `RS_CM_00500`_, `RS_CM_00501`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90508
      
      <Verification criteria text>
   
.. stake_req:: Mapping of StopOfferService method
   :id: STK_CM_90509
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to stop offering a Service, the DDS Binding shall perform the following operations:
   
   - Call *dispose()* using the sample and the Instance Handle kept during Service Instance announcement (see [:need:`STK_CM_90508`])
   - It shall remove all DDS DataWriters associated with `ServiceInterface.event`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` created in previous calls to the *OfferService()* method.
   - It shall remove all DDS DataWriters and DataReaders associated with the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`\ s defined in the role `ServiceInterface.method`_ created in previous calls to the *OfferService()* method.
   - It shall remove all DDS DataWriters associated with `ServiceInterface.field`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` with their `Field.hasNotifier`_ attribute set to *true* created in previous calls to the *OfferService()* method.
   - It shall remove all DDS DataWriters and DataReaders associated with the `ServiceInterface.field`_\ s in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` with `Field.hasGetter`_ and/or `Field.hasSetter`_ attributes set to *true* created in previous calls to the *OfferService()* method.

   (`RS_CM_00204`_, `RS_CM_00105`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90509
      
      <Verification criteria text>
   
.. stake_req:: Mapping of FindService method
   :id: STK_CM_90510
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to find remote Services, the DDS Binding shall perform the following operations:
   
   - [:need:`STK_CM_90511`] It shall look for an existing DDS DomainParticipant capable of finding remote Services Instances. If such DomainParticipant does not exist, the DDS binding shall create a new one as specified in [:need:`STK_CM_90512`].
   - [:need:`STK_CM_90513`] It shall create a DataReader matching the Topic and QoS policies defined by [:need:`STK_CM_90508`], looking into all samples received for those associated with Service Instances that: (1) match the filter criteria specified in the *FindService()* call, (2) have a compatible :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version, and (3) have a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version that is not part of a :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`.\ `DdsRequiredServiceInstance.blacklistedVersion`_.
   - It shall return a *HandleType* object for every Service Instance that: (1) matches the filter criteria, (2) has a compatible :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version, and (3) has a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version that is not part of a :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`.\ `DdsRequiredServiceInstance.blacklistedVersion`_.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00102`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90510
      
      <Verification criteria text>
   
.. stake_req:: Finding a DDS DomainParticipant suitable for performing client-side operations
   :id: STK_CM_90511
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall provide client-side methods with a DDS DomainParticipant capable of discovering and communicating with remote DDS DomainParticipants assigned to the requested Service Instance(s). The configuration of the DomainParticipant is described in the TPS_ManifestSpecification:
   
   - The Domain ID of the DomainParticipant shall be derived from the Manifest, where the :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>` element defines the `DdsServiceInstanceProps.domainId`_.
   - The QoS Profile of the DomainParticipant shall be derived from the Manifest, where the :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>` element defines the `DdsQosProps.qosProfile`_.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00102`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90511
      
      <Verification criteria text>
   
.. stake_req:: Creating a DDS DomainParticipant suitable for performing client-side operations
   :id: STK_CM_90512
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   To create a DomainParticipant capable of discovering and communicating with remote DDS DomainParticipants assigned to Service Instances, the binding implementation shall use the configuration parameters in the TPS_ManifestSpecification described in [:need:`STK_CM_90511`].
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00102`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90512
      
      <Verification criteria text>
   
.. stake_req:: Discovering remote Service Instances through the ara.com://services/discovery topic
   :id: STK_CM_90513
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   DDS DomainParticipants created or retrieved in the context of Service Discoverty are responsible for discovering remote DomainParticipants assigned to ara::com Service Instances.
   
   To retrieve a list of discovered Service Instances, the DDS binding shall process inbound *ServiceAnnouncementMessage* samples from the *ara.com://services/discovery* topic. This shall be done by calling *read()* on the DataReader object defined by [:need:`STK_CM_90510`].
   
   If `DdsRequiredServiceInstance.requiredServiceInstanceId`_ is set to *ALL*, the binding shall return a new handle for each service instance declared by inbound *ServiceAnnouncementMessage*, as long as its *interface_id* field matches the corresponding `DdsServiceInterfaceDeployment.serviceInterfaceId`_.
   
   Else, if `DdsRequiredServiceInstance.requiredServiceInstanceId`_ is set to any value other than *ALL*, the binding should return a new handle for each service instance declared by inbound *ServiceAnnouncementMessage*, as long as its *interface_id* field matches the `DdsServiceInterfaceDeployment.serviceInterfaceId`_ and its *instance_id* field matches `DdsRequiredServiceInstance.requiredServiceInstanceId`_.
   
   In either case, before returning new handles, the binding implementation shall evaluate the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version for the corresponding Service Instance in the content of the *ServiceAnnouncementMessage* samples. The binding shall return a new handle only if:
   
   #. The :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version of the discovered service instance is compatible with the `AdaptivePlatformServiceInstance.serviceInterfaceDeployment`_ version of the :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>` according to [RS_CM_00501]
   #. The :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` contract version is not part of any :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`.\ `DdsRequiredServiceInstance.blacklistedVersion`_, according to [RS_CM_00701].

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00102`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90513
      
      <Verification criteria text>
   
.. stake_req:: Mapping of StartFindService method
   :id: STK_CM_90514
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to start a continuous service search, the DDS Binding shall perform the following operations:
   
   - [:need:`STK_CM_90511`] It shall look for an existing DDS DomainParticipant capable of finding remote Service Instances. If such DomainParticipant does not exist, the DDS binding shall create it as specified in [:need:`STK_CM_90512`].
   - It shall continuously monitor arrival of *ServiceAnnouncementMessage* samples through the *ara.com://services/discovery* topic, calling *FindServiceHandler* whenever a matching Service Instance is discovered.

   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00102`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90514
      
      <Verification criteria text>
   
.. stake_req:: Mapping of StopFindService method
   :id: STK_CM_90515
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to stop a continuous service search initiated by a previous call to *StartFindService()*, the DDS Binding shall perform the following operations:
   
   - [:need:`STK_CM_90511`] It shall look for an existing DDS DomainParticipant capable of finding remote Service Instances. If such DomainParticipant does not exist, *StopFindService()* shall return and perform no further action.
   - It shall stop monitoring the arrival of *ServiceAnnouncementMessage* samples through the *ara.com://services/discovery* topic.

   (`RS_CM_00204`_, `RS_CM_00200`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90515
      
      <Verification criteria text>
   

.. _chap_3a_Haning_Events__77da6a01:

Handling Events
^^^^^^^^^^^^^^^

.. stake_req:: Mapping Events to DDS Topics
   :id: STK_CM_11015
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall map every :ref:`VariableDataPrototype<ARMetaClass_VariableDataPrototype>` defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterface.event`_ to a DDS Topic. The equivalent DDS Topic shall be configured as follows:
   
   - The Topic Name shall be derived from the Manifest according to the following rules:

     - If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION* or *SERVICE_INSTANCE_RESOURCE_INSTANCE_ID*, then the topic name shall be set to *ara.com://services/<InterfaceID>/<Major>.<Minor>/<TopicName>*
     - Additionally, if the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, then samples of this topic shall be sent and received via DataWriters and DataReaders whose respective parent Publisher and Subscriber objects include the following partition in the PARTITION QoS policy: *ara.com://services/<InterfaceID>/<InstanceId>*
     - Finally, if the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_TOPIC_PREFIX*, then the topic name shall be set to *ara.com://services/<InterfaceID>/<InstanceID>/<TopicName>*
     - Where:
   - **<InterfaceID>** 
             is the value of :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`.\ `DdsServiceInterfaceDeployment.serviceInterfaceId`_
             
   - **<InstanceID>** 
             is the value of either :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>`.\ `DdsProvidedServiceInstance.serviceInstanceId`_ or :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`.\ `DdsRequiredServiceInstance.requiredServiceInstanceId`_
             
   - **<Major> and <Minor>** 
             are the values of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.majorVersion`_ and :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.minorVersion`_, respectively
             
   - **<TopicName>** 
             is the value of :ref:`DdsEventDeployment<ARMetaClass_DdsEventDeployment>`.\ `DdsEventDeployment.topicName`_
             


   - The Topic Data Type shall be defined as specified in [STK_CM_11016], and shall be registered under the equivalent data type name.

   (`RS_CM_00204`_, `RS_CM_00201`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11015
      
      <Verification criteria text>
   
.. stake_req:: DDS Topic data type definition
   :id: STK_CM_11016
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The data type of a DDS Topic representing an Event shall be constructed according to the following IDL definition:
   
   
   .. code-block:: 
      
      struct <eventTypeName>EventType {
          @key uint16 instance_id;
          <eventTypeName> data;
      };
      
   Where:
   
   - **<eventTypeName>** 
         is the *Cpp Implementation Data Type symbol*
         
   - **instance_id** 
         is a *@key* member of the type, which identifies all samples with the same *instance_id* as samples of the same Topic Instance.
         
   - **data** 
         is the actual value of the `ServiceInterface.event`_, which shall be constructed and encoded according to the DDS serialization rules. The *@external* annotation is optionally allowed, for cases where references yield implementation benefits over values.
         

   (`RS_CM_00204`_, `RS_CM_00201`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11016
      
      <Verification criteria text>
   
The DDS serialization rules are defined in section :ref:`Serialization of Payload<chap_3a_ddsserialization>`.

.. stake_req:: Mapping of Send method
   :id: STK_CM_11017
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to send an event message, the DDS Binding shall construct a new sample of the equivalent DDS Topic data type (see [:need:`STK_CM_11016`]) as follows:
   
   - The Instance Id field (\ *instance_id*\ ) shall be derived from the Manifest, where the :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>` element defines the `DdsProvidedServiceInstance.serviceInstanceId`_.
   - The Data field (\ *data*\ ) shall point to the *data* input parameter of the *Send()* method.

   That sample shall be then passed as a parameter to the *write()* method of the DDS DataWriter associated with the `ServiceInterface.event`_, which shall serialize the sample according to the serialization rules, and publish it over DDS.
   
   (`RS_CM_00204`_, `RS_CM_00201`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11017
      
      <Verification criteria text>
   
The DDS serialization rules are defined in section :ref:`Serialization of Payload<chap_3a_ddsserialization>`.

.. stake_req:: Mapping of Subscribe method
   :id: STK_CM_11018
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to subscribe to an event, the DDS binding shall create a DDS DataReader using the DDS Subscriber created for the proxy in [:need:`STK_CM_11009`]. The rules to create the DataReader are specified in [:need:`STK_CM_11019`].
   
   (`RS_CM_00204`_, `RS_CM_00103`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11018
      
      <Verification criteria text>
   
.. stake_req:: Creating a DDS DataReader for event subscription
   :id: STK_CM_11019
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall create a DDS DataReader for the Topic associated with the `ServiceInterface.event`_ (see [:need:`STK_CM_11015`]). If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, to ensure the proxy communicates only with the service instance it is bound to, the binding implementation shall use the DDS Subscriber created in [:need:`STK_CM_11002`] (whose partition name is *"ara.com://services/<svcId>_<reqSvcInId>"*\ ) to create the DataReader.
   
   The DataReader shall be configured as follows:
   
   - *DataReaderQos* shall be set as specified in the Manifest, where the :ref:`DdsEventQosProps<ARMetaClass_DdsEventQosProps>` element defines the `DdsQosProps.qosProfile`_ that shall be used. To configure the DataReader's cache size according to the *maxSampleCount* specified in the *Subscribe()* method call, the value of the DataReader's HISTORY QoS specified in `DdsQosProps.qosProfile`_ shall be overridden as follows:

     - *history.kind = KEEP_LAST_HISTORY_QOS*
     - *history.depth = <maxSampleCount>*

   - *Listener* shall be an instance of the *DataReaderListener* class specified in [:need:`STK_CM_11020`].
   - *StatusMask* shall be set to *STATUS_MASK_NONE*.

   (`RS_CM_00204`_, `RS_CM_00103`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11019
      
      <Verification criteria text>
   
.. stake_req:: Defining a DDS DataReaderListener
   :id: STK_CM_11020
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS Binding implementation shall define a *DataReaderListener* class capable of handling notifications when a new sample is received and/or when the matched status of the subscription changes. This class shall derive from the standard *DataReaderListener* class `DOC_DDS`_, specifying that the samples to be handled are of the Topic data type specified in [:need:`STK_CM_11016`].
   
   The *DataReaderListener* shall implement the following methods according to the specified instructions:
   
   - A Constructor that initializes two member variables that hold references to an *EventReceiveHandler* and a *SubscriptionStateChangeHandler*.
   - An *on_data_available()* method that calls the *EventReceiveHandler* if it has been set and there are valid samples in the DataReader's cache.
   - An *on_subscription_matched()* method that calls *GetSubscriptionState()* and passes the resulting *SubscriptionState* to *SubscriptionStateChangeHandler* if it has been set.
   - A *set_event_receive_handler()* method that takes as an input parameter a reference to an *EventReceiveHandler* and updates the member variable holding a reference to an *EventReceiveHandler* to point to the input parameter.
   - A *set_subscription_state_change_handler()* method that takes as an input parameter a reference to a *SubscriptionStateChangeHandler* and updates the member variable holding a reference to a *SubscriptionStateChangeHandler* to point to the input parameter.

   (`RS_CM_00204`_, `RS_CM_00103`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11020
      
      <Verification criteria text>
   
.. stake_req:: Mapping of Unsubscribe method
   :id: STK_CM_11021
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to unsubscribe from a service event, the DDS binding shall delete the DataReader associated with the `ServiceInterface.event`_.
   
   (`RS_CM_00204`_, `RS_CM_00104`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11021
      
      <Verification criteria text>
   
.. stake_req:: Mapping of GetSubscriptionState method
   :id: STK_CM_11022
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to provide the subscription state, the DDS binding shall check if the DataReader associated with the subscription exists:
   
   - If it does exist, the binding shall call the DataReader's *get_subscription_matched_status()* method next.

     - If the *total_count* attribute of the resulting *SubscriptionMatchedStatus* is greater than zero, *GetSubscriptionState()* shall return *SubscriptionState = kSubscribed*.
     - Otherwise, it shall return *SubscriptionState = kSubscriptionPending*.

   - Else, if it does not exist---which indicates that either *Subscribe()* has never invoked or *Unsubscribe()* has been called before---*GetSubscriptionState()* shall return *SubscriptionState = kNotSubscribed*.

   (`RS_CM_00204`_, `RS_CM_00106`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11022
      
      <Verification criteria text>
   
.. stake_req:: Mapping of GetNewSamples method
   :id: STK_CM_11023
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to get new samples, the DDS binding shall perform a *take()* on the DataReader as follows:
   
   - If a *maxNumberOfSamples* is specified, the binding implementation shall invoke *take()* with *max_samples = maxNumberOfSamples*.
   - Else, if no *maxNumberOfSamples* is specified (i.e., if *maxNumberOfSamples* is equal to the default value *std::numeric_limits<std::size_t>::max()*\ ), the binding implementation shall invoke *take()* without specifying a *max_samples* limit.

   After calling *take()*, the binding implementation shall invoke the `Callable`_ *f* for every valid sample taken from the DataReader's cache (i.e., every sample with *SampleInfo.valid_data* equal to *true*\ ), providing *f* with a reference to the corresponding sample.
   
   (`RS_CM_00204`_, `RS_CM_00202`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11023
      
      <Verification criteria text>
   
.. stake_req:: Mapping of GetFreeSampleCount method
   :id: STK_CM_11024
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to provide the number of free sample slots, the binding implementation shall return the number free sample slots in the DDS DataReader's cache.
   
   (`RS_CM_00204`_, `RS_CM_00202`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11024
      
      <Verification criteria text>
   
.. stake_req:: Mapping of SetReceiveHandler method
   :id: STK_CM_11025
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to register an *EventReceiveHandler*, the binding implementation shall perform the following operations:
   
   - It shall get a reference to the DataReader's listener using the *get_listener()* method.
   - It shall use the *set_event_receive_handler()* method to instruct the listener to invoke the new *EventReceiveHandler* whenever there is data available.
   - It shall update the DataReader's listener by calling *set_listener()* with *listener* equal to the new listener object and *StatusMask* set as follows:

     - If the original value of *StatusMask* was *STATUS_MASK_NONE* or *DATA_AVAILABLE_STATUS*, set it to *DATA_AVAILABLE_STATUS*.
     - If the original value of *StatusMask* was *SUBSCRIPTION_MATCHED_STATUS*, set it to *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*.
     - If the original value of *StatusMask* was *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*, set it to *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*.


   (`RS_CM_00204`_, `RS_CM_00203`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11025
      
      <Verification criteria text>
   
.. stake_req:: Mapping of UnsetReceiveHandler method
   :id: STK_CM_11026
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to unregister an *EventReceiveHandler*, the binding implementation shall perform the following operations:
   
   - It shall get a reference to the DataReader's listener using the *get_listener()* method.
   - It shall use the *set_event_receive_handler()* method to unset the internal *EventReceiveHandler* that is called whenever there is data available.
   - It shall update the DataReader's listener by calling *set_listener()* with *listener* equal to the new listener object and *StatusMask* set as follows:

     - If the original value of *StatusMask* was *STATUS_MASK_NONE* or *DATA_AVAILABLE_STATUS*, set it to *STATUS_MASK_NONE*.
     - If the original value of *StatusMask* was *SUBSCRIPTION_MATCHED_STATUS*, set it to *SUBSCRIPTION_MATCHED_STATUS*.
     - If the original value of *StatusMask* was *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*, set it to *SUBSCRIPTION_MATCHED_STATUS*.


   (`RS_CM_00204`_, `RS_CM_00203`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11026
      
      <Verification criteria text>
   
.. stake_req:: Mapping of SetSubscriptionStateHandler method
   :id: STK_CM_11027
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to register a *SubscriptionStateChangeHandler*, the binding implementation shall perform the following operations:
   
   - It shall get a reference to the DataReader's listener using the *get_listener()* method.
   - It shall use the *set_subscription_state_change_handler()* method to instruct the listener to invoke the new *SubscriptionStateChangeHandler* whenever there is a change in the *SubscriptionMatchedStatus*.
   - It shall update the DataReader's listener by calling *set_listener()* with *listener* equal to the new listener object and *StatusMask* set as follows:

     - If the original value of *StatusMask* was *STATUS_MASK_NONE* or *SUBSCRIPTION_MATCHED_STATUS*, set it to *SUBSCRIPTION_MATCHED_STATUS*.
     - If the original value of *StatusMask* was *DATA_AVAILABLE_STATUS*, set it to *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*.
     - If the original value of *StatusMask* was *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*, set it to *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*.


   (`RS_CM_00204`_, `RS_CM_00106`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11027
      
      <Verification criteria text>
   
.. stake_req:: Mapping of UnsetSubscriptionStateHandler method
   :id: STK_CM_11028
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to unregister a *SubscriptionStateChangeHandler*, the binding implementation shall perform the following operations:
   
   - It shall get a reference to the DataReader's listener using the *get_listener()* method.
   - It shall use the *set_subscription_state_change_handler()* method to instruct the listener to unset the internal *SubscriptionStateChangeHandler* that is called whenever there is a change in the *SubscriptionMatchedStatus*.
   - It shall update the DataReader's listener by calling *set_listener()* with *listener* equal to the new listener object and *StatusMask* set as follows:

     - If the original value of *StatusMask* was *STATUS_MASK_NONE* or *SUBSCRIPTION_MATCHED_STATUS*, set it to *STATUS_MASK_NONE*.
     - If the original value of *StatusMask* was *DATA_AVAILABLE_STATUS*, set it to *DATA_AVAILABLE_STATUS*.
     - If the original value of *StatusMask* was *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*, set it to *DATA_AVAILABLE_STATUS*.


   (`RS_CM_00204`_, `RS_CM_00106`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11028
      
      <Verification criteria text>
   

.. _chap_3a_dds_2d_triggers:

Handling Triggers
^^^^^^^^^^^^^^^^^

.. stake_req:: Mapping Triggers to DDS Topics
   :id: STK_CM_10524
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall map every :ref:`Trigger<ARMetaClass_Trigger>` defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterface.trigger`_ to a DDS Topic. The equivalent DDS Topic shall be configured as follows:
   
   - The Topic Name shall be derived from the Manifest according to the following rules:

     - If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION* or *SERVICE_INSTANCE_RESOURCE_INSTANCE_ID*, then the topic name shall be set to *ara.com://services/<InterfaceID>/<Major>.<Minor>/<TopicName>*
     - Additionally, if the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, then samples of this topic shall be sent and received via DataWriters and DataReaders whose respective parent Publisher and Subscriber objects include the following partition in the PARTITION QoS policy: *ara.com://services/<InterfaceID>/<InstanceId>*
     - Finally, if the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_TOPIC_PREFIX*, then the topic name shall be set to *ara.com://services/<InterfaceID>/<InstanceID>/<TopicName>*
     - Where:
   - **<InterfaceID>** 
             is the value of :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`.\ `DdsServiceInterfaceDeployment.serviceInterfaceId`_
             
   - **<InstanceID>** 
             is the value of either :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>`.\ `DdsProvidedServiceInstance.serviceInstanceId`_ or :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`.\ `DdsRequiredServiceInstance.requiredServiceInstanceId`_
             
   - **<Major> and <Minor>** 
             are the values of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.majorVersion`_ and :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.minorVersion`_, respectively
             
   - **<TopicName>** 
             is the value of :ref:`DdsEventDeployment<ARMetaClass_DdsEventDeployment>`.\ `DdsEventDeployment.topicName`_ associated with the `ServiceInterface.trigger`_
             


   - The Topic Data Type shall be defined as specified in [STK_CM_10525], and shall be registered under the equivalent data type name.

   (`RS_CM_00204`_, `RS_CM_00201`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10524
      
      <Verification criteria text>
   
.. stake_req:: DDS Topic data type definition
   :id: STK_CM_10525
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The data type of a DDS Topic representing a trigger shall be constructed according to the following IDL definition:
   
   
   .. code-block:: 
      
      struct TriggerType {
          @key uint16 instanceIdentifier;
      };
      
   Where:
   
   - **instance_id** 
         is a *@key* member of the type, which identifies all samples with the same *instance_id* as samples of the same Topic Instance.
         

   (`RS_CM_00204`_, `RS_CM_00201`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10525
      
      <Verification criteria text>
   
.. stake_req:: Mapping of Send method
   :id: STK_CM_10526
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to send a trigger message, the DDS Binding shall construct a new sample of the equivalent DDS Topic data type (see [:need:`STK_CM_10525`]) as follows:
   
   - The Instance Id field (\ *instance_id*\ ) shall be derived from the Manifest, where the :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>` element defines the `DdsProvidedServiceInstance.serviceInstanceId`_.

   That sample shall be then passed as a parameter to the *write()* method of the DDS DataWriter associated with the `ServiceInterface.trigger`_, which shall serialize the sample according to the serialization rules, and publish it over DDS.
   
   (`RS_CM_00204`_, `RS_CM_00201`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10526
      
      <Verification criteria text>
   
The DDS serialization rules are defined in section :ref:`Serialization of Payload<chap_3a_ddsserialization>`.

.. stake_req:: Mapping of Subscribe method
   :id: STK_CM_10527
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to subscribe to a trigger, the DDS binding shall create a DDS DataReader using the DDS Subscriber created for the proxy in [:need:`STK_CM_11009`] or [:need:`STK_CM_90513`]. The rules to create the DataReader are specified in [:need:`STK_CM_10528`].
   
   (`RS_CM_00204`_, `RS_CM_00103`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10527
      
      <Verification criteria text>
   
.. stake_req:: Creating a DDS DataReader for trigger subscription
   :id: STK_CM_10528
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall create a DDS DataReader for the Topic associated with the `ServiceInterface.trigger`_ (see [:need:`STK_CM_10524`]). If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, to ensure the proxy communicates only with the service instance it is bound to, the binding implementation shall use the DDS Subscriber created in [:need:`STK_CM_11009`] (whose partition name is *"ara.com://services/<svcId>_<reqSvcInId>"*\ ) to create the DataReader.
   
   The DataReader shall be configured as follows:
   
   - *DataReaderQos* shall be set as specified in the Manifest, where the :ref:`DdsEventQosProps<ARMetaClass_DdsEventQosProps>` element defines the `DdsQosProps.qosProfile`_ that shall be used.
   - *Listener* shall be an instance of the *DataReaderListener* class specified in [:need:`STK_CM_11020`].
   - *StatusMask* shall be set to *STATUS_MASK_NONE*.

   (`RS_CM_00204`_, `RS_CM_00103`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10528
      
      <Verification criteria text>
   
.. stake_req:: Defining a DDS DataReaderListener
   :id: STK_CM_10529
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS Binding implementation shall define a *DataReaderListener* class capable of handling notifications when a new sample is received and/or when the matched status of the subscription changes. This class shall derive from the standard *DataReaderListener* class `DOC_DDS`_, specifying that the samples to be handled are of the Topic data type specified in [:need:`STK_CM_10525`].
   
   The *DataReaderListener* shall implement the following methods according to the specified instructions:
   
   - A Constructor that initializes two member variables that hold references to an *TriggerReceiveHandler* and a *SubscriptionStateChangeHandler*.
   - An *on_data_available()* method that calls the *TriggerReceiveHandler* if it has been set and there are valid samples in the DataReader's cache.
   - An *on_subscription_matched()* method that calls *GetSubscriptionState()* and passes the resulting *SubscriptionState* to *SubscriptionStateChangeHandler* if it has been set.
   - A *set_trigger_receive_handler()* method that takes as an input parameter a reference to an *TriggerReceiveHandler* and updates the member variable holding a reference to an *TriggerReceiveHandler* to point to the input parameter.
   - A *set_subscription_state_change_handler()* method that takes as an input parameter a reference to a *SubscriptionStateChangeHandler* and updates the member variable holding a reference to a *SubscriptionStateChangeHandler* to point to the input parameter.

   (`RS_CM_00204`_, `RS_CM_00103`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10529
      
      <Verification criteria text>
   
.. stake_req:: Mapping of Unsubscribe method
   :id: STK_CM_10530
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to unsubscribe from a service trigger, the DDS binding shall delete the DataReader associated with the `ServiceInterface.trigger`_.
   
   (`RS_CM_00204`_, `RS_CM_00104`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10530
      
      <Verification criteria text>
   
.. stake_req:: Mapping of GetSubscriptionState method
   :id: STK_CM_10531
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to provide the subscription state, the DDS binding shall check if the DataReader associated with the subscription exists:
   
   - If it does exist, the binding shall call the DataReader's *get_subscription_matched_status()* method next.

     - If the *total_count* attribute of the resulting *SubscriptionMatchedStatus* is greater than zero, *GetSubscriptionState()* shall return *SubscriptionState = kSubscribed*.
     - Otherwise, it shall return *SubscriptionState = kSubscriptionPending*.

   - Else, if it does not exist---which indicates that either *Subscribe()* has never invoked or *Unsubscribe()* has been called before---*GetSubscriptionState()* shall return *SubscriptionState = kNotSubscribed*.

   (`RS_CM_00204`_, `RS_CM_00106`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10531
      
      <Verification criteria text>
   
.. stake_req:: Mapping of GetNewTriggers method
   :id: STK_CM_10532
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to get new triggers, the DDS binding shall perform a *take()* on the DataReader without specifying a *max_samples* limit.
   
   After calling *take()*, the binding implementation shall increase the internal trigger count proportionally to the number of samples returned by take().
   
   (`RS_CM_00204`_, `RS_CM_00202`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10532
      
      <Verification criteria text>
   
.. stake_req:: Mapping of SetReceiveHandler method
   :id: STK_CM_10534
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to register an *TriggerReceiveHandler*, the binding implementation shall perform the following operations:
   
   - It shall get a reference to the DataReader's listener using the *get_listener()* method.
   - It shall use the *set_trigger_receive_handler()* method to instruct the listener to invoke the new *TriggerReceiveHandler* whenever there is data available.
   - It shall update the DataReader's listener by calling *set_listener()* with *listener* equal to the new listener object and *StatusMask* set as follows:

     - If the original value of *StatusMask* was *STATUS_MASK_NONE* or *DATA_AVAILABLE_STATUS*, set it to *DATA_AVAILABLE_STATUS*.
     - If the original value of *StatusMask* was *SUBSCRIPTION_MATCHED_STATUS*, set it to *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*.
     - If the original value of *StatusMask* was *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*, set it to *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*.


   (`RS_CM_00204`_, `RS_CM_00203`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10534
      
      <Verification criteria text>
   
.. stake_req:: Mapping of UnsetReceiveHandler method
   :id: STK_CM_10535
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to unregister an *TriggerReceiveHandler*, the binding implementation shall perform the following operations:
   
   - It shall get a reference to the DataReader's listener using the *get_listener()* method.
   - It shall use the *set_trigger_receive_handler()* method to unset the internal *TriggerReceiveHandler* that is called whenever there is data available.
   - It shall update the DataReader's listener by calling *set_listener()* with *listener* equal to the new listener object and *StatusMask* set as follows:

     - If the original value of *StatusMask* was *STATUS_MASK_NONE* or *DATA_AVAILABLE_STATUS*, set it to *STATUS_MASK_NONE*.
     - If the original value of *StatusMask* was *SUBSCRIPTION_MATCHED_STATUS*, set it to *SUBSCRIPTION_MATCHED_STATUS*.
     - If the original value of *StatusMask* was *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*, set it to *SUBSCRIPTION_MATCHED_STATUS*.


   (`RS_CM_00204`_, `RS_CM_00203`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10535
      
      <Verification criteria text>
   
.. stake_req:: Mapping of SetSubscriptionStateHandler method
   :id: STK_CM_10536
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to register a *SubscriptionStateChangeHandler*, the binding implementation shall perform the following operations:
   
   - It shall get a reference to the DataReader's listener using the *get_listener()* method.
   - It shall use the *set_subscription_state_change_handler()* method to instruct the listener to invoke the new *SubscriptionStateChangeHandler* whenever there is a change in the *SubscriptionMatchedStatus*.
   - It shall update the DataReader's listener by calling *set_listener()* with *listener* equal to the new listener object and *StatusMask* set as follows:

     - If the original value of *StatusMask* was *STATUS_MASK_NONE* or *SUBSCRIPTION_MATCHED_STATUS*, set it to *SUBSCRIPTION_MATCHED_STATUS*.
     - If the original value of *StatusMask* was *DATA_AVAILABLE_STATUS*, set it to *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*.
     - If the original value of *StatusMask* was *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*, set it to *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*.


   (`RS_CM_00204`_, `RS_CM_00106`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10536
      
      <Verification criteria text>
   
.. stake_req:: Mapping of UnsetSubscriptionStateHandler method
   :id: STK_CM_10537
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to unregister a *SubscriptionStateChangeHandler*, the binding implementation shall perform the following operations:
   
   - It shall get a reference to the DataReader's listener using the *get_listener()* method.
   - It shall use the *set_subscription_state_change_handler()* method to instruct the listener to unset the internal *SubscriptionStateChangeHandler* that is called whenever there is a change in the *SubscriptionMatchedStatus*.
   - It shall update the DataReader's listener by calling *set_listener()* with *listener* equal to the new listener object and *StatusMask* set as follows:

     - If the original value of *StatusMask* was *STATUS_MASK_NONE* or *SUBSCRIPTION_MATCHED_STATUS*, set it to *STATUS_MASK_NONE*.
     - If the original value of *StatusMask* was *DATA_AVAILABLE_STATUS*, set it to *DATA_AVAILABLE_STATUS*.
     - If the original value of *StatusMask* was *DATA_AVAILABLE_STATUSSUBSCRIPTION_MATCHED_STATUS*, set it to *DATA_AVAILABLE_STATUS*.


   (`RS_CM_00204`_, `RS_CM_00106`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10537
      
      <Verification criteria text>
   

.. _chap_3a_dds_2d_method_2d_calls:

Handling Method Calls
^^^^^^^^^^^^^^^^^^^^^

The RPC over DDS Specification (DDS-RPC) `DOC_DDS_2d_RPC`_ introduces the concept of DDS Services. These Services provide the mechanisms required to define and implement methods that can be invoked remotely by DDS \`\`client'' applications using the building blocks of the DDS data-centric publish-subscribe middleware `DOC_DDS`_. In this section, we specify how to handle ara::com method calls over DDS by defining the appropriate mapping between ara::com service methods and DDS service methods.

.. stake_req:: Mapping Methods to DDS Service Methods and Topics
   :id: STK_CM_11100
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Every :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` containing one or more :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`\ s defined in the role `ServiceInterface.method`_ shall have an associated DDS Service to enable ara::com Service Instances to offer those operations, and to enable client applications to invoke them. The equivalent DDS Service shall provide all of the `ServiceInterface.method`_\ s of the corresponding :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   
   DDS Services shall be constructed according to the Basic Service Mapping Profile of the RPC over DDS specification `DOC_DDS_2d_RPC`_, which assigns two DDS Topics to every DDS Service: a Request Topic and a Reply Topic. Thus, every :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` containing one or more :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`\ s defined in the role `ServiceInterface.method`_ shall trigger the creation of two equivalent DDS Topics.
   
   The equivalent DDS Request Topic shall be configured as follows:
   
   - The Request Topic Name shall be derived from the Manifest according to the following rules:

     - If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION* or *SERVICE_INSTANCE_RESOURCE_INSTANCE_ID*, then the topic name shall be set to *ara.com://services/<InterfaceID>/<Major>.<Minor>/<TopicName>*
     - Additionally, if the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, then samples of this topic shall be sent and received via DataWriters and DataReaders whose respective parent Publisher and Subscriber objects include the following partition in the PARTITION QoS policy: *ara.com://services/<InterfaceID>/<InstanceId>*
     - Finally, if the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_TOPIC_PREFIX*, then the topic name shall be set to *ara.com://services/<InterfaceID>/<InstanceID>/<TopicName>*
   - **<InterfaceID>** 
             is the value of :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`.\ `DdsServiceInterfaceDeployment.serviceInterfaceId`_
             
   - **<InstanceID>** 
             is the value of either :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>`.\ `DdsProvidedServiceInstance.serviceInstanceId`_ or :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`.\ `DdsRequiredServiceInstance.requiredServiceInstanceId`_
             
   - **<Major> and <Minor>** 
             are the values of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.majorVersion`_ and :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.minorVersion`_, respectively
             
   - **<TopicName>** 
             is the value of :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`.\ `DdsServiceInterfaceDeployment.methodRequestTopicName`_
             


   - The Request Topic Data Type shall be defined as specified in [:need:`STK_CM_11101`], and shall be registered under the equivalent data type's name.

   The equivalent DDS Reply Topic shall be configured as follows:
   
   - The Reply Topic Name shall be derived from the Manifest according to the following rules:

     - If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION* or *SERVICE_INSTANCE_RESOURCE_INSTANCE_ID*, then the topic name shall be set to *ara.com://services/<InterfaceID>/<Major>.<Minor>/<TopicName>*
     - Additionally, if the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, then samples of this topic shall be sent and received via DataWriters and DataReaders whose respective parent Publisher and Subscriber objects include the following partition in the PARTITION QoS policy: *ara.com://services/<InterfaceID>/<InstanceId>*
     - Finally, if the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_TOPIC_PREFIX*, then the topic name shall be set to *ara.com://services/<InterfaceID>/<InstanceID>/<TopicName>*
     - Where:
   - **<InterfaceID>** 
             is the value of :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`.\ `DdsServiceInterfaceDeployment.serviceInterfaceId`_
             
   - **<InstanceID>** 
             is the value of either :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>`.\ `DdsProvidedServiceInstance.serviceInstanceId`_ or :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`.\ `DdsRequiredServiceInstance.requiredServiceInstanceId`_
             
   - **<Major> and <Minor>** 
             are the values of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.majorVersion`_ and :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.minorVersion`_, respectively
             
   - **<TopicName>** 
             is the value of :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`.\ `DdsServiceInterfaceDeployment.methodReplyTopicName`_
             


   - The Reply Topic Data Type shall be defined as specified in [:need:`STK_CM_11102`], and shall be registered under the equivalent data type's name.

   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11100
      
      <Verification criteria text>
   
.. stake_req:: DDS Service Request Topic data type definition
   :id: STK_CM_11101
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   As specified in section 7.5.1.1.6 of `DOC_DDS_2d_RPC`_, the Request Topic data type is a structure composed of a Request Header with meta-data a Call Structure with data. The IDL definition of the Request Topic data type is the following:
   
   
   .. code-block:: 
      
      struct <svcId>Method_Request {
          dds::rpc::RequestHeader header;
          <svcId>Method_Call data;
      };
      
   Where:
   
   - **<svcId>** 
         is the corresponding `DdsServiceInterfaceDeployment.serviceInterfaceId`_.
         
   - **dds::rpc::RequestHeader** 
         is the standard Request Header defined in section 7.5.1.1.1 of `DOC_DDS_2d_RPC`_.
         
   - **<svcId>Method_Call** 
         is the union that holds the value of the input parameters of the corresponding methods, according to the rules specified in section 7.5.1.1.6 of `DOC_DDS_2d_RPC`_.
         

   *dds::rpc::RequestHeader* shall be constructed as specified in section 7.5.1.1.1 of `DOC_DDS_2d_RPC`_. On top of that, the binding implementation shall set *instanceName* (a member of the *RequestHeader* structure that specifies the DDS Service instance name) to a string representation of the `DdsProvidedServiceInstance.serviceInstanceId`_ of the service instance that provides the methods.
   
   *<svcId>Method_Call* shall be constructed as specified in section 7.5.1.1.6 of `DOC_DDS_2d_RPC`_:
   
   - The name of the union shall be *<svcId>Method_Call*.
   - The union discriminator shall be a 32-bit signed integer.
   - The union shall have a default case of type *dds::rpc::UnknownOperation* (defined in section 7.5.1.1.1 of `DOC_DDS_2d_RPC`_\ ) for unsupported and unknown operations.
   - The union shall have a case label for each :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` with the role `ServiceInterface.method`_, where:

     - The integer value of the case label shall be a 32-bit hash of the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`'s `Referrable.shortName`_. The binding implementation shall compute the hash as specified in section 7.5.1.1.2 of `DOC_DDS_2d_RPC`_. Representations of the service interface in OMG IDL `DOC_OMG_2d_IDL42`_ shall define 32-bit signed integer constants (i.e., *const int32* *<svcId>Method_<methodName>_Hash*; where *<methodName>* is the `Referrable.shortName`_ of the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`\ ) to simplify the representation of the union cases (see below).
     - The member name for the case label shall be the `Referrable.shortName`_ of the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`.
     - The type for each case label shall be *<svcId>Method_<methodName>_In*, which shall be constructed as specified in section 7.5.1.1.4 of `DOC_DDS_2d_RPC`_ (see below).


   The IDL definition of the *<svcId>Method_Call* union is the following:
   
   
   .. code-block:: 
      
      union <svcId>Method_Call switch(int32) {
      default:
          dds::rpc::UnknownOperation unknownOp;
      case <svcId>Method_<method0Name>_Hash:
          <svcId>Method_<method0Name>_In <method0Name>;
      case <svcId>Method_<method1Name>_Hash:
          <svcId>Method_<method1Name>_In <method1Name>;
      // ...
      case <svcId>Method_<methodNName>_Hash:
          <svcId>Method_<methodNName>_In <methodNName>;
      };
      
   As defined in section 7.5.1.1.4 of `DOC_DDS_2d_RPC`_, the *<svcId>Method_<methodName>_In* structure shall contain as members all the :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>`\ s of the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` with `ArgumentDataPrototype.direction`_ set to `ArgumentDirectionEnum.in`_ or `ArgumentDirectionEnum.inout`_. The IDL representation of *<svcId>Method_<methodName>_In* is the following:
   
   
   .. code-block:: 
      
      struct <svcId>Method_<methodName>_In {
          <ArgumentDataPrototype[0]>;
          <ArgumentDataPrototype[1]>;
          // ...
          <ArgumentDataPrototype[n]>;
      };
      
   In accordance with `DOC_DDS_2d_RPC`_, for methods with no input parameters, the DDS binding shall generate a *<svcId>Method_<methodName>_In* structure with a single member named *dummy* of type *dds::rpc::UnusedMember* (see section 7.5.1.1.1 of `DOC_DDS_2d_RPC`_\ ).
   
   The resulting Request Topic data type shall be encoded according to the DDS serialization rules. Unions, such as the *<svcId>Method_Call* union, shall be serialized as specified in section 7.4.3.5 of `DOC_DDS_2d_XTYPES`_.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00200`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11101
      
      <Verification criteria text>
   
.. stake_req:: DDS Service Reply Topic data type definition
   :id: STK_CM_11102
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   As specified in section 7.5.1.1.7 of `DOC_DDS_2d_RPC`_, the Reply Topic data type is a structure composed of a Reply Header with meta-data and a Return Structure with data. The IDL definition of the Reply Topic data type is the following:
   
   
   .. code-block:: 
      
      struct <svcId>Method_Reply {
          dds::rpc::ReplyHeader header;
          <svcId>Method_Return data;
      };
      
   Where:
   
   - **<svcId>** 
         is the corresponding `DdsServiceInterfaceDeployment.serviceInterfaceId`_.
         
   - **dds::rpc::ReplyHeader** 
         is the standard Reply Header defined in section 7.5.1.1.1 of `DOC_DDS_2d_RPC`_.
         
   - **<svcId>Method_Return** 
         is the union that holds the return values (i.e., return values, output parameter values, and/or errors) of the corresponding response, according to the rules specified in section 7.5.1.1.7 of `DOC_DDS_2d_RPC`_.
         

   *dds::rpc::ReplyHeader* shall be constructed as specified in section 7.5.1.1.1 of `DOC_DDS_2d_RPC`_.
   
   *<svcId>Method_Return* shall be constructed as specified in section 7.5.1.1.7 of `DOC_DDS_2d_RPC`_:
   
   - The name of the union shall be *<svcId>Method_Return*.
   - The union discriminator shall be a 32-bit signed integer.
   - The union shall have a default case of type *dds::rpc::UnknownOperation* (defined in section 7.5.1.1.1 of `DOC_DDS_2d_RPC`_\ ) for unsupported and unknown operations.
   - The union shall have a case label for each :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` with the role `ServiceInterface.method`_, where:

     - The integer value of the case label shall be a 32-bit hash of the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`'s `Referrable.shortName`_. The binding implementation shall compute the hash as specified in section 7.5.1.1.2 of `DOC_DDS_2d_RPC`_. Representations of the service interface in OMG IDL `DOC_OMG_2d_IDL42`_ shall define 32-bit signed integer constants (i.e., *const int32* *<svcId>Method_<methodName>_Hash*; where *<methodName>* is the `Referrable.shortName`_ of the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`\ ) to simplify the representation of the union cases (see below).
     - The member name for the case label shall be the `Referrable.shortName`_ of the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`.
     - The type for each case label shall be *<svcId>Method_<methodName>_Result*, which shall be constructed as specified in section 7.5.1.1.4 of `DOC_DDS_2d_RPC`_ (see below).


   The IDL definition of *<svcId>Method_Return* is the following:
   
   
   .. code-block:: 
      
      union <svcId>Method_Return switch(int32) {
      default:
          dds::rpc::UnknownOperation unknownOp;
      case <svcId>Method_<method0Name>_Hash:
          <svcId>Method_<method0Name>_Result <method0Name>;
      case <svcId>Method_<method1Name>_Hash:
          <svcId>Method_<method1Name>_Result <method1Name>;
      // ...
      case <svcId>Method_<methodNName>_Hash:
          <svcId>Method_<methodNName>_Result <methodNName>
      };
      
   As defined in section 7.5.1.1.5 of `DOC_DDS_2d_RPC`_, the *<svcId>Method_<methodName>_Result* union shall be constructed as follows:
   
   - The union discriminator shall be a 32-bit signed integer.
   - The union shall have a case with label *dds::RETCODE_OK* to represent a successful return:

     - The value of *RETCODE_OK* shall be 0x00, as specified in section 2.3.3 of `DOC_DDS`_.
     - The successful case shall have a single member named *result* of type *<svcId>Method_<methodName>_Out* (see below).

   - The union shall also have a case with label *dds::RETCODE_ERROR* to represent the :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` the method may return:

     - The value of *RETCODE_ERROR* shall be 0x01, as specified in section 2.3.3 of `DOC_DDS`_.
     - The error case shall have a single member named *error* of type *ara::core::ErrorCode* (see [:need:`STK_CM_10428`]).


   The IDL representation of *<svcId>Method_<methodName>_Result* is the following:
   
   
   .. code-block:: 
      
      union <svcId>Method_<methodName>_Result switch(int32) {
      case dds::RETCODE_OK:
          <svcId>Method_<methodName>_Out result;
      case dds::RETCODE_ERROR:
          ara::core::ErrorCode error;
      };
      
   Lastly, as defined in section 7.5.1.1.5 of `DOC_DDS_2d_RPC`_, the *<svcId>Method_<methodName>_Out* structure be constructed as follows:
   
   - The structure shall contain as members all the :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>`\ s of the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` with `ArgumentDataPrototype.direction`_ set to `ArgumentDirectionEnum.out`_ or `ArgumentDirectionEnum.inout`_.
   - The members of the structure representing `ArgumentDirectionEnum.out`_ and `ArgumentDirectionEnum.inout`_ arguments shall appear in the structure in the same order as they were declared.
   - If the method has no `ArgumentDirectionEnum.out`_, and no `ArgumentDirectionEnum.inout`_ arguments, the structure shall contain a single member named *dummy* of type *dds::rpc::UnusedMember* (in accordance with section 7.5.1.1.1 of `DOC_DDS_2d_RPC`_\ ).

   The IDL representation of *<svcId>Method_<methodName>_Out* is the following:
   
   
   .. code-block:: 
      
      struct <svcId>Method_<methodName>_Out {
          <ArgumentDataPrototype[0]>;
          <ArgumentDataPrototype[1]>;
          // ...
          <ArgumentDataPrototype[n]>;
      };
      
   The resulting Reply Topic data type shall be encoded according to the DDS serialization rules. Unions, such as the *<svcId>Method_<methodName>_Result* union, shall be serialized as specified in section 7.4.3.5 of `DOC_DDS_2d_XTYPES`_.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00200`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11102
      
      <Verification criteria text>
   
.. stake_req:: Mapping of ara::core::ErrorCode
   :id: STK_CM_10431
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   A :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` shall be represented according to the following IDL `DOC_OMG_2d_IDL42`_:
   
   
   .. code-block:: 
      
      module dds {
      module ara {
      module core {
      
      struct ErrorCode {
          uint64 error_domain_value;
          int32 error_code;
      };
      
      }; // module core
      }; // module ara
      }; // module dds
      
   Where:
   
   - **error_domain_value** 
         is a 64-bit unsigned integer representing the :ref:`ApApplicationErrorDomain<ARMetaClass_ApApplicationErrorDomain>`. `ApApplicationErrorDomain.value`_, to which the raised :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` belongs.
         
   - **error_code** 
         is a 32-bit signed integer representing the :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`. `ApApplicationError.errorCode`_, which is represented on binding level as *ara::core::ErrorCode::Value()*.
         

   *ara::core::ErrorCode* shall be serialized according to the DDS serialization rules. Since IDL modules are translated to C++ namespaces during IDL to C++ code generation, the additional top-level module *dds* prevents clashing of the generated C++ type with ara::com's own *ara::core::ErrorCode* definition.
   
   (`RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10431
      
      <Verification criteria text>
   
The DDS serialization rules are defined in section :ref:`Serialization of Payload<chap_3a_ddsserialization>`.

.. stake_req:: Creating a DataWriter to handle method requests on the client side
   :id: STK_CM_11103
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall create a DDS DataWriter for the Request Topic associated with the `ServiceInterface.method`_\ s of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` (see [:need:`STK_CM_11101`]) upon proxy instantiation.
   
   If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, to ensure the proxy communicates only with the service instance it is bound to, the binding implementation shall use the DDS Publisher created in [:need:`STK_CM_11009`] (whose partition name is *"ara.com://services/<svcId>_<reqSvcInId>"*\ ) to create the DataWriter.
   
   The DataWriter shall be configured as follows:
   
   - *DataWriterQos* shall be set as specified in the Manifest, where the :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>` element defines the `DdsQosProps.qosProfile`_ that shall be used.

   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11103
      
      <Verification criteria text>
   
.. stake_req:: Creating a DataReader to handle method responses on the client side
   :id: STK_CM_11104
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall create a DDS DataReader for the Reply Topic associated with the `ServiceInterface.method`_\ s of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` (see [:need:`STK_CM_11102`]) upon proxy instantiation.
   
   If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, to ensure the proxy communicates only with the service instance it is bound to, the binding implementation shall use the DDS Subscriber created in [:need:`STK_CM_11009`] (whose partition name is *"ara.com://services/<svcId>_<reqSvcInId>"*\ ) to create the DataReader.
   
   The DataReader shall be configured as follows:
   
   - *DataReaderQos* shall be set as specified in the Manifest, where the :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>` element defines the `DdsQosProps.qosProfile`_ that shall be used.

   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00215`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11104
      
      <Verification criteria text>
   
.. stake_req:: Creating a DataReader to handle method requests on the server side
   :id: STK_CM_11105
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall create a DDS DataReader for the Request Topic associated with the `ServiceInterface.method`_\ s of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` (see [:need:`STK_CM_11101`]) as part of the *OfferService()* operation (see [:need:`STK_CM_11001`]).
   
   If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, the binding shall use the DDS Subscriber created in [:need:`STK_CM_11002`] (whose partition name is *"ara.com://services/<svcId>_<svcInId>"*\ ) to create the DataReader.
   
   The DataReader shall be configured as follows:
   
   - *DataReaderQos* shall be set as specified in the Manifest, where the :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>` element defines the `DdsQosProps.qosProfile`_ that shall be used.
   - *Listener* and *StatusMask* shall be set according to the value of *MethodCallProcessingMode* that was selected in the constructor of the *ServiceSkeleton* class:

     - For *MethodCallProcessingMode = kEvent* or *kEventSingleThread*, *Listener* shall be set to an instance of the *DataReaderListener* class specified in [:need:`STK_CM_11110`], and *StatusMask* shall be set to *DATA_AVAILABLE_STATUS*.
     - For *MethodCallProcessingMode = kPoll*, *Listener* shall remain unset, and *StatusMask* shall be set to *STATUS_MASK_NONE*.


   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11105
      
      <Verification criteria text>
   
.. stake_req:: Creating a DataWriter to handle method responses on the server side
   :id: STK_CM_11106
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall create a DDS DataWriter for the Reply Topic associated with the `ServiceInterface.method`_\ s of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` (see [:need:`STK_CM_11102`]) as part of the *OfferService()* operation (see [:need:`STK_CM_11101`]).
   
   If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, the binding implementation shall use the DDS Publisher created in [:need:`STK_CM_11002`] (whose partition name is *"ara.com://services/<svcId>_<svcInId>"*\ ) to create the DataWriter.
   
   The DataWriter shall be configured as follows:
   
   - *DataWriterQos* shall be set as specified in the Manifest, where the :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>` element defines the `DdsQosProps.qosProfile`_ that shall be used.

   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11106
      
      <Verification criteria text>
   
.. stake_req:: Calling a service method from the client side
   :id: STK_CM_11107
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to call a method from the client side, the DDS binding shall construct a new sample of the Request Topic---an instance of the Request Topic data type defined in [:need:`STK_CM_11101`])---as follows:
   
   - To initialize the *RequestHeader* object,

     - *requestId* shall be set by the underlying DDS implementation according to the rules specified in `DOC_DDS_2d_RPC`_.
     - *instanceName* shall be set by the binding implementation to the `DdsProvidedServiceInstance.serviceInstanceId`_ of the remote service instance.

   - To initialize the *<svcId>Method_Call* object, the binding implementation shall first select the appropriate union case (as specified in [:need:`STK_CM_11101`], the hash of the method's name is the union discriminator that selects the union case), and then set accordingly the structure containing all the `ArgumentDirectionEnum.in`_ and `ArgumentDirectionEnum.inout`_ arguments.

   That sample shall then be passed as a parameter to the *write()* method of the DDS DataWriter created in [:need:`STK_CM_11103`] to handle method requests on the client side, which shall serialize the sample according to the DDS serialization rules, and publish it over DDS.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11107
      
      <Verification criteria text>
   
The DDS serialization rules are defined in section :ref:`Serialization of Payload<chap_3a_ddsserialization>`.

.. stake_req:: Notifying the client of a response to a method call
   :id: STK_CM_11108
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   To notify the client application of a response as a result of a method call, the DDS binding implementation shall invoke either the *set_value()* operation or the *SetError()* operation of the *ara::core::Promise* corresponding to the *ara::core::Future* that is returned to the caller.
   
   If the discriminator of the *<svcId>Method_<methodName>_Result* union holding the response for the specific method call in the received DDS Reply Topic sample is *dds::RETCODE_OK* (i.e., 0 as defined in `DOC_DDS`_\ ), the binding implementation shall call the *ara::core::Promise*'s *set_value()* operation (see [SWS_CORE_00345] and [SWS_CORE_00346]) using the members representing the `ArgumentDirectionEnum.out`_ and `ArgumentDirectionEnum.inout`_ arguments in the corresponding *<svcId>Method_<methodName>_Out result* (see [:need:`STK_CM_11102`]).
   
   Else, for any other discriminator value, the binding implementation shall call the *ara::core::Promise*'s *SetError()* operation (see [SWS_CORE_00347]) with the corresponding *ara::core::ErrorCode*, which is based on the corresponding :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` (see [:need:`STK_CM_11102`]).
   
   In either case, the associated set operation shall be performed upon the reception of a new Reply Topic sample by the corresponding DDS DataReader (see [:need:`STK_CM_11104`]). The DDS binding shall use the DataReader's *take()* to process the sample. Moreover, to correlate a request with a response, the binding shall compare the *header.relatedRequestId* of the received sample with the original *requestId* that was set and sent in [:need:`STK_CM_11107`]\ [#d1e56856]_ \ [#d1e56866]_.
   
   If a received *relatedRequestId* does not correspond to a *requestId* that has been sent by the client, the response shall be discarded.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00215`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11108
      
      <Verification criteria text>
   
.. stake_req:: Processing a method call on the server side (event driven)
   :id: STK_CM_11109
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   In case a *MethodCallProcessingMode* of either *kEvent* or *kEventSingleThread* has been passed to the constructor of the *ServiceSkeleton* (see [:need:`STK_CM_00130`]), the binding implementation shall create a *DataReaderListener* to process the requests asynchronously---as described in [:need:`STK_CM_11110`]---and attach an instance of it to the DataReader processing the requests in accordance with [:need:`STK_CM_11105`]. The listener is responsible for identifying the method that shall process the request and dispatch it (see [:need:`STK_CM_11110`]).
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11109
      
      <Verification criteria text>
   
.. stake_req:: Creating a DataReaderListener to process asynchronous requests on the server side
   :id: STK_CM_11110
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   According to [:need:`STK_CM_11105`], a *MethodCallProcessingMode* of either *kEvent* or *kEventSingleThread* requires the instantiation of a DataReaderListener to process asynchronously requests on the server side. The resulting listener shall derive from the standard *DataReaderListener* class `DOC_DDS`_, specifying that the data type of the samples to be handled is the Request Topic data type defined in [:need:`STK_CM_11101`].
   
   The *DataReaderListener* shall implement the following methods according to the specified instructions:
   
   - An *on_data_available()* method responsible for reading the received requests from the DataReader's cache---using the *take()* operation---and dispatching them to the appropriate methods for processing. To identify the method of the *ServiceSkeleton* class that shall process each request, *on_data_available()* shall use the union discriminator of the *<svcId>Method_Call* and provide the destination method with the specific :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>`\ s in the union case.

   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11110
      
      <Verification criteria text>
   
.. stake_req:: Processing a method call on the server side (polling)
   :id: STK_CM_11111
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   In case a *MethodCallProcessingMode* of *kPoll* has been passed to the constructor of the *ServiceSkeleton* (see [:need:`STK_CM_00130`]), the *ProcessNextMethodCall* method is be responsible for calling *take()* on the DataReader processing the Request Topic associated with the service (see [:need:`STK_CM_11105`]). *ProcessNextMethodCall*, shall take only the first sample from the DataReader's cache and dispatch the call the appropriate service method (see [:need:`STK_CM_00191`]) of the *ServiceSkeleton* class according to the value of the of the discriminator of the *<svcId>Method_Call* union and provide the destination method with the specific :ref:`ArgumentDataPrototype<ARMetaClass_ArgumentDataPrototype>`\ s in the union case.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11111
      
      <Verification criteria text>
   
.. stake_req:: Sending a method call response from the server side
   :id: STK_CM_11112
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The binding implementation shall send a response upon the return (either as a result of a normal return or through one of the possible :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s referenced by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` in the role `ClientServerOperation.possibleApError`_\ ) of the service method (see [:need:`STK_CM_10306`] and [:need:`STK_CM_10307`]).
   
   To send the response, the DDS binding shall construct a new sample of the Reply Topic ---an instance of the Reply Topic data type defined in [:need:`STK_CM_11102`])---as follows:
   
   - To initialize the *ReplyHeader* object,

     - *relatedRequestId* shall be set to the value of the *header.requestId* attribute of the request that triggered the method call (see [:need:`STK_CM_11107`]).

   - To initialize the *<svcId>Method_Return* object, the binding implementation shall:

     - Select the appropriate union case (as specified in [:need:`STK_CM_11102`], the hash of the method's name is the union discriminator that selects the union case).
     - Set the *<svcId>Method_<methodName>_Result* union selecting its union discriminator based on whether the operation generated the correct result or raised an :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`:

       - If operation generated the correct result, the binding shall select the union case for *dds::RETCODE_OK* and set the *<svcId>Method_<methodName>_Out* structure with all the `ArgumentDirectionEnum.out`_ and `ArgumentDirectionEnum.inout`_ arguments.
       - Otherwise, if the operation raised an :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`, the binding shall select the union case 0x01 and construct the corresponding ara::core::ErrorCode (see [:need:`STK_CM_11102`]).



   The sample shall then be passed as a parameter to the *write()* method of the DDS DataWriter created in [:need:`STK_CM_11105`] to handle method responses on the server side, which shall serialize the sample according to the DDS serialization rules, and publish it over DDS.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11112
      
      <Verification criteria text>
   
The DDS serialization rules are defined in section :ref:`Serialization of Payload<chap_3a_ddsserialization>`.


.. _chap_3a_dds_2d_fields:

Handling Fields
^^^^^^^^^^^^^^^

.. stake_req:: Mapping Fields with hasNotifier attribute to DDS Topics
   :id: STK_CM_11130
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall assign a DDS Topic to every :ref:`Field<ARMetaClass_Field>` defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterface.field`_ with `Field.hasNotifier`_ *= true* to enable its notification semantics over DDS. The equivalent DDS Topic shall be configured as follows:
   
   - The Topic Name shall be derived from the Manifest according to the following rules:

     - If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION* or\ *SERVICE_INSTANCE_RESOURCE_INSTANCE_ID*, then the topic name shall be set to *ara.com://services/<InterfaceID>/<Major>.<Minor>/<TopicName>*
     - Additionally, if the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, then samples of this topic shall be sent and received via DataWriters and DataReaders whose respective parent Publisher and Subscriber objects include the following partition in the PARTITION QoS policy: *ara.com://services/<InterfaceID>/<InstanceId>*
     - Finally, if the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_TOPIC_PREFIX*, then the topic name shall be set to *ara.com://services/<InterfaceID>/<InstanceID>/<TopicName>*
     - Where:
   - **<InterfaceID>** 
             is the value of :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`.\ `DdsServiceInterfaceDeployment.serviceInterfaceId`_
             
   - **<InstanceID>** 
             is the value of either :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>`.\ `DdsProvidedServiceInstance.serviceInstanceId`_ or :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`.\ `DdsRequiredServiceInstance.requiredServiceInstanceId`_
             
   - **<Major> and <Minor>** 
             are the values of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.majorVersion`_ and :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.minorVersion`_, respectively
             
   - **<TopicName>** 
             is the value of :ref:`DdsEventDeployment<ARMetaClass_DdsEventDeployment>`.\ `DdsEventDeployment.topicName`_ defined for :ref:`DdsFieldDeployment<ARMetaClass_DdsFieldDeployment>` in the `DdsFieldDeployment.notifier`_ role
             


   - The Topic Data Type shall be defined as specified in [:need:`STK_CM_11131`], and shall be registered under the equivalent data type's name.

   (`RS_CM_00204`_, `RS_CM_00201`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11130
      
      <Verification criteria text>
   
.. stake_req:: Field Notifier DDS Topic data type definition
   :id: STK_CM_11131
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The data type of a DDS Topic representing a Field Notifier shall be constructed according to the following IDL definition:
   
   
   .. code-block:: 
      
      struct <fieldTypeName>FieldNotifierType {
          @key uint16 instance_id;
          <fieldTypeName> data;
      };
      
   Where:
   
   - **<fieldTypeName>** 
         is the *Cpp Implementation Data Type symbol* `DOC_SWS_2d_LanguageBindingForModeledAPdatatypes`_.
         
   - **instance_id** 
         is a *@key* member of the type, which identifies all samples with the same *instance_id* as samples of the same Topic Instance.
         
   - **data** 
         is the actual value of the `ServiceInterface.field`_, which shall be constructed and encoded according to the DDS serialization rules. The *@external* annotation is optionally allowed, for cases where references yield implementation benefits over values.
         

   (`RS_CM_00204`_, `RS_CM_00201`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11131
      
      <Verification criteria text>
   
The DDS serialization rules are defined in section :ref:`Serialization of Payload<chap_3a_ddsserialization>`.

.. stake_req:: Mapping of Update method
   :id: STK_CM_11132
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to transmit a field notification message, the DDS binding shall construct a new sample of the equivalent DDS Topic data type (see [:need:`STK_CM_11131`]) as follows:
   
   - The Instance Id field (\ *instance_id*\ ) shall be derived from the Manifest, where the :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>` element defines the `DdsProvidedServiceInstance.serviceInstanceId`_.
   - The Data field (\ *data*\ ) shall point to the data input parameter of the *Update()* method.

   That sample shall be then passed as a parameter to the *write()* method of the DDS DataWriter associated with the `ServiceInterface.field`_, which shall serialize the sample according to the DDS serialization rules specified, and publish it over DDS.
   
   (`RS_CM_00204`_, `RS_CM_00201`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11132
      
      <Verification criteria text>
   
The DDS serialization rules are defined in section :ref:`Serialization of Payload<chap_3a_ddsserialization>`.

.. stake_req:: Mapping of Subscribe method
   :id: STK_CM_11133
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to subscribe to a field, the DDS binding shall create a DDS DataReader to handle the subscription using the DDS Subscriber created for the proxy in [:need:`STK_CM_11002`]. The rules to create the DataReader are specified in [:need:`STK_CM_11134`].
   
   (`RS_CM_00204`_, `RS_CM_00103`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11133
      
      <Verification criteria text>
   
.. stake_req:: Creating a DDS DataReader for field subscription
   :id: STK_CM_11134
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall create a DDS DataReader for the Topic associated with the `ServiceInterface.field`_ (see [:need:`STK_CM_11130`]). If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, to ensure the proxy communicates only with the service instance it is bound to, the binding implementation shall use the DDS Subscriber created in [:need:`STK_CM_11009`] (whose partition name is *"ara.com://services/<svcId>_<reqSvcInId>"*\ ) to create the DataReader.
   
   The DataReader shall be configured as follows:
   
   - *DataReaderQos* shall be set as specified in the Manifest, where the :ref:`DdsFieldQosProps<ARMetaClass_DdsFieldQosProps>` element defines the `DdsQosProps.qosProfile`_ that shall be used. To configure the DataReader's cache size according to the field subscription semantics, the *maxSampleCount* specified in the *Subscribe()* method call, the value of the DataReader's HISTORY QoS specified in `DdsQosProps.qosProfile`_ shall be overridden as follows:

     - *history.kind = KEEP_LAST_HISTORY_QOS*
     - *history.depth = <maxSampleCount>*


     Moreover, to ensure that the proxy received the current value of the field as soon as it creates the subscription, the DataReaders's DURABILITY QoS shall be overridden as follows:

     - *durability.kind = TRANSIENT_LOCAL_DURABILITY_QOS*


     Likewise, the RELIABILITY QoS shall be overridden as follows:

     - *reliability.kind = RELIABLE_RELIABILITY_QOS*

   - *Listener* shall be an instance of the *DataReaderListener* class specified in [:need:`STK_CM_11135`].
   - *StatusMask* shall be set to *STATUS_MASK_NONE*.

   (`RS_CM_00204`_, `RS_CM_00103`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11134
      
      <Verification criteria text>
   
.. stake_req:: Creating a DDS DataReaderListener for field subscription
   :id: STK_CM_11135
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS implementation shall define a *DataReaderListener* class to handle field notifications when a new sample is received and/or the matched status of the subscription changes following the instructions specified in [:need:`STK_CM_11020`].
   
   The *DataReaderListener* class shall specify that the samples to be handled are of the Topic data type specified in [:need:`STK_CM_11131`].
   
   (`RS_CM_00204`_, `RS_CM_00103`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11135
      
      <Verification criteria text>
   
.. stake_req:: Mapping of Unsubscribe method
   :id: STK_CM_11136
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to unsubscribe from a field event, the DDS binding shall delete the DataReader associated with the `ServiceInterface.field`_ notifier.
   
   (`RS_CM_00204`_, `RS_CM_00104`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11136
      
      <Verification criteria text>
   
.. stake_req:: Mapping of GetSubscriptionState method
   :id: STK_CM_11137
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The GetSubscriptionState method shall be mapped as specified in [:need:`STK_CM_11022`] using the DataReader created in [:need:`STK_CM_11134`].
   
   (`RS_CM_00204`_, `RS_CM_00106`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11137
      
      <Verification criteria text>
   
.. stake_req:: Mapping of GetNewSamples method
   :id: STK_CM_11138
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The GetNewSamples method shall be mapped as specified in [:need:`STK_CM_11023`] using the DataReader created in [:need:`STK_CM_11134`].
   
   (`RS_CM_00204`_, `RS_CM_00202`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11138
      
      <Verification criteria text>
   
.. stake_req:: Mapping of GetFreeSampleCount method
   :id: STK_CM_11139
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The GetFreeSampleCount method shall be mapped as specified in [:need:`STK_CM_11024`] using the DataReader created in [:need:`STK_CM_11134`].
   
   (`RS_CM_00204`_, `RS_CM_00202`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11139
      
      <Verification criteria text>
   
.. stake_req:: Mapping of SetReceiveHandler method
   :id: STK_CM_11140
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The SetReceiveHandler method shall be mapped as specified in [:need:`STK_CM_11025`] using the DataReader created in [:need:`STK_CM_11134`].
   
   (`RS_CM_00204`_, `RS_CM_00203`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11140
      
      <Verification criteria text>
   
.. stake_req:: Mapping of UnsetReceiveHandler method
   :id: STK_CM_11141
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The UnsetReceiveHandler method shall be mapped as specified in [:need:`STK_CM_11026`] using the DataReader created in [:need:`STK_CM_11134`].
   
   (`RS_CM_00204`_, `RS_CM_00203`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11141
      
      <Verification criteria text>
   
.. stake_req:: Mapping of SetSubscriptionStateHandler method
   :id: STK_CM_11142
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The SetSubscriptionStateHandler method shall be mapped as specified in [:need:`STK_CM_11027`] using the DataReader created in [:need:`STK_CM_11134`].
   
   (`RS_CM_00204`_, `RS_CM_00106`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11142
      
      <Verification criteria text>
   
.. stake_req:: Mapping of UnsetSubscriptionStateHandler method
   :id: STK_CM_11143
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The UnsetSubscriptionStateHandler method shall be mapped as specified in [:need:`STK_CM_11028`] using the DataReader created in [:need:`STK_CM_11134`].
   
   (`RS_CM_00204`_, `RS_CM_00106`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11143
      
      <Verification criteria text>
   
.. stake_req:: Mapping of Field Get/Set methods to DDS Service Methods and Topics
   :id: STK_CM_11144
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Every :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` containing one or more :ref:`Field<ARMetaClass_Field>`\ s defined in the role `ServiceInterface.field`_ with `Field.hasGetter`_ or `Field.hasSetter`_ attributes set to *true* shall have an associated DDS Service to enable ara::com Service Instances to offer those operations, and to enable client applications to invoke them. The equivalent DDS Service shall provide the getter and setter methods for all the `ServiceInterface.field`_\ s in the corresponding :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.
   
   In compliance with [:need:`STK_CM_11100`], these DDS Services shall be constructed according to the Basic Service Mapping Profile of the RPC over DDS specification `DOC_DDS_2d_RPC`_. Thus, every :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` containing one or more `ServiceInterface.field`_\ s with the `Field.hasGetter`_ or `Field.hasSetter`_ attributes enabled shall trigger the creation of a pair of DDS Topics: a Request Topic and a Reply Topic.
   
   The equivalent DDS Request Topic shall be configured as follows:
   
   - The Request Topic Name shall be derived from the Manifest according to the following rules:

     - If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION* or *SERVICE_INSTANCE_RESOURCE_INSTANCE_ID*, then the topic name shall be set to *ara.com://services/<InterfaceID>/<Major>.<Minor>/<TopicName>*
     - Additionally, if the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, then samples of this topic shall be sent and received via DataWriters and DataReaders whose respective parent Publisher and Subscriber objects include the following partition in the PARTITION QoS policy: *ara.com://services/<InterfaceID>/<InstanceId>*
     - Finally, if the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_TOPIC_PREFIX*, then the topic name shall be set to *ara.com://services/<InterfaceID>/<InstanceID>/<TopicName>*
     - Where:
   - **<InterfaceID>** 
             is the value of :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`.\ `DdsServiceInterfaceDeployment.serviceInterfaceId`_
             
   - **<InstanceID>** 
             is the value of either :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>`.\ `DdsProvidedServiceInstance.serviceInstanceId`_ or :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`.\ `DdsRequiredServiceInstance.requiredServiceInstanceId`_
             
   - **<Major> and <Minor>** 
             are the values of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.majorVersion`_ and :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.minorVersion`_, respectively
             
   - **<TopicName>** 
             is the value of :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`.\ `DdsServiceInterfaceDeployment.fieldRequestTopicName`_
             


   - The Request Topic Data Type shall be defined as specified in [:need:`STK_CM_11145`].

   The equivalent DDS Reply Topic shall be configured as follows:
   
   - The Reply Topic Name shall be derived from the Manifest according to the following rules:

     - If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION* or *SERVICE_INSTANCE_RESOURCE_INSTANCE_ID*, then the topic name shall be set to *ara.com://services/<InterfaceID>/<Major>.<Minor>/<TopicName>*
     - Additionally, if the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, then samples of this topic shall be sent and received via DataWriters and DataReaders whose respective parent Publisher and Subscriber objects include the following partition in the PARTITION QoS policy: *ara.com://services/<InterfaceID>/<InstanceId>*
     - Finally, if the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_TOPIC_PREFIX*, then the topic name shall be set to *ara.com://services/<InterfaceID>/<InstanceID>/<TopicName>*
     - Where:
   - **<InterfaceID>** 
             is the value of :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`.\ `DdsServiceInterfaceDeployment.serviceInterfaceId`_
             
   - **<InstanceID>** 
             is the value of either :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>`.\ `DdsProvidedServiceInstance.serviceInstanceId`_ or :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`.\ `DdsRequiredServiceInstance.requiredServiceInstanceId`_
             
   - **<Major> and <Minor>** 
             are the values of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.majorVersion`_ and :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.minorVersion`_, respectively
             
   - **<TopicName>** 
             is the value of :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`.\ `DdsServiceInterfaceDeployment.fieldReplyTopicName`_
             


   - The Reply Topic Data Type shall be defined as specified in [:need:`STK_CM_11146`].

   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11144
      
      <Verification criteria text>
   
.. stake_req:: DDS Service Request Topic data type definition for Field getter and setter operations
   :id: STK_CM_11145
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   As specified in section 7.5.1.1.6 of `DOC_DDS_2d_RPC`_, the Request Topic data type is a structure composed of a Request Header with meta-data and a Call Structure with data. The IDL definition of the Request Topic data type for the DDS Service handling field getters and setters is the following:
   
   
   .. code-block:: 
      
      struct <svcId>Field_Request {
          dds::rpc::RequestHeader header;
          <svcId>Field_Call data;
      };
      
   Where:
   
   - **<svcId>** 
         is the corresponding `DdsServiceInterfaceDeployment.serviceInterfaceId`_.
         
   - **dds::rpc::RequestHeader** 
         is the standard Request Header defined in section 7.5.1.1.1 of `DOC_DDS_2d_RPC`_.
         
   - **<svcId>Field_Call** 
         is the union that holds the value of the input parameters of the corresponding methods, according to the rules specified in section 7.5.1.1.6 of `DOC_DDS_2d_RPC`_.
         

   *dds::rpc::RequestHeader* shall be constructed as specified in section 7.5.1.1.1 of `DOC_DDS_2d_RPC`_. On top of that, the binding implementation shall set the *instanceName* (a member of the *RequestHeader* structure that specifies the DDS service instance name) to a string representation of the `DdsProvidedServiceInstance.serviceInstanceId`_ of the service instance that provides the fields (which have getters or setters).
   
   *<svcId>Field_Call* shall be constructed as specified in section 7.5.1.1.6 of `DOC_DDS_2d_RPC`_.
   
   - The name of the union shall be *<svcId>Field_Call*.
   - The union discriminator shall be a 32-bit signed integer.
   - The union shall have a default case of type *dds::rpc::UnknownOperation* (defined in section 7.5.1.1.1 of `DOC_DDS_2d_RPC`_\ ) for unsupported and unknown operations.
   - The union shall have a case label for each `Field.hasGetter`_ and `Field.hasSetter`_ attribute equal to *true* in the :ref:`Field<ARMetaClass_Field>`\ s defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` with the role `ServiceInterface.field`_, where:

     - The integer value of the case label shall be a 32-bit hash of the field getter or setter name. That is, *"Get<fieldName>"* and *"Set<fieldName>"*; where *<fieldName>* is the `Referrable.shortName`_ of the :ref:`Field<ARMetaClass_Field>`. The binding implementation shall compute the hash as specified in section 7.5.1.1.2 of `DOC_DDS_2d_RPC`_. Representations of the service interface in OMG IDL `DOC_OMG_2d_IDL42`_ shall define 32-bit signed integer constants (i.e., *const int32 <svcId>Field_Get<fieldName>_Hash* or *const int32 <svcId>Field_Set<fieldName>_Hash*\ ) to simplify the representation of the union cases (see below).
     - The member name for the case label shall be *get<FieldName>* for getter methods and *set<FieldName>* for setter methods.
     - The type for each case level shall be *<svcId>Field_Get<fieldName>_In* for getter methods, and *<svcId>Field_Set<fieldName>_In* for setter methods, which shall be constructed as specified in section 7.5.1.1.4 of `DOC_DDS_2d_RPC`_ (see below).


   The IDL definition of the *<svcId>Field_Call* union is the following:
   
   
   .. code-block:: 
      
      union <svcId>Field_Call switch(int32) {
      default:
          dds::rpc::UnknownOperation unknownOp;
      case <svcId>Field_Get<Field0Name>_Hash:
          <svcId>Field_Get<Field0Name>_In get<Field0Name>;
      case <svcId>Field_Set<Field0Name>_Hash:
          <svcId>Field_Set<Field0Name>_In set<Field0Name>;
      case <svcId>Field_Get<Field1Name>_Hash:
          <svcId>Field_Get<Field1Name>_In get<Field1Name>;
      case <svcId>Field_Set<Field1Name>_Hash:
          <svcId>Field_Set<Field1Name>_In set<Field1Name>;
      // ...
      case <svcId>Field_Get<FieldNName>_Hash:
          <svcId>Field_Get<FieldNName>_In get<FieldNName>;
      case <svcId>Field_Set<FieldNName>_Hash:
          <svcId>Field_Set<FieldNName>_In set<FieldNName>;
      };
      
   According to 7.5.1.1.4 of `DOC_DDS_2d_RPC`_, *<svcId>Field_Set<FieldName>_In* structures shall contain as member, the corresponding :ref:`StdCppImplementationDataType<ARMetaClass_StdCppImplementationDataType>` representing the value of :ref:`Field<ARMetaClass_Field>` to be set. Conversely, *<svcId>Field_Get<FieldName>_In* shall contain a single member named *dummy* of type *dds::rpc::UnusedMember* (see section 7.5.1.1.1 of `DOC_DDS_2d_RPC`_\ ) to indicate that the method has no input parameters.
   
   The resulting Request Topic data type shall be encoded according to the DDS serialization rules. Unions, such as the *<svcId>Field_Call* union, shall be serialized as specified in section 7.4.3.5 of `DOC_DDS_2d_XTYPES`_.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11145
      
      <Verification criteria text>
   
.. stake_req:: DDS Service Reply Topic data type definition for Field getter and setter operations
   :id: STK_CM_11146
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   As specified in section 7.5.1.1.7 of `DOC_DDS_2d_RPC`_, the Reply Topic data type is a structure composed of a Reply Header with meta-data and a Return Structure with data. The IDL definition of the Reply Topic data type for the DDS Service handling field getters and setters is the following:
   
   
   .. code-block:: 
      
      struct <svcId>Field_Reply {
          dds::rpc::ReplyHeader header;
          <svcId>Field_Return data;
      };
      
   Where:
   
   - **<svcId>** 
         is the corresponding `DdsServiceInterfaceDeployment.serviceInterfaceId`_.
         
   - **dds::rpc::ReplyHeader** 
         is the standard Reply Header defined in section 7.5.1.1.1 of `DOC_DDS_2d_RPC`_.
         
   - **<svcId>Field_Return** 
         is the union that holds the return values of the corresponding response, according to the rules specified in section 7.5.1.1.7 of `DOC_DDS_2d_RPC`_.
         

   *dds::rpc::ReplyHeader* shall be constructed as specified in section 7.5.1.1.1 of `DOC_DDS_2d_RPC`_.
   
   *<svcId>Field_Return* shall be constructed as specified in section 7.5.1.1.7 of `DOC_DDS_2d_RPC`_:
   
   - The name of the union shall be *<svcId>Field_Return*.
   - The union discriminator shall be a 32-bit signed integer.
   - The union shall have a default case of type *dds::rpc::UnknownOperation* (defined in section 7.5.1.1.1 of `DOC_DDS_2d_RPC`_\ ) for unsupported and unknown operations.
   - The union shall have a case label for each `Field.hasGetter`_ and `Field.hasSetter`_ attribute equal to *true* in the :ref:`Field<ARMetaClass_Field>`\ s defined in the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` with the role `ServiceInterface.field`_, where:

     - The integer value of the case label shall be a 32-bit hash of the field getter or setter name. That is, *"Get<FieldName>"* and *"Set<FieldName>"*; where *<FieldName>* is the `Referrable.shortName`_ of the :ref:`Field<ARMetaClass_Field>`. The binding implementation shall compute the hash as specified in section 7.5.1.1.2 of `DOC_DDS_2d_RPC`_. Representations of the service interface in OMG IDL `DOC_OMG_2d_IDL42`_ shall define 32-bit signed integer constants (i.e., *const int32 <svcId>Field_Get<FieldName>_Hash* or *const int32 <svcId>Field_Set<FieldName>_Hash*\ ) to simplify the representation of the union cases (see below).
     - The member name of the case label shall be *get<FieldName>* for getter methods and *set<FieldName>* for setter methods.
     - The type for each case label shall be *<svcId>Field_Get<FieldName>_Result* for getter methods and *<svcId>Field_Set<FieldName>_Result* for setter methods, which shall be constructed as specified in section 7.5.1.1.4 of `DOC_DDS_2d_RPC`_ (see below).


   The IDL definition of *<svcId>Field_Return* is the following:
   
   
   .. code-block:: 
      
      union <svcId>Field_Return switch(int32) {
      default:
          dds::rpc::UnknownOperation unknownOp;
      case <svcId>Field_Get<Field0Name>_Hash:
          <svcId>Field_Get<Field0Name>_Result get<Field0Name>;
      case <svcId>Field_Set<Field0Name>_Hash:
          <svcId>Field_Set<Field0Name>_Result set<Field0Name>;
      case <svcId>Field_Get<Field1Name>_Hash:
          <svcId>Field_Get<Field1Name>_Result get<Field1Name>;
      case <svcId>Field_Set<Field1Name>_Hash:
          <svcId>Field_Set<Field1Name>_Result set<Field1Name>;
      // ...
      case <svcId>Field_Get<FieldNName>_Hash:
          <svcId>Field_Get<FieldNName>_Result get<FieldNName>;
      case <svcId>Field_Set<FieldNName>_Hash:
          <svcId>Field_Set<FieldNName>_Result set<FieldNName>;
      };
      
   According with [:need:`STK_CM_00112`] and [:need:`STK_CM_00113`], both getters and setters have the same output parameter. Therefore, in accordance with section 7.5.1.1.5 of `DOC_DDS_2d_RPC`_, both the *<svcId>Field_Get<FieldName>_Result* and *<svcId>Field_Set<FieldName>_Result* unions shall be constructed as follows:
   
   - The union discriminator shall be a 32-bit signed integer.
   - The union shall have a case with label *dds::RETCODE_OK* to represent a successful return:

     - The value of *RETCODE_OK* shall be 0, as specified in section 2.3.3 of `DOC_DDS`_.
     - The successful case shall have a single member named *result_* of type *<svcId>Field_Get<FieldName>_Out* to hold the value to be returned to the getter, or type *<svcId>Field_Set<FieldName>_Out* to hold the value to be returned to the setter (see below).


   The IDL representation of *<svcId>Field_Get<FieldName>_Result* is the following:
   
   
   .. code-block:: 
      
      union <svcId>Field_Get<FieldName>_Result switch(int32) {
      case dds::RETCODE_OK:
          <svcId>Field_Get<FieldName>_Out result_;
      };
      
   Likewise, the IDL representation of *<svcId>Field_Set<FieldName>_Result* is the following:
   
   
   .. code-block:: 
      
      union <svcId>Field_Set<FieldName>_Result switch(int32) {
      case dds::RETCODE_OK:
          <svcId>Field_Set<FieldName>_Out result_;
      };
      
   Both types *<svcId>Field_Get<FieldName>_Out* and its counterpart *<svcId>Field_Set<FieldName>_Out* shall map to a structure with a single member named *return_* of the :ref:`StdCppImplementationDataType<ARMetaClass_StdCppImplementationDataType>` representing the value of the corresponding :ref:`Field<ARMetaClass_Field>`.
   
   The resulting Reply Topic data type shall be encoded according to the DDS serialization rules. Unions, such as the *<svcId>Field_Return* union, shall be serialized as specified in section 7.4.3.5 of `DOC_DDS_2d_XTYPES`_.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11146
      
      <Verification criteria text>
   
.. stake_req:: Creating a DataWriter to handle get/set requests on the client side
   :id: STK_CM_11147
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall create a DDS DataWriter for the Request Topic associated with the getters and setters of the `ServiceInterface.field`_\ s of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` (see [:need:`STK_CM_11145`]) upon proxy instantiation.
   
   If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, to ensure the proxy communicates only with the service instance it is bound to, the binding implementation shall use the DDS Publisher created in [:need:`STK_CM_11009`] (whose partition name is *"ara.com://services/<svcId>_<reqSvcInId>"*\ ) to create the DataWriter.
   
   The DataWriter shall be configured as follows:
   
   - *DataWriterQos* shall be set as specified in the Manifest, where the :ref:`DdsFieldQosProps<ARMetaClass_DdsFieldQosProps>` element defines the `DdsQosProps.qosProfile`_ that shall be used.

   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11147
      
      <Verification criteria text>
   
.. stake_req:: Creating a DataReader to handle get/set responses on the client side
   :id: STK_CM_11148
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall create a DDS DataReader for the Reply Topic associated with the getters and setters of the `ServiceInterface.field`_\ s of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` (see [:need:`STK_CM_11146`]) upon proxy instantiation.
   
   If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, to ensure the proxy communicates only with the service instance it is bound to, the binding implementation shall use the DDS Subscriber created in [:need:`STK_CM_11009`] (whose partition name is *"ara.com://services/<svcId>_<reqSvcInId>"*\ ) to create the DataReader.
   
   The DataReader shall be configured as follows:
   
   - *DataReaderQos* shall be set as specified in the Manifest, where the :ref:`DdsFieldQosProps<ARMetaClass_DdsFieldQosProps>` element defines the `DdsQosProps.qosProfile`_ that shall be used.

   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00215`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11148
      
      <Verification criteria text>
   
.. stake_req:: Creating a DataReader to handle get/set requests on the server side
   :id: STK_CM_11149
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall create a DDS DataReader for the Request Topic associated with the getters and setters of the `ServiceInterface.field`_\ s of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` (see [:need:`STK_CM_11145`]).
   
   If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, the binding shall use the DDS Subscriber created in [:need:`STK_CM_11002`] (whose partition name is *"ara.com://services/<svcId>_<svcInId>"*\ ) to create the DataReader.
   
   The DataReader shall be configured as follows:
   
   - *DataReaderQos* shall be set as specified in the Manifest, where the :ref:`DdsFieldQosProps<ARMetaClass_DdsFieldQosProps>` element defines the `DdsQosProps.qosProfile`_ that shall be used.
   - *Listener* and *StatusMask* shall be set according to the value of *MethodCallProcessingMode* that was selected in the constructor of the *ServiceSkeleton* class:

     - For *MethodCallProcessingMode = kEvent* or *kEventSingleThread*, *Listener* shall be set to an instance of the *DataReaderListener* class specified in [:need:`STK_CM_11154`], and *StatusMask* shall be set to *DATA_AVAILABLE_STATUS*.
     - For *MethodCallProcessingMode = kPoll*, *Listener* shall remain unset, and *StatusMask* shall be set to *STATUS_MASK_NONE*.


   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11149
      
      <Verification criteria text>
   
.. stake_req:: Creating a DataWriter to handle get/set responses on the server side
   :id: STK_CM_11150
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The DDS binding shall create a DDS DataWriter for the Reply Topic associated with the getters and setters of the `ServiceInterface.field`_\ s of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` (see [:need:`STK_CM_11146`]).
   
   If the provided or consumed Service Instance has been advertised with the *identifier_type* attribute set to *SERVICE_INSTANCE_RESOURCE_PARTITION*, the binding implementation shall use the DDS Publisher created in [:need:`STK_CM_11002`] (whose partition name is *"ara.com://services/<svcId>_<svcInId>"*\ ) to create the DataWriter.
   
   The DataWriter shall be configured as follows:
   
   - *DataWriterQos* shall be set as specified in the Manifest, where the :ref:`DdsFieldQosProps<ARMetaClass_DdsFieldQosProps>` element defines the `DdsQosProps.qosProfile`_ that shall be used.

   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11150
      
      <Verification criteria text>
   
.. stake_req:: Calling get/set method associated with a field from the client side
   :id: STK_CM_11151
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When instructed to call the *Get()* or *Set()* method associated with a :ref:`Field<ARMetaClass_Field>` from the client side, the DDS binding shall construct a new sample of the corresponding Request Topic---an instance of the Request Topic data type defined in [:need:`STK_CM_11145`]---as follows:
   
   - To initialize the *RequestHeader* object,

     - *requestId* shall be set by the underlying DDS implementation according to the rules specified in `DOC_DDS_2d_RPC`_.
     - *instanceName* shall be set by the binding implementation to the `DdsProvidedServiceInstance.serviceInstanceId`_ of the remote service instance.

   - To initialize the *<svcId>Field_Call* object, the binding implementation shall first select the appropriate union case (as specified in [:need:`STK_CM_11145`], the hash of the field getter/setter's name is the union discriminator that selects the union case). Then,

     - If the call corresponds to a getter, the binding shall leave the *dummy* member of the *<svcId>Field_Get<FieldName>_In* structure unset.
     - Else, if the call corresponds to a setter, the binding shall set accordingly the only member of the *<svcId>Field_Set<FieldName>_In* structure with the new value for the field.


   That sample shall then be passed as a parameter to the *write()* method of the DDS DataWriter created in [:need:`STK_CM_11147`] to handle get/set requests on the client side, which shall serialize the sample according to the DDS serialization rules, and publish it over DDS.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00217`_, `RS_CM_00218`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11151
      
      <Verification criteria text>
   
The DDS serialization rules are defined in section :ref:`Serialization of Payload<chap_3a_ddsserialization>`.

.. stake_req:: Notifying the client of the response to the get/set method call
   :id: STK_CM_11152
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   To notify the client application of a response as a result of call to a *Get()* or *Set()* method associated with a :ref:`Field<ARMetaClass_Field>`, the DDS binding implementation shall invoke the *set_value()* operation (see [SWS_CORE_00345] and [SWS_CORE_00346]) with the value of the corresponding *result_* member of either the *<svcId>Field_Get<FieldName>_Result* structure, for get operations; or *<svcId>Field_Set<FieldName>_Out*, for set operations.
   
   The associated set operation shall be performed upon the reception of a new Reply Topic sample by the corresponding DDS DataReader (see [:need:`STK_CM_11148`]). The DDS binding shall use the DataReader's *take()* method to process the sample. Moreover, to correlate a request with a response, the binding shall compare the *header.relatedRequestsId* of the received sample with the original *requestId* that was sent in [:need:`STK_CM_11151`]\ [#d1e60243]_. If the *relatedRequestId* does not correspond to a *requestId* that has been sent by the client, the response shall be discarded.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00217`_, `RS_CM_00218`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11152
      
      <Verification criteria text>
   
.. stake_req:: Processing a get/set method call associated with a field on the server side (event driven)
   :id: STK_CM_11153
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   In case a *MethodCallProcessingMode* of either *kEvent* or *kEventSingleThread* has been passed to the constructor of the *ServiceSkeleton* (see [:need:`STK_CM_00130`]), the binding implementation shall create a *DataReaderListener* to process the requests asynchronously---as described in [:need:`STK_CM_11154`]---and attach an instance of it to the DataReader processing the requests for the getters and setters of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`'s `ServiceInterface.field`_\ s in accordance with [:need:`STK_CM_11149`]. The listener is responsible for identifying the method that shall process the request and dispatch it (see [:need:`STK_CM_11154`]).
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00220`_, `RS_CM_00221`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11153
      
      <Verification criteria text>
   
.. stake_req:: Creating a DataReaderListener to process asynchronous requests for field getters and setters on the server side
   :id: STK_CM_11154
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   According to [:need:`STK_CM_11149`], a *MethodCallProcessingMode* of either *kEvent* or *kEventSingleThread* requires the instantiation of a *DataReaderListener* to process asynchronously requests on the server side. The resulting listener shall derive from the standard *DataReaderListener* class `DOC_DDS`_, specifying that the type of the samples to be handled is the Request Topic data type defined in [:need:`STK_CM_11145`].
   
   The *DataReaderListener* shall implement the following method according to the specified instructions:
   
   - An *on_data_available()* method responsible for reading the received requests from the DataReader's cache---using the *take()* operation---and dispatching it to the corresponding registered *SetHandler* or---if it applies---*GetHandler* (see [:need:`STK_CM_00114`] and [:need:`STK_CM_00116`]). To identify the field of the *ServiceSkeleton* class, the operation (i.e., *Set()* or *Get()*\ ), and therefore the corresponding handler; *on_data_available()* shall use the union discriminator of the *<svcId>Field_Call* union (see [:need:`STK_CM_11145`]). In the case of a *Set()* operation, the method shall provide the corresponding *SetHandler* with the only member of the received *<svcId>Field_<FieldName>_In* structure, which contains the new value to be set. In the case of a *Get()* operation, the binding shall dispatch to the corresponding *GetHandler*---if it was registered---or to an internal lookup operation for the current value of the field if it was not.

   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00220`_, `RS_CM_00221`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11154
      
      <Verification criteria text>
   
.. stake_req:: Processing a get/set method call associated with a field on the server side (polling)
   :id: STK_CM_11155
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   In case a *MethodCallProcessingMode* of *kPoll* has been passed to the constructor of the *ServiceSkeleton* (see [:need:`STK_CM_00130`]), the *ProcessNextMethodCall* method is responsible for calling *take()* on the DataReader processing the Request Topic associated with the service (see [:need:`STK_CM_11145`]). *ProcessNextMethodCall* shall take only the first sample from the DataReader's cache and dispatch it to the corresponding registered *SetHandler* or---if it applies---*GetHandler* (see [:need:`STK_CM_00114`] and [:need:`STK_CM_00116`]).
   
   To identify the field of the *ServiceSkeleton* class, the operation (i.e., *Set()* or *Get()*\ ), and therefore the corresponding handler, the binding implementation shall use the union discriminator of the *<svcId>Field_Call* union (see [:need:`STK_CM_11145`]). In the case of a *Set()* operation, the binding shall provide the corresponding *SetHandler* with the only member of the received *<svcId>Field_<FieldName>_In* structure, which contains the new value to be set. In the case of a *Get()* operation, the binding shall call the corresponding *GetHandler*---if it was registered---or dispatch to an internal lookup operation for the current value of the field if it was not.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00220`_, `RS_CM_00221`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11155
      
      <Verification criteria text>
   
.. stake_req:: Sending a response for a get/set method call associated with a field from the server side
   :id: STK_CM_11156
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The binding implementation shall send a response upon the return of (1) a *SetHandler* in the case of a *Set()* operation; (2) a *GetHandler* in the case of a *Get()* operation where a *GetHandler* has previously been registered; or (3) a lookup operation\ [#d1e60631]_ as a result of a *Get()* operation where no *GetHandler* was previously registered.
   
   To send the response, the DDS binding shall construct a new sample of the Reply Topic---an instance of the Reply Topic data type defined in [:need:`STK_CM_11146`]---as follows:
   
   - To initialize the *ReplyHeader* object,

     - *relatedRequestId* shall be set to the value of the *header.requestId* attribute of the request that triggered the method call (see [:need:`STK_CM_11151`]).

   - To initialize the *<svcId>Field_Return* object, the binding implementation shall:

     - Select the appropriate union case (as specified in [:need:`STK_CM_11146`]), the hash of the field's getter/setter method is the union discriminator that selects the union case).
     - Set the appropriate *<svcId>Field_Get<FieldName>_Result*---for *Get()* operations---or *<svcId>Field_Set<FieldName>_Result*---for *Set()* operations. In both cases, the binding shall select the union case for *dds::RETCODE_OK* and set the corresponding structure with the value retrieved upon the return of (1), (2), or (3).


   The sample shall then be passed as a parameter to the *write()* method of the DDS DataWriter created in [:need:`STK_CM_11150`] to handle method responses on the server side, which shall serialize the sample according to the DDS serialization rules, an publish it over DDS.
   
   (`RS_CM_00204`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00220`_, `RS_CM_00221`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11156
      
      <Verification criteria text>
   
The DDS serialization rules are defined in section :ref:`Serialization of Payload<chap_3a_ddsserialization>`.


.. _chap_3a_ddsserialization:

Serialization of Payload
^^^^^^^^^^^^^^^^^^^^^^^^

.. stake_req:: DDS standard serialization rules
   :id: STK_CM_11040
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The serialization of the payload shall be done according to the DDS standard serialization rules defined in section 7.4.3.5 of `DOC_DDS_2d_XTYPES`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11040
      
      <Verification criteria text>
   

.. _chap_3a_Basic_Data_Types__86db5c21:

Basic Data Types
""""""""""""""""

.. stake_req:: DDS serialization of StdCppImplementationDataType of Identifiable.category VALUE
   :id: STK_CM_11041
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   :ref:`StdCppImplementationDataType<ARMetaClass_StdCppImplementationDataType>` of `Identifiable.category`_ *VALUE* shall be serialized according to the standard serialization rules for the equivalent DDS *PRIMITIVE_TYPE* defined in section 7.4.3.5 of `DOC_DDS_2d_XTYPES`_. Table `tab_3a_baseTypesDds`_ provides the equivalent DDS *PRIMITIVE_TYPE*\ s for the primitive :ref:`StdCppImplementationDataType<ARMetaClass_StdCppImplementationDataType>`\ s with `Identifiable.category`_ VALUE defined in `DOC_SWS_2d_PlatformTypes`_.
   
   (`RS_CM_00204`_, `RS_CM_00200`_, `RS_CM_00102`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11041
      
      <Verification criteria text>
   

.. _tab_3a_baseTypesDds:
   
   +---------------+--------------+------------------------------------------------------+
   | **Type**      | **DDS Type** | **Remark**                                           |
   +---------------+--------------+------------------------------------------------------+
   | boolean       | Boolean      |                                                      |
   +---------------+--------------+------------------------------------------------------+
   | std::uint8_t  | Byte         | Shall be encoded as a Byte type (opaque 8-bit type). |
   +---------------+--------------+------------------------------------------------------+
   | std::uint16_t | UInt16       |                                                      |
   +---------------+--------------+------------------------------------------------------+
   | std::uint32_t | UInt32       |                                                      |
   +---------------+--------------+------------------------------------------------------+
   | std::uint64_t | UInt64       |                                                      |
   +---------------+--------------+------------------------------------------------------+
   | std::int8_t   | Byte         | Shall be encoded as a Byte type (opaque 8-bit type). |
   +---------------+--------------+------------------------------------------------------+
   | std::int16_t  | Int16        |                                                      |
   +---------------+--------------+------------------------------------------------------+
   | std::int32_t  | Int32        |                                                      |
   +---------------+--------------+------------------------------------------------------+
   | std::int64_t  | Int64        |                                                      |
   +---------------+--------------+------------------------------------------------------+
   | float         | Float32      |                                                      |
   +---------------+--------------+------------------------------------------------------+
   | double        | Float64      |                                                      |
   +---------------+--------------+------------------------------------------------------+


.. _chap_3a_Enuion_Data_Types__58735fc1:

Enumeration Data Types
""""""""""""""""""""""

.. stake_req:: DDS serialization of enumeration data types
   :id: STK_CM_11042
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Enumeration data types shall be serialized according to the standard serialization rules for DDS *ENUM_TYPE* defined in section 7.4.3.5 of `DOC_DDS_2d_XTYPES`_.
   
   The bit bound of the *ENUM_TYPE* shall be set to the size of the enumeration's underlying basic data type (i.e., the *Primitive Cpp Implementation Data Type* according to [SWS_LBAP_00027]) in bits.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11042
      
      <Verification criteria text>
   

.. _chap_3a_Strred_Data_Types__28_stts_29___71907862:

Structured Data Types (structs)
"""""""""""""""""""""""""""""""

.. stake_req:: DDS serialization of StdCppImplementationDataType of Identifiable.category STRUCTURE
   :id: STK_CM_11043
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   :ref:`StdCppImplementationDataType<ARMetaClass_StdCppImplementationDataType>` of `Identifiable.category`_ *STRUCTURE* shall be serialized according to the standard serialization rules for DDS *STRUCT_TYPE* defined in section 7.4.3.5 of `DOC_DDS_2d_XTYPES`_.
   
   Optional members of the structure shall be marked as optional as specified in section 7.2.2.4.4.5 of `DOC_DDS_2d_XTYPES`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11043
      
      <Verification criteria text>
   

.. _chap_3a_Strngs__cd164fb8:

Strings
"""""""

.. stake_req:: DDS serialization of StdCppImplementationDataType of Identifiable.category STRING with string Referrable.shortName
   :id: STK_CM_11044
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   An :ref:`StdCppImplementationDataType<ARMetaClass_StdCppImplementationDataType>` of `Identifiable.category`_ *STRING* shall be serialized according to the standard serialization rules for DDS *STRING_TYPE* defined in section 7.4.3.5 of `DOC_DDS_2d_XTYPES`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11044
      
      <Verification criteria text>
   
.. stake_req:: Encoding Format and Endianness of Strings in DDS
   :id: STK_CM_11046
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Section 7.4.1.1.2 of `DOC_DDS_2d_XTYPES`_ specifies the standard character encoding format for *STRING_TYPE*: UTF-8. The serialized version shall not include a Byte Order Mark (BOM), as byte order information is already available in the RTPS Encapsulation Identifier and the XCDR serialization format `DOC_DDS_2d_XTYPES`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_, `RS_AP_00136`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11046
      
      <Verification criteria text>
   

Vectors and Arrays
""""""""""""""""""

.. stake_req:: DDS serialization of CppImplementationDataType of Identifiable.category VECTOR
   :id: STK_CM_11047
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   A :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` of `Identifiable.category`_ *VECTOR* shall be serialized according to the standard serialization rules for DDS *SEQUENCE_TYPE* defined in section 7.4.3.5 of `DOC_DDS_2d_XTYPES`_.
   
   Binding implementations shall serialize *VECTOR* :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>`\ s with more than one dimension, as nested DDS sequences.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11047
      
      <Verification criteria text>
   
.. stake_req:: DDS serialization of CppImplementationDataType of Identifiable.category ARRAY
   :id: STK_CM_11048
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   A :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` of `Identifiable.category`_ *ARRAY* shall be serialized according to the standard serialization rules for DDS *ARRAY_TYPE* defined in section 7.4.3.5 of `DOC_DDS_2d_XTYPES`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11048
      
      <Verification criteria text>
   

.. _chap_3a_Assive_Maps__b0a871e3:

Associative Maps
""""""""""""""""

.. stake_req:: DDS serialization of CppImplementationDataType of Identifiable.category ASSOCIATIVE_MAP
   :id: STK_CM_11049
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` of `Identifiable.category`_ *ASSOCIATIVE_MAP* shall be serialized according to the standard serialization rules for DDS *MAP_TYPE* defined in section 7.4.3.5 of `DOC_DDS_2d_XTYPES`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11049
      
      <Verification criteria text>
   

Variant
"""""""

.. stake_req:: DDS serialization of CppImplementationDataType of Identifiable.category VARIANT
   :id: STK_CM_11050
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` of `Identifiable.category`_ *VARIANT* shall be serialized according to the standard serialization rules for DDS *UNION_TYPE* defined in section 7.4.3.5 of `DOC_DDS_2d_XTYPES`_.
   
   (`RS_CM_00204`_, `RS_CM_00201`_, `RS_CM_00202`_, `RS_CM_00211`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11050
      
      <Verification criteria text>
   

End-to-end communication protection
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The present DDS network binding is defined in terms of interactions between *ara::com* APIs and standard DDS APIs. Hence, End-to-end communication protection as described in sections `End-to-end communication protection for Events`_ and `End-to-end communication protection for Methods`_ doesn't apply, because API calls can't be checksummed or payloaded the same way serialized messages are.

By no means does this imply that DDS is exempt from E2E protection assurances, they are simply provided by the DDS middleware. Please find below the different kinds of faults defined in `DOC_PRS_2d_E2EProtocol`_ (derived from ISO-26262-6:2011, annex D.2.4) and their corresponding DDS/RTPS protection mechanism:

- Repetition, loss, insertion, incorrect sequence, information from a sender received by only a subset of receivers, and blocking access to a communication channel: submessage 64-bit sequence number, as defined in `DOC_DDS_2d_RTPS`_ section 8.3.5.4 "SequenceNumber", and additional SequenceNumber-typed fields in section 8.3.7 "RTPS Submessages"
- Delay of information and blocking access to a communication channel: *LATENCY_BUDGET* Quality of Service policy, as defined in `DOC_DDS`_ section 2.2.3.8 "LATENCY_BUDGET"
- Masquerade or incorrect addressing of information: DDS Security authentication plugin, as defined in `DOC_DDS_2d_SECURITY`_ section 8.3 "Authentication Plugin"
- Corruption of information, asymmetric information sent from a sender to multiple receivers: *rtpsMessageChecksum* under HeaderExtension submessage ([RTPS 2.5 or higher]). In absence of this feature, `DOC_DDS_2d_SECURITY`_ also provides message integrity verification built into its message authentication protocol
- Translation of these fault conditions into *ara::com::e2e::ProfileCheckStatus* values depends on the specific capacities of the DDS implementation to report per-sample the status of the aforementioned protection measures (sequence numbers, latency budget, message authentications, checksums)
