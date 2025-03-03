#####################################
COM Specification for the IPC-Binding
#####################################


.. sw_req:: FIFO semantics for IPC bindings
   :id: SWS_CM_EXT_00097
   :status: rejected
   :reject_reason: Delegated to PIPC, as the FIFO semantics of events for IPC bindings is realized there.
   :satisfied_by: BP_DEP_PIPC
   :safety_level: ASIL-B
   :tags: DELEGATED
   
   The Communication Management shall provide buffering with FIFO semantics between sender and receiver of events for IPC bindings.

   .. note:: Only usage of FIFO buffers is checked, the guarantee that FIFO semantics are followed under all circumstances is not verified.


.. sw_req:: Mapping PIPC Subscription States to ARA Subscription States
   :id: SWS_CM_EXT_00301
   :status: accepted
   :satisfied_by: SC_COM_BINDING_PIPC
   :relates_to: 
   :safety_level: QM
   :securityrelevant: False
   
   The Subscription States from the PIPC namespace shall be mapped to their according ARA Subscription States.

   .. verify:: PIPC's Subscription States are mapped properly.
      :id: VC_SWS_CM_EXT_00301

      The following mappings are done:

      - pipc::pub_sub::SubscriberPublicState::kSubscribed -> ara::com::SubscriptionState::kSubscribed
      - pipc::pub_sub::SubscriberPublicState::kNotSubscribed -> ara::com::SubscriptionState::kNotSubscribed
      - pipc::pub_sub::SubscriberPublicState::kSubscriptionPending -> ara::com::SubscriptionState::kSubscriptionPending


.. sw_req:: Mapping PIPC ReturnCode to ComErrc enumeration
   :id: SWS_CM_EXT_00302
   :status: new/changed
   :satisfied_by: SC_COM_BINDING_PIPC
   :relates_to: 
   :safety_level: QM
   :securityrelevant: False
   
   The `ReturnCode` from the PIPC namespace shall be mapped to `ComErrc` values.

   .. verify:: PIPC's Return Codes are mapped properly.
      :id: VC_SWS_CM_EXT_00302

      The following mappings are done:

      - pipc::ReturnCode::kOk -> ara::com::ComErrc::kOk
      - pipc::ReturnCode::kMaxSamplesReached -> ara::com::ComErrc::kSampleAllocationFailure
      - pipc::ReturnCode::kServiceNotOffered -> ara::com::ComErrc::kServiceNotOffered
      - all other return codes -> ara::com::ComErrc::kCommunicationStackError


.. sw_req:: Mapping PIPC replies to a Method call's Future
   :id: SWS_CM_EXT_00200
   :status: verified
   :satisfied_by: SC_COM_BINDING_PIPC
   :safety_level: ASIL-B
   :securityrelevant: False
   
   For replies to a PIPC RPC request, the following conditions shall be checked:

    - The payload is valid, meaning either a value of 'true' is passed for void output or the sample pointer is valid for non-void output
    - In case E2E is used, the payload check succeeds
    - In case serialization is used, the deserialization succeeds

   Only if all checks succeed, the request's promise shall be set to the (deserialized) payload of the received reply.
   If any check fails, the request's promise shall be set to an error.
   
   .. verify:: The request's promise is set to a value or an error as described.
      :id: VC_SWS_CM_EXT_00200
      
      A reply is received and its promise is set to a value if all checks succeed or to an error otherwise.

.. sw_req:: Connection thread pool for the process
   :id: SWS_CM_EXT_00211
   :status: verified
   :satisfied_by: SC_COM_SD, SC_COM_CONFIG_CLIENT_FLATCFG, SC_COM_PIPC
   :safety_level: ASIL-B
   :securityrelevant: False
   
   Each process shall contain a connection thread pool containing static allocated threads used to communicate with other processes.
   The size of the thread pool is configurable for each process.
   In case the size of the thread pool is 0, no static threads will be allocated. In this case, the connection threads will be created dynamically when connecting to other processes.

   .. verify:: Thread pool of the process is configurable
      :id: VC_SWS_CM_EXT_00211
      
      Configure the size of the threadpool for a process and check:
      - in case the size configured is bigger than 0, the respective number of threads should pe preallocated
      - in case the size configured is 0, the threads are created dynamically

