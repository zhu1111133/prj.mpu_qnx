**************************************
librb-sm-plugin-if-ecureset-request.so
**************************************

.. sw_bin:: librb-sm-plugin-if-ecureset-request.so
    :id: SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_ECURESET_REQUEST
    :status: accepted
    :includes:  PUB_ARA_STM_REQUESTRESET,
                PUB_ARA_STM_EXECUTERESET,
                PUB_ARA_STM_ENABLERAPIDSHUTDOWN,
                PUB_ARA_STM_PERSISTENCYHANDLER,
                SC_PLUGIN_INTERFACE_ECURESET_REQUEST,
                SC_STM_SEH_RR
    :realized_by: 
    :bin_type: shared_lib
    :safety_level: QM
    :tags: architecture_stm

    ``stm-interface-reset_request`` Instantiates an interface towards DiagnosticManger per DiagnosticAddress
