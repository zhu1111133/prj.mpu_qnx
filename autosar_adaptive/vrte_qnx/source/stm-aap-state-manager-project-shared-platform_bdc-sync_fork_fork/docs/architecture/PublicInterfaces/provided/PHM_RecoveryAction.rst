====================
PHM - RecoveryAction
====================

Interfaces to interact with PlatformHealthManagement.



.. pub_if:: RecoveryHandler
    :id: PUB_ARA_STM_RECOVERYHANDLER
    :status: accepted
    :realized_by: SC_PLUGIN_INTERFACE_RECOVERY_ACTION
    :safety_level: ASIL-B
    :tags: architecture_public_Interfaces
    

    Virtual method to be implemented by StateManagement. Has to be instantiated once.
    Called by PlatformHealthManagement inform State Management about a problem within a FunctionGroup.
    Parameters: 
    executionError : ara::exec::ExecutionErrorEvent
    supervision : [alive; deadline; logical]

