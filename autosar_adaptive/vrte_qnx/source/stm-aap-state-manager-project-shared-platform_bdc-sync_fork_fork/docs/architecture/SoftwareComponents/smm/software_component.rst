######################
State Machine Manager
######################

.. sw_comp:: StateMachineManager
    :id: SC_STM_SMM
    :status: accepted
   

    This component manages StateMachines of type Controller and of type Agent, including the interaction with incoming
    events from EXM (:need:`SC_STM_FGM`), PHM (:need:`SC_PLUGIN_INTERFACE_RECOVERY_ACTION`), NM (:need:`SC_PLUGIN_INTERFACE_NETWORK_STATE`), 
    UCM (:need:`SC_PLUGIN_INTERFACE_UPDATE_REQUEST`) and StateMachine related service interfaces (:need:`SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE`,
    :need:`SC_PLUGIN_INTERFACE_STATE_MACHINE_NOTIFICATION`, :need:`SC_PLUGIN_INTERFACE_FUNCTION_GROUP_NOTIFICATION`).

    **Detailed Design**

    follow this :ref:`link<smm_detailed_design-reference-label>`


.. des_dec:: StateMachineManager Interactions
    :id: DD_SMM_INTERACTION
    :status: accepted   
    :relates_to: SC_STM_SMM

    The configuration to be supported from AUTOSAR 22-11 and later versions demands a much more generic solution
    towards handling *StateMachines* and state transitions. 

    The *StateMachine* configuration happens in a higher abstraction layer as the *FunctionGroup* configuration.
    Therefore the existing external and internal interactions of the State Manager between sub-components and other
    processes has to be adjusted to handle *StateMachineState* transitions and not only *FunctionGroupState* transitions.

    **Option A**
    
    - to adjust all existing STM Software Components in order to handle both FunctionGroups and StateMachines.
    - e.g. 
        - FGM should also know how to trigger the *FunctionGroupState* requests sequence from an ActionList from a specific 
    *StateMachineState*.

    **Option B**

    - create a new Software Component (StateMachineManager), which 
        - knowns how to handle StateMachine's configurations
        - interacts with the needed STM sub-components

    **Decision**

    Option A could break the current well-defined responsibilities from each STM sub-component, since a *StateMachineState* transition
    can interact with *FunctionGroups* but also with other *StateMachines*, which could configure state machines from other STM levels like
    CM and OSM. 

    Option B could offer a mechanism for orchestrating StateMachineState requests by interacting with the existing STM sub-components and 
    handling the life-cycle of each configured *StateMachine*.

.. des_dec:: StateMachineManager handling of ExecutionErrorEvents
    :id: DD_SMM_EXECUTION_ERROR_EVENT_HANDLING
    :status: accepted
    :relates_to: SC_STM_SMM

    Both PHM and EXM can send ExecutionErrorEvents to STM. The EXM uses the "fire and forget" notification based on the received value
    from the StateClient::GetExecutionError(); meanwhile, the RecoveryHandler defined by AUTOSAR 21-11 was is also fire-and-forget, was
    adjusted in the xAAP solution and expects an ara::core::Future<void>.

    This means, that if the :need:`SC_STM_SMM` receives an event from the :need:`PUB_ARA_STM_RECOVERYHANDLER`, the result of the request
    is mandatory to be sent back from the :need:`SC_STM_SMM` to the :need:`PUB_ARA_STM_RECOVERYHANDLER`, whereas the event sent by the
    :need:`SC_STM_FGM` is not expected, and if received, should be ignored.

    **Option 1**

    - Create different events sending the ExecutionErrorEvent, so that the sender is known: PHM interface or FGM.
    - Advantages
        - :need:`SC_STM_SMM` would know if a response is needed or not.
    - Disadvantage
        - two different events are needed, even if the information to be passed in identical (ExecutionErrorEvent), and even if the behavior from the :need:`SC_STM_SMM` is identical, no matter if PHM or FGM request the error recovery.


    **Option 2**

    - define only one event for error recovery actions.
    - Advantages
        - One event for sending the ExecutionErrorEvent has to be defined.
        - The :need:`SC_STM_SMM` does not need to make differentiation about who was the sender.
    - Disadvantage
        - The response is relevant only for :need:`PUB_ARA_STM_RECOVERYHANDLER` but not for :need:`SC_STM_FGM`.


    **Decision**

    Since from the point of view (responsibilities) of the :need:`SC_STM_SMM` it is irrelevant, who sent the event, since the internal behavior 
    is the same: trigger a *StateMachineState* transition based on the income *ExectionError* and the StateMachine error table, Option 2 is 
    chosen.

    **Events interaction**

    .. uml:: ../../Concepts/StateMachine/diagrams/component/execution_error_events.puml


.. des_dec:: StateMachineManager block Shutdown and Restart during update session
    :id: DD_SMM_BLOCK_SHUTDOWN_AND_RESTART_DURING_UPDATE_SESSION
    :status: accepted
    :relates_to: SC_STM_SMM   

    AUTOSAR 23-11 expects that the Controller RequestState API is completely blocked once an update session is actively ongoing. This means,
    once the UCMS started calling the methods PrepareUpdate, VerifyUpdate and PrepareRollback. This blocking action automatically prevents
    any external request for shutting down or restarting the adaptive machine.

    But between the granted RequestUpdateSession and the first PrepareUpdate, VerifyUpdate and PrepareRollback the Controller needs to still 
    block external requests for shutdown or restart. Except for a request coming from  :need:`PUB_ARA_STM_RESETMACHINE`.

    **Option 1**
    Once the RequestUpdateSession is granted, the StateMachineState service interface is completely blocked.

    - Advantages:
        - Easier to implement, since service for the controller stops offering.
    - Disadvantages:
        - The flexibility to still change to other Controller states is lost. 

    **Option 2**
    Once the RequestUpdateSession is granted, the StateMachineState service interface is not blocked. StateMachineState transitions can be 
    performed, as long as they are not the Shutdown nor Restart. And the restart request is not coming from :need:`PUB_ARA_STM_RESETMACHINE`.

    - Advantages:
        - As long as the update session is not really actively started by the UCMS, the controller can still react to transition requests.
    - Disadvantages:
        - The :need:`SC_STM_SMM` needs to implement a special logic to identify and reject transitions related to shutdown and restart.

    **Decision**
    Option 2 is taken. Since as long as the very first PrepareUpdate(), VerifyUpdate() or PrepareRollback() is not coming from the UCMS 
    the STM cannot know which StateMachines are impacted at all, and there is no need to block any of them in advance.


Concept
----------

For detailed information about the SMM concept see here: :ref:`link<state_machine_manager_concept>`


Detailed Design
----------------

.. toctree::
    :maxdepth: 1

    ./statemachine_database.rst


