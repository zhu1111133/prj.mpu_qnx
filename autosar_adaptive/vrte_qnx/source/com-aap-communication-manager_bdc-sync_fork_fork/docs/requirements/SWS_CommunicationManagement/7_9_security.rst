Security
========

SOME/IP network binding
"""""""""""""""""""""""

.. sw_req:: SecOC secure channel for events and triggers using reliable transport
   :id: SWS_CM_EXT_90109
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_SIPGW_CONFIG_READER, SC_COM_SIPGW_GATEWAY
   :securityrelevant: False
   
   A SecOC secure channel shall be created and used if:
   
   - A :ref:`SecOcSecureComProps<ARMetaClass_SecOcSecureComProps>` instance is referenced in the role `ServiceInstanceToMachineMapping.secureComPropsForTcp`_ by a :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` and an *event* or *trigger* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is selected for transmission over the secured channel by the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` and this *event* or *trigger* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is configured for transmission over \`\`tcp'' by `SomeipEventDeployment.transportProtocol`_ in the associated :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.

   

   .. note:: SecOC secure channel for events is supported, triggers are not supported.
   
   .. verify:: Events and triggers are transmitted correctly over secured channel using tcp
      :id: VC_SWS_CM_EXT_90109
      
      Events and triggers are transmitted over secured channel correctly via secureComPropsForTcp.
   
.. sw_req:: SecOC secure channel for events and triggers using unreliable transport
   :id: SWS_CM_EXT_90116
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_SIPGW_CONFIG_READER, SC_COM_SIPGW_GATEWAY
   :securityrelevant: False
   
   A SecOC secure channel shall be created and used if:
   
   - A :ref:`SecOcSecureComProps<ARMetaClass_SecOcSecureComProps>` instance is referenced in the role `ServiceInstanceToMachineMapping.secureComPropsForUdp`_ by a :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` and an *event* or *trigger* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is selected for transmission over the secured channel by the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` and this *event* or *trigger* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is configured for transmission over \`\`udp'' by `SomeipEventDeployment.transportProtocol`_ in the associated :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.

   

   .. note:: SecOC secure channel for events is supported, triggers are not supported.
   
   .. verify:: Events and triggers are transmitted correctly over secured channel using udp
      :id: VC_SWS_CM_EXT_90116
      
      Events and triggers are transmitted over secured channel correctly via secureComPropsForUdp.

.. sw_req:: SecOC verification results
   :id: SWS_CM_EXT_11278_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_ARA_COM, SC_COM_SIPGW_GATEWAY
   :securityrelevant: False
   
   Communication Management shall make each verification result (\ ``VerificationStatusResult``\ ) accessible via the `VerificationStatus`_ service.
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_EXT_11278_1
      
      Check that VerificationStatusResult is accessible on each SecOC event received by the gateway.
   
.. sw_req:: SecOc override the verification result
   :id: SWS_CM_EXT_11279_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_ARA_COM, SC_COM_SIPGW_GATEWAY
   :securityrelevant: False
   
   Communication Management shall allow the configuration of *SecOC* behavior via the `VerificationStatusConfigurationByDataId.VerifyStatusOverride`_ or `VerificationStatusConfigurationByFreshnessId.VerifyStatusOverride`_ methods. The overwrite options are defined by ``OverrideStatus``. The configuration is available per `VerificationStatusConfigurationByDataId.VerifyStatusOverride.dataID`_ in the case of `VerificationStatusConfigurationByDataId`_ service or per `VerificationStatusConfigurationByFreshnessId.VerifyStatusOverride.freshnessID`_ in the case of `VerificationStatusConfigurationByFreshnessId`_ service.
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_EXT_11279_1
      
      Check that VerifyStatusOverride configurations are applied on each SecOC event received by the gateway.
   

Signal based network binding
""""""""""""""""""""""""""""

