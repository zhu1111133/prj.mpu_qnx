Communication API
=================

In the following chapter the functional API specification shall be described.


.. _fscapi_3a_OfferService:

Offer service
-------------

For the service offering C++ API reference, see chapter :ref:`Offer service<capis_3a_OfferService>`.

.. stake_req:: Uniqueness of offered service on local machine
   :id: STK_CM_00102
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Upon a call to *OfferService()* the Communication Management shall check the offered service for uniqueness on the local machine using information available to the service discovery. If the implementation detects a duplication (i.e., a service with the same *serviceInstanceId*, *serviceInterfaceId* and *majorVersion* on the same VLAN (e.g.according to [constr_1723] of `DOC_TPS_2d_ManifestSpecification`_\ ) is already registered, the requested service offering shall not start, and the function shall return positively after error is logged.
   
   (`RS_CM_00200`_, `RS_CM_00101`_, `RS_CM_00108`_)
   
   .. verify:: Check uniqueness before offering the service.
      :id: VC_STK_CM_00102
      
      The uniqueness of the service shall be checked on the local machine using information available to the service discovery.
      If the service is not unique, don't start it and log an error.
   
**Note: System/vehicle-wide Uniqueness of offered service** (see [RS_CM_00108]); System/vehicle-wide uniqueness should be targeted in a best-effort way, i.e., if knowledge about a a remotely offered service is available, this knowledge shall be used in the uniqueness check.

.. stake_req:: Protocol where a service is offered
   :id: STK_CM_00103
   :status: accepted
   :satisfied_by: SWS_CM_ARA_EXT_00103
   :safety_level: QM
   :securityrelevant: False
   
   When a new service is offered by the application, the Communication Management shall check over which protocols this service shall be offered. This information is configured in the class of :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>` referencing the offered :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterfaceDeployment.serviceInterface`_. According of the type of the :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>` the Communication Management shall trigger the service offering over respective protocol. If the class is :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` then the Some/IP network binding shall handle the *OfferService* call as described in [:need:`STK_CM_00203`]. If the class is :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`, then the DDS network binding shall handle the *OfferService* call as described in [:need:`STK_CM_11001`]. If the class is :ref:`UserDefinedServiceInterfaceDeployment<ARMetaClass_UserDefinedServiceInterfaceDeployment>`, the Communication Management implementer is responsible for implementing the *OfferService* method in an appropriate way.
   
   (`RS_CM_00101`_)

   .. note:: DDS(STK_CM_11001) and UserDefinedServiceInterfaceDeployment are not implemented yet.

   .. verify:: A service is offered and redirected to the configured deployment.
      :id: VC_STK_CM_00103
      
      A service is offered depending on its deployment information.
      A call to the OfferService() API is redirected to the correct generated binding.
   
.. stake_req:: StopOfferService
   :id: STK_CM_00104
   :status: accepted
   :satisfied_by: SWS_CM_ARA_EXT_00104
   :safety_level: QM
   :securityrelevant: False
   
   When a service calls *StopOfferService*, the Communication Management shall check over which network binding the offered service shall be stopped. This information is configured in the class of :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>` referencing the offered :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterfaceDeployment.serviceInterface`_. If the class is :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` then the Some/IP network binding shall handle the mapping of the *StopOfferService* method as described in [:need:`STK_CM_00204`]. If the class is :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`, then the DDS network binding shall handle the mapping of the *StopOfferService* as described in [:need:`STK_CM_11005`]. If the class is :ref:`UserDefinedServiceInterfaceDeployment<ARMetaClass_UserDefinedServiceInterfaceDeployment>`, the Communication Management implementer is responsible for implementing the *StopOfferService* method in an appropriate way.
   
   (`RS_CM_00101`_)

   .. note:: DDS(STK_CM_11005) and UserDefinedServiceInterfaceDeployment are not implemented yet.
   
   .. verify::  Create different deployments and see if these are correctly offered stopped.
      :id: VC_STK_CM_00104
      
      Create different deployments and see if these are correctly offered stopped.
   

.. _fscapi_3a_ServiceSkeletonCreation:

Service skeleton creation
-------------------------

For the service skeleton creation C++ API reference, see chapter :ref:`Service skeleton creation<capis_3a_SkeletonCreation>`.

.. stake_req:: InstanceIdentifier check during the creation of service skeleton
   :id: STK_CM_10410
   :status: accepted
   :satisfied_by: SWS_CM_EXT_10410
   :safety_level: QM
   :securityrelevant: False
   
   The Communication Management shall check the value of the *InstanceIdentifier* argument: the identifier shall be unique. If the same *InstanceIdentifier* is used for the creation of more than one skeleton instance of the same service shall be handled as violation according to [SWS_CORE_00003].
   
   (`RS_CM_00101`_)
   
   .. verify:: Offering two service instances with identical InstanceIdentifier shall report an error.
      :id: VC_STK_CM_10410
      
      Offering two service instances with identical InstanceIdentifier shall report an error.
   
.. stake_req:: InstanceSpecifier check during the creation of service skeleton
   :id: STK_CM_10450
   :status: accepted
   :satisfied_by: SWS_CM_EXT_10450
   :safety_level: QM
   :securityrelevant: False
   
   The Communication Management shall check the value of the *InstanceSpecifier* argument: the specifier shall be unique, using the same instance specifier for the creation of more than one skeleton instance of the same service shall be handled as violation according to [SWS_CORE_00003].
   
   (`RS_CM_00101`_, `RS_AP_00137`_)
   
   .. verify:: Offering two service instances with identical InstanceSpecifier shall report an error.
      :id: VC_STK_CM_10450
      
      Offering two service instances with identical InstanceSpecifier shall report an error.
   
.. stake_req:: InstanceIdentifierContainer check during the creation of service skeleton
   :id: STK_CM_10451
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   The Communication Management shall check the value of the *InstanceIdentifierContainer* argument:
   
   - the container size shall be bigger than zero
   - the identifiers of the container shall be unique
   - the identifiers of the container shall correspond to the same instance specifier.

   If there are failing checks, and the same InstanceIdentifier is used for the creation of more than one skeleton instance of the same service shall be handled as violation according to [SWS_CORE_00003].
   
   (`RS_CM_00101`_)
   
   .. verify:: Illegal conditions of the InstanceIdentifierContainer shall report an error.
      :id: VC_STK_CM_10451
      
      If one of the conditions described in the requirement is not met, an error shall be reported.
   

.. _fscapi_3a_ProcessingOfServiceMethods:

Processing of service methods
-----------------------------

For the processing of service methods C++ API reference, see chapter :ref:`Processing of service methods<capis_3a_ProcessingOfServiceMethods>`.

.. stake_req:: Service method processing modes
   :id: STK_CM_10411
   :status: verified
   :satisfied_by: SWS_CM_EXT_10411
   :safety_level: QM
   :securityrelevant: False
   
   The following service method processing modes shall be supported:
   
   - **Polling**: Instead of calling a provided service method, the Communication Management software collects incoming service method invocations. The processing of each invocation is explicitly triggered by the implementation providing the service method using the mechanism defined in [:need:`STK_CM_00199`].
   - **Event-driven, concurrent**: The Communication Management software activates the invoked service method when the invocation arrives. Consumer concurrent calls are allowed and will be processed concurrently on provider side by using different threads. 
     
     This is the default mode.
   - **Event-driven, sequential**: The Communication Management software activates the invoked service method when the invocation arrives. Consumer concurrent calls are allowed, but will not be processed concurrently on provider side, by instead executing them one after the other to avoid the need of synchronization mechanisms in the implementation providing the service method.

   (`RS_CM_00211`_)
   
   .. verify:: Method is able to be processed in all described 3 modes.
      :id: VC_STK_CM_10411
      
      Method is able to be processed in all 3 described modes.
   

.. _fscapi_3a_RegisteringGetHandlersForFields:

Registering get handlers for fields
-----------------------------------

For the registering get handlers for fields C++ API reference, see chapter :ref:`Registering get handlers for fields<capis_3a_RegisteringGetHandlersForFields>`.

.. stake_req:: Invoking GetHandlers
   :id: STK_CM_10412
   :status: verified
   :satisfied_by: SWS_CM_EXT_10412_1
   :safety_level: QM
   :securityrelevant: False
   
   The registered *GetHandler* shall be called by the implementation whenever the Communication Management receives a *Get*.
   
   (`RS_CM_00218`_)
   
   .. verify:: The GetHandler is used upon registration.
      :id: VC_STK_CM_10412
      
      On the Skeleton side, a given GetHandler is registered for a Field.
      On the Proxy side, the Get method of a field is called and invokes the respective Get handler on the Skeleton side.   


.. _fscapi_3a_RegisteringSetHandlersForFields:

Registering set handlers for fields
-----------------------------------

For the registering set handlers for fields C++ API reference, see chapter :ref:`Registering set handlers for fields<capis_3a_RegisteringSetHandlersForFields>`.

.. stake_req:: Invoking SetHandlers
   :id: STK_CM_10413
   :status: verified
   :satisfied_by: SWS_CM_EXT_10413_1
   :safety_level: QM
   :securityrelevant: False
   
   The registered *SetHandler* shall be called by the implementation whenever the Communication Management receives a *Set*.
   
   (`RS_CM_00218`_)
   
   .. verify:: The SetHandler is used upon registration.
      :id: VC_STK_CM_10413
      
      On the Skeleton side, a given SetHandler is registered for a Field.
      On the Proxy side, the Set method of a field is called and invokes the respective Set handler on the Skeleton side.
   
Note: Upon a call to the *SetHandler*, the Service Provider has to validate the received *field* value (it can accept, modify or reject it). After that, it sets the new value in the future object (see [:need:`STK_CM_00116`]). If the *SetHandler* needs to access the current *field* value to validate the new *field* value, the skeleton implementation has to provide a replica of the underlying *field* value that is accessible from application level.

.. stake_req:: Notify the Field value after a call to the SetHandler function
   :id: STK_CM_10415
   :status: verified
   :satisfied_by: SWS_CM_EXT_10415_1
   :safety_level: QM
   :securityrelevant: False
   
   The Communication Management implementation shall take the effective *field* value returned by the *SetHandler* function, and send it back to the requester as return value of the *set* function (see [:need:`STK_CM_00113`]), and to all the other subscribed entities via notification (see [:need:`STK_CM_00119`]).
   
   (`RS_CM_00218`_)

   ..note:: In the current implementation the effective *field* value returned by the *SetHandler* function will be sent via notification to all subscribed entities, including the requester.
   
   .. verify:: The SetHandler returns the set value and subscribers receive an event with the new sample.
      :id: VC_STK_CM_10415
      
      Two apps are subscribed to one service. One app calls the SetHandler and receives the actual set value as return value of the handler.
      All apps receive a notify event with the updated sample.
   
.. stake_req:: Ensuring the existence of valid Field values
   :id: STK_CM_00128
   :status: verified
   :satisfied_by: SWS_CM_EXT_00128_1
   :safety_level: QM
   :securityrelevant: False
   
   To ensure the existence of a valid field values upon a call to the *Subscribe()* method (see [:need:`STK_CM_00141`]) or to the *Get()* method (see [:need:`STK_CM_00112`]) the ara::com implementation shall do the following: If a service containing a *Field* is offered via a call to *OfferService()* (see [:need:`STK_CM_00101`]), if *Update()* has not been called yet and one or more of the following applies:
   
   - *hasNotifier* = *true*
   - *hasGetter* = *true* and a *GetHandler* (see [:need:`STK_CM_00114`]) has not yet been registered.

   Then the error code *ComErrc::kFieldValueIsNotValid* shall be returned in the result type of OfferService(). The error shall be logged.
   
   (`RS_CM_00218`_)
   
   .. verify:: Field values are checked and error handling done as described in the requirement.
      :id: VC_STK_CM_00128
      
      Field values are checked and error handling done as described in the requirement.
   
.. stake_req:: Ensuring the existence of SetHandler
   :id: STK_CM_00129
   :status: verified
   :satisfied_by: SWS_CM_EXT_00129_1
   :safety_level: QM
   :securityrelevant: False
   
   Upon a call to *OfferService()* in a skeleton implementation for a given service, the following error check shall be made: if for at least one contained *Field* having *hasSetter* = *true* no *SetHandler* (see [:need:`STK_CM_00116`]) has been registered yet, the error code *ComErrc::kSetHandlerNotSet* shall be returned in the result type of OfferService(). The error shall be logged.
   
   (`RS_CM_00218`_)
   
   .. verify:: The SetHandlers of all fields within a skeleton are checked upon offering the service.
      :id: VC_STK_CM_00129
      
      Instantiate a Skeleton which contains a Field with *hasSetter* = *true* and do not register a SetHandler.
      Offer the service and verify that an error is returned.   


.. _fscapi_3a_FindService:

Find service
------------

For the find service C++ API reference, see chapter :ref:`Find service<capis_3a_FindService>`.

.. stake_req:: Find service handler invocation
   :id: STK_CM_00124
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_00124
   :securityrelevant: False
   
   After calling the *StartFindService* method, the *FindServiceHandler* shall be called by the Communication Management software to receive the found services. By the first call, the *FindServiceHandler* shall receive the initially known matches, if there are any. In following, the *FindServiceHandler* shall be called every time the availability of any of the services matching the given instance criteria changes.
   
   (`RS_CM_00102`_)
   
   .. verify:: The FindServiceHandler gets called as described in the specification.
      :id: VC_STK_CM_00124
      
      The FindServiceHandler gets called as described in the specification.
   
.. stake_req:: Calling stop find service for already stopped finds
   :id: STK_CM_10382
   :status: verified
   :satisfied_by: SWS_CM_EXT_10382
   :safety_level: QM
   :securityrelevant: False
   
   Calls to the *StopFindService* method using a *FindServiceHandle* obtained from a *StartFindService* that already has been stopped shall be silently ignored.
   
   (`RS_CM_00102`_)
   
   .. verify:: A call to StopFindService for already stopped finds is ignored.
      :id: VC_STK_CM_10382
      
      Verify the following situation is true:
      1.) Server offers a Service
      2.) Client calls StartFindService which call the FindServiceHandler
      3.) Client calls StopFindService
      4.) Client calls StopFindService again but nothing happens
   

Receive events
--------------

For the event data access C++ API reference, see chapter `Receive event`_.

.. stake_req:: FIFO semantics
   :id: STK_CM_00709
   :status: accepted
   :satisfied_by: SWS_CM_EXT_00097, SWS_CM_EXT_00098
   :safety_level: QM
   :securityrelevant: False
   
   The Communication Management shall provide buffering with FIFO semantics between sender and receiver of events.
   
   (`RS_CM_00203`_)

   .. note:: Only usage of FIFO buffers is checked, the guarantee that FIFO semantics are followed under all circumstances is not verified.
   
.. stake_req:: No implicit context switches
   :id: STK_CM_00710
   :status: in clarification
   :satisfied_by: SC_COM_PIPC
   :safety_level: QM
   :securityrelevant: False
   
   Reception of a new event shall not lead to an implicit context switch in the receiver process when polling behavior is employed (i.e. No ReceiveHandler has been set via *SetReceiveHandler()*\ )
   
   (`RS_CM_00203`_)
   
   .. verify:: When not using event reception with trigger, sending an event shall have no impact on receiver process schedule.
      :id: VC_STK_CM_00710
      
      When not using event reception with trigger, sending an event shall have no impact on receiver process schedule.
   

Receive event by polling
^^^^^^^^^^^^^^^^^^^^^^^^

For the polling access no additional APIs on top of `Receive event`_ are needed.


.. _fscapi_3a_ReceiveEventByGettingTriggered:

Receive event by getting triggered
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

For the receive event by getting triggered C++ API reference, see chapter :ref:`Receive event by getting triggered<capis_3a_ReceiveEventByGettingTriggered>`.

.. stake_req:: Event Receive Handler call serialization
   :id: STK_CM_00182
   :status: verified
   :satisfied_by: SWS_CM_EXT_00182_1
   :safety_level: QM
   :securityrelevant: False
   
   The Communication Management shall serialize calls to the registered *EventReceiveHandler* function as it is not guaranteed that the callback function is re-entrant.
   
   (`RS_CM_00203`_)
   
   .. verify:: Upon receiving multiple events, the EventReceiveHandler shall only be called again after its previous execution has finished.
      :id: VC_STK_CM_00182
      
      Upon receiving multiple events, the EventReceiveHandler shall only be called again after its previous execution has finished. Covered by code review.
   
.. stake_req:: STK_CM_00711
   :id: STK_CM_00711
   :status: verified
   :satisfied_by: SWS_CM_EXT_00711_1
   :safety_level: QM
   :securityrelevant: False
   
   After the Communication Management has called the registered *EventReceiveHandler* function for a specific *Event* class instance, the next call to *GetNewSamples* on the same instance shall provide at least one data sample as long as *GetFreeSampleCount* is not already returning 0 at the point in time of the call.
   
   (`RS_CM_00203`_)
   
   .. verify:: If a EventReceiveHandler is invoked, there shall be at least one sample available.
      :id: VC_STK_CM_00711
      
      If a EventReceiveHandler is invoked, there shall be at least one sample available.
   

.. _fscapi_3a_CallAServiceMethod:

Call a service method
---------------------

For the call a service method C++ API reference, see chapter :ref:`Call a service method<capis_3a_CallAServiceMethod>`.

.. stake_req:: Initiate a method call
   :id: STK_CM_10414
   :satisfied_by: SWS_CM_EXT_10414_1
   :status: verified
   :safety_level: QM 
   :securityrelevant: False
   
   At the point of time when the caller calls the method (see [:need:`STK_CM_00196`]), the Communication Management software does not know yet if the result shall be returned with synchronous or asynchronous behavior. Therefore the Communication Management software shall instantiate the *ara::core::Future* object to be returned to the caller, but shall not perform actions which lead to uncontrolled context switches from the caller point of view, e.g. an asynchronous event-style mechanism for a wait-on-event.
   
   (`RS_CM_00212`_, `RS_CM_00213`_, `RS_AP_00138`_)
   
   .. verify:: ara::core::Future is instantiated on method call.
      :id: VC_STK_CM_10414
      
      On method call, an instantiated ara::core::Future object is directly returned to the caller. From the caller point of view, no actions which lead 
      to uncontrolled context switches are performed.
   
.. stake_req:: Context of return checked errors
   :id: STK_CM_10371
   :status: verified
   :satisfied_by: SWS_CM_EXT_10371_1
   :safety_level: QM
   :securityrelevant: False
   
   If during processing of a method call one of the checked errors (see `chap_3a_ErrorTypes`_\ ) occurs, the corresponding *ara::core::ErrorCode* shall be returned in the context of the *ara::core::Future::GetResult()*/*ara::core::Future::get()* call.
   
   (`RS_CM_00211`_, `RS_CM_00212`_, `RS_CM_00213`_, `RS_CM_00214`_)
   
   .. verify:: Errors during method call processing are returned via respective ara::core::Future.
      :id: VC_STK_CM_10371
      
      If one of the checked error types occurs during method call processing, the respective error is notified via ara::core::Future::GetResult()/ara::core::Future::get()
      to the method caller.
   
.. stake_req:: No checked errors for Fire and Forget method calls
   :id: STK_CM_90436
   :satisfied_by: STK_CM_90435
   :status: rejected
   :reject_reason: :need:`STK_CM_90435` defines the API of the Fire & Forget method call operator. Since this operator is defined with a void return type, it is ensured that a *Fire and Forget method* call does not return checked errors.
   :safety_level: QM
   :securityrelevant: False
   
   There shall be no checked errors returned for *Fire and Forget method* calls.
   
   (`RS_CM_00225`_)
   

Update notification events for fields
-------------------------------------

.. stake_req:: Provision of an update notification event for a Field
   :id: STK_CM_00120
   :status: accepted
   :satisfied_by: SWS_CM_EXT_00120
   :safety_level: QM
   :securityrelevant: False
   
   If `Field.hasNotifier`_ is true, update notification events for the *Field* shall be provided as of the following requirements:
   
   - [:need:`STK_CM_00141`] Method to subscribe to a service event. This subscribe leads immediately to a service event that contains the initial field value send from provider side to the consumer.
   - [:need:`STK_CM_00151`] Method to unsubscribe from a service event.
   - [:need:`STK_CM_00316`] Method to query the subscription state.
   - [:need:`STK_CM_00701`] Method to receive a service event using polling.
   - [:need:`STK_CM_00181`] Method to enable service event trigger.
   - [:need:`STK_CM_00182`] Event Receive Handler call serialization.
   - [:need:`STK_CM_00183`] Method to disable service event trigger.
   - [:need:`STK_CM_00333`] Method to set a subscription state change handler.
   - [:need:`STK_CM_00334`] Method to unset a subscription state change handler.

   Except that the corresponding methods reside in the *Field* class instead of the *Event* class.
   
   (`RS_CM_00218`_)
   
   .. verify:: If a Field has a notifier, it supports the methods and behavior as described in the spec.
      :id: VC_STK_CM_00120
      
      A Field configured with notifier supports the above described methods are callable and lead to the same behavior as if an event was used.
   

.. _fscapi_3a_InstanceSpecifierTranslation:

Instance Specifier Translation
------------------------------

For the instance specifier translation C++ API reference, see chapter :ref:`Instance Specifier Translation<capis_3a_InstanceSpecifierTranslation>`.

.. stake_req:: InstanceSpecifier translation to InstanceIdentifiers
   :id: STK_CM_10452
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_10452_1
   :securityrelevant: False
   
   The Communication Management shall translate an *InstanceSpecifier* to *InstanceIdentifier*\ s. Based on the match there shall be zero, 1 or multiple *InstanceIdentifier*\ s .
   
   (`RS_CM_00200`_, `RS_AP_00137`_)
   
   .. verify:: After the translation there should be 0, 1 or multiple InstanceIdentifiers
      :id: VC_STK_CM_10452
      
      After the translation there should be 0, 1 or multiple InstanceIdentifiers
   

Invalid Value
-------------

.. stake_req:: Implementation of SwDataDefProps.invalidValue
   :id: STK_CM_10453
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   For AUTOSAR data types which have an `SwDataDefProps.invalidValue`_ specified, header file shall also contain the following definition in the same namespace as type declaration:
   
   
   .. code-block:: 
      
      constexpr static <SourceDataType> kInvalidValue<DataType> = <InvalidValue>;
      
   where
   
   - *<DataType>* is the short name of the data type
   - *<SourceDataType>* is data type, implicitly convertible to *<DataType>*; 
     
     In simplest case *<DataType>* itself.
   - *<InvalidValue>* is the value defined as `SwDataDefProps.invalidValue`_ for the data type

   (`RS_CM_00001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10453
      
      <Verification criteria text>
   
**Note:** `SwDataDefProps.invalidValue`_\ s are only applicable to :ref:`CppImplementationDataType<ARMetaClass_CppImplementationDataType>` of `Identifiable.category`_ ``TYPE_REFERENCE``  and ``STRING`` .