.. sw_req:: Reaching the limit of the connection threads
   :id: SWS_CM_EXT_00219
   :status: verified
   :satisfied_by: SC_COM_SD, SC_COM_PIPC
   :safety_level: ASIL-B
   :securityrelevant: False

   In case a process which tries to initiate a connection violates the limit of connection threads of itself or of the connection partner, it shall terminate with a critical error.

   .. verify:: Process that violates connection threads limit die with a critical errror
      :id: VC_SWS_CM_EXT_00219

      Try to initiate a connection in this 2 scenarios:
      - from a process that has reached the limit of connection threads to a process with available connection threads
      - from a process with available connection threads to a process that has reached the limit of connection threads
      In both cases, the process initiating the connection shall terminate with a critical error.


Implicit IPC binding
--------------------

.. sw_req:: For a Service Interface Configuration the ID Mapping for Service Components shall be stable
   :id: SWS_CM_EXT_00201
   :status: verified
   :satisfied_by: SC_COM_GEN_MAPPING
   :safety_level: QM
   :securityrelevant: False
   
   As long as the configuration of a Service Interface is stable (no additional Service Components are added, removed or the shortname changed), the ID Mapping for Service Components shall not change.
   
   .. verify:: The regeneration of the mapping does not change the mapping of the IDs to the Service Interface Components.
      :id: VC_SWS_CM_EXT_00201
      
      - Create a Service Interface Configuration without any deployment information with at least three Service Components of each Type: Event, Method and Field.
      - Generate the ID Mapping for the Service Interface Configuration and check the mapped IDs.
      - Regenerate the ID Mapping for the Service Interface Configuration and check the mapped IDs. 
      - Change the Service Interface Configuration by either adding a new Service Component of each Type or change the shortName.
      - Generate the ID Mapping for the Service Interface Configuration and check the mapped IDs. 

.. sw_req:: Resolution of ara::com::InstanceIdentifier of type Implicit IPC Deployment
   :id: SWS_CM_EXT_00204
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_SD
   :securityrelevant: False
   
   The ara::com::InstanceIdentifier with a DeploymentType::IMPLICIT shall be resolved to a Service Instance of type DeploymentType::IMPLICIT.
   The Service ID shall be generated according to :need:`SWS_CM_EXT_00207`.
   The Instance ID shall be handled according to :need:`SWS_CM_EXT_00208`. The Instance ID shall be the criteria to query for the Service Instance of DeploymentType::IMPLICIT.
   An ara::com::InstanceIdentifier's Instance ID shall be resolved to exactly one Service Instance, otherwise an ara::core::ErrorCode::kNetworkBindingFailure shall be returned according to :need:`SWS_CM_EXT_00220`.

   .. verify:: Verify that an ara::com::InstanceIdentifier is resolved to exactly one Service Instance.
      :id: VC_SWS_CM_EXT_00204
      
      Verify that an ara::com::InstanceIdentifier is resolved to exactly one Service Instance.

.. sw_req:: Backward compatible handling of the ara::com::InstanceIdentifier resolution for Implicit IPC Deployment
   :id: SWS_CM_EXT_00204_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_SD
   :securityrelevant: False

   The resolution of the backward compatible ara::com::InstanceIdentifier shall query for the ara::com::InstanceIdentifier's Instance ID (see :need:`SWS_CM_EXT_00208`) and shall take over the Service ID from the deployment configuration (see :need:`SWS_CM_EXT_00207`).
   If an ara::com::InstanceIdentifier resolves to a set of Service Instances and not all Service Instances have the same Service ID, an ara::core::ErrorCode::kInstanceIDCouldNotBeResolved shall be returned according to :need:`SWS_CM_EXT_00220`.

   .. verify:: Verify that the Service IDs which are found are equal.
      :id: VC_SWS_CM_EXT_00204_1
      
      Check that the Service IDs of the found Service Instances are equal.


.. sw_req:: Service ID for Implicit Deployment
   :id: SWS_CM_EXT_00207
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_MAPPING
   :securityrelevant: False
   
   The Service ID shall be defined during the generation of the service implementation based on the Namespace of the Service Interface and the Service Interface name. The Service ID shall be unique for each supported Deployment Type for one :ref:`Machine<ARMetaClass_Machine>`.

   .. verify:: Verify that the Service ID is generated as part of the application design.
      :id: VC_SWS_CM_EXT_00207
      
      Check that the Service ID is generated if the configuration only contains a Service Interface.

