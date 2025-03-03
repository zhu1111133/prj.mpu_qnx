******
rb-stm
******

.. sw_bin:: rb-stm
    :id: SB_EXE_STM
    :status: accepted
    :bin_type: executable
    :safety_level: ASIL-B
    :tags: architecture_stm
    :includes: SC_STM_DAEMON,
               SB_LIB_STM_GENERIC,               
               SC_STM_PH,
               SC_STM_SUPERVISION_HANDLER,
               SC_STM_FGM,
               SC_STM_SMM,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHMRECOVERYACTION,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_DIAGMONITOR,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHM_REPORTER,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_NETWORK_STATE,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_STATE_MACHINE,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_TRIGGEROUT_STATE_MACHINE,
               SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_ALLOWED
   
 
    State Management. Collects information from the environment to decide which action has to be taken.
    - controls lifecycle of StateMachines
    - switches FunctionGroup states (including MachineFG) using StateClient APi of ExM
    - does recovery actions on PHM notification
    - interacts with UCM and NM
    - diagnostic monitor of FunctionGroup
    - (not yet implemented) notification of FunctionGroup state transitions (SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_TRIGGEROUT_FUNCTION_GROUP)
    - (disabled) switches Component states
    - (disabled) executes diagnostic resets (SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_ECURESET_REQUEST, SC_STM_SEH_RR)
