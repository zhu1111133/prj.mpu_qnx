#############
Event Handler
#############

.. sw_comp:: EventHandler
    :id: SC_STM_EH
    :status: accepted
    :includes: SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHMRECOVERYACTION,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_ECURESET_REQUEST,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_COMPSTATE_REQUEST,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_COMPSTATE_STATUS,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_DIAGCONVERSATION,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_DIAGMONITOR,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_DEFAULTFG,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_UPDATEFG,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_MACHINEFG,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_OSMSTATENOTIFIER,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_TRIGGERIN_GENERIC,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_ECURESET_REQUEST,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHM_REPORTER,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_NETWORK_STATE,
               SC_STM_SEH_RR

        This component handles all events within StateManager and interacts with all other StateManager components and the external interfaces.

        **Detailed Design**

        * follow this :ref:`link<eh_detailed_design-reference-label>`

.. des_dec:: FunctionGroupManager Interactions
    :id: DD_STM_EH
    :status: accepted
    :relates_to:  SC_STM_EH
   

    This is how :need:`SC_STM_EH` works internally