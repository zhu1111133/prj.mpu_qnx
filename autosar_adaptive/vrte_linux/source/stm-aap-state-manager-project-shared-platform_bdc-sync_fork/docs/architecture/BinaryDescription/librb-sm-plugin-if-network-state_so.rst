***********************************
librb-sm-plugin-if-network-state.so
***********************************

.. sw_bin:: librb-sm-plugin-if-network-state.so
    :id: SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_NETWORK_STATE
    :status: accepted
    :includes:  PUB_ARA_STM_NETWORKCURRENTSTATE,
                PUB_ARA_STM_NETWORKREQUESTEDTSTATE,
                SC_PLUGIN_INTERFACE_NETWORK_STATE,
                SC_STM_NM
    :realized_by:
    :bin_type: shared_lib
    :safety_level: QM
    :tags: architecture_stm

    ``librb-sm-plugin-if-network-state`` project specific interface plugin instantiating ara::com interface to interact with Network Management