.. sw_req:: Instance ID for Implicit Deployment
   :id: SWS_CM_EXT_00208
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERVICE_IF
   :securityrelevant: False
   
   The Instance ID shall be defined by the given ara::com::InstanceIdentifier of DeploymentType::IMPLICIT provided by:
   - the User on construction of the Skeleton. The Skeleton's composition of Instance ID and Service ID (see :need:`SWS_CM_EXT_00207`) shall be unique for one :ref:`Machine<ARMetaClass_Machine>`.
   - the User on invocation of Proxy FindService. 

   .. verify:: Verify that the Instance ID is used correctly when provided by the user.
      :id: VC_SWS_CM_EXT_00208
      
      Check that the Instance ID is used when creating a Skeleton or invoking Proxy FindService.

.. sw_req:: Event ID for Implicit Deployment
   :id: SWS_CM_EXT_00209
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_MAPPING
   :securityrelevant: False
   
   The Event ID shall be defined during the generation of the service implementation. The Event ID shall be unique for one Service Interface.

   .. verify:: Verify that the Event ID is created correctly when provided by the user.
      :id: VC_SWS_CM_EXT_00209
      
      Check that the Event ID is created implicitly when creating an InstanceIdentifier.

.. sw_req:: Method ID for Implicit Deployment
   :id: SWS_CM_EXT_00210
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_MAPPING
   :securityrelevant: False
   
   The Method ID shall be defined during the generation of the service implementation. The Method ID shall be unique for one Service Interface.

   .. verify:: Verify that the Method ID is created correctly when provided by the user.
      :id: VC_SWS_CM_EXT_00210
      
      Check that the Method ID is created implicitly when creating an InstanceIdentifier.   


Explicit IPC binding
--------------------

.. sw_req:: Resolution of ara::com::InstanceIdentifier of type Explicit IPC Deployment
   :id: SWS_CM_EXT_00203
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_SD
   :securityrelevant: False
   
   The ara::com::InstanceIdentifier's Service ID and Instance ID (see :need:`SWS_CM_EXT_00401`) shall be resolved to a set of Service Instances of type DeploymentType::IPC (refer to :need:`SWS_CM_EXT_00400`) if an USER-DEFINED-SERVICE-INTERFACE-DEPLOYMENT schema element is configured.
   The resolution shall query for the ara::com::InstanceIdentifier's Service ID (see :need:`SWS_CM_EXT_00205`) and the Instance IDs (see :need:`SWS_CM_EXT_00206`).
   If no Service Instance is found, an ara::core::ErrorCode::kInstanceIDCouldNotBeResolved shall be returned according to :need:`SWS_CM_EXT_00220`.

   .. verify:: Verify that a FindService call resolves all configured user defined service deployment elements as specified.
      :id: VC_SWS_CM_EXT_00203
      
      Verify that a FindService call resolves all configured user defined service deployment elements.
      Verify that a FindService call finds all required Service Instances if those are actively offered on the system.

.. sw_req:: Backward compatible handling of the ara::com::InstanceIdentifier resolution for Explicit IPC Deployment
   :id: SWS_CM_EXT_00203_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_SD
   :securityrelevant: False

   The resolution of the backward compatible ara::com::InstanceIdentifier shall query for the ara::com::InstanceIdentifier's Instance ID (see :need:`SWS_CM_EXT_00206`) and shall take over the Service ID from the deployment configuration (see :need:`SWS_CM_EXT_00205`).
   If an ara::com::InstanceIdentifier resolves to a set of Service Instances and not all Service Instances have the same Service ID, an ara::core::ErrorCode::kInstanceIDCouldNotBeResolved shall be returned according to :need:`SWS_CM_EXT_00220`.

   .. verify:: Verify that the Service ID is extracted from the UserDefinedServiceInterfaceDeployment element.
      :id: VC_SWS_CM_EXT_00203_1
      
      Check that the Service ID is extracted from the UserDefinedServiceInterfaceDeployment element correctly and an error is returned in case of different Service IDs in the query result.

.. sw_req:: Service ID for Explicit Deployment
   :id: SWS_CM_EXT_00205
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_CONFIG_CLIENT_FLATCFG
   :securityrelevant: False
   
   The Service ID shall be extracted from the Deployment configuration provided by the User.
   The configuration element is the USER-DEFINED-SERVICE-INTERFACE-DEPLOYMENT schema element in the Manifest.
   The USER-DEFINED-SERVICE-INTERFACE-DEPLOYMENT schema element shall be extended with a Special Data Group element which contains the Service ID.

   .. verify:: Verify that the Service ID is extracted from the UserDefinedServiceInterfaceDeployment element.
      :id: VC_SWS_CM_EXT_00205
      
      Check that the Service ID is extracted from the specified element correctly.

