#################################################
InterfacePlugin TriggerOut_StateMachine
#################################################

.. sw_comp:: Interface_TriggerOut_StateMachine
    :id: SC_PLUGIN_INTERFACE_STATE_MACHINE_NOTIFICATION
    :status: accepted

    This component instantiates an interface towards Adaptive Application. It forwards 
    internal state of a StateMachine to applications which subscribe to this interface.

    **Detailed Design**: :cpp:class:`bosch::vrte::stm::eh::CTriggerOutServiceSkelImpl`

.. des_dec:: Interface_StateMachine_Status Interactions
    :id: DD_PLUGIN_INTERFACE_STATE_MACHINE_NOTIFICATION
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_STATE_MACHINE_NOTIFICATION

    This is how :need:`SC_PLUGIN_INTERFACE_STATE_MACHINE_NOTIFICATION` and :need:`SC_STM_SMM` interact.


        .. uml::              
            
            package STM{
                component SMM
                component EH
                component Interface_TriggerOut_StateMachine <<plugin>>
            }
            component [ara::com]
            component [Application]     


            SMM . EH : acceptEvent\n[EV_EH_SM_STATE_NOTIFICATION] 
            EH . Interface_TriggerOut_StateMachine : handleEvent
            Interface_TriggerOut_StateMachine . [ara::com] : StateMachine_State
            [ara::com] . [Application] : StateMachine_State     

            legend
                currently implemented values based on AUTOSAR 23-11
                |inTransition |
                |StateMachineState ShortName|
            end legend

     more detailed views can be found here:

        .. uml:: ../../Concepts/StateMachine/diagrams/component/statemachine_triggerout.puml

        .. uml:: ../../Concepts/StateMachine/diagrams/sequence/statemachine_notifications.puml        
