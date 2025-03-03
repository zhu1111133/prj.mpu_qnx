=============================
App - TriggerOut_StateMachine
=============================

Interface for User Applications 

.. pub_if:: StateMachine_StateNotifier
    :id: PUB_ARA_STM_TRIGGEROUT_STATE_MACHINE_STATE_NOTIFIER
    :status: accepted
    :realized_by:  SC_PLUGIN_INTERFACE_STATE_MACHINE_NOTIFICATION
    :safety_level: ASIL-B
    :tags: architecture_public_Interfaces
   
                
    ara::com field provided by StateManagement. Can be read by the intended "User" to retrieve if 
    the name of the entered StateMachineState or "InTransition".

