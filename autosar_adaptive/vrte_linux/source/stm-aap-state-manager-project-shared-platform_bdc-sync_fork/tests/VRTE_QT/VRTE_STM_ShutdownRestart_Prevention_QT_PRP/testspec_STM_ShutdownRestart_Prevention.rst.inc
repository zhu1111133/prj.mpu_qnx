
 .. test_spec:: request_restart_and_shutdown_while_update_session_is_active_and_get_prevention
   :id: TS_BINARY_SHUTDOWN_RESTART_PREVENTION_DURING_UPDATE_SESSION_ACTIVE
   :status: accepted
   :tests: SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SB_LIB_STM_PROJECT_PLUGIN_OSM_FSM,
           SB_LIB_STM_PROJECT_PLUGIN_FGM_DEFAULTFG,
           SB_LIB_STM_PROJECT_PLUGIN_FGM_MACHINEFG,
           SB_LIB_STM_PROJECT_PLUGIN_FGM_UPDATEFG ,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_DEFAULTFG,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_MACHINEFG,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_UPDATEFG


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **TEST 001 REQUEST RESTART AND SHUTDOWN WHILE UPDATE SESSION IS ACTIVE AND GET PREVENTION**                                                          |
   +======================================================================================================================================================+
   | **ACTOR:** UpdateRequestProxyMockApp, ExampleApp                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. Request to start Update session to UpdateRequestProxyMockApp                                                                                      |
   | #. Trigger Restart to ExampleApp                                                                                                                     |
   | #. The STM sends failed notification                                                                                                                 |
   | #. The ExampleApp return error                                                                                                                       |
   | #. Trigger Shutdown to ExampleApp                                                                                                                    |
   | #. The STM sends failed notification                                                                                                                 |
   | #. The ExampleApp return error                                                                                                                       |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. Update session is active                                                                                                                          |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+


 .. test_spec:: request_restart_and_shutdown_while_diagnostic_session_is_active_and_get_prevention
   :id: TS_BINARY_SHUTDOWN_RESTART_PREVENTION_DURING_DIAGNOSTIC_SESSION_ACTIVE
   :status: accepted
   :tests: SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SB_LIB_STM_PROJECT_PLUGIN_OSM_FSM,
           SB_LIB_STM_PROJECT_PLUGIN_FGM_DEFAULTFG,
           SB_LIB_STM_PROJECT_PLUGIN_FGM_MACHINEFG,
           SB_LIB_STM_PROJECT_PLUGIN_FGM_UPDATEFG ,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_DEFAULTFG,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_MACHINEFG,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_FG_UPDATEFG


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **TEST 002 REQUEST RESTART AND SHUTDOWN WHILE DIAGNOSTIC SESSION IS ACTIVE AND GET PREVENTION**                                                      |
   +======================================================================================================================================================+
   | **ACTOR:** DiagMonitorMockApp, ExampleApp                                                                                                            |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. Request to start Diagnostic session to DiagMonitorMockApp                                                                                         |
   | #. Trigger Restart to ExampleApp                                                                                                                     |
   | #. The STM sends failed notification                                                                                                                 |
   | #. The ExampleApp return error                                                                                                                       |
   | #. Trigger Shutdown to ExampleApp                                                                                                                    |
   | #. The STM sends failed notification                                                                                                                 |
   | #. The ExampleApp return error                                                                                                                       |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. Diagnostic session is active                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+

   ==========
   Test setup
   ==========

   .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============

      **STM_ShutdownRestart_Prevention_QT_PRP.py :**

        .. literalinclude:: /tests/VRTE_QT/VRTE_STM_ShutdownRestart_Prevention_QT_PRP/STM_ShutdownRestart_Prevention_QT_PRP.py
