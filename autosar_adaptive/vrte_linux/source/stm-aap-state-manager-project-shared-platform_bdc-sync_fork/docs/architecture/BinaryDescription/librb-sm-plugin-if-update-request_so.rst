************************************
librb-sm-plugin-if-update-request.so
************************************

.. sw_bin:: librb-sm-plugin-if-update-request.so
    :id: SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST
    :status: accepted
    :includes:  PUB_ARA_STM_REQUESTUPDATE,
                PUB_ARA_STM_STOPUPDATE,
                PUB_ARA_STM_PREPAREUPDATE,
                PUB_ARA_STM_VERIFYUPDATE,
                PUB_ARA_STM_PREPAREROLLBACK,
                PUB_ARA_STM_RESETMACHINE,
                PUB_ARA_STM_PERSISTENCYHANDLER,
                SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                SC_STM_PH
    :realized_by: 
    :bin_type: shared_lib
    :safety_level: QM
    :tags: architecture_stm

    ``stm-interface-update_request`` interface towards UCM to perform updates per SoftwareCluster
