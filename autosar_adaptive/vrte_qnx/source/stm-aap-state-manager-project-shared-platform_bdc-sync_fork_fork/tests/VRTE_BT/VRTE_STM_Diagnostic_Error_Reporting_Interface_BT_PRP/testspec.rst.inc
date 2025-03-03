.. test_spec:: verify_that_a_failed_fg_state_change_request_is_reported_to_diagnostic_monitor
   :id: TS_BINARY_DIAGNOSTIC_ERROR_REPORTING_FAIL_FG_STATE
   :status: accepted
   :tags: test_req_based
   :tests: SWS_SM_EXT_00054,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_DIAGMONITOR

   .. warning:: SWS_SM_00401 must be added again, once this BT is set to status accepted. #74029

   **Test Design**

      | This test checks if error reporting to DiagnosticMonitor interface is working correctly . DiagnosticMonitor is mocked.
      | StateManagement starts and registers FunctionGroups to DiagnosticMonitor. Later a FunctionGroup state change fails
      | Expected result: DiagnosticMonitor receives and accepts all reporting for failed FunctionGroup

   **Test Details**

   .. uml:: ./diagrams/DIAGNOSTIC_ERROR_REPORTING_FAIL_FG_STATE.puml


.. test_spec:: verify_that_statemanagement_on_initmonitor_method_via_diagmonitormockapp
   :id: TS_BINARY_DIAGNOSTIC_ERROR_REPORTING_INIT_MONITOR
   :status: accepted
   :tags: test_req_based
   :tests: SWS_SM_EXT_00054,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_DIAGMONITOR

   .. warning:: SWS_SM_00401 must be added again, once this BT is set to status accepted. #74029

   **Test Design**

      | This test checks if initialization of the DiagnosticMonitor interface is working correctly. DiagnosticMonitor is mocked.
      | StateManagement starts and registers FunctionGroups to DiagnosticMonitor.
      | Expected result: DiagnosticMonitor receives and accepts all registered FunctionGroups.

   **Test Details**

   .. uml:: ./diagrams/DIAGNOSTIC_ERROR_REPORTING_INIT_MONITOR.puml