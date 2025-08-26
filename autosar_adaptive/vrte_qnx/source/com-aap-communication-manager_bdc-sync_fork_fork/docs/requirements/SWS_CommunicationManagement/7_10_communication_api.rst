#################################
COM Specification for the COM API
#################################

.. sw_req:: Conditions for discarding events
   :id: SWS_CM_EXT_00099
   :status: accepted
   :satisfied_by: SC_COM_ARA_COM, SC_COM_BINDING_PIPC, SC_COM_PIPC
   :safety_level: QM
   :securityrelevant: False
   
   A Proxy Event is considered subscribed if its *Subscribe* method has been called and unsubscribed if its *Subscribe* method has not been called yet or its *Unsubscribe* method has been called. If a Proxy Event is not subscribed, events addressed towards it shall be discarded without further action.

   .. verify:: Events are discarded when not subscribed.
      :id: VC_SWS_CM_EXT_000099

      If a Proxy event is not subscribed as described in the requirement, a received event is discarded.


.. sw_req:: Re-usage of Methods Implementation for Getter & Setter Methods for Fields
   :id: SWS_CM_EXT_00100
   :status: verified
   :satisfied_by: SC_COM_BINDING, SC_COM_ARA_COM
   :safety_level: ASIL-B
   :securityrelevant: False
   
   The Get & Set Methods for Fields shall be realized by re-using the Methods implementation.
   
   .. note:: Re-usage of existing implementations in turn means that all tested & proven functionality of these Method implementations is also applicable to the Fields using them.
   
   .. verify:: Fields re-use Method implementations.
      :id: VC_SWS_CM_EXT_00100
      
      The class binding::FieldSubscriber holds instances adhering to IProxyMethod. Calls to the Field's Get & Set methods are forwarded to these instances.


.. sw_req:: Re-usage of Events Implementation for Notifier Events in Fields
   :id: SWS_CM_EXT_00109
   :status: verified
   :satisfied_by: SC_COM_BINDING, SC_COM_ARA_COM
   :safety_level: ASIL-B
   :securityrelevant: False
   
   The Notifier Event for Fields shall be realized by re-using the Events implementation.
   
   .. note:: Re-usage of existing implementations in turn means that all tested & proven functionality of these Event implementations is also applicable to the Fields using them.
   
   .. verify:: Fields re-use Event implementations.
      :id: VC_SWS_CM_EXT_00109
      
      The class binding::FieldSubscriber holds an instance adhering to IProxyEvent. Calls to the Field's Event-related methods are forwarded to this instance.

Service Discovery
-----------------

.. sw_req:: Subscription State API
   :id: SWS_CM_EXT_00300
   :status: accepted
   :satisfied_by: SC_COM_ARA_COM
   :relates_to: 
   :safety_level: QM
   :securityrelevant: False
   
   The Communication Management shall provide an API *ara::com::SubscriptionState GetSubscriptionState() const;* as mentioned by SWS_CM_EXT_00316.

   .. verify:: The API is available.
      :id: VC_SWS_CM_EXT_00300

      The API exists for Proxy Events.

.. sw_req:: Calling ara::core::Abort if an unrecoverable state is reached
   :id: SWS_CM_EXT_01001
   :status: accepted
   :satisfied_by: SC_COM_ARA_COM
   :safety_level: ASIL-B
   :securityrelevant: False
   
   If an unrecoverable state is reached, called violation in terms of requirement SWS_CORE_00003, ara::core::Abort() shall be called. The call shall be invoked in the context of the User Process, were the unrecoverable state is reached.
   This requirement refers to SWS_CORE_00003.
   
   .. verify:: The thread aborts with the POSIX Signal SIGABRT.
      :id: VC_SWS_CM_EXT_01001
      
      The thread which called the ara::core::Abort() exits with the POSIX Signal SIGABRT.


.. sw_req:: FindService method with an InstanceIdentifier as argument
   :id: SWS_CM_EXT_00220
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERVICE_IF
   :securityrelevant: False
   
   The FindService method shall be a member of the Proxy class.

   +--------------------------------+-------------------------------------------------------------------------------------------+
   | **Service Interface Name**     | Provided by the user                                                                      |
   +--------------------------------+-------------------------------------------------------------------------------------------+
   | **NameSpace**                  | Provided by the user                                                                      |
   +--------------------------------+-------------------------------------------------------------------------------------------+
   | **Method**                     | FindService                                                                               |
   +--------------------------------+-------------------------------------------------------------------------------------------+
   | **Description**                | A synchronous call which returns all handles for service instances                        |
   |                                | it has found based on the InstanceIdentifier, otherwise an ara::core::ErrorCode.          |
   +--------------------------------+-------------------------------------------------------------------------------------------+
   | **Parameter Types**            | **Type**                      | **ara::com::InstanceIdentifier**                          |
   |                                +-------------------------------+-----------------------------------------------------------+
   |                                | **Description**               | The InstanceIdentifier which is the search criteria.      |
   |                                |                               | Based on the Deployment type (see :need:SWS_CM_EXT_00401`)|
   |                                |                               | of the InstanceIdentifier, the method searches for a set  |
   |                                |                               | of service instances.                                     |
   |                                +-------------------------------+-----------------------------------------------------------+
   |                                | **Direction**                 | IN                                                        |
   +--------------------------------+-------------------------------+-----------------------------------------------------------+
   | **Return Types**               | **Type**                      | **ara::core::Result<ServiceHandleContainer<HandleType>>** |
   |                                +-------------------------------+-----------------------------------------------------------+
   |                                | **ara::core::Result Values**  | A ServiceHandleContainer including a HandleType for       |
   |                                |                               | each found service instance, if the                       |
   |                                |                               | find request executed successfully.                       |
   |                                +-------------------------------+-----------------------------------------------------------+
   |                                | **ara::core::Result Errors**  | ara::com::ComErrc::kInstanceIDCouldNotBeResolved:         |  
   |                                |                               | If the InstanceIdentifier could not be resolved           |
   |                                |                               | unambiguously.                                            |
   |                                |                               |                                                           |
   |                                |                               | ara::com::ComErrc::kNetworkBindingFailure:                |
   |                                |                               | If a local failure has been detected by the network       |
   |                                |                               | binding.                                                  |
   +--------------------------------+-------------------------------+-----------------------------------------------------------+

   .. verify:: Verify the IPC FindService API call works as expected using an InstanceIdentifier as argument.
      :id: VC_SWS_CM_EXT_00220
      
      Check the IPC FindService API finds the corresponding Service Instances that match the InstanceIdentifier.


.. sw_req:: OfferService method
   :id: SWS_CM_EXT_00221
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_SERVICE_IF
   :securityrelevant: False

   The OfferService method shall be a member of the Skeleton class.

   +--------------------------------+-------------------------------------------------------------------------------------------+
   | **Service Interface Name**     | Provided by the user                                                                      |
   +--------------------------------+-------------------------------------------------------------------------------------------+
   | **NameSpace**                  | Provided by the user                                                                      |
   +--------------------------------+-------------------------------------------------------------------------------------------+
   | **Method**                     | OfferService                                                                              |
   +--------------------------------+-------------------------------------------------------------------------------------------+
   | **Description**                | This method offers its configured Service Instance. Method is idempotent                  |
   |                                | - could be called repeatedly. In case of any Failure an ara::core::ErrorCode is returned. |
   +--------------------------------+-------------------------------------------------------------------------------------------+
   | **Parameter Types**            |                                                                                           |
   +--------------------------------+-------------------------------+-----------------------------------------------------------+
   | **Return Types**               | **Type**                      | ara::core::Result<void>                                   |
   |                                +-------------------------------+-----------------------------------------------------------+
   |                                | **ara::core::Result Values**  |                                                           |
   |                                +-------------------------------+-----------------------------------------------------------+
   |                                | **ara::core::Result Errors**  | ara::com::ComErrc::kCommunicationStackError:              |    
   |                                |                               | If a local failure has been detected.                     |
   |                                |                               |                                                           |
   |                                |                               | ara::com::ComErrc::kSetHandlerNotSet:                     |
   |                                |                               | If the offered service contains a Field that is           |
   |                                |                               | defined with hasSetter=true, and no SetHandler has        |
   |                                |                               | been registered yet.                                      |
   |                                |                               |                                                           |
   |                                |                               | ara::com::ComErrc::kFieldValueIsNotValid:                 |
   |                                |                               | If the offered service contains a Field, and the          |
   |                                |                               | Field value is not valid, the service shall not be        |
   |                                |                               | offered.                                                  |
   +--------------------------------+-------------------------------+-----------------------------------------------------------+
      
   .. verify:: Verify the IPC OfferService API call applies to its specification.
      :id: VC_SWS_CM_EXT_00221
      
      Check the IPC OfferService API offers the corresponding Service Instances that matches the InstanceIdentifier past to the Skeleton during construction.


API Data Types
--------------

.. sw_req:: Definition of DeploymentType enum
   :id: SWS_CM_EXT_00400
   :status: verified
   :satisfied_by: SC_COM_ARA_COM
   :safety_level: ASIL-B
   :securityrelevant: False

   The Communication Management shall provide a DeploymentType enum in ara::com namespace with the following values:

   .. code-block:: c++

      enum class DeploymentType : uint8_t
      {
         RESERVED = 0,
         IMPLICIT,
         IPC,
         SOME_IP
      };

   .. verify:: DeploymentType enum is provided.
      :id: VC_SWS_CM_EXT_00400

      DeploymentType enum is provided as mentioned in the requirement text.


.. sw_req:: Instance Identifier Format
   :id: SWS_CM_EXT_00401
   :status: verified
   :satisfied_by: SC_COM_ARA_COM
   :safety_level: ASIL-B
   :securityrelevant: False

   The InstanceIdentifier constructor shall take a string with the following format: ara::com::InstanceIdentifier("<deployment type>:<instance id>:<service id>"), where :

   - *<deployment type>* should be one of the following strings: "implicit", "ipc" or "someip". This parameter is optional. If its not mentioned then "implicit" will be used by default. The strings shall be case insensitive. 
   - *<instance id>* must be a valid uint16 number in case of "someip" and "ipc", a valid uint32 number in case of "implicit", or strings "any" or "all" can be used. This is a mandatory parameter.
   - *<service id>* should be a valid uint16 number (it cannot be 0 because its reserved). This is an optional parameter. If its not provided, then any found service will be used. For "implicit" deployments this parameter shall not be used.

   The mapping of the *<deployment type>* strings shall be as following:

   - "implicit" shall be mapped to DeploymentType::IMPLICIT.
   - "ipc" shall be mapped to DeploymentType::IPC.
   - "someip" shall be mapped to DeploymentType::SOME_IP.

   .. note:: In case the format of the string provided to the constructor is corrupted, the behaviour is according to SWS_CM_EXT_00302_1.

   .. verify:: Check that Instance Identifier uses the correct format.
      :id: VC_SWS_CM_EXT_00401

      InstanceIdentifier can be created by providing the input in the corresponding format.
      InstanceIdentifier class contains the corresponding members to the format: deploymentType, instanceId and serviceId.


.. sw_req:: Instance Identifier comparison operators
   :id: SWS_CM_EXT_00402
   :status: verified
   :satisfied_by: SC_COM_ARA_COM
   :safety_level: ASIL-B
   :securityrelevant: False

   The InstanceIdentifier shall satisfy the *EqualityComparable* and *LessThanComparable* requirements according to :need:`SWS_CM_EXT_00302_1`.

   The order of ``operator<`` shall be as follows:

   - First, the *<deployment type>* is compared. DeploymentType::IMPLICIT < DeploymentType::IPC < DeploymentType::SOME_IP.
   - Second, if the *<deployment type>* is the same, the *<service id>* shall be compared. If a InstanceIdentifier is created without a *<service id>*, then default 0 shall be used.
   - Third, if the *<service id>* is the same, the *<instance id>* shall be compared.

   .. verify:: Check that Instance Identifier comparison operators works as expected.
      :id: VC_SWS_CM_EXT_00402

      Compare multiple combinations of InstanceIdentifiers to check that comparison operators works as expected.


.. sw_req:: ClientFlatConfig class
   :id: SWS_CM_EXT_00403
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_CONFIG_CLIENT_FLATCFG
   :safety_level: ASIL-B
   :securityrelevant: False

   The Communication Management shall provide a ClientFlatConfig class, in namespace com::config, which has the responsibility of loading the flatbuffer file, and shall also provide helper functions in order to retrieve the Service Instance configuration. The ClientFlatConfig class shall provide the following definitions:

   .. code-block:: c++

      class ClientFlatConfig
      {
         public:

            static ClientFlatConfig& GetInstance();

            const someip::ProvidedServiceInstance* getSomeipProvidedInstance(const ara::com::InstanceIdentifier& identifier, const char* interfaceName) const;

            const someip::RequiredServiceInstance* getSomeipRequiredInstance(const ara::com::InstanceIdentifier& identifier, const char* interfaceName) const;

            const ipc::ProvidedServiceInstance* getIpcProvidedInstance(const ara::com::InstanceIdentifier& identifier, const char* interfaceName) const;

            const ipc::RequiredServiceInstance* getIpcRequiredInstance(const ara::com::InstanceIdentifier& identifier, const char* interfaceName) const;

            ara::core::Result<ara::com::InstanceIdentifierContainer> ResolveInstanceIDs(ara::core::InstanceSpecifier modelName);
      };

   .. verify:: Communication Management is providing ClientFlatConfig class.
      :id: VC_SWS_CM_EXT_00403

      Verify that Communication Management is provided ClientFlatConfig class as mentioned in the requirement text.

.. sw_req:: ClientFlatConfig functions used to retrieve the Service Interface configuration
   :id: SWS_CM_EXT_00404
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_CONFIG_CLIENT_FLATCFG
   :safety_level: ASIL-B
   :securityrelevant: False

   During calls to *getSomeipProvidedInstance*, *getSomeipRequiredInstance*, *getIpcProvidedInstance* and *getIpcRequiredInstance* the *interfaceName* and *InstanceIdentifier* *serviceId* and *instanceId* shall be used to search and return a configuration.
   If the *serviceId* is set to 0, then any found configuration with the given *interfaceName* and *instanceId* shall be returned. If no configuration is found for the given *interfaceName* and *InstanceIdentifier*, then nullptr shall be returned.

   .. verify:: ClientFlatConfig functions for getting the *Service Interface* configuration behaves as expected.
      :id: VC_SWS_CM_EXT_00404

      Create configuration files to cover the input for all the getter functions.
      Call com::config::ClientFlatConfig API to get the IPC/SOMEIP instances and check if the returned instances configuration are as expected.

.. sw_req:: Composition of a Service Instance
   :id: SWS_CM_EXT_00405
   :status: verified
   :satisfied_by: SC_COM_GEN_MAPPING, SC_COM_CONFIG_CLIENT_FLATCFG
   :safety_level: ASIL-B
   :securityrelevant: False

   A Service Instance shall be composed of the Service ID and Instance ID.
   The Service Instance shall be composed of the Components Events, Methods and Fields IDs.
   The handling of the values differs depending on the deployment type of the Service Instance (see :need:`SWS_CM_EXT_00400`).

   +--------------------------------+--------------------------------------------------------------------------------+
   | **Element**                    | **Deployment dependent Deviation of the Value**                                |
   |                                +--------------------------+--------------------------+--------------------------+
   |                                | **Implicit**             | **IPC**                  | **SOME_IP**              |
   +--------------------------------+--------------------------+--------------------------+--------------------------+
   | **Service ID**                 | :need:`SWS_CM_EXT_00207` | :need:`SWS_CM_EXT_00205` |                          |
   +--------------------------------+--------------------------+--------------------------+--------------------------+
   | **Instance ID**                | :need:`SWS_CM_EXT_00208` | :need:`SWS_CM_EXT_00206` |                          |
   +--------------------------------+--------------------------+--------------------------+--------------------------+
   | **Event IDs**                  | :need:`SWS_CM_EXT_00209` | :need:`SWS_CM_EXT_00217` |                          |
   +--------------------------------+--------------------------+--------------------------+--------------------------+
   | **Method IDs**                 | :need:`SWS_CM_EXT_00210` | :need:`SWS_CM_EXT_00218` |                          |
   +--------------------------------+--------------------------+--------------------------+--------------------------+
   | **Field IDs**                  |                          |                          |                          |
   +--------------------------------+--------------------------+--------------------------+--------------------------+

   
   .. verify:: Verify that the Service Instance is composed correctly according to the Components Requirements
      :id: VC_SWS_CM_EXT_00405

      Verify that the Service Instance is composed with all configured elements.
      Verify that the Values of the Service Instance Components are correct according to the Components Requirements.


Communication API
=================

In the following chapter the functional API specification shall be described.


Offer service
-------------

For the service offering C++ API reference, see chapter :ref:`Offer service<capis_3a_OfferService>`.

.. sw_req:: Protocol where a service is offered
   :id: SWS_CM_ARA_EXT_00103
   :status: accepted
   :satisfied_by: SC_COM_SD
   :safety_level: QM
   :securityrelevant: False
   
   When a new service is offered by the application, the Communication Management shall check over which protocols this service shall be offered. This information is configured in the class of :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>` referencing the offered :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterfaceDeployment.serviceInterface`_. According of the type of the :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>` the Communication Management shall trigger the service offering over respective protocol. If the class is :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` then the Some/IP network binding shall handle the *OfferService* call as described in [:need:`SWS_CM_ARA_EXT_00203`]. If the class is :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`, then the DDS network binding shall handle the *OfferService* call as described in [:need:`STK_CM_11001`]. If the class is :ref:`UserDefinedServiceInterfaceDeployment<ARMetaClass_UserDefinedServiceInterfaceDeployment>`, the Communication Management implementer is responsible for implementing the *OfferService* method in an appropriate way.
   
   

   .. note:: DDS(STK_CM_11001) and UserDefinedServiceInterfaceDeployment are not implemented yet.

   .. verify:: A service is offered and redirected to the configured deployment.
      :id: VC_SWS_CM_ARA_EXT_00103
      
      A service is offered depending on its deployment information.
      A call to the OfferService() API is redirected to the correct generated binding.
   
.. sw_req:: StopOfferService
   :id: SWS_CM_ARA_EXT_00104
   :status: accepted
   :satisfied_by: SC_COM_SD
   :safety_level: QM
   :securityrelevant: False
   
   When a service calls *StopOfferService*, the Communication Management shall check over which network binding the offered service shall be stopped. This information is configured in the class of :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>` referencing the offered :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` in the role `ServiceInterfaceDeployment.serviceInterface`_. If the class is :ref:`SomeipServiceInterfaceDeployment<ARMetaClass_SomeipServiceInterfaceDeployment>` then the Some/IP network binding shall handle the mapping of the *StopOfferService* method as described in [:need:`SWS_CM_ARA_EXT_00204`]. If the class is :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`, then the DDS network binding shall handle the mapping of the *StopOfferService* as described in [:need:`STK_CM_11005`]. If the class is :ref:`UserDefinedServiceInterfaceDeployment<ARMetaClass_UserDefinedServiceInterfaceDeployment>`, the Communication Management implementer is responsible for implementing the *StopOfferService* method in an appropriate way.
   
   

   .. note:: DDS(STK_CM_11005) and UserDefinedServiceInterfaceDeployment are not implemented yet.
   
   .. verify::  Create different deployments and see if these are correctly offered stopped.
      :id: VC_SWS_CM_ARA_EXT_00104
      
      Create different deployments and see if these are correctly offered stopped.
   

Service skeleton creation
-------------------------

For the service skeleton creation C++ API reference, see chapter :ref:`Service skeleton creation<capis_3a_SkeletonCreation>`.

.. sw_req:: InstanceIdentifier check during the creation of service skeleton
   :id: SWS_CM_EXT_10410
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_SD
   :safety_level: ASIL-B
   :securityrelevant: False
   
   The Communication Management shall check the value of the *InstanceIdentifier* argument: the identifier shall be unique. If the same *InstanceIdentifier* is used for the creation of more than one skeleton instance of the same service shall be handled as violation [SWS_CORE_00003].
   In case of violation, the ara::com::Exception with the ErrorCode ComErrc::kNetworkBindingError shall be thrown. 
   
   .. verify:: Offering two service instances with identical InstanceIdentifier shall report an error.
      :id: VC_SWS_CM_EXT_10410
      
      Offering two service instances with identical InstanceIdentifier shall report an error.
   
.. sw_req:: InstanceSpecifier check during the creation of service skeleton
   :id: SWS_CM_EXT_10450
   :status: accepted
   :satisfied_by: SC_COM_ARA_COM
   :safety_level: QM
   :securityrelevant: False
   
   The Communication Management shall check the value of the *InstanceSpecifier* argument: the specifier shall be unique, using the same instance specifier for the creation of more than one skeleton instance of the same service shall be handled as violation according to [SWS_CORE_00003].
   
   .. verify:: Offering two service instances with identical InstanceSpecifier shall report an error.
      :id: VC_SWS_CM_EXT_10450
      
      Offering two service instances with identical InstanceSpecifier shall report an error.
   
.. sw_req:: InstanceIdentifierContainer check during the creation of service skeleton
   :id: SWS_CM_EXT_10451
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   The Communication Management shall check the value of the *InstanceIdentifierContainer* argument:
   
   - the container size shall be bigger than zero
   - the identifiers of the container shall be unique
   - the identifiers of the container shall correspond to the same instance specifier.

   If there are failing checks, and the same InstanceIdentifier is used for the creation of more than one skeleton instance of the same service shall be handled as violation according to [SWS_CORE_00003].
   
   .. verify:: Illegal conditions of the InstanceIdentifierContainer shall report an error.
      :id: VC_SWS_CM_EXT_10451
      
      If one of the conditions described in the requirement is not met, an error shall be reported.
   

Processing of service methods
-----------------------------

For the processing of service methods C++ API reference, see chapter :ref:`Processing of service methods<capis_3a_ProcessingOfServiceMethods>`.

.. sw_req:: Service method processing modes
   :id: SWS_CM_EXT_10411
   :status: verified
   :satisfied_by: SC_COM_ARA_COM
   :safety_level: ASIL-B
   :securityrelevant: False
   
   The following service method processing modes shall be supported:
   
   - **Polling**: Instead of calling a provided service method, the Communication Management software collects incoming service method invocations. The processing of each invocation is explicitly triggered by the implementation providing the service method using the mechanism defined in [:need:`SWS_CM_EXT_00199_1`].
   - **Event-driven, concurrent**: The Communication Management software activates the invoked service method when the invocation arrives. Consumer concurrent calls are allowed and will be processed concurrently on provider side by using different threads. 
     
     This is the default mode.
   - **Event-driven, sequential**: The Communication Management software activates the invoked service method when the invocation arrives. Consumer concurrent calls are allowed, but will not be processed concurrently on provider side, by instead executing them one after the other to avoid the need of synchronization mechanisms in the implementation providing the service method.

   
   
   .. verify:: Method is able to be processed in all described 3 modes.
      :id: VC_SWS_CM_EXT_10411
      
      Method is able to be processed in all 3 described modes.
   

Registering get handlers for fields
-----------------------------------

For the registering get handlers for fields C++ API reference, see chapter :ref:`Registering get handlers for fields<capis_3a_RegisteringGetHandlersForFields>`.

.. sw_req:: Invoking GetHandlers
   :id: SWS_CM_EXT_10412_1
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_BINDING, SC_COM_BINDING_PIPC
   :safety_level: ASIL-B
   :securityrelevant: False
   
   The registered *GetHandler* shall be called by the implementation whenever the Communication Management receives a *Get*.
   
   .. verify:: The GetHandler is used upon registration.
      :id: VC_SWS_CM_EXT_10412_1
      
      On the Skeleton side, a given GetHandler is registered for a Field.
      On the Proxy side, the Get method of a field is called and invokes the respective Get handler on the Skeleton side.   


Registering set handlers for fields
-----------------------------------

For the registering set handlers for fields C++ API reference, see chapter :ref:`Registering set handlers for fields<capis_3a_RegisteringSetHandlersForFields>`.

.. sw_req:: Invoking SetHandlers
   :id: SWS_CM_EXT_10413_1
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_BINDING, SC_COM_BINDING_PIPC
   :safety_level: ASIL-B
   :securityrelevant: False
   
   The registered *SetHandler* shall be called by the implementation whenever the Communication Management receives a *Set*.
   
   .. verify:: The SetHandler is used upon registration.
      :id: VC_SWS_CM_EXT_10413_1
      
      On the Skeleton side, a given SetHandler is registered for a Field.
      On the Proxy side, the Set method of a field is called and invokes the respective Set handler on the Skeleton side.
   
Note: Upon a call to the *SetHandler*, the Service Provider has to validate the received *field* value (it can accept, modify or reject it). After that, it sets the new value in the future object (see [:need:`SWS_CM_EXT_00116_1`]). If the *SetHandler* needs to access the current *field* value to validate the new *field* value, the skeleton implementation has to provide a replica of the underlying *field* value that is accessible from application level.

.. sw_req:: Notify the Field value after a call to the SetHandler function
   :id: SWS_CM_EXT_10415_1
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_BINDING, SC_COM_BINDING_PIPC
   :safety_level: ASIL-B
   :securityrelevant: False
   
   The Communication Management implementation shall take the effective *field* value returned by the *SetHandler* function, and send it back to the requester as return value of the *set* function (see [:need:`SWS_CM_EXT_00113_1`]), and to all the other subscribed entities via notification (see [:need:`STK_CM_00119`]).
   
   

   ..note:: In the current implementation the effective *field* value returned by the *SetHandler* function will be sent via notification to all subscribed entities, including the requester.
   
   .. verify:: The SetHandler returns the set value and subscribers receive an event with the new sample.
      :id: VC_SWS_CM_EXT_10415_1
      
      Two apps are subscribed to one service. One app calls the SetHandler and receives the actual set value as return value of the handler.
      All apps receive a notify event with the updated sample.
   
.. sw_req:: Ensuring the existence of valid Field values
   :id: SWS_CM_EXT_00128_1
   :status: verified
   :satisfied_by: SC_COM_BINDING
   :safety_level: ASIL-B
   :securityrelevant: False
   
   To ensure the existence of a valid field values upon a call to the *Subscribe()* method (see [:need:`SWS_CM_EXT_00141_1`]) or to the *Get()* method (see [:need:`SWS_CM_EXT_00112_1`]) the ara::com implementation shall do the following: If a service containing a *Field* is offered via a call to *OfferService()* (see [:need:`SWS_CM_EXT_00101_1`]), if *Update()* has not been called yet and one or more of the following applies:
   
   - *hasNotifier* = *true*
   - *hasGetter* = *true* and a *GetHandler* (see [:need:`SWS_CM_EXT_00114_1`]) has not yet been registered.

   Then the error code *ComErrc::kFieldValueIsNotValid* shall be returned in the result type of OfferService(). The error shall be logged.
   
   .. verify:: Field values are checked and error handling done as described in the requirement.
      :id: VC_SWS_CM_EXT_00128_1
      
      Field values are checked and error handling done as described in the requirement.
   
.. sw_req:: Ensuring the existence of SetHandler
   :id: SWS_CM_EXT_00129_1
   :status: verified
   :satisfied_by: SC_COM_BINDING
   :safety_level: ASIL-B
   :securityrelevant: False
   
   Upon a call to *OfferService()* in a skeleton implementation for a given service, the following error check shall be made: if for at least one contained *Field* having *hasSetter* = *true* no *SetHandler* (see [:need:`SWS_CM_EXT_00116_1`]) has been registered yet, the error code *ComErrc::kSetHandlerNotSet* shall be returned in the result type of OfferService(). The error shall be logged.
   
   .. verify:: The SetHandlers of all fields within a skeleton are checked upon offering the service.
      :id: VC_SWS_CM_EXT_00129_1
      
      Instantiate a Skeleton which contains a Field with *hasSetter* = *true* and do not register a SetHandler.
      Offer the service and verify that an error is returned.   


Find service
------------

For the find service C++ API reference, see chapter :ref:`Find service<capis_3a_FindService>`.

.. sw_req:: Find service handler invocation
   :id: SWS_CM_EXT_00124
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_SD
   :safety_level: ASIL-B
   :securityrelevant: False
   
   After calling the *StartFindService* method, the *FindServiceHandler* shall be called by the Communication Management software to receive the found services. By the first call, the *FindServiceHandler* shall receive the initially known matches, if there are any. In following, the *FindServiceHandler* shall be called every time the availability of any of the services matching the given instance criteria changes.
   
   .. verify:: The FindServiceHandler gets called as described in the specification.
      :id: VC_SWS_CM_EXT_00124
      
      After StartFindService, FindServicehandler will be called whenever the service specified any instance becomes available, until StopFindService has been executed.
   
.. sw_req:: Calling stop find service for already stopped finds
   :id: SWS_CM_EXT_10382
   :status: verified
   :satisfied_by: SC_COM_ARA_COM, SC_COM_SD
   :safety_level: ASIL-B
   :securityrelevant: False
   
   Calls to the *StopFindService* method using a *FindServiceHandle* obtained from a *StartFindService* that already has been stopped shall be silently ignored.
   
   .. verify:: A call to StopFindService for already stopped finds is ignored.
      :id: VC_SWS_CM_EXT_10382
      
      Verify the following situation is true:
      1.) Server offers a Service
      2.) Client calls StartFindService which call the FindServiceHandler
      3.) Client calls StopFindService
      4.) Client calls StopFindService again but nothing happens
   

Receive event by getting triggered
----------------------------------

.. sw_req:: Event Receive Handler call serialization
   :id: SWS_CM_EXT_00182_1
   :status: verified
   :satisfied_by: SC_COM_PIPC
   :safety_level: ASIL-B
   :securityrelevant: False
   
   The Communication Management shall serialize calls to the registered *EventReceiveHandler* function as it is not guaranteed that the callback function is re-entrant.
   
   .. verify:: Upon receiving multiple events, the EventReceiveHandler shall only be called again after its previous execution has finished.
      :id: VC_SWS_CM_EXT_00182_1
      
      Upon receiving multiple events, the EventReceiveHandler shall only be called again after its previous execution has finished. Covered by code review.
   
.. sw_req:: SWS_CM_EXT_00711_1
   :id: SWS_CM_EXT_00711_1
   :status: verified
   :satisfied_by: SC_COM_PIPC
   :safety_level: ASIL-B
   :securityrelevant: False
   
   After the Communication Management has called the registered *EventReceiveHandler* function for a specific *Event* class instance, the next call to *GetNewSamples* on the same instance shall provide at least one data sample as long as *GetFreeSampleCount* is not already returning 0 at the point in time of the call.
   
   .. verify:: If a EventReceiveHandler is invoked, there shall be at least one sample available.
      :id: VC_SWS_CM_EXT_00711_1
      
      If a EventReceiveHandler is invoked, there shall be at least one sample available.
   

Call a service method
---------------------

For the call a service method C++ API reference, see chapter :ref:`Call a service method<capis_3a_CallAServiceMethod>`.

.. sw_req:: Initiate a method call
   :id: SWS_CM_EXT_10414_1
   :satisfied_by: SC_COM_ARA_COM, SC_COM_BINDING_PIPC, SC_COM_GEN_SERVICE_IF
   :status: verified
   :safety_level: ASIL-B 
   :securityrelevant: False
   
   At the point of time when the caller calls the method (see [:need:`SWS_CM_EXT_00196_1`]), the Communication Management software does not know yet if the result shall be returned with synchronous or asynchronous behavior. Therefore the Communication Management software shall instantiate the *ara::core::Future* object to be returned to the caller, but shall not perform actions which lead to uncontrolled context switches from the caller point of view, e.g. an asynchronous event-style mechanism for a wait-on-event.
   
   .. verify:: ara::core::Future is instantiated on method call.
      :id: VC_SWS_CM_EXT_10414_1
      
      On method call, an instantiated ara::core::Future object is directly returned to the caller. From the caller point of view, no actions which lead 
      to uncontrolled context switches are performed.
   
.. sw_req:: Context of return checked errors
   :id: SWS_CM_EXT_10371_1
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_COM_BINDING_PIPC, SC_COM_PIPC
   
   If during processing of a method call one of the checked errors (see `chap_3a_ErrorTypes`_\ ) occurs, the corresponding *ara::core::ErrorCode* shall be returned in the context of the *ara::core::Future::GetResult()*/*ara::core::Future::get()* call.
   
   .. verify:: Errors during method call processing are returned via respective ara::core::Future.
      :id: VC_SWS_CM_EXT_10371_1
      
      If one of the checked error types occurs during method call processing, the respective error is notified via ara::core::Future::GetResult()/ara::core::Future::get()
      to the method caller.
  

Update notification events for fields
-------------------------------------

.. sw_req:: Provision of an update notification event for a Field
   :id: SWS_CM_EXT_00120
   :status: accepted
   :satisfied_by: SC_COM_ARA_COM, SC_COM_BINDING, SC_COM_BINDING_PIPC
   :safety_level: QM
   :securityrelevant: False
   
   If `Field.hasNotifier`_ is true, update notification events for the *Field* shall be provided as of the following requirements:
   
   - [:need:`SWS_CM_EXT_00141_1`] Method to subscribe to a service event. This subscribe leads immediately to a service event that contains the initial field value send from provider side to the consumer.
   - [:need:`SWS_CM_EXT_00151`] Method to unsubscribe from a service event.
   - [:need:`SWS_CM_EXT_00316`] Method to query the subscription state.
   - [:need:`SWS_CM_EXT_00701_1`] Method to receive a service event using polling.
   - [:need:`SWS_CM_EXT_00181`] Method to enable service event trigger.
   - [:need:`SWS_CM_EXT_00182_1`] Event Receive Handler call serialization.
   - [:need:`SWS_CM_EXT_00183_1`] Method to disable service event trigger.
   - [:need:`SWS_CM_EXT_00333`] Method to set a subscription state change handler.
   - [:need:`SWS_CM_EXT_00334`] Method to unset a subscription state change handler.

   Except that the corresponding methods reside in the *Field* class instead of the *Event* class.
   
   .. verify:: If a Field has a notifier, it supports the methods and behavior as described in the spec.
      :id: VC_SWS_CM_EXT_00120
      
      A Field configured with notifier supports the above described methods are callable and lead to the same behavior as if an event was used.
   

Instance Specifier Translation
------------------------------

For the instance specifier translation C++ API reference, see chapter :ref:`Instance Specifier Translation<capis_3a_InstanceSpecifierTranslation>`.

.. sw_req:: InstanceSpecifier translation to InstanceIdentifiers
   :id: SWS_CM_EXT_10452_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_SERVICE_DEPLOYMENT
   :securityrelevant: False
   
   The Communication Management shall translate an *InstanceSpecifier* to *InstanceIdentifier*\ s. Based on the match there shall be zero, 1 or multiple *InstanceIdentifier*\ s .
   
   .. verify:: After the translation there should be 0, 1 or multiple InstanceIdentifiers
      :id: VC_SWS_CM_EXT_10452_1
      
      After the translation there should be 0, 1 or multiple InstanceIdentifiers
   
