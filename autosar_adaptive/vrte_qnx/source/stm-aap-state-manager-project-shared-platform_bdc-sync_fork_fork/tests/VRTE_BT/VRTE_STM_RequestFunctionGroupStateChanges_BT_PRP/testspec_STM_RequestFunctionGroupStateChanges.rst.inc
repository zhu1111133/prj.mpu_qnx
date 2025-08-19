.. test_spec:: adaptive_application_requests_default_function_group_state_change_and_gets_notified_on_the_change
   :id: TS_BINARY_REQUEST_FG_STATE_CHANGE_DEFAULT_FG_STATE_CHANGE
   :status: accepted
   :tests: SWS_SM_00001, 
           SWS_SM_00006, 
           SWS_SM_00400, 
           SWS_SM_00401, 
           SWS_SM_91009, 
           SWS_SM_91003



   =========
   Test case
   =========

   +--------------------------------------------------------------------------------------------------------------------------------+
   |  **ADAPTIVE APPLICATION REQUESTS DEFAULT FUNCTION GROUP STATE CHANGE AND GETS NOTIFIED ON THE CHANGE**                         |
   +================================================================================================================================+
   | **ACTOR:** Adaptive Application                                                                                                |
   +--------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE:** Application sends state change request for DefaultFG from On-->Off, Off-->On, On-->Standby and On-->On           |
   +--------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                |
   +--------------------------------------------------------------------------------------------------------------------------------+
   | #. The Application requests DefaultFG State **Off**                                                                            |
   | #. The STM receives the DefaultFG State **Off** request.                                                                       |
   | #. The STM sends the request to ExM via ExecutionClient Interface.                                                             |
   | #. The STM receives the response from ExM about state transition of DefaultFG **Off** successfully                             |
   | #. The STM sets the function group state of DefaultFG **Off**                                                                  |
   | #. The STM notifies the Application that the DefaultFG State **Off** request succeeds.                                         |
   | #. The Application requests DefaultFG State **On**                                                                             |
   | #. The STM receives the DefaultFG State **On** request.                                                                        |
   | #. The STM sends the request to ExM via ExecutionClient Interface.                                                             |
   | #. The STM receives the response from ExM about state transition of DefaultFG **On** successfully                              |
   | #. The STM sets the function group state of DefaultFG **On**                                                                   |
   | #. The STM notifies the Application that the DefaultFG State **On** request succeeds.                                          |
   | #. The Application requests DefaultFG State **Standby**.                                                                       |
   | #. The STM receives the DefaultFG State **Standby** request.                                                                   |
   | #. The STM rejects the request because the DefaultFG state **Standby** does not define in the state list of DefaultFG          |
   | #. The STM notifies the Application that the DefaultFG State **Standby** request fails.                                        |
   | #. The Application requests DefaultFG State **On** while DefaultFG State is **On**                                             |
   | #. The STM receives the DefaultFG State **On** request.                                                                        |
   | #. The STM rejects the request because the current DefaultFG state is same with the state of the request.                      |
   | #. The STM notifies the Application that the DefaultFG State **On** request fails.                                             |
   +--------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                             |
   +--------------------------------------------------------------------------------------------------------------------------------+
   | OSM state is **RUN**.                                                                                                          |
   +--------------------------------------------------------------------------------------------------------------------------------+


.. test_spec:: adaptive_application_requests_machinefg_state_change_from_on_to_restart_and_gets_notified_on_the_change
   :id: TS_BINARY_REQUEST_FG_STATE_CHANGE_MACHINE_FG_TO_RESTART
   :status: accepted
   :tests: SWS_SM_00001, 
           SWS_SM_00006, 
           SWS_SM_00400, 
           SWS_SM_00401, 
           SWS_SM_91009, 
           SWS_SM_91003


   =========
   Test case
   =========

   +--------------------------------------------------------------------------------------------------------------------------------+
   |  **ADAPTIVE APPLICATION REQUESTS MACHINEFG STATE CHANGE FROM ON TO RESTART AND GETS NOTIFIED ON THE CHANGE**                   |
   +================================================================================================================================+
   | **ACTOR:** Adaptive Application                                                                                                |
   +--------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE:** Application sends state change request for DefaultFG from On-->Restart                                           |
   +--------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                |
   +--------------------------------------------------------------------------------------------------------------------------------+
   | #. The Application requests MachineFG State **Restart**                                                                        |
   | #. The STM receives the MachineFG State **Restart** request.                                                                   |
   | #. The STM sends the request to ExM via ExecutionClient Interface.                                                             |
   | #. The STM receives the response from ExM about state transition of MachineFG **Restart** successfully                         |
   | #. The STM sets the function group state of MachineFG **Restart**                                                              |
   | #. The STM receives the MachineFG State **RestartOS** request.                                                                 |
   | #. The STM sends the request to ExM via ExecutionClient Interface.                                                             |
   | #. The STM receives the response from ExM about state transition of MachineFG **RestartOS** successfully                       |
   | #. The STM sets the function group state of MachineFG **RestartOS**                                                            |
   | #. The STM notifies the Application that the MachineFG State **Restart** request succeeds.                                     |
   | #. The QNX domain restarts                                                                                                     |
   +--------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                             |
   +--------------------------------------------------------------------------------------------------------------------------------+
   | OSM state is **RUN**.                                                                                                          |
   +--------------------------------------------------------------------------------------------------------------------------------+


.. test_spec:: adaptive_application_requests_machinefg_state_change_from_on_to_shutdown_and_gets_notified_on_the_change
   :id: TS_BINARY_REQUEST_FG_STATE_CHANGE_MACHINEFG_TO_SHUTDOWN
   :status: accepted
   :tests: SWS_SM_00001, 
           SWS_SM_00006, 
           SWS_SM_00400, 
           SWS_SM_00401, 
           SWS_SM_91009, 
           SWS_SM_91003


   =========
   Test case
   =========

   +--------------------------------------------------------------------------------------------------------------------------------+
   |  **ADAPTIVE APPLICATION REQUESTS MACHINEFG STATE CHANGE FROM ON TO SHUTDOWN AND GETS NOTIFIED ON THE CHANGE**                  |
   +================================================================================================================================+
   | **ACTOR:** Adaptive Application                                                                                                |
   +--------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE:** Application sends state change request for DefaultFG from On-->Shutdown                                          |
   +--------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                |
   +--------------------------------------------------------------------------------------------------------------------------------+
   | #. The Application requests MachineFG State **Shutdown**                                                                       |
   | #. The STM receives the MachineFG State **Shutdown** request.                                                                  |
   | #. The STM sends the request to ExM via ExecutionClient Interface.                                                             |
   | #. The STM receives the response from ExM about state transition of MachineFG **ShutdownOS** successfully                      |
   | #. The STM sets the function group state of MachineFG **Shutdown**                                                             |
   | #. The STM receives the MachineFG State **ShutdownOS** request.                                                                |
   | #. The STM sends the request to ExM via ExecutionClient Interface.                                                             |
   | #. The STM receives the response from ExM about state transition of MachineFG **ShutdownOS** successfully                      |
   | #. The STM sets the function group state of MachineFG **ShutdownOS**                                                           |
   | #. The STM notifies the Application that the MachineFG State **Shutdown** request succeeds.                                    |
   | #. The QNX domain shutdowns                                                                                                    |
   +--------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                             |
   +--------------------------------------------------------------------------------------------------------------------------------+
   | OSM state is **RUN**.                                                                                                          |
   +--------------------------------------------------------------------------------------------------------------------------------+


.. test_spec:: translation_state_of_default_function_group_fails
   :id: TS_BINARY_REQUEST_FG_STATE_CHANGE_UNKNOWN_STATE_OF_DEFAULT_FG
   :status: accepted
   :tests: SWS_SM_00001, 
           SWS_SM_00006, 
           SWS_SM_00400, 
           SWS_SM_00401, 
           SWS_SM_91009, 
           SWS_SM_91003


   =========
   Test case
   =========

   +---------------------------------------------------------------------------------------------------------------------------------------------+
   |  **TRANSLATION STATE OF DEFAULT FUNCTION GROUP FAILS **                                                                                     |
   +=============================================================================================================================================+
   | **ACTOR:** Adaptive Application                                                                                                             |
   +---------------------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE:** Application sends state change request for DefaultFG from Off-->On, this translation state fails, DefaultFG state keeps "Off" |
   +---------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                             |
   +---------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The Application requests DefaultFG State **Off**                                                                                         |
   | #. The STM receives the DefaultFG State **Off** request.                                                                                    |
   | #. The STM sends the request to ExM via ExecutionClient Interface.                                                                          |
   | #. The STM receives the response from ExM about state transition of DefaultFG **Off** successfully                                          |
   | #. The STM sets the function group state of DefaultFG **Off**                                                                               |
   | #. The STM notifies the Application that the DefaultFG State **Off** request succeeds.                                                      |
   | #. The Application requests DefaultFG State **On**                                                                                          |
   | #. The STM receives the DefaultFG State **On** request.                                                                                     |
   | #. The STM sends the request to ExM via ExecutionClient Interface.                                                                          |
   | #. The STM receives the response from ExM about state transition of DefaultFG **On** unsuccessfully                                         |
   | #. The STM tries to send the request to ExM via ExecutionClient Interface three times and all of them fails                                 |
   | #. The STM notifies the Application that the DefaultFG State **On** request fails                                                           |
   | #. The STM sends the event to diagnostic monitor to inform the failure of the transition state                                              |
   +---------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                          |
   +---------------------------------------------------------------------------------------------------------------------------------------------+
   | OSM state is **RUN**.                                                                                                                       |
   +---------------------------------------------------------------------------------------------------------------------------------------------+


   =========
   Test case
   =========

   +---------------------------------------------------------------------------------------------------------------------------------------------+
   |  **HANDLE MULTIPLE FUNCTION GROUP STATE CHANGE REQUESTS IN PARALLEL**                                                                       |
   +=============================================================================================================================================+
   | **ACTOR:** Adaptive Application                                                                                                             |
   +---------------------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE:** Application sends state change requests for FooFG, BarFG, and FooBarFG from Off-->On                                          |
   +---------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                             |
   +---------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The Application requests FooFG, BarFG, and FooBarFG states **On** at the same time (in three different threads)                          |
   | #. The STM receives the state change requests.                                                                                              |
   | #. The STM sends the requests to ExM via ExecutionClient Interface.                                                                         |
   | #. The STM receives the response from ExM about successful state transition of the requested function groups.                               |
   +---------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                          |
   +---------------------------------------------------------------------------------------------------------------------------------------------+
   | OSM state is **RUN**.                                                                                                                       |
   | Used dummy function groups are loaded successfully.                                                                                         |
   +---------------------------------------------------------------------------------------------------------------------------------------------+

.. test_spec:: test_parallel_state_change_requests
   :id: TS_BINARY_PARALLEL_STATE_CHANGE_REQUESTS
   :status: accepted
   :tests: SWS_SM_00001,
           SWS_SM_00005,
           SWS_SM_00006,
           SB_EXE_STM

   ==========
   Test setup
   ==========
      **Test case name : STM_RequestFunctionGroupStateChanges_BT_PRP**

      .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============

      **STM_RequestFunctionGroupStateChanges_BT_PRP.py :**

        .. literalinclude:: /tests/VRTE_BT/VRTE_STM_RequestFunctionGroupStateChanges_BT_PRP/STM_RequestFunctionGroupStateChanges_BT_PRP.py