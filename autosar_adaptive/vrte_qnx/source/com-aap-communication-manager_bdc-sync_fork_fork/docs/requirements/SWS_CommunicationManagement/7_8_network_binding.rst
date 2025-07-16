Network binding
===============

.. sw_req:: Change of Service Interface Deployment
   :id: SWS_CM_EXT_10384_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, SC_COM_CONFIG_CLIENT_FLATCFG
   :securityrelevant: False
   
   A change of the service interface deployment shall be possible without re-compiling the involved adaptive applications. -- This means that the following changes in the service interface deployment shall be possible without the need for a re-compilation of the adaptive applications:
   
   - changes to the concrete type of :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>` and the composed :ref:`ServiceMethodDeployment<ARMetaClass_ServiceMethodDeployment>`, :ref:`ServiceFieldDeployment<ARMetaClass_ServiceFieldDeployment>`, and :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>` (e.g., changing a :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` to a :ref:`UserDefinedServiceInterfaceDeployment<ARMetaClass_UserDefinedServiceInterfaceDeployment>`\ )
   - changes to one or more attributes of meta-classes derived from :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>`, :ref:`ServiceMethodDeployment<ARMetaClass_ServiceMethodDeployment>`, :ref:`ServiceFieldDeployment<ARMetaClass_ServiceFieldDeployment>`, and :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>` (e.g., changing the value of :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.separationTime`_\ )
   - backwards-compatible changes to the technology specific service version number of the :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>`.

   
   
   .. verify:: After change of the Service Interface deployment, the Apps are still functional without a re-compilation
      :id: VC_SWS_CM_EXT_10384_1
      
      After change of the Service Interface deployment, including Service Event, Method, and Field deployments, the Apps are still functional without a re-compilation.
   
Note that changes to :ref:`SomeipServiceVersion<ARMetaClass_SomeipServiceVersion>`.\ `SomeipServiceVersion.majorVersion`_ are an exception here, since any change to :ref:`SomeipServiceVersion<ARMetaClass_SomeipServiceVersion>`.\ `SomeipServiceVersion.majorVersion`_ indicates an incompatible change of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` and thus affects the involved adaptive applications mandating a re-compilation of the involved adaptive applications.

.. sw_req:: Change of Service Instance Deployment
   :id: SWS_CM_EXT_10385_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, SC_COM_CONFIG_CLIENT_FLATCFG
   :securityrelevant: False
   
   A change of the service instance deployment shall be possible without re-compiling the involved adaptive applications. -- This means that the following changes in the service instance deployment shall be possible without the need for a re-compilation of the adaptive applications:
   
   - changes to the concrete type of :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` and/or :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` (e.g., changing a :ref:`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` to a :ref:`ProvidedUserDefinedServiceInstance<ARMetaClass_ProvidedUserDefinedServiceInstance>` and a :ref:`RequiredSomeipServiceInstance<ARMetaClass_RequiredSomeipServiceInstance>` to a :ref:`RequiredUserDefinedServiceInstance<ARMetaClass_RequiredUserDefinedServiceInstance>`\ )
   - changes to one or more attributes of meta-class derived from :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` and/or :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` (e.g., changing the value of the :ref:`SomeipProvidedEventGroup<ARMetaClass_SomeipProvidedEventGroup>`.\ `SomeipProvidedEventGroup.multicastThreshold`_ or the :ref:`SomeipSdServerServiceInstanceConfig<ARMetaClass_SomeipSdServerServiceInstanceConfig>`.\ `SomeipSdServerServiceInstanceConfig.serviceOfferTimeToLive`_\ ).
   - backwards-compatible changes to the technology specific service version number of the :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>`.

   
   
   .. verify:: After change of the Service Instance deployment, the Apps are still functional without a re-compilation
      :id: VC_SWS_CM_EXT_10385_1
      
      After change of the Service Instance deployment, the Apps are still functional without a re-compilation.
   
Note that changes to :ref:`SomeipServiceVersion<ARMetaClass_SomeipServiceVersion>`.\ `SomeipServiceVersion.majorVersion`_ are an exception here, since any change to :ref:`SomeipServiceVersion<ARMetaClass_SomeipServiceVersion>`.\ `SomeipServiceVersion.majorVersion`_ indicates an incompatible change of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` and thus affects the involved adaptive applications mandating a re-compilation of the involved adaptive applications.

.. sw_req:: Change of Network Configuration
   :id: SWS_CM_EXT_10386_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   A change of the network configuration shall be possible without re-compiling the involved adaptive applications. -- This means that the following changes in the network configuration shall be possible without the need for a re-compilation of the adaptive applications:
   
   - changes to one or more attributes of a concrete :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` (e.g., changing the value of the :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.udpPort`_ or the :ref:`SomeipServiceInstanceToMachineMapping<ARMetaClass_SomeipServiceInstanceToMachineMapping>`.\ `SomeipServiceInstanceToMachineMapping.tcpPort`_.

   
   
   .. verify:: after change of network configuration, the involved adaptive applications work properly without a re-compiling
      :id: VC_SWS_CM_EXT_10386_1
      
      Check the applications work properly without a re-compiling after change of tcpPort, udpCollectionBufferSizeThreshold and udpPort of SomeipServiceInstanceToMachineMapping as a safety net for verification.
   
