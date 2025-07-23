=================
NM - NetworkState
=================

Interfaces to interact with NetworkManagement.


.. pub_if:: NetworkCurrentState
    :id: PUB_ARA_STM_NETWORKCURRENTSTATE
    :status: accepted
    :realized_by:  SC_PLUGIN_INTERFACE_NETWORK_STATE
    :tags: architecture_public_Interfaces
   
    ara::com field has to be instatiated per NetworkHandle
    Set by NetworkManagement inform StateManagement about a change in the status of a (partial) network.
    When configured StateManagement shall set the corresponding FuntionGroup(s) to the corresponding state
    
.. pub_if:: NetworkRequestedState
    :id: PUB_ARA_STM_NETWORKREQUESTEDTSTATE
    :status: accepted
    :realized_by:  SC_PLUGIN_INTERFACE_NETWORK_STATE
    :tags: architecture_public_Interfaces
    
    ara::com field has to be instatiated per NetworkHandle
    Set by StateManagement to request a change in the status of a (partial) network from NetworkManagement,
    When the configured FunctionGroup(s) change their state.