.. sw_req:: Instance ID for Explicit Deployment
   :id: SWS_CM_EXT_00206
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_CONFIG_CLIENT_FLATCFG
   :securityrelevant: False
   
   The Instance ID shall be extracted from the Deployment configuration provided by the User.
   The configuration element shall have two XOR sources:
    - In case of a provided Service Instance: It shall be the PROVIDED-USER-DEFINED-SERVICE-INSTANCE schema element in the Manifest.
      The schema element shall be extended with a Special Data Group element which contains the Instance ID.
    - In case of a required Service Instance: It shall be the REQUIRED-USER-DEFINED-SERVICE-INSTANCE schema element in the Manifest.
      The schema element shall be extended with a Special Data Group element which contains the Instance ID.

   .. verify:: Verify that the Instance ID is extracted from the RequiredUserDefinedServiceInstance element.
      :id: VC_SWS_CM_EXT_00206
      
      Check that the Instance ID is extracted from the RequiredUserDefinedServiceInstance and ProvidedUserDefinedServiceInstance correctly, based on the Namespace of the Service Interface and the Service Interface name (Service Interface manifest element ref).

.. sw_req:: Event ID for Explicit Deployment
   :id: SWS_CM_EXT_00217
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_CONFIG_CLIENT_FLATCFG
   :securityrelevant: False
   
   The Event ID shall be defined during the generation of the service implementation. The Event ID shall be unique for one Service Interface.

   .. verify:: Verify that the Event ID is created correctly when provided by the user.
      :id: VC_SWS_CM_EXT_00217
      
      Check that the Event ID is extracted from the configuration correctly.

.. sw_req:: Method ID for Explicit Deployment
   :id: SWS_CM_EXT_00218
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_CONFIG_CLIENT_FLATCFG
   :securityrelevant: False
   
   The Method ID shall be defined during the generation of the service implementation. The Method ID shall be unique for one Service Interface.

   .. verify:: Verify that the Method ID is created correctly when provided by the user.
      :id: VC_SWS_CM_EXT_00218
      
      Check that the Method ID is extracted from the configuration correctly.


Service Discovery
-----------------

.. sw_req:: Service Discovery for IPC bindings
   :id: SWS_CM_EXT_00111
   :status: verified
   :satisfied_by: SC_COM_SD
   :safety_level: ASIL-B
   :securityrelevant: False

   For Service Instances with deployment type set to DeploymentType::IMPLICIT or DeploymentType::IPC the IPC Service Discovery Mechanism shall be used.

   .. verify:: Check that the correct Service Discovery Protocol is used based on the deployment type.
      :id: VC_SWS_CM_EXT_00111

      Check that Service Discovery Callbacks from Proxies and Skeletons with deployment typeset to *implicit* or *ipc* are handled by the IPC Service Discovery Mechanism.
      IPC Service Discover works without starting the SOME/IP Gateway.

.. sw_req:: Offering a ServiceInterface which does not contain any events, methods, or fields
   :id: SWS_CM_EXT_00112
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_SD
   :securityrelevant: False
   
   If a ServiceInterface does not contain any events, methods or fields it still shall be offered.

   .. verify:: ServiceInterface that does not contain any events, methods or fields is handled correctly.
      :id: VC_SWS_CM_EXT_00112

     Check that a ServiceInterface that does not contain any events, methods or fields is handled correctly.

API Reference
-------------

.. sw_req:: Ipc skeleton initialization
   :id: SWS_CM_EXT_00501
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_CONFIG_CLIENT_FLATCFG
   :safety_level: ASIL-B
   :securityrelevant: False

   The Communication Management shall call ClientFlatConfig::getIpcProvidedInstance() during Skeleton construction in case of DeploymentType::IPC. The configuration returned by ClientFlatConfig::getIpcProvidedInstance() shall be used to initialize the instance and all components within. If ClientFlatConfig::getIpcProvidedInstance() returns nullptr, then the skeleton constructor shall throw an exception as mentioned in [SWS_CORE_00003].

   .. verify:: Ipc configuration is used.
      :id: VC_SWS_CM_EXT_00501

      Verify that Ipc configuration is used in case of DeploymentType::IPC.

.. sw_req:: Implicit skeleton initialization
   :id: SWS_CM_EXT_00502
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_CONFIG_CLIENT_FLATCFG
   :safety_level: ASIL-B
   :securityrelevant: False

   The Communication Management shall use the static generated ServiceInterface configuration during Skeleton construction in case of DeploymentType::IMPLICIT.

   .. verify:: Static generated configuration is used.
      :id: VC_SWS_CM_EXT_00502

      Verify that static generated configuration is used in case of DeploymentType::IMPLICIT.

.. sw_req:: Ipc proxy initialization
   :id: SWS_CM_EXT_00504
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_CONFIG_CLIENT_FLATCFG
   :safety_level: ASIL-B
   :securityrelevant: False

   The Communication Management shall call ClientFlatConfig::getIpcRequiredInstance() during Proxy construction in case of DeploymentType::IPC. The configuration returned by ClientFlatConfig::getIpcRequiredInstance() shall be used to initialize the instance and all components within. If ClientFlatConfig::getIpcRequiredInstance() returns nullptr, then the proxy constructor shall throw an exception as mentioned in [SWS_CORE_00003].

   .. verify:: Ipc configuration is used.
      :id: VC_SWS_CM_EXT_00504

      Verify that Ipc configuration is used in case of DeploymentType::IPC.

.. sw_req:: Implicit proxy initialization
   :id: SWS_CM_EXT_00505
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_CONFIG_CLIENT_FLATCFG
   :safety_level: ASIL-B
   :securityrelevant: False

   The Communication Management shall use the static generated ServiceInterface configuration during Proxy construction in case of DeploymentType::IMPLICIT.

   .. verify:: Static generated configuration is used.
      :id: VC_SWS_CM_EXT_00505

      Verify that static generated configuration is used in case of DeploymentType::IMPLICIT.

.. sw_req:: FindService behavior for IPC Deployment
   :id: SWS_CM_EXT_00202
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_SD
   :securityrelevant: False
   
   The synchronous FindService method shall resolve the argument ara::com::InstanceIdentifier to a set of required Service Instances.
   The FindService method shall resolve the ara::com::InstanceIdentifier depending on the configured deployment types of the service interface, see :need:`SWS_CM_EXT_00203` and :need:`SWS_CM_EXT_00204`.
   For each resolved Service Instance, the FindService method shall query the registry of available Service Instances.
   The query shall include the Service ID and the Instance ID of the resolved Service Instance (see :need:`SWS_CM_EXT_00405`).
   If the query successfully returns within the FindService method, the method shall return a ServiceHandleContainer containing a HandleType for each active Service Instance on the :ref:`Machine<ARMetaClass_Machine>` which matches the query.
   If a Service Instance is configured to be required, but can not be found active on the :ref:`Machine<ARMetaClass_Machine>` during the FindService call, then no HandleType shall be returned (this is no error).
   In case of any failure, the method shall return an ara::core::ErrorCode with the failure reason according to :need:`SWS_CM_EXT_00220`.

   .. verify:: Verify that a FindService call resolves all configured user defined service deployment elements as specified.
      :id: VC_SWS_CM_EXT_00202
      
      Verify that a FindService call resolves all configured user defined service deployment elements.
      Verify that a FindService call finds all required Service Instances if those are actively offered on the Machine.
      Verify that the failure handing returns the error codes according to :need:`SWS_CM_EXT_00220`.

.. sw_req:: OfferService behavior for IPC Deployment
   :id: SWS_CM_EXT_00216
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_SD
   :securityrelevant: False
   
   The OfferService method shall offer the Skeleton's configured Service Instance (see :need:`SWS_CM_EXT_00501`, :need:`SWS_CM_EXT_00502`) for the :ref:`Machine<ARMetaClass_Machine>`. The method shall trigger an OfferService message for the provided Service Instance.
   The message shall include the Service ID and the Instance ID of the provided Service Instance and the Service Interface Component IDs (see :need:`SWS_CM_EXT_00212`, :need:`SWS_CM_EXT_00213`, :need:`SWS_CM_EXT_00214`, :need:`SWS_CM_EXT_00215`).
   The OfferService method shall indicate by returning an ara::core::Result of type void, that all Service Instances are offered.
   In case of any failure, the method shall return an ara::core::ErrorCode with the failure reason according to :need:`SWS_CM_EXT_00221`.

   .. verify:: Verify that a OfferService call offers the configured provided Service Instance for the Machine.
      :id: VC_SWS_CM_EXT_00216
      
      Verify that a OfferService call offers the configured Service Instance for the Machine.
      Verify that the errors reported by the API are returned for the correct situations.

.. sw_req:: Response message result.
   :id: SWS_CM_EXT_10308_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_BINDING_PIPC, SC_COM_GEN_SERVICE_IF
   :securityrelevant: False
   
   The result of the response message *ara::core::Future* shall contain either a valid value or an *ara::core::ErrorCode*. The *ara::core::ErrorCode* shall match one of the possible :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s referenced by the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` in the role `ClientServerOperation.possibleApError`_ or in role `ClientServerOperation.possibleApErrorSet`_.\ `ApApplicationErrorSet.apApplicationError`_ of the service method.
   
   .. verify:: Verify response message result
      :id: VC_SWS_CM_EXT_10308_1

      Ensure that the response message *ara::core::Future* contains one of the following results:

      - a valid value or
      - an *ara::core::ErrorCode*
      
      In case of containing an *ara::core::ErrorCode*, check this error matches one of the possible :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s of the service method.

.. sw_req:: Handling invalid messages
   :id: SWS_CM_EXT_10430_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_BINDING_PIPC, SC_COM_GEN_SERVICE_IF
   :securityrelevant: False
   
   If the application error is not referenced as in [:need:`SWS_CM_EXT_10308_1`] the error response message shall be discarded and the incident shall be logged.
   The *Future* returned by the function operator() of the method class shall comply to [:need:`STK_CM_10440`].
   
   .. verify:: Verify discarding an invalid message
      :id: VC_SWS_CM_EXT_10430_1

      Verify that the message is discarded if the application error is not referenced as in [:need:`SWS_CM_EXT_10308_1`].

      If the message is discarded, the following is checked:
      - The incident shall be logged.
      - The *Future* returned by the function operator() of the method class shall comply to [:need:`STK_CM_10440`].

Methods
^^^^^^^

.. sw_req:: Identifying the right IPC method
   :id: SWS_CM_EXT_00214
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_MAPPING, SC_COM_CONFIG_CLIENT_FLATCFG, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   A method shall be identifiable by using the Service ID and the Method ID.
   A unique combination of a Service ID and Method ID shall always identify the same method.
   
   .. verify:: Verify the uniqueness of an IPC method.
      :id: VC_SWS_CM_EXT_00214
      
      Check that an unique combination of a Service Id and Method ID always identifies the same method.

.. sw_req:: Identifying the right IPC getter/setter method
   :id: SWS_CM_EXT_00215
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_MAPPING, SC_COM_CONFIG_CLIENT_FLATCFG, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   A getter/setter method shall be identifiable by using the Service ID and the Method ID.
   A unique combination of a Service ID and Method ID shall always identify the same getter/setter method.
   
   .. verify:: Verify the uniqueness of an IPC getter/setter method.
      :id: VC_SWS_CM_EXT_00215
      
      Check that an unique combination of a Service Id and Method ID always identifies the same getter/setter method.

Events
^^^^^^

.. sw_req:: Identifying the right IPC event
   :id: SWS_CM_EXT_00212
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_MAPPING, SC_COM_CONFIG_CLIENT_FLATCFG, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   An event shall be identifiable by using the Service ID and the Event ID.
   A unique combination of a Service ID and Event ID shall always identify the same event.
   
   .. verify:: Verify the uniqueness of an IPC event.
      :id: VC_SWS_CM_EXT_00212
      
      Check that an unique combination of a Service Id and Event ID always identifies the same event.

.. sw_req:: Identifying the right IPC notifier event
   :id: SWS_CM_EXT_00213
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_MAPPING, SC_COM_CONFIG_CLIENT_FLATCFG, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   A notifier event shall be identifiable by using the Service ID and the Event ID.
   A unique combination of a Service ID and Event ID shall always identify the same notifier event.
   
   .. verify:: Verify the uniqueness of an IPC notifier event.
      :id: VC_SWS_CM_EXT_00213
      
      Check that an unique combination of a Service Id and Event ID always identifies the same notifier event.

.. sw_req:: Slow Event Receivers can not interfere other Event Subscribers or the Event Provider
   :id: SWS_CM_EXT_10608
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   A subscriber of an event which does not restitute sent samples shall not interfere or block other Subscribers or the provider of the same event.

   .. note:: The test which verifies this requirement can be found in PIPC repository (*Subscribe_Send_Receive* in BT *pub_sub_loan_maxSampleCount*) 
   
   .. verify:: Verify that sendEvent can not be blocked by a process which does not restitutes the sent samples.
      :id: VC_SWS_CM_EXT_10608
      
      Verify that a provider or an event can not be blocked by a process which does not restitute the sent samples. Also other processes which are subscribed to the same event are not be blocked and receive each sent event.
