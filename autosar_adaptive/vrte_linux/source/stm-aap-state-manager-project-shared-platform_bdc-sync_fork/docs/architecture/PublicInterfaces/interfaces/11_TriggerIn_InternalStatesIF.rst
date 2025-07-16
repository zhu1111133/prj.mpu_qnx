################################################
InterfacePlugin TriggerIn Internal State Request
################################################

.. sw_comp:: Interface_TriggerInternalState
    :id: SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST
    :status: accepted
    :relates_to: SC_STM_CM, SC_STM_OSM
   
    This component instantiates an ara::com TriggerInOut interface towards Applications. 
    Trigger field can be used to request state changes in the states of components connected to ComponentManger or to change state of OSM


.. des_dec:: Interface_OSM_Status Interactions
    :id: DD_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST

    This is how :need:`SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST` and :need:`SC_STM_OSM` respective :need:`SC_STM_CM` interact.


        .. uml::

                       
            
            component [Application]     
            component [ara::com]
            package STM{
            component Interface_TriggerInternalState
            component EH
            component OSM
            component CM
            }


            [Application] . [ara::com] : State     
            [ara::com] . Interface_TriggerInternalState : State
            Interface_TriggerInternalState .EH : acceptEvent
            EH . OSM : handleEvent[EV_EH_OSM_REQUEST_STATE_RUN,\nEV_EH_OSM_REQUEST_STATE_DIAGNOSTIC,\nEV_EH_OSM_REQUEST_STATE_CALIBRATE]
            EH .. CM : handleEvent[EV_EH_EXAMPLE_COMPONENT_REQUEST_OFF,\nEV_EH_EXAMPLE_COMPONENT_REQUEST_ON,\nEV_EH_EXAMPLE_COMPONENT_REQUEST_UPDATE,\nEV_EH_EXAMPLE_COMPONENT_REQUEST_MEMORY_TEST]


            legend
                currently valid States to be requested from OSM
                |State | STM internal event|
                |kRun |EV_EH_OSM_REQUEST_STATE_RUN|
                |kDiagnostic|EV_EH_OSM_REQUEST_STATE_DIAGNOSTIC|
                |kCalibrate|EV_EH_OSM_REQUEST_STATE_CALIBRATE|

                currently valid States to be requested from CM
                |State | STM internal event|
                |Off|EV_EH_EXAMPLE_COMPONENT_REQUEST_OFF|
                |On|EV_EH_EXAMPLE_COMPONENT_REQUEST_ON|
                |Update|EV_EH_EXAMPLE_COMPONENT_REQUEST_UPDATE|
                |MemoryTest|EV_EH_EXAMPLE_COMPONENT_REQUEST_MEMORY_TEST|
            end legend

     more detailed view for requesting states from OSM can be found here:

        .. uml:: ../../SequenceDiagrams/external/05_21_01_Influence_Internal_States_OSM.puml

     more detailed view for requesting states from CM can be found here:

        .. uml:: ../../SequenceDiagrams/external/04_21_01_Influence_Internal_States_CM.puml      

            