.. sw_req:: SWS_CM_EXT_11346_1
   :id: SWS_CM_EXT_11346_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_SIPGW_CONFIG_READER, SC_COM_SIPGW_GATEWAY
   :securityrelevant: False
   
   If the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` is used in a signal-service-translation (the attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ equals `SerializationTechnologyEnum.signalBased`_\ ), CM shall check if the :ref:`PduTriggering<ARMetaClass_PduTriggering>` of this :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` is referenced by a :ref:`SecuredIPdu<ARMetaClass_SecuredIPdu>` and use the :ref:`SecureCommunicationAuthenticationProps<ARMetaClass_SecureCommunicationAuthenticationProps>`, :ref:`SecureCommunicationFreshnessProps<ARMetaClass_SecureCommunicationFreshnessProps>` and :ref:`SecureCommunicationProps<ARMetaClass_SecureCommunicationProps>` of the :ref:`SecuredIPdu<ARMetaClass_SecuredIPdu>` as configuration of SecOc.
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_EXT_11346_1
      
      Configure an S2S Event with SecOC and check that communication is working between two applications on different machines. 
      If the SecOC MAC is wrong on the receiving side, the event should be dropped.
      

Configuration of Access Control
""""""""""""""""""""""""""""""""

.. sw_req:: IAM Module Instantiation
   :id: SWS_CM_EXT_10492
   :status: rejected
   :reject_reason: Delegated to SEC, because SEC is responsible for IAM instantiation (reference can be found by SWS_CM_10492 in SEC specification).
   :tags: DELEGATED
   :safety_level: QM
   :securityrelevant: False
   
   If no :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>` is defined on the Machine, 
   :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>` shall be instantiated, initialized and reach a valid state. 
   
   .. note:: Requirement is set to verified in SEC specification.

.. sw_req:: Local Access Control Activation
   :id: SWS_CM_EXT_10493
   :status: rejected
   :reject_reason: Delegated to SEC, because SEC is responsible for access control activation (reference can be found by SWS_CM_10493 in SEC specification).
   :tags: DELEGATED
   :safety_level: QM
   :securityrelevant: False
   
   Assuming :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>` is defined on the Machine (according to [:need:`SWS_CM_EXT_10492`])
   :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`.\ :ref:`localComAccessControlEnabled<IamModuleInstantiation.localComAccessControlEnabled>` 
   shall be defined and configured according to the customers preferences.

   .. note:: Requirement is set to verified in SEC specification.

.. sw_req:: Conditions to enable local IAM  
   :id: SWS_CM_EXT_10603
   :status: rejected
   :reject_reason: This conditions are just additional information, no functional requirement which can be implemented or verified. 
   :safety_level: QM
   :securityrelevant: False
   :tags: INFO   

   Local IAM is considered as switched on (enabled) if

   - :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>` is defined on the Machine and
   - :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`.\ `IamModuleInstantiation.localComAccessControlEnabled`_ is not defined or is set to true.

   Otherwise local IAM is considered switched off (disabled). 
     
.. sw_req:: IAM access control 
   :id: SWS_CM_EXT_10604
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_IAM
   :securityrelevant: False
   
   If IAM is switched on (according to [:need:`SWS_CM_EXT_10603`]) CM shall perform access control.
   Otherwise CM shall perform no access control.

   .. verify:: Correct access control 
      :id: VC_SWS_CM_EXT_10604
      
      Try to construct a Skeleton twice, once with switched on IAM and once with switched off IAM. Access control is performed only for the first construction. 
      Try to perform a (Start)FindService twice, once with switched on IAM and once with switched off IAM. Access control is performed only for the first try.

.. sw_req:: IsGrantedRequiredComponent method
   :id: SWS_CM_EXT_10605
   :status: rejected
   :reject_reason: Delegated to Sec (reference can be found by SWS_CM_10605 in SEC specification)
   :tags: DELEGATED
   :safety_level: QM
   :securityrelevant: False

   A method shall be provided to verify the grants for a component. The following method specification shall be used:

   .. _tab_parameters_SWS_CM_EXT_10605:

   +-------------------+----------------------------------------------------------------------------+
   | **Name**          | IsGrantedRequiredComponent                                                 |
   +-------------------+----------------------------------------------------------------------------+
   | **NameSpace**     | ara::iam                                                                   |
   +-------------------+----------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to verify grants for a component.     |
   +-------------------+----------------------------------------------------------------------------+
   | **Noexcept**      | false                                                                      |
   +-------------------+----------------------------------------------------------------------------+
   | **Parameter**     | **uid**                                                                    |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The unique identifier of the subject.                  |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint64_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **serviceId**                                                              |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The identifier of the service.                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint16_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **instanceId**                                                             |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The identifier of the instance.                        |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint32_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **componentId**                                                            |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The identifier of the component.                       |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint16_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   +-------------------+-------------------+--------------------------------------------------------+
   | **Return Type**   | true if the subject has grants to access the component                     |
   |                   +----------------------------------------------------------------------------+
   |                   | false otherwise.                                                           |
   +-------------------+----------------------------------------------------------------------------+

   .. note:: Requirement is set to verified in SEC specification.
  
.. sw_req:: Restrictions on executing methods
   :id: SWS_CM_EXT_90001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_IAM, SC_COM_SD
   :securityrelevant: False
   
   The invocation of a method by an application shall be executed depending on whether the calling process has appropriate grants for the method execution (see [:need:`SWS_CM_EXT_10605`]).
   The calling process (subject) and the method (object) shall be explicitly identifiably (the method shall be identified according to [:need:`SWS_CM_EXT_00214`]). 

   From a temporal perspective the enforcement of intent shall take place when a user calls one of the following methods:

   - the function call operator (\ *operator()*\ ) of the respective *Method* class (see [:need:`STK_CM_00196`])
   - the *Set()* method of the respective *Field* class (see [:need:`STK_CM_00113`])
   - the *Get()* method of the respective *Field* class (see [:need:`STK_CM_00112`])  
   
   The grants shall be enforced before a value is accessed or a continuation is executed.

   If appropriate grants are present the execution shall be executed. 
   If they are not present then the error code *ComErrc::kGrantEnforcementError* shall be returned in the *Future* of the 
   respective methods (operator(), Set(), Get()), the method on the executer side shall not be executed and the error shall be logged.
   If no grant exists, no state change shall take place. 
   
   .. verify:: Verify restrictions on executing methods
      :id: VC_SWS_CM_EXT_90001
      
      Ensure that two methods (objects) are defined and that the calling process (subject) has grants to access one object and no grants to access the other. 
      For the first object, for which grants are included, the execution is proceeded. 
      For the second object, for which no grants are granted, the following behavior is checked:

      - the error code *ComErrc::kGrantEnforcementError* is returned in the *Future* of the respective methods (operator(), Set(), Get())
      - the method on the executer side is not executed
      - the error is logged
      - no state changes happened

   
.. sw_req:: Restrictions on receiving events
   :id: SWS_CM_EXT_90003
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_IAM, SC_COM_SD
   :securityrelevant: False
   
   Subscribing to event notifications shall be enabled depending on whether the calling process has appropriate grants for the event subscription (see [:need:`SWS_CM_EXT_10605`]).
   The calling process (subject) and the event (object) shall be explicitly identifiably (the event shall be identified according to [:need:`SWS_CM_EXT_00212`]).

   From a temporal perspective the enforcement of the intent shall take place when the user calls the following method:
   
   - the *Subscribe()* method of the respective *Event* class (see [:need:`STK_CM_00141`])

   The grants shall be enforced before a value is accessed or a continuation is executed.
   
   If appropriate grants are present the execution shall be executed. 
   Otherwise the subscription to the event shall be dropped silently.
   
   .. verify:: Verify restrictions on receiving methods
      :id: VC_SWS_CM_EXT_90003
      
      Ensure that two methods (objects) are defined and that the calling process (subject) has grants to access one object and no grants to access the other. 
      For the first object, for which grants are included, the execution is proceeded. 
      For the second object, for which no grants are granted, the following behavior is checked:

      - the subscription is dropped silently

.. sw_req:: IsGrantedOfferService method
   :id: SWS_CM_EXT_10606
   :status: rejected
   :reject_reason: Delegated to Sec (reference can be found by SWS_CM_10606 in SEC specification)
   :tags: DELEGATED
   :safety_level: QM
   :securityrelevant: False
   
   A method shall be provided to verify the grants for a service instance offer. The following method specification shall be used:

   .. _tab_parameters_SWS_CM_EXT_10606:

   +-------------------+----------------------------------------------------------------------------+
   | **Name**          | IsGrantedOfferService                                                      |
   +-------------------+----------------------------------------------------------------------------+
   | **NameSpace**     | ara::iam                                                                   |
   +-------------------+----------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to verify grants for the offer of a   |
   |                   | service instance.                                                          |
   +-------------------+----------------------------------------------------------------------------+
   | **Noexcept**      | false                                                                      |
   +-------------------+----------------------------------------------------------------------------+
   | **Parameter**     | **uid**                                                                    |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The unique identifier of the subject.                  |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint64_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **serviceId**                                                              |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The identifier of the service.                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint16_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **instanceId**                                                             |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The identifier of the instance.                        |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint32_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   +-------------------+-------------------+--------------------------------------------------------+
   | **Return Type**   | true if the subject has grants to offer the service instance               |
   |                   +----------------------------------------------------------------------------+
   |                   | false otherwise.                                                           |
   +-------------------+----------------------------------------------------------------------------+

   .. note:: Requirement is set to verified in SEC specification.


.. sw_req:: Restrictions on offering services with default constructor
   :id: SWS_CM_EXT_90005_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_SD, SC_COM_GEN_SERVICE_IF
   :securityrelevant: False
   
   Offering a service instance shall be enabled depending on whether the calling process has appropriate grants for the offering (see [:need:`SWS_CM_EXT_10606`]).
   The calling process (subject) and the service instance (object) shall be explicitly identifiably (the service shall be identified according to [:need:`SWS_CM_EXT_00205`]). 
   From a temporal perspective the enforcement of the intent shall take place after the invocation of the following method:
   
   - the default constructor of the respective *ServiceSkeleton* class (see [:need:`STK_CM_00130`])

   If appropriate grants are present the execution shall be executed. 
   Otherwise the default constructor shall throw and the error shall be logged.
   
   .. verify:: Verify restrictions on offering services
      :id: VC_SWS_CM_EXT_90005_1
      
      Ensure that two service instances (objects) are defined and that the calling process (subject) has grants to access one object and no grants to access the other. 
      For the first object, for which grants are included, the execution is proceeded. 
      For the second object, for which no grants are granted, the following behavior is checked:

      - the default constructor throws 
      - the error is logged

.. sw_req:: Restrictions on offering services with named constructor
   :id: SWS_CM_EXT_90005_2
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   Offering a service instance shall be enabled depending on whether the calling process has appropriate grants for the offering (see [:need:`SWS_CM_EXT_10606`]).
   The calling process (subject) and the service instance (object) shall be explicitly identifiably (the service shall be identified according to [:need:`SWS_CM_EXT_00205`]). 
   From a temporal perspective the enforcement of the intent shall take place after the invocation of the following method:
   
   - the named constructor of the respective *ServiceSkeleton* class (see [:need:`STK_CM_00130`])

   If appropriate grants are present the execution shall be executed. 
   Otherwise the error code *ComErrc::kGrantEnforcementError* shall be returned in the Result of the named constructor function 
   Create() for the *ServiceSkeleton* class and the error shall be logged.
   
   .. verify:: Verify restrictions on offering services
      :id: VC_SWS_CM_EXT_90005_2
      
      Ensure that two service instances (objects) are defined and that the calling process (subject) has grants to access one object and no grants to access the other. 
      For the first object, for which grants are included, the execution is proceeded. 
      For the second object, for which no grants are granted, the following behavior is checked:

      - the error code *ComErrc::kGrantEnforcementError* is returned in the Result of the named constructor function Create() for the *ServiceSkeleton* class
      - the error is logged

.. sw_req:: IsGrantedFindService method
   :id: SWS_CM_EXT_10607
   :status: rejected
   :reject_reason: Delegated to Sec (reference can be found by SWS_CM_10607 in SEC specification)
   :tags: DELEGATED
   :safety_level: QM
   :securityrelevant: False
   
   A method shall be provided to verify the grants for the usage of a service instance. The following method specification shall be used:

   .. _tab_parameters_SWS_CM_EXT_10607:

   +-------------------+----------------------------------------------------------------------------+
   | **Name**          | IsGrantedFindService                                                       |
   +-------------------+----------------------------------------------------------------------------+
   | **NameSpace**     | ara::iam                                                                   |
   +-------------------+----------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to verify grants for the usage of a   |
   |                   | service instance.                                                          |
   +-------------------+----------------------------------------------------------------------------+
   | **Noexcept**      | false                                                                      |
   +-------------------+----------------------------------------------------------------------------+
   | **Parameter**     | **uid**                                                                    |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The unique identifier of the subject.                  |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint64_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **serviceId**                                                              |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The identifier of the service.                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint16_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **instanceId**                                                             |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The identifier of the instance.                        |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint32_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   +-------------------+-------------------+--------------------------------------------------------+
   | **Return Type**   | true if the subject has grants for the usage of the service instance       |
   |                   +----------------------------------------------------------------------------+
   |                   | false otherwise.                                                           |
   +-------------------+----------------------------------------------------------------------------+

   .. note:: Requirement is set to verified in SEC specification.


.. sw_req:: Restrictions on using services with default constructor
   :id: SWS_CM_EXT_90006_1
   :status: verified
   :satisfied_by: SC_COM_SD, SC_COM_GEN_SERVICE_IF
   :safety_level: QM
   :securityrelevant: False
   
   Using a service instance shall be enabled depending on whether the calling process has appropriate grants for the usage (see [:need:`SWS_CM_EXT_10607`]).
   The calling process (subject) and the service instance (object) shall be explicitly identifiably (the service shall be identified according to [:need:`SWS_CM_EXT_00205`]). 
   From a temporal perspective the enforcement of the intent shall take place after the invocation of the following method:
   
   - the default constructor of the respective *ServiceProxy* class (see [:need:`STK_CM_00131`])

   If appropriate grants are present the execution shall be executed. 
   Otherwise the default constructor shall throw and the error shall be logged.
   
   .. verify:: Verify restrictions on using services
      :id: VC_SWS_CM_EXT_90006_1
      
      Ensure that two service instances (objects) are defined and that the calling process (subject) has grants to access one object and no grants to access the other. 
      For the first object, for which grants are included, the execution is proceeded. 
      For the second object, for which no grants are granted, the following behavior is checked:

      - the default constructor throws
      - the error is logged

.. sw_req:: Restrictions on using services with named constructor
   :id: SWS_CM_EXT_90006_2
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   Using a service instance shall be enabled depending on whether the calling process has appropriate grants for the usage (see [:need:`SWS_CM_EXT_10607`]).
   The calling process (subject) and the service instance (object) shall be explicitly identifiably (the service shall be identified according to [:need:`SWS_CM_EXT_00205`]). 
   From a temporal perspective the enforcement of the intent shall take place after the invocation of the following method:
   
   - the named constructor of the respective *ServiceProxy* class (see [:need:`STK_CM_00131`])

   If appropriate grants are present the execution shall be executed. 
   Otherwise the error code *ComErrc::kGrantEnforcementError* shall be returned in the Result of the named constructor function Create() 
   for the *ServiceProxy* class and the error shall be logged.

   .. verify:: Verify restrictions on using services
      :id: VC_SWS_CM_EXT_90006_2
      
      Ensure that two service instances (objects) are defined and that the calling process (subject) has grants to access one object and no grants to access the other. 
      For the first object, for which grants are included, the execution is proceeded. 
      For the second object, for which no grants are granted, the following behavior is checked:

      - the error code *ComErrc::kGrantEnforcementError* is returned in the Result of the named constructor function Create() for the *ServiceProxy* class
      - the error is logged

.. sw_req:: IAM-lib initialization 
   :id: SWS_CM_EXT_10600
   :status: verified
   :satisfied_by: SC_COM_IAM, SC_COM_SD
   :safety_level: ASIL-B
   :securityrelevant: False

   IAM-lib initialization shall succeed when local IAM is switched on (refer to [:need:`SWS_CM_EXT_10603`]) for explicit IPC deployment. 
   It shall be ensured that if a customer switches on local IAM users of implicit IPC and SOMEIP are not affected.
   
   .. verify:: Check if IAM-lib initialization succeed
      :id: VC_SWS_CM_EXT_10600
      
      With switched on local IAM for explicit IPC deployment the initialization of IAM-lib succeeds, while implicit IPC and SOMEIP deployments are not affected. 
