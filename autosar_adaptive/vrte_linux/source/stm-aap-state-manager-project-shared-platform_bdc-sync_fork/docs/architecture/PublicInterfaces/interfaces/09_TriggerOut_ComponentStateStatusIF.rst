#################################################
InterfacePlugin TriggerOut  ComponentState Status
#################################################

.. sw_comp:: Interface_TriggerOut_ComponentStateStatus
    :id: SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS
    :status: accepted
    :relates_to: SC_STM_CM
    

    This component instantiates an interface in Application, which is registered to :need:`SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST`,
    thus it can reflect the result of requests which came in via Interface_TriggerOut_ComponentStateRequest.

   

    **Detailed Design**: :cpp:class:`bosch::vrte::stm::Interface_TriggerOut_ComponentStateStatus`
    

.. des_dec:: Interface_TriggerOut_ComponentStateStatus Interactions
    :id: DD_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS

    This is how :need:`SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS` and Application interact.


        .. uml::

            package Application{
            component Interface_TriggerOut_ComponentStateStatus
            }
            component [ara::com]
            package STM{
            component Interface_TriggerOut_ComponentStateStatusSkel
            component CM
            component EH
            }


            Interface_TriggerOut_ComponentStateStatus . [ara::com] : Result[kSuccess,\nkGeneralError,\nkPending,\nkInvalid,\nkAborted,\nkRejected,\nkUnchanged]     
            [ara::com] . Interface_TriggerOut_ComponentStateStatusSkel : notify
            Interface_TriggerOut_ComponentStateStatusSkel . EH : acceptEvent
            EH . CM : handleEvent[EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,\EV_EH_REQUEST_COMPONENT_STATE_GENERAL_ERROR,\EV_EH_REQUEST_COMPONENT_STATE_PENDING,\EV_EH_REQUEST_COMPONENT_STATE_INVALID,\nEV_EH_REQUEST_COMPONENT_STATE_ABORTED,\nEV_EH_REQUEST_COMPONENT_STATE_REJECTED,\nEV_EH_REQUEST_COMPONENT_STATE_UNCHANGED]

           legend
                currently valid Results to be reported from Application
                |Result | STM internal event|
                |kSuccess|EV_EH_REQUEST_COMPONENT_STATE_SUCCESS|
                |kGeneralError|EV_EH_REQUEST_COMPONENT_STATE_GENERAL_ERROR|
                |kPending|EV_EH_REQUEST_COMPONENT_STATE_PENDING|
                |kInvalid|EV_EH_REQUEST_COMPONENT_STATE_INVALID|
                |kAborted|EV_EH_REQUEST_COMPONENT_STATE_ABORTED|
                |kRejected|EV_EH_REQUEST_COMPONENT_STATE_REJECTED|
                |kUnchanged|EV_EH_REQUEST_COMPONENT_STATE_UNCHANGED|
            end legend            

     more detailed view can be found here:

        .. uml:: ../../SequenceDiagrams/external/03_19_03_AppInteraction.puml
