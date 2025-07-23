=====================================
App - TriggerInOut FunctionGroupState
=====================================

Interface for User Applications 

.. pub_if:: FunctionGroupStateTrigger
    :id: PUB_ARA_STM_TRIGGERIN_FUNCTIONGROUP_STATE_TRIGGER
    :status: accepted
    :realized_by:  SC_PLUGIN_INTERFACE_TRIGGER_IN_OUT
    :tags: architecture_public_Interfaces
   
                
    ara::com field provided by StateManagement. Can be set by the intended "User" to change the state
    of the FunctionGroup assigned to this interface

.. pub_if:: FunctionGroupStateNotifier
    :id: PUB_ARA_STM_TRIGGERIN_FUNCTIONGROUP_STATE_NOTIFIER
    :status: accepted
    :realized_by:  SC_PLUGIN_INTERFACE_TRIGGER_IN_OUT
    :tags: architecture_public_Interfaces
  

    ara::com field provided by StateManagement. Can be read by the intended "User" to retrieve
    state of the assigned FunctionGroup.

    