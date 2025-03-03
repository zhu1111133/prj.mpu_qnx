##################################################
InterfacePlugin TriggerOut  ComponentState Request
##################################################

.. sw_comp:: Interface_TriggerOut_ComponentStateRequest
    :id: SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST
    :status: accepted
    :relates_to: SC_STM_CM
    

    This component instantiates an interface towards Applications. It forwards 
    requests of CM to Applications registered to thic interface, to request change to application internal component state.

   

    **Detailed Design**: :cpp:class:`bosch::vrte::stm::Interface_TriggerOut_ComponentStateRequest`
    

.. des_dec:: Interface_TriggerOut_ComponentStateRequest Interactions
    :id: DD_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST

    This is how :need:`SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST` and Application interact.
        .. uml::


            package STM{
            component CM
            component EH
            component Interface_TriggerOut_ComponentStateRequest
            }
            component [ara::com]
            component [Application]     

            CM . EH : acceptEvent[EV_EH_EXAMPLE_COMPONENT_REQUEST_OFF,\nEV_EH_EXAMPLE_COMPONENT_REQUEST_ON,\nEV_EH_EXAMPLE_COMPONENT_REQUEST_UPDATE,\nEV_EH_EXAMPLE_COMPONENT_REQUEST_MEMORY_TEST]
            EH . Interface_TriggerOut_ComponentStateRequest : handleEvent
            Interface_TriggerOut_ComponentStateRequest . [ara::com] : State
            [ara::com] . [Application] : State[kOn,\nkOff,\nkUpdate,\nkMemory_Test]     

           legend
                currently valid States to be requested from CM
                |State | STM internal event|
                |kOff|EV_EH_EXAMPLE_COMPONENT_REQUEST_OFF|
                |kOn|EV_EH_EXAMPLE_COMPONENT_REQUEST_ON|
                |kUpdate|EV_EH_EXAMPLE_COMPONENT_REQUEST_UPDATE|
                |kMemory_Test|EV_EH_EXAMPLE_COMPONENT_REQUEST_MEMORY_TEST|
            end legend 

     more detailed view can be found here:

        .. uml:: ../../SequenceDiagrams/external/03_19_03_AppInteraction.puml
            