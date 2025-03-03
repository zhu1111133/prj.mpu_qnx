**************************************
librb-sm-plugin-if-osmstatenotifier.so
**************************************

.. sw_bin:: librb-sm-plugin-if-osmstatenotifier.so
    :id: SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_OSMSTATENOTIFIER
    :status: accepted
    :includes:  PUB_ARA_STM_TRIGGEROUT_OSM_STATE_NOTIFIER,
                SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER
    :realized_by:
    :bin_type: shared_lib
    :safety_level: QM
    :tags: architecture_stm

    ``librb-sm-plugin-if-osmstatenotifier`` project specific interface plugin instantiating ara::com interface to reflect state of OSM statemachine to the outside world
