#############################
InterfacePlugin NetworkState
#############################

.. sw_comp:: Interface_NetworkState
    :id: SC_PLUGIN_INTERFACE_NETWORK_STATE
    :status: accepted
    :relates_to: SC_STM_NM
    
    This component instantiates an ara::com service interface towards NetworkManagement. 
    NetworkRequestedState field can be used to request state changes in the networks controlled by the respective NetworkHandle.
    NetworkCurrentState field will reflect the state of the networks controlled by the respective NetworkHandle after request processed.

.. des_dec:: Interface_NetworkState Interactions
    :id: DD_PLUGIN_INTERFACE_NETWORK_STATE
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_NETWORK_STATE

    This is how :need:`SC_PLUGIN_INTERFACE_NETWORK_STATE` and NetworkManagement interact via ara::com.