Abstract network protocol bindings for service ports shall be specified inside the service instance manifest to deploy network bindings of service instances.

.. sw_req:: Abstract Network Protocol Binding
   :id: SWS_CM_EXT_10590_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   The usage of abstract network protocol binding for :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` and :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` shall be supported to deploy network bindings of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s. An abstract network protocol binding shall cover *SOME/IP*, *DDS* and *UserDefined* protocols and is specified inside the service instance manifest. It is used with an *InstanceSpecifier* and shall be specified as followed: 
   
   ``<port context>::<port name>`` , where:
   
   - ``<port context>``  specifies the instantiation context of the port which might be an instantiation path or any other unique identifiable information.
   - ``<port name>``  specifies the port name.

   Note: it is possible to specify multiple technology bindings for a port (Multi-Binding).
   
   
   
   .. note:: The current implementation does not yet support multi-binding.
   
   .. verify:: Check if it is able to specify abstract network protocol bindings by port context and port name which is specified in the service instance manifest
      :id: VC_SWS_CM_EXT_10590_1
      
      - In case ResolveInstanceIDs is called with an instance specifier constructed with the string <port context>/<port name>", it returns the InstanceIdentifiers mapped to the RPortPrototype, after the related service's proxy API has been used at least once.
      - In case ResolveInstanceIDs is called, during the construction of the service's skeleton, with an instance specifier constructed with the string <port context>/<port name>", it returns the InstanceIdentifiers mapped to the PPortPrototype.
   
.. sw_req:: Reception of a malformed message
   :id: SWS_CM_EXT_10416_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   In case any network binding does receive a message, which it identifies as malformed, the message shall be discarded and the error shall not be propagated to the application.
   
   .. verify:: Received malformed messages are discarded
      :id: VC_SWS_CM_EXT_10416_1
      
      Received malformed message are discarded.
   
Note: The incident should also be logged if logging is configured and the corresponding network binding supports it.

.. sw_req:: Failures during deserialization of response messages
   :id: SWS_CM_EXT_10444
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False 

   In case of failures during deserialization of response messages, the *ara::com* implementation shall make the *Future* returned by the *Set* or *Get* method of the respective *Field* class (see [:need:`STK_CM_00112`] and [:need:`STK_CM_00113`]) ready according to [:need:`STK_CM_10440`].
    
   .. verify:: Failures during deserialization of response messages are reported via the respective ara::core::future
      :id: VC_SWS_CM_EXT_10444
      
      Failures during deserialization of response messages are reported via the respective ara::core::Future according to [:need:`STK_CM_10440`]. The adaptive application can gather the error code
      by calling ara::core::Future::GetResult()/ara::core::Future::get(). 

.. sw_req:: SWS_CM_EXT_99003_1
   :id: SWS_CM_EXT_99003_1
   :status: verified
   :satisfied_by: SC_COM_GEN_SERVICE_IF, SC_COM_GEN_MAPPING, SC_COM_SERVICE_DEPLOYMENT, SC_COM_SIPGW_CONFIG_READER, SC_COM_SIPGW_GATEWAY, BP_DEP_ARA_SOMEIP
   :safety_level: QM
   :securityrelevant: False
   
   The version of :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>` shall be evaluated by the Service Discovery in terms of backwards-compatibility based on the used network binding for service connection.
   
   .. verify:: Service discovery works for newer and backwards-compatible service interface on the used network binding.
      :id: VC_SWS_CM_EXT_99003_1
      
      - In case of the SOME/IP network binding

        - In any of the following cases, application can find service

          - Major versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are the same, minor versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are the same and versionDrivenFindBehavior is exactOrAnyMinorVersion
          - Major versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are the same, minor version of the SomeipRequiredServiceInstance is ANY and versionDrivenFindBehavior is exactOrAnyMinorVersion
          - Major versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are the same, minor version of the SomeipRequiredServiceInstance is smaller than or equal to minor version of the SomeipProvidedSeviceInstance and versionDrivenFindBehavior is minimumMinorVersion

        - In any of the following cases, application can not find service

          - Major versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are different
          - Major versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are the same, minor versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are different and versionDrivenFindBehavior is exactOrAnyMinorVersion
          - Major versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are the same, minor version of the SomeipRequiredServiceInstance is bigger than minor version of the SomeipProvidedSeviceInstance and versionDrivenFindBehavior is minimumMinorVersion

      Here, **major version of the SomeipProvidedSeviceInstance** indicates the majorVersion defined in the SomeipServiceInterfaceDeployment referenced by the offered ProvidedSomeipServiceInstance, 
      **minor version of the SomeipProvidedSeviceInstance** indicates the minorVersion defined in the SomeipServiceInterfaceDeployment referenced by the offered ProvidedSomeipServiceInstance, 
      **major version of the SomeipRequiredServiceInstance** indicates the majorVersion defined in the SomeipServiceInterfaceDeployment referenced by the searched RequiredSomeipServiceInstance and 
      **minor version of the SomeipRequiredServiceInstance** indicates the requiredMinorVersion defined in the searched RequiredSomeipServiceInstance.
