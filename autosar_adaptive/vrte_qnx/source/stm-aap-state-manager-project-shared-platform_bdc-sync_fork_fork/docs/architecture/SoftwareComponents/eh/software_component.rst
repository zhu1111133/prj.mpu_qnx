#############
Event Handler
#############

.. sw_comp:: EventHandler
    :id: SC_STM_EH
    :status: accepted
    
        This component handles all events within StateManager and interacts with all other StateManager components and the external interfaces.

        **Detailed Design**

        * follow this :ref:`link<eh_detailed_design-reference-label>`

.. des_dec:: EventHandler Interactions
    :id: DD_STM_EH
    :status: accepted
    :relates_to:  SC_STM_EH
   

    | :need:`SC_STM_EH` is the central instance within StateManager, which accepts events from all StateManager sub-components and forwards them to all other 
    | StateManager sub-components (including plugins and interfaces). To enable EventHandler to do its job, all sub-componenets have to register to EventHandler at startup. EventHandler has a list of
    | all available events in the system, thus it can judge if received events are valid at all. Additionally it registers newly registered sub-components to SupervisionHandler.


    | Here is a static view:

    .. uml::

        component EventHandler
        component FunctionGroupManager
        component PluginManager
        component StateMachineManager
        component SupervisionHandler
        component ECUCFG
        FunctionGroupManager . EventHandler : uses
        PluginManager . EventHandler : uses
        StateMachineManager . EventHandler : uses
        SupervisionHandler . EventHandler : uses
        ECUCFG . EventHandler : uses

    |

    | Here is a dynamic view example : forwarding event to other sub-components

    .. uml::

        participant "FunctionGroupManager" order 1
        participant "EventHandler" order 2
        participant "PluginManager" order 3
        participant "StateMachineManager" order 4
        participant "SupervisionHandler" order 5
        participant "ECUCFG" order 6
        
        "FunctionGroupManager" -> "EventHandler": acceptEvent
        "EventHandler" -> "PluginManager": push(f_event, f_data)
        "EventHandler" -> "StateMachineManager": push(f_event, f_data)
        "EventHandler" -> "SupervisionHandler": push(f_event, f_data)
        "EventHandler" -> "ECUCFG": push(f_event, f_data)

