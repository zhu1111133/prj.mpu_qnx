====================================
App - TriggerIn InternalStateRequest
====================================

Interface for User Applications 

.. pub_if:: InternalStateRequest
    :id: PUB_ARA_STM_TRIGGERIN_INTERNAL_STATE_REQUEST
    :status: draft
    :realized_by:  SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST
    :safety_level: ASIL-B
    :tags: architecture_public_Interfaces

    .. warning:: ComponentManager is disabled. There is no fix date for enabling it again.    

    ara::com field provided by StateManagement. Can be set by the intended "User" to change the state
    of all Components registered to StateManagers ComponentHandler, additionally it can be used to change 
    StateManagemens internal Operational state

