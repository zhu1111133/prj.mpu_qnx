**********************************
librb-sm-plugin-if-fg-defaultfg.so
**********************************

.. sw_bin:: librb-sm-plugin-if-fg-defaultfg.so
    :id: SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_DEFAULTFG
    :status: accepted
    :includes:  PUB_ARA_STM_TRIGGERIN_FUNCTIONGROUP_STATE_TRIGGER,
                PUB_ARA_STM_TRIGGERIN_FUNCTIONGROUP_STATE_NOTIFIER,
                SC_PLUGIN_INTERFACE_TRIGGER_IN_OUT
    :realized_by:
    :bin_type: shared_lib
    :safety_level: QM
    :tags: architecture_stm

    ``librb-sm-plugin-if-fg-defaultfg`` project specific interface plugin instantiating ara::com interface to request state changes in DefaultFG statemachine
