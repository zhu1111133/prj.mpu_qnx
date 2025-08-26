.. test_spec:: verify_update_successfull_after_start_update_session_and_prepare_update
   :id: TS_BINARY_DYNAMICSOTA_VERIFY_UPDATE_SUCCESS
   :status: accepted
   :tests: SWS_SM_00207, SWS_SM_EXT_00008, SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **VERIFY UPDATE SUCCESSFULL AFTER START UPDATE SESSION AND PREPARE UPDATE**                                                                          |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE**  VerifyUpdate is successfull when correctly calling StartUpdateSession and PrepareUpdate before.                                        |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                                                                     |
   | #. The STM receives the **StartUpdate** message.                                                                                                     |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   | #. The UCM sends **PrepareUpdate** request to STM with "DefaultFG" as the function group.                                                            |
   | #. The STM unloads librb-sm-plugin-if-fg-defaultfg.so                                                                                                |
   | #. The STM accepts the PrepareUpdate request with code 0.                                                                                            |
   | #. The UCM sends **VerifyUpdate** request to STM with "DefaultFG" as the function group.                                                             |
   | #. The STM loads librb-sm-plugin-if-fg-defaultfg.so                                                                                                  |
   | #. The STM accepts the VerifyUpdate request with code 0.                                                                                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. StartupFinished Reached and OSM state is **RUN**                                                                                                  |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+


.. test_spec:: verify_update_fails_without_preceeding_prepare_update
   :id: TS_BINARY_DYNAMICSOTA_VERIFY_UPDATE_WITHOUT_PREPARE
   :status: accepted
   :tests: SWS_SM_00207, SWS_SM_EXT_00008, SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **VERIFY UPDATE FAILS WITHOUT PRECEEDING PREPARE UPDATE**                                                                                            |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE**  VerifyUpdate without preceeding PrepareUpate will return an error.                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                                                                     |
   | #. The STM receives the **StartUpdate** message.                                                                                                     |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   | #. The UCM sends **VerifyUpdate** request to STM with "DefaultFG" as function group.                                                                 |
   | #. The STM rejects the VerifyUpdate request with code 6.                                                                                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. StartupFinished Reached and OSM state is **RUN**                                                                                                  |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+


.. test_spec:: verify_update_fails_with_unknown_function_group
   :id: TS_BINARY_DYNAMICSOTA_VERIFY_UPDATE_FAIL_UNKNOWN_FG
   :status: accepted
   :tests: SWS_SM_00207, SWS_SM_EXT_00008, SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **VERIFY UPDATE FAILS WITH UNKNOWN FUNCTION GROUP**                                                                                                  |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE**  VerifyUpdate fails when the function group is not known.                                                                               |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                                                                     |
   | #. The STM receives the **StartUpdate** message.                                                                                                     |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   | #. The UCM sends **VerifyUpdate** request to STM with "UndefinedTestFG as function group.                                                            |
   | #. The STM rejects the VerifyUpdate request with code 6.                                                                                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. StartupFinished Reached and OSM state is **RUN**                                                                                                  |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+

   ==========
   Test setup
   ==========

      **Test case name : STM_SOTA_VerifyUpdate**

      .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============

      **STM_SOTA_VerifyUpdate.py :**

        .. literalinclude:: /tests/VRTE_QT/VRTE_STM_SOTA_QT_PRP/STM_SOTA_VerifyUpdate.py