#############################
InterfacePlugin TriggerInOut
#############################

.. sw_comp:: Interface_TriggerInOut
    :id: SC_PLUGIN_INTERFACE_TRIGGER_IN_OUT
    :status: accepted
    :relates_to: SC_STM_FGM

    This component instantiates an ara::com TriggerInOut interface towards Applications. 
    Trigger field can be used to request state changes in the components connected to the instance.
    Notifier field will reflect the state of the component after request processed.
    Main usecase is to request FunctionGroup States and reflect their States after processing

.. des_dec:: Interface_TriggerInOut Interactions
    :id: DD_PLUGIN_INTERFACE_TRIGGER_IN_OUT
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_TRIGGER_IN_OUT

    This is how :need:`SC_PLUGIN_INTERFACE_TRIGGER_IN_OUT` and :need:`SC_STM_FGM` interact.

    Here is a static view:

    .. uml::

        component [Application]     
        component [ara::com]
        package STM {
            component Interface_TriggerInOut
            component EH
            component FG
        }
       
        [Application] . [ara::com] : value
        [ara::com] . Interface_TriggerInOut : value
        Interface_TriggerInOut . EH : acceptEvent(EV_EH_SET_FG_STATE\FG\value)
        EH . FG : handleEvent(EV_EH_SET_FG_STATE\value)
    
    Here is a dynamic view:

     .. uml:: ../../SequenceDiagrams/internal/14_Influence_FG_States_detailed.puml

   