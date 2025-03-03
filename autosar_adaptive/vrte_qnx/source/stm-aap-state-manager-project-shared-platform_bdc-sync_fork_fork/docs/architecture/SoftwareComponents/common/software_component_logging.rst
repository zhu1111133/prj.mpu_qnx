*******
Logging
*******

.. sw_comp:: logging
    :id: SC_STM_LOGGING
    :status: accepted

        ``logging`` component abstracts the platform logging, and defines macros for different log-levels, to be used by all sub-components

        **Detailed Design**

        * follow this :ref:`link<common_detailed_design-reference-label>`

.. des_dec:: Logging interaction
    :id: DD_STM_LOGGING
    :status: accepted
    :relates_to:  SC_STM_LOGGING

    | This is how :need:`SC_STM_LOGGING` interacts with ara::log and all StateManager sub-components 

.. uml::

        component EventHandler
        component FunctionGroupManager
        component PluginManager
        component StateMachineManager
        component SupervisionHandler
        component ECUCFG
        component Logging
        interface "ara::log"
        EventHandler . Logging : uses
        FunctionGroupManager . Logging : uses
        PluginManager . Logging : uses
        StateMachineManager . Logging : uses
        SupervisionHandler . Logging : uses
        ECUCFG . Logging : uses    
        Logging . "ara::log" : getStream(log-level, message) 
