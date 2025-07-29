.. test_spec:: reject_stop_update_when_no_update_session_is_running
   :id: TS_BINARY_DYNAMICSOTA_NEGATIVE_RESPONSE_STOP_NO_UPDATE
   :status: accepted
   :tests: SWS_SM_91010, SWS_SM_91017, SWS_SM_00005 ,SWS_SM_00208, SWS_SM_EXT_00006, SWS_SM_EXT_00009, SWS_SM_EXT_00011, SWS_SM_EXT_00074, SWS_SM_EXT_00075, SWS_SM_EXT_00076 ,SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **REJECT STOP UPDATE WHEN NO UPDATE SESSION IS RUNNING**                                                                                             |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends the **StopUpdate** message.                                                                                                         |
   | #. The STM receives the **StopUpdate** message.                                                                                                      |
   | #. The STM rejects the StopUpdate request.                                                                                                           |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. No update session is currently running (OSM state is **RUN**).                                                                                    |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **POST CONDITION:**                                                                                                                                  |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. No update session is currently running (OSM state is **RUN**).                                                                                    |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+


.. test_spec:: reject_prepare_update_when_one_of_the_function_groups_is_unknown
   :id: TS_BINARY_DYNAMICSOTA_NEGATIVE_RESPONSE_PREPARE_UNKNOWN_FG
   :status: accepted
   :tests: SWS_SM_91010, SWS_SM_91017, SWS_SM_00005 ,SWS_SM_00208, SWS_SM_EXT_00006, SWS_SM_EXT_00009, SWS_SM_EXT_00011, SWS_SM_EXT_00074, SWS_SM_EXT_00075, SWS_SM_EXT_00076 ,SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **REJECT PREPARE UPDATE WHEN ONE OF THE FUNCTION GROUPS IS UNKNOWN**                                                                                 |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                                                                     |
   | #. The STM receives the **StartUpdate** request.                                                                                                     |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   | #. The UCM sends **PrepareUpdate** request to STM with "UndefinedTestFG" and "DefaultFG" as function groups.                                         |
   | #. The STM rejects the PrepareUpdate request with code 7.                                                                                            |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. No update session is currently running (OSM state is **RUN**).                                                                                    |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+


.. test_spec:: reject_verify_update_when_one_of_the_function_groups_is_unknown
   :id: TS_BINARY_DYNAMICSOTA_NEGATIVE_RESPONSE_VERIFY_UNKNOWN_FG
   :status: accepted
   :tests: SWS_SM_91010, SWS_SM_91017, SWS_SM_00005 ,SWS_SM_00208, SWS_SM_EXT_00006, SWS_SM_EXT_00009, SWS_SM_EXT_00011, SWS_SM_EXT_00074, SWS_SM_EXT_00075, SWS_SM_EXT_00076 ,SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **REJECT VERIFY UPDATE WHEN ONE OF THE FUNCTION GROUPS IS UNKNOWN**                                                                                  |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                                                                     |
   | #. The STM receives the **StartUpdate** request.                                                                                                     |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   | #. The UCM sends **VerifyUpdate** request to STM with "UndefinedTestFG" as function group.                                                           |
   | #. The STM rejects the VerifyUpdate request with code 6.                                                                                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. No update session is currently running (OSM state is **RUN**).                                                                                    |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+


.. test_spec:: reject_prepare_rollback_when_one_of_the_function_groups_is_unknown
   :id: TS_BINARY_DYNAMICSOTA_NEGATIVE_RESPONSE_ROLLBACK_UNKNOWN_FG
   :status: accepted
   :tests: SWS_SM_91010, SWS_SM_91017, SWS_SM_00005 ,SWS_SM_00208, SWS_SM_EXT_00006, SWS_SM_EXT_00009, SWS_SM_EXT_00011, SWS_SM_EXT_00074, SWS_SM_EXT_00075, SWS_SM_EXT_00076 ,SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **REJECT PREPARE ROLLBACK WHEN ONE OF THE FUNCTION GROUPS IS UNKNOWN**                                                                               |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                                                                     |
   | #. The STM receives the **StartUpdate** request.                                                                                                     |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   | #. The UCM sends **PrepareRollback** request to STM with "UndefinedTestFG" as function group.                                                        |
   | #. The STM rejects the PrepareRollback request with code 8.                                                                                          |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. No update session is currently running (OSM state is **RUN**).                                                                                    |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+


.. test_spec:: reject_prepare_update_when_one_of_the_function_groups_is_machinefg
   :id: TS_BINARY_DYNAMICSOTA_NEGATIVE_RESPONSE_PREPARE_MACHINEFG
   :status: accepted
   :tests: SWS_SM_91010, SWS_SM_91017, SWS_SM_00005 ,SWS_SM_00208, SWS_SM_EXT_00006, SWS_SM_EXT_00009, SWS_SM_EXT_00011, SWS_SM_EXT_00074, SWS_SM_EXT_00075, SWS_SM_EXT_00076 ,SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **REJECT PREPARE UPDATE WHEN ONE OF THE FUNCTION GROUPS IS MACHINEFG**                                                                               |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                                                                     |
   | #. The STM receives the **StartUpdate** request.                                                                                                     |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   | #. The UCM sends **PrepareUpdate** request to STM with "MachineFG" as one of the function groups.                                                    |
   | #. The STM rejects the PrepareRollback request with code 5.                                                                                          |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. No update session is currently running (OSM state is **RUN**).                                                                                    |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+

.. test_spec:: reject_prepare_update_when_one_of_the_function_groups_is_platformfg
   :id: TS_BINARY_DYNAMICSOTA_NEGATIVE_RESPONSE_PREPARE_PLATFORMFG
   :status: accepted
   :tests: SWS_SM_91010, SWS_SM_91017, SWS_SM_00005 ,SWS_SM_00208, SWS_SM_EXT_00006, SWS_SM_EXT_00009, SWS_SM_EXT_00011, SWS_SM_EXT_00074, SWS_SM_EXT_00075, SWS_SM_EXT_00076 ,SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **REJECT PREPARE UPDATE WHEN ONE OF THE FUNCTION GROUPS IS PLATFORMFG**                                                                              |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                                                                     |
   | #. The STM receives the **StartUpdate** request.                                                                                                     |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   | #. The UCM sends **PrepareUpdate** request to STM with "PlatformFG" as one of the function groups.                                                   |
   | #. The STM rejects the PrepareRollback request with code 5.                                                                                          |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. No update session is currently running (OSM state is **RUN**).                                                                                    |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+


.. test_spec:: reject_verify_update_when_one_of_the_function_groups_is_machinefg
   :id: TS_BINARY_DYNAMICSOTA_NEGATIVE_RESPONSE_VERIFY_MACHINEFG
   :status: accepted
   :tests: SWS_SM_91010, SWS_SM_91017, SWS_SM_00005 ,SWS_SM_00208, SWS_SM_EXT_00006, SWS_SM_EXT_00009, SWS_SM_EXT_00011, SWS_SM_EXT_00074, SWS_SM_EXT_00075, SWS_SM_EXT_00076 ,SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **REJECT VERIFY UPDATE WHEN ONE OF THE FUNCTION GROUPS IS MACHINEFG**                                                                                |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                                                                     |
   | #. The STM receives the **StartUpdate** request.                                                                                                     |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   | #. The UCM sends **VerifyUpdate** request to STM with "MachineFG" as one of the function groups.                                                     |
   | #. The STM rejects the VerifyUpdate request with code 5.                                                                                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. No update session is currently running (OSM state is **RUN**).                                                                                    |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+

.. test_spec:: reject_verify_update_when_one_of_the_function_groups_is_platformfg
   :id: TS_BINARY_DYNAMICSOTA_NEGATIVE_RESPONSE_VERIFY_PLATFORMFG
   :status: accepted
   :tests: SWS_SM_91010, SWS_SM_91017, SWS_SM_00005 ,SWS_SM_00208, SWS_SM_EXT_00006, SWS_SM_EXT_00009, SWS_SM_EXT_00011, SWS_SM_EXT_00074, SWS_SM_EXT_00075, SWS_SM_EXT_00076 ,SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **REJECT VERIFY UPDATE WHEN ONE OF THE FUNCTION GROUPS IS PLATFORMFG**                                                                               |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                                                                     |
   | #. The STM receives the **StartUpdate** request.                                                                                                     |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   | #. The UCM sends **VerifyUpdate** request to STM with "PlatformFG" as one of the function groups.                                                    |
   | #. The STM rejects the VerifyUpdate request with code 5.                                                                                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. No update session is currently running (OSM state is **RUN**).                                                                                    |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+

.. test_spec:: reject_rollback_update_when_one_of_the_function_groups_is_machinefg
   :id: TS_BINARY_DYNAMICSOTA_NEGATIVE_RESPONSE_ROLLBACK_MACHINEFG
   :status: accepted
   :tests: SWS_SM_91010, SWS_SM_91017, SWS_SM_00005 ,SWS_SM_00208, SWS_SM_EXT_00006, SWS_SM_EXT_00009, SWS_SM_EXT_00011, SWS_SM_EXT_00074, SWS_SM_EXT_00075, SWS_SM_EXT_00076 ,SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **REJECT PREPARE ROLLBACK WHEN ONE OF THE FUNCTION GROUPS IS MACHINEFG**                                                                             |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                                                                     |
   | #. The STM receives the **StartUpdate** request.                                                                                                     |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   | #. The UCM sends **PrepareRollback** request to STM with "MachineFG" as one of the function groups.                                                  |
   | #. The STM rejects the PrepareRollback request with code 5.                                                                                          |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. No update session is currently running (OSM state is **RUN**).                                                                                    |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+

.. test_spec:: reject_rollback_update_when_one_of_the_function_groups_is_platformfg
   :id: TS_BINARY_DYNAMICSOTA_NEGATIVE_RESPONSE_ROLLBACK_PLATFORMFG
   :status: accepted
   :tests: SWS_SM_91010, SWS_SM_91017, SWS_SM_00005 ,SWS_SM_00208, SWS_SM_EXT_00006, SWS_SM_EXT_00009, SWS_SM_EXT_00011, SWS_SM_EXT_00074, SWS_SM_EXT_00075, SWS_SM_EXT_00076 ,SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **REJECT PREPARE ROLLBACK WHEN ONE OF THE FUNCTION GROUPS IS PLATFORMFG**                                                                            |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                                                                     |
   | #. The STM receives the **StartUpdate** request.                                                                                                     |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   | #. The UCM sends **PrepareRollback** request to STM with "PlatformFG" as one of the function groups.                                                 |
   | #. The STM rejects the PrepareRollback request with code 5.                                                                                          |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. No update session is currently running (OSM state is **RUN**).                                                                                    |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+

   ==========
   Test setup
   ==========

      **Test case name : STM_SOTA_NegativeResponse**

      .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============

      **STM_SOTA_NegativeResponse.py :**

        .. literalinclude:: /tests/VRTE_BT/VRTE_STM_SOTA_BT_PRP/STM_SOTA_NegativeResponse.py

