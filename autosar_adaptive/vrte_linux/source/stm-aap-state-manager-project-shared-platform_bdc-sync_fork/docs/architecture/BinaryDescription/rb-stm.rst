******
rb-stm
******

.. sw_bin:: rb-stm
    :id: SB_EXE_RB-STM
    :status: accepted
    :includes: SB_LIB_STM_GENERIC,
               PUB_ARA_STM_REPORTEXECUTIONSTATE,
               PUB_ARA_STM_GETEXECUTIONERROR,
               SC_STM_ECUCFG,
               SC_STM_PLUGINMANAGER,
               SC_STM_LOGGING
    :bin_type: executable
    :safety_level: QM
    :tags: architecture_stm
   
 
    State Management. Collects information from the environment to decide which action has to be taken.
    - switches FunctionGroup states (including MachineFG) using StateClient APi of ExM
    - switches Component states
    - does recovery actions on PHM notification
    - executes diagnostic resets
    - interacts with UCM

