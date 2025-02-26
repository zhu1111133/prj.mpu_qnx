***************************************
librb-sm-plugin-if-compstate-request.so
***************************************

.. sw_bin:: librb-sm-plugin-if-compstate-request.so
    :id: SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_COMPSTATE_REQUEST
    :status: accepted
    :includes: PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
               SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST
    :realized_by:
    :bin_type: shared_lib
    :safety_level: QM
    :tags: architecture_stm

    ``librb-sm-plugin-if-compstate-request`` project specific interface plugin providing the ara.sm.triggerout_componentstaterequest interface. Components register to this interface in order to receive state change requests.

