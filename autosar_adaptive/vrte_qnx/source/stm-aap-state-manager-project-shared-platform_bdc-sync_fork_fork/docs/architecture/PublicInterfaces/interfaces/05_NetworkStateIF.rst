#############################
InterfacePlugin NetworkState
#############################

.. sw_comp:: Interface_NetworkState
    :id: SC_PLUGIN_INTERFACE_NETWORK_STATE
    :status: accepted
    
    This component instantiates an ara::com service interface towards NetworkManagement (NM). 
    NetworkRequestedState field can be used to request state changes in the networks controlled by the respective NetworkHandle (inside NM).
    NetworkCurrentState field will reflect the state of the networks controlled by the respective NetworkHandle after request processed.

.. des_dec:: Interface_NetworkState Interactions
    :id: DD_PLUGIN_INTERFACE_NETWORK_STATE
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_NETWORK_STATE

    This is how :need:`SC_PLUGIN_INTERFACE_NETWORK_STATE` and StateMachineManager interact via ara::com.

    Here is a static view:

        .. uml::

            component [NM]
            component [ara::com]
            
            package STM{
                component Interface_NetworkState
                component SMM
            }
            
            [NM] . [ara::com] : [NetworkRequestedState,\n NetworkCurrentState]
            [ara::com] .Interface_NetworkState : NmNetworkHandle\n value
            Interface_NetworkState . SMM : via EH\n [EV_NM_NOTIFY_NMH_STATE,\nEV_NM_SET_NMH_STATE,\nEV_NM_SET_NMH_STATE_FAILED,\nEV_NM_SET_NMH_STATE_SUCCESS]


    Here are the dynamic views and detailed concept:

    .. uml:: ../../Concepts/StateMachine/diagrams/sequence/nm_change_to_statemachinestate.puml

    .. uml:: ../../Concepts/StateMachine/diagrams/sequence/nm_statemachinestate_to_nmh.puml


    For the complete NM-STM interaction please refer to the following documentation:

    :ref:`NetworkState changes via StateMachines<state_machine_network_state>`
