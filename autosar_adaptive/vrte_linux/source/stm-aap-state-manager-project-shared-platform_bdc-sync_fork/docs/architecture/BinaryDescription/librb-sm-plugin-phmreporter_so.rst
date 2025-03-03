******************************
librb-sm-plugin-phmreporter.so
******************************

.. sw_bin:: librb-sm-plugin-phmreporter.so
    :id: SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHM_REPORTER
    :status: accepted
    :includes: PUB_ARA_PHM_REPORT_CHECKPOINT,
               SC_PLUGIN_INTERFACE_PHMREPORTER,
               SC_STM_SUPERVISION_HANDLER
               
    :realized_by:
    :bin_type: shared_lib
    :safety_level: QM
    :tags: architecture_stm

    ``librb-sm-plugin-phmreporter.so`` project specific plugin containing interface towards PHM to report checkpoints(e.g. alive)
