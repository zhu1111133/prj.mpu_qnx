######################################################
InterfacePlugin RequestState StateMachineState Request
######################################################

.. sw_comp:: Interface_StateMachineService
    :id: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE
    :status: accepted
   
    This component instantiates an ara::com StateMachineService interface towards Applications. 
    RequestState method can be used to request StateMachine state changes handled by :need:`SC_STM_SMM`.

    For detailed information about the SMM concept see here: :ref:`link<state_machine_manager_concept>`

    **Detailed Design**: :cpp:class:`bosch::vrte::stm::eh::StateMachineServiceSkelImpl`


.. des_dec:: Interface_StateMachineService Interactions
    :id: DD_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE

    This is how :need:`SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE`, :need:`SC_STM_EH` and :need:`SC_STM_SMM` interact.

    .. uml:: ../../Concepts/StateMachine/diagrams/component/statemachineserviceif.puml

.. des_dec:: Lifecycle of StateMachineService instances
    :id: DD_LIFECYCLE_OF_STATEMACHINESERVICE_INSTANCES
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE

    Each project will defined at ARXML level several *StateMachines*, with their respecting ARXML *Ports* as well as the service interface 
    *StateMachineService* design and deployment. By modelling the ARXML deployment all the needed information about the *ServiceInstances*,
    their *IDs*, and to which *StateMachine* they are mapped to can be retrieved automatically when parsing the FlatBuffers configuration.

    Therefore there is no need to hard-code at cpp-level any additional plugin per *StateMachine*. Rather a generic *StateMachineService* 
    plugin is implemented, capable to identify the different *StateMachineService* instances and their mapped *StateMachine*. As well as
    handling their lifecycle based on :need:`SWS_SM_00600`, :need:`SWS_SM_00618` and :need:`SWS_SM_00619`.

    .. uml:: ../../Draft/StateMachine/diagrams/component/statemachineservice_instances.puml

    The *StateMachine* of type *Controller* or the :need:`SC_STM_SMM` (during an update session) will use internal event in order to request 
    start, start_and_block or stop offering a specific *ServiceInstance*.

    Event: "EV_EH_SET_SM_SERVICE_INSTANCE"
    Pattern "EV_EH_SET_SM_SERVICE_INSTANCE;<affected StateMachine>;<START|STOP|START_AND_BLOCK>"

    Example:

    .. uml:: ../../Concepts/StateMachine/diagrams/sequence/start_stop_agent_services.puml
    
    Example for start_and_block:

    .. uml:: ../../Concepts/StateMachine/diagrams/sequence/ucm_verifyupdate.puml


.. des_dec:: Usage of Trigger as data from internal event
    :id: DD_TRIGGER_FOR_EVENT_HANDLER_DATA_EVENT
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE

    The application-request contains the event based on the look-up table from a specific *StateMachine*. This means, the application does not request 
    a specific *StateMachineState*, but rather sends the *trigger* event. Note that the same event -based on the *currentState*- can trigger different
    *nextStates*.

    Example for same *Trigger* and different *NextStates* based on *CurrentState*.

    +------------------+------------------------+--------------------+-----------------------+
    | **StateMachine** | **Trigger**            | **CurrentState**   | **NextState**         |
    +==================+========================+====================+=======================+
    | SM_1             | 1000                   | S_RUN              | S_RUN_RECOVERY        |
    +                  +------------------------+--------------------+-----------------------+
    |                  | 1000                   | S_DIAGNOSTIC       | S_DIAGNOSTIC_RECOVERY |
    +                  +------------------------+--------------------+-----------------------+
    |                  | 1000                   | S_RUN_RECOVERY     | S_OFF                 |
    +------------------+------------------------+--------------------+-----------------------+

    Once the request is received by the *StateMachineService*, it has to be forwarded via :need:`SC_STM_EH` to the :need:`SC_STM_SMM`. See :need:`DD_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE`.
    
    The trigger event and not the StateMachineState has to be forwarded by :need:`SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE`, otherwise the *StateMachineService* 
    would need to parse the lookup tables as well in order to find out which *nextState* matches to the Trigger and *currentState*. To infer the nextState and 
    therefore coordinate the StateMachineState transition is responsibility from the :need:`SC_STM_SMM`.
