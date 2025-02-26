.. test_spec:: verify_that_a_failed_fg_state_change_request_is_reported_to_diagnostic_monitor
   :id: TS_BINARY_DIAGNOSTIC_ERROR_REPORTING_FAIL_FG_STATE
   :status: accepted
   :tests: SWS_SM_EXT_00046, SC_STM_FGM, SWS_SM_00401, SWS_SM_EXT_00056, SWS_SM_EXT_00054,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_DIAGMONITOR,
           SB_LIB_STM_PROJECT_PLUGIN_FGM_DEFAULTFG,
           SB_LIB_STM_PROJECT_PLUGIN_FGM_MACHINEFG,
           SB_LIB_STM_PROJECT_PLUGIN_FGM_UPDATEFG ,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_DEFAULTFG,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_MACHINEFG,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_UPDATEFG,
           PUB_ARA_DIA_MONITOR_INIT_MONITOR,
           PUB_ARA_DIA_MONITOR_REPORT_MONITOR_ACTION


   


   =========
   Test case
   =========

      - **Testcase : Verify that StateManagement on InitMonitor method via DiagMonitorMockApp**

      +----------------------------------------------------------------------------+---------------------------------------------------------------------+
      |                                Description                                 |                           Expected Result                           |
      +============================================================================+=====================================================================+
      | Start QNX machine.                                                         | diagmonitor plugin is loaded                                        |
      +----------------------------------------------------------------------------+---------------------------------------------------------------------+
      | Send init monitor trigger.                                                 | Init monitor called for specific Monitor Instance                   |
      +----------------------------------------------------------------------------+---------------------------------------------------------------------+




.. test_spec:: verify_that_statemanagement_on_initmonitor_method_via_diagmonitormockapp
   :id: TS_BINARY_DIAGNOSTIC_ERROR_REPORTING_INIT_MONITOR
   :status: accepted
   :tests: SWS_SM_EXT_00046, SC_STM_FGM, SWS_SM_00401, SWS_SM_EXT_00056, SWS_SM_EXT_00054,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_DIAGMONITOR,
           SB_LIB_STM_PROJECT_PLUGIN_FGM_DEFAULTFG,
           SB_LIB_STM_PROJECT_PLUGIN_FGM_MACHINEFG,
           SB_LIB_STM_PROJECT_PLUGIN_FGM_UPDATEFG ,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_DEFAULTFG,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_MACHINEFG,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_UPDATEFG

   :satisfied_by: BT_DIAGNOSTIC_ERROR_REPORTING


   =========
   Test case
   =========

    
      **Testcase : Verify that a failed FG State change request is reported to diagnostic monitor**

      +----------------------------------------------------------------------------+---------------------------------------------------------------------+
      |                                Description                                 |                           Expected Result                           |
      +============================================================================+=====================================================================+
      | Start QNX machine.                                                         | DiagMonitor plugin is loaded                                        |
      +----------------------------------------------------------------------------+---------------------------------------------------------------------+
      | Set state function group "DefautFg" to Off.                                | State of function group "DefaultFG" is Off                          |
      +----------------------------------------------------------------------------+---------------------------------------------------------------------+
      | Remove rb-stm-dummy-fg-app.                                                | The transition of DefaultFG is failed and report to                 |
      |                                                                            | diagnostic monitor                                                  |
      +----------------------------------------------------------------------------+---------------------------------------------------------------------+
      | Set state function group "DefautFg" to On.                                 | Setting function group "DefaultFG" to state "On" failed             |
      |                                                                            | after retrying 3 times and error event "kFailed" should be sent from|
      |                                                                            | DiagMonitor plugin                                                  |
      +----------------------------------------------------------------------------+---------------------------------------------------------------------+

   ==========
   Test setup
   ==========

      **Test case name : STM_Diagnostic_Error_Reporting_Interface_QT_PRP**

      .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============
      .. literalinclude:: /tests/VRTE_QT/VRTE_STM_Diagnostic_Error_Reporting_Interface_QT_PRP/STM_Diagnostic_Error_Reporting_Interface_QT_PRP.py
