.. _state_machine_service_concept:

State Machine Service concept
------------------------------

Based on AUTOSAR 23-11 the way of requesting a state transition to a StateMachine is done via the *StateMachineService* service
interface, which contains the Method *RequestState(TransitionRequestType u_int32-value)*. See :need:`SWS_SM_91022` and :need:`SWS_SM_91023`.

.. note:: 
    This Service has the purpose to request StateMachineState transitions via a *Trigger* (u_int32 value). 
    Error recovery actions are based on errors been received via the *StateClient* API (EXM-STM interaction) or *ErrorRecovery* API (PHM-STM interaction)

.. note::
    In order to get Notifications about StateMachineState changes the *TriggerOut* service interface shall be used.
    Please refer to :ref:`StateMachine Notification concept<triggerout_state_machine_notification_concept>`.

Handling of StateMachineService instances lifecycle
----------------------------------------------------

For each *StateMachine* found in the ARXML project configuration, a service instance of type *StateMachineService* will be automatically 
recognized and its lifecycle will be handled based on :need:`SWS_SM_00600`, :need:`SWS_SM_00618` and :need:`SWS_SM_00619`.

.. uml:: diagrams/component/statemachineservice_instances.puml

See the software component description for more information :need:`SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE`.

The :need:`DD_LIFECYCLE_OF_STATEMACHINESERVICE_INSTANCES` describes how ServiceInstances are started or stopped.

.. uml:: diagrams/sequence/start_stop_agent_services.puml

.. warning:: 
    StateMachineService for Agents are offered at runtime during processing of the "Agent/start" ActionListItem configured by user, which produces heap allocation.

ARXML configuration
--------------------

For each configured *StateMachine* the following actions are needed:

1. The User needs to prepare the *proxy*/*proxies* for the service interface *StateMachineSerivice* (see :need:`SWS_SM_91022`)
1. The User needs to define the *InstanceID* for each service interface (following AUTOSAR 21-11 configuration).
2. The User needs to add a mapping between the service interface instance and the *StateMachine* (Admin-Data solution. Please see below example).

Internally the StateManagement will ensure:

- to automatically generate the *Skeleton* of the *StateMachineSerivice* creating as many instances as *StateMachines* found in the ARXML configuration.
- to automatically generate glue code between the *Skeleton* and the internal logic from the *StateManagement*.
- to offer the service interface instance when the *StateMachine* is started (see :need:`SWS_SM_00618`).
- to interact with the service interface *Proxies* whenever transition requests to a *StateMachine* are raised (see :need:`SWS_SM_00603`, :need:`SWS_SM_00604`, :need:`SWS_SM_00605`, :need:`SWS_SM_00606`, :need:`SWS_SM_00607`).

The following simplified diagram shows the above relationships.

.. uml:: diagrams/component/statemachine_serviceIf.puml

**ServiceInstance ID as part of deployment phase**

The creation of the ServiceInterface *StateMachineSerivice* as well as the needed deploy elements for the 
*ProvidedSomeipServiceInstance* follows the AUTOSAR 21-11 ARXML modelling.

The relevant parts are shown as example for a *StateMachineService* interface for the *StateMachine* *Controller*.

The *InstanceID* can be found inside the **ProvidedSomeipServiceInstance**.

.. code-block:: xml

    <AR-PACKAGE>
        <SHORT-NAME>ServiceInstances</SHORT-NAME>
        <ELEMENTS>
            <PROVIDED-SOMEIP-SERVICE-INSTANCE>
                <SHORT-NAME>StateMachineService_Controller</SHORT-NAME>
                <SERVICE-INTERFACE-DEPLOYMENT-REF DEST="SOMEIP-SERVICE-INTERFACE-DEPLOYMENT">.....</SERVICE-INTERFACE-DEPLOYMENT-REF>
                <SD-SERVER-CONFIG-REF DEST="SOMEIP-SD-SERVER-SERVICE-INSTANCE-CONFIG">.......</SD-SERVER-CONFIG-REF>
                <SERVICE-INSTANCE-ID>10000</SERVICE-INSTANCE-ID>
            </PROVIDED-SOMEIP-SERVICE-INSTANCE>

..

**ServiceInstance to StateMachine mapping**

The mapping between the *StateMachine* and a service instance of the *StateMachineService* service interface is done as as child element
of the respective *StateMachineDefinition*.

.. code-block:: xml

    <SDG GID="StateMachineDefinition">
        <SDG-CAPTION>
            <SHORT-NAME>SM_CORE</SHORT-NAME>
        </SDG-CAPTION>
        ...
        <SDX-REF DEST="PROVIDED-SOMEIP-SERVICE-INSTANCE">path_to_ProvidedSomeipServiceInstance/StateMachineService_Controller</SDX-REF>
        ...
    </SDG>

..
