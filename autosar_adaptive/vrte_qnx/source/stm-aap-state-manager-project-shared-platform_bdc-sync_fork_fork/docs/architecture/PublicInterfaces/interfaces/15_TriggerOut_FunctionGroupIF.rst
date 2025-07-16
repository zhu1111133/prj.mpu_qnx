#################################################
InterfacePlugin TriggerOut_FunctionGroup
#################################################

.. sw_comp:: Interface_TriggerOut_FunctionGroup
    :id: SC_PLUGIN_INTERFACE_FUNCTION_GROUP_NOTIFICATION
    :status: draft

    This component instantiates an interface towards Adaptive Application. It forwards 
    internal state of a FunctionGroup to applications which subscribe to this interface.

    **Detailed Design**: to be added when implementation is done

.. des_dec:: Interface_FunctionGroup_Status Interactions
    :id: DD_PLUGIN_INTERFACE_FUNCTION_GROUP_NOTIFICATION
    :status: draft
    :relates_to: SC_PLUGIN_INTERFACE_FUNCTION_GROUP_NOTIFICATION

    This is how :need:`SC_PLUGIN_INTERFACE_FUNCTION_GROUP_NOTIFICATION` and :need:`SC_STM_FGM` interact.


        .. uml::              
            
            package STM{
                component FGM
                component EH
                component Interface_TriggerOut_FunctionGroup <<plugin>>
            }
            component [ara::com]
            component [Application]     


            FGM . EH : acceptEvent\n[EV_FGM_SET_FG_STATE_SUCCESS,\nEV_FGM_SET_FG_STATE_FAIL]
            EH . Interface_TriggerOut_FunctionGroup : handleEvent
            Interface_TriggerOut_FunctionGroup . [ara::com] : FunctionGroup_State
            [ara::com] . [Application] : FunctionGroup_State     

            legend
                currently implemented values based on AUTOSAR 21-11
                |Undefined FunctionGroupState|
                |FunctionGroupState ShortName|
            end legend

     more detailed views can be found here:

        .. uml:: ../../Concepts/StateMachine/diagrams/component/funcgroup_triggerout.puml

        .. uml:: ../../Concepts/StateMachine/diagrams/sequence/functiongroup_notifications.puml        
