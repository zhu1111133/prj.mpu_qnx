#####################
COM Client Flatbuffer
#####################

.. config:: comclient_<app_name>__SWCL_1_flatcfg.bin
    :id: CFG_COMCLIENT_FLATBUFFER
    :status: accepted
    :cfg_type: file
    :realized_by: SC_COM_CONFIG_CLIENT_FLATCFG

    Description:
    """"""""""""

        Flatbuffer containing the service deployment configuration to configure the COM user library during runtime per process.

        Configuration guideline for explicit IPC deployments:
        :ref:`IPC_DEPLOYMENT_ROLLOUT`

        TODO:
        Configuration guideline for SOMEIP deployments:
        <reference_to_guideline>


    Integration:
    """"""""""""

        Flatbuffer deployment onto the target:
        :ref:`COM_CLIENT_FLATBUFFER_DEPLOYMENT`
