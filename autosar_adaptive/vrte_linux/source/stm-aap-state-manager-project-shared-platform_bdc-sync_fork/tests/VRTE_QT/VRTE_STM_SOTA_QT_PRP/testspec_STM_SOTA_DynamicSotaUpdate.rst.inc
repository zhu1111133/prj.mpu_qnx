.. test_spec:: Verify_that_Dynamic_SOTA_functionality_is_performed_properly
   :id: TS_BINARY_DYNAMIC_SOTA_UPDATE_FULL
   :status: accepted
   :tests: SWS_SM_00203,
           SWS_SM_00204,
           SWS_SM_00205, 
           SWS_SM_00206, 
           SWS_SM_00207, 
           SWS_SM_91018, 
           SWS_SM_91019, 
           SWS_SM_91016, 
           SWS_SM_EXT_00040, 
           SWS_SM_EXT_00007, 
           SWS_SM_EXT_00013, 
           SWS_SM_EXT_00014, 
           SWS_SM_EXT_00015, 
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST,
           PUB_ARA_STM_REQUESTUPDATE,
           PUB_ARA_STM_STOPUPDATE,
           PUB_ARA_STM_PREPAREUPDATE,
           PUB_ARA_STM_VERIFYUPDATE,
           PUB_ARA_STM_PREPAREROLLBACK,
           PUB_ARA_STM_RESETMACHINE,
           PUB_ARA_STM_PERSISTENCYHANDLER


   =========
   Test case
   =========

   +---------------------------------------------------------------------------------------------------------------+
   | **DYNAMIC SOTA UPDATE**                                                                                       |
   +===============================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management) - Use UpdateRequestMockApp to simulate UCM                   |
   +---------------------------------------------------------------------------------------------------------------+
   | **USE CASE**  Update of one Software Cluster with one function group `DefaultFG` in the UpdatedFGList.        |
   +---------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                               |
   +---------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                              |
   | #. The STM receives the **StartUpdate** request.                                                              |
   | #. The STM sets the OSM state to **UPDATE**.                                                                  |
   | #. Shutdown request is prevented                                                                              |
   | #. STM resets function group lists which stored from previous update session                                  |
   | #. The update_session flag is stored in persistency with value true                                           |
   | #. The STM informs the StartUpdate session is successful                                                      |
   | #. The UCM sends **PrepareUpdate** request to STM with UpdatedFGList is 'DefaultFG'                           |
   | #. The STM receives the **PrepareUpdate** request.                                                            |
   | #. DefaultFG state is set to Off.                                                                             |
   | #  Plugins of DefaultFG is unloaded.                                                                          |
   | #. The STM informs the PrepareUpdate session is successful                                                    |
   | #. The UCM sends **VerifyUpdate** request to STM with with UpdatedFGList is 'DefaultFG'                       |
   | #. The STM receives the **VerifyUpdate** request.                                                             |
   | #. The STM reloads ECU configuration                                                                          |
   | #. DefaultFG is persisted in the list FG_list_VerifyUpdate                                                    |
   | #. Plugins of DefaultFG is loaded.                                                                            |
   | #. DefaultFG interface is initialized.                                                                        |
   | #. DefaultFG function group is created                                                                        |
   | #. DefaultFG state is set Verify state                                                                        |
   | #. The STM informs the VerifyUpdate session is successful                                                     |
   | #. The UCM sends **StopUpdate** request to STM.                                                               |
   | #. The STM receives the **StopUpdate** request.                                                               |
   | #. The event **EV_EH_STOP_UPDATE** broadcasts to sub-components                                               |
   | #. The STM resets the shutdown prevention, shutdown is allowed                                                |
   | #. The STM sets the OSM state to **RUN**.                                                                     |
   | #. DefaultFG state is set On state                                                                            |
   | #. The event **EV_EH_STOP_UPDATE_SUCCESS** broadcasts to sub-components                                       |
   | #. The STM informs the StopUpdate session is successful                                                       |
   | #. The update_session flag in persistency is updated with value false                                         |
   | #. The FG_list_VerifyUpdate list in persistency is cleared                                                    |
   +---------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                            |
   +---------------------------------------------------------------------------------------------------------------+
   | #. OSM state is in RUN state.                                                                                 |
   | #. StartupFinished Reached.                                                                                   |
   +---------------------------------------------------------------------------------------------------------------+

   ==========
   Test setup
   ==========

      **Test case name : STM_SOTA_DynamicSotaUpdate**

      .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============

      **STM_SOTA_DynamicSotaUpdate.py :**

        .. literalinclude:: /tests/VRTE_QT/VRTE_STM_SOTA_QT_PRP/STM_SOTA_DynamicUpdate.py
