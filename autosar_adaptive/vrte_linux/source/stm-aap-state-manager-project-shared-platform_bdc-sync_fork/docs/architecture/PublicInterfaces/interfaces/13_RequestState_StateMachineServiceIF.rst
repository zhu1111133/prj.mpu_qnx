######################################################
InterfacePlugin RequestState StateMachineState Request
######################################################

.. sw_comp:: Interface_StateMachineService
    :id: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE
    :status: new
    :relates_to: DD_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE, SC_STM_SMM
   
    This component instantiates an ara::com StateMachineService interface towards Applications. 
    RequestState method can be used to request state changes in the states of StateMachines connected to StateMachineManager (:need:`SC_STM_SMM`).

    For detailed information about the SMM concept see here: :ref:`link<state_machine_manager_concept>`


.. des_dec:: Interface_StateMachineService Interactions
    :id: DD_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE
    :status: new

    This is how :need:`SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE`, :need:`SC_STM_EH` and :need:`SC_STM_SMM` interact.

    .. uml:: ../../DraftConcepts/StateMachineAr2211/diagrams/component/statemachineserviceif.puml

.. des_dec:: Usage of Trigger-or-Error as data from internal event
    :id: DD_TRIGGER_OR_ERROR_FOR_EVENT_HANDLER_DATA_EVENT
    :status: new

    The application-request contains the event based on the look-up table from a specific *StateMachine*. This means, the application does not request 
    a specific StateMachineState, but rather sends the trigger/error event. Note that the same event -based on the *currentState*- can trigger different
    *nextStates*.

    Example for same *Trigger* and different *NextStates* based on *CurrenState*.

    +------------------+------------------------+--------------------+-----------------------+
    | **StateMachine** | **Trigger**            | **CurrentState**   | **NextState**         |
    +==================+========================+====================+=======================+
    | SM_1             | ev_GoToRecoveryState   | S_RUN              | S_RUN_RECOVERY        |
    +                  +------------------------+--------------------+-----------------------+
    |                  | ev_GoToRecoveryState   | S_DIAGNOSTIC       | S_DIAGNOSTIC_RECOVERY |
    +                  +------------------------+--------------------+-----------------------+
    |                  | ev_GoToRecoveryState   | S_RUN_RECOVERY     | S_OFF                 |
    +------------------+------------------------+--------------------+-----------------------+

    Once the request is received by the StateMachineService, it has to be forwarded via :need:`SC_STM_EH` to the :need:`SC_STM_SMM`. See :need:`DD_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE`.
    
    The trigger/error event and not the StateMachineState has to be forwarded by :need:`SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE`, otherwise the *StateMachineService* 
    would need to parse the lookup tables as well in order to find out which *nextState* matches to the Trigger/Error and *currentState*. To infer the nextState and 
    therefore coordinate the StateMachineState transition is responsibility from the :need:`SC_STM_SMM`.