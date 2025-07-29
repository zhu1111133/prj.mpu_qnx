#################################
InterfacePlugin UpdateRequest 
#################################




.. sw_comp:: Interface_UpdateRequest
    :id: SC_PLUGIN_INTERFACE_UPDATE_REQUEST
    :status: accepted
    :relates_to: PUB_ARA_STM_PERSISTENCYHANDLER
   
                
    This component instantiates an interface towards UpdateAndConfigurationManagement. It forwards 
    requests of UCM to a SpecialEventHandler , which realizes all project specific steps to 
    fulfill project specific requirements for an UpdateRequest


    **Detailed Design**: :cpp:class:`bosch::vrte::stm::CUpdateRequestSkeletonImpl`


.. des_dec:: Interface_UpdateRequest Interactions
    :id: DD_PLUGIN_INTERFACE_UPDATE_REQUEST_INTERACTION
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_UPDATE_REQUEST

    This is how :need:`SC_PLUGIN_INTERFACE_UPDATE_REQUEST` and UCM interact via ara::com.

        Here is a static view:

        .. uml::

            component [PER]           

            component [UCM]
            component [ara::com]
            
            package STM{
            component Interface_UpdateRequest
            component EH
            component FG
            component OSM
            }

            
            [UCM] . [ara::com] : [RequestUpdateSession, \nStopUpdateSession,\n PrepareUpdate,\nVerifyUpdate,\nPrepareRollback,\nResetMachine]
            [ara::com] .Interface_UpdateRequest : value
            Interface_UpdateRequest . [PER] : getValue(UpdateSessionRunning)
            Interface_UpdateRequest . EH : acceptEvent [EV_EH_START_UPDATE,\nEV_EH_STOP_UPDATE,\nEV_EH_PREPARE_UPDATE,\nEV_EH_VERIFY_UPDATE,\nEV_EH_PREPARE_ROLLBACK,\nEV_EH_RESET_MACHINE_SET_FG_STATE]
            EH . FG : handleEvent [EV_EH_PREPARE_UPDATE,\nEV_EH_VERIFY_UPDATE,\nEV_EH_PREPARE_ROLLBACK,\nEV_EH_RESET_MACHINE_SET_FG_STATE]
            EH .. OSM : handleEvent [EV_EH_START_UPDATE,\nEV_EH_STOP_UPDATE]


here are the dynamic views:
:ref:`link<sota-sequences-reference-label>`

.. uml:: ../../SequenceDiagrams/external/12_ucm_stm_update_request.puml