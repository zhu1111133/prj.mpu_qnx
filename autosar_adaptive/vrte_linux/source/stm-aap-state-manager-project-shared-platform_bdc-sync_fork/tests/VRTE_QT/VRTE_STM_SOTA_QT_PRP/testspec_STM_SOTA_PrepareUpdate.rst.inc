.. test_spec:: unload_defaultfg_ext_if_plugin_when_prepare_update_is_called
   :id: TS_BINARY_STM_SOTA_PREPAREUPDATE_UNLOAD
   :status: accepted
   :tests: SWS_SM_91010, SWS_SM_00206,SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST

   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **UNLOAD DEFAULTFG EXT-IF PLUGIN WHEN PREPARE UPDATE IS CALLED**                                                                                     |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                                                                     |
   | #. The STM receives the **StartUpdate** request.                                                                                                     |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   | #. The UCM sends **PrepareUpdate** request to STM with "DefaultFG" as the function group.                                                            |
   | #. The STM unloads librb-sm-plugin-if-fg-defaultfg.so                                                                                                |
   | #. The STM accepts the PrepareUpdate request with code 0.                                                                                            |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. No update session is currently running (OSM state is **RUN**).                                                                                    |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+


.. test_spec:: unload_already_off_defaultfg_ext_if_plugin_when_prepare_update_is_called
   :id: TS_BINARY_STM_SOTA_PREPAREUPDATE_UNLOAD_ALREADY_OFF
   :status: accepted
   :tests: SWS_SM_91010, SWS_SM_00206,SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST

   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **UNLOAD ALREADY OFF DEFAULTFG EXT-IF PLUGIN WHEN PREPARE UPDATE IS CALLED**                                                                         |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                                                                     |
   | #. The STM receives the **StartUpdate** request.                                                                                                     |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   | #. The STM is notified that DefaultFG is set to Off.                                                                                                 |
   | #. The UCM sends **PrepareUpdate** request to STM with "DefaultFG" as the function group.                                                            |
   | #. The STM accepts the PrepareUpdate request with code 0.                                                                                            |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. No update session is currently running (OSM state is **RUN**).                                                                                    |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+

   ==========
   Test setup
   ==========

      **Test case name : STM_SOTA_PrepareUpdate**

      .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============

      **STM_SOTA_PrepareUpdate.py :**

        .. literalinclude:: /tests/VRTE_QT/VRTE_STM_SOTA_QT_PRP/STM_SOTA_PrepareUpdate.py