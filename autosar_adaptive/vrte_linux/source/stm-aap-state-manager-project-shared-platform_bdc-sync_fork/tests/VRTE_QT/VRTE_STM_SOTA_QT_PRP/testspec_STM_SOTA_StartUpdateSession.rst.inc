.. test_spec:: verify_that_stm_will_start_sota_update_session_successfully_when_received_startupdate_request_from_updaterequest_interface
   :id: TS_BINARY_DYNAMIC_SOTA_START_UPDATE_SESSION_REQUEST
   :status: accepted
   :tests:  SWS_SM_00209, SWS_SM_EXT_00001,  SWS_SM_EXT_00002, SWS_SM_EXT_00003, SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========

      - Testcase 1: Verify that STM will start SOTA Update session successfully when received StartUpdate request from UpdateRequest Interface.

      +----------------------------------------------------------------------------+---------------------------------------------------------------------+
      |                                Description                                 |                           Expected Result                           |
      +============================================================================+=====================================================================+
      | Start QNX machine.                                                         | OSM state is in RUN state                                           |
      +----------------------------------------------------------------------------+---------------------------------------------------------------------+
      | Send StartUpdate request via UpdateRequest interface.                      | STM received StartUpdate request                                    |
      |                                                                            | OSM state is changed to UPDATE state                                |
      |                                                                            | Shutdown request is prevented                                       |
      |                                                                            | Reset function group lists stored from previous update session      |
      |                                                                            | update_session flag is stored in persistency with value true        |
      |                                                                            | StartUpdate session is successful                                   |
      +----------------------------------------------------------------------------+---------------------------------------------------------------------+
      | Send restart machine request.                                              | Restart machine request is received but restart process is not      |
      |                                                                            | perform                                                             |
      +----------------------------------------------------------------------------+---------------------------------------------------------------------+
      | Send shutdown machine request.                                             | Shutdown machine request is received but shutdown process is not    |
      |                                                                            | perform                                                             |
      +----------------------------------------------------------------------------+---------------------------------------------------------------------+


.. test_spec:: verify_that_stm_will_reject_the_request_when_received_startupdate_request_when_update_session_is_on_going
   :id: TS_BINARY_DYNAMIC_SOTA_START_UPDATE_SESSION_REQUEST_REJECT_ONGOING
   :status: accepted
   :tests:  SWS_SM_00209, SWS_SM_EXT_00001,  SWS_SM_EXT_00002, SWS_SM_EXT_00003, SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========

      - Testcase 2: Verify that STM will reject the request when received StartUpdate request when Update session is on going.

      +----------------------------------------------------------------------------+---------------------------------------------------------------------+
      |                                Description                                 |                           Expected Result                           |
      +============================================================================+=====================================================================+
      | Start QNX machine.                                                         | OSM state is in RUN state                                           |
      +----------------------------------------------------------------------------+---------------------------------------------------------------------+
      | Send StartUpdate request via UpdateRequest interface the first time.       | STM received StartUpdate request                                    |
      |                                                                            | OSM state is changed to UPDATE state                                |
      |                                                                            | Shutdown request is prevented                                       |
      |                                                                            | Reset function group lists stored from previous update session      |
      |                                                                            | update_session flag is stored in persistency with value true        |
      |                                                                            | StartUpdate session is successfull                                  |
      +----------------------------------------------------------------------------+---------------------------------------------------------------------+
      | Send StartUpdate request via UpdateRequest interface the second time.      | STM received StartUpdate request                                    |
      |                                                                            | STM reject Update request                                           |
      +----------------------------------------------------------------------------+---------------------------------------------------------------------+

   ==========
   Test setup
   ==========

      **Test case name : STM_SOTA_StartUpdateSession**

      .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============

      **STM_SOTA_StartUpdateSession.py :**

        .. literalinclude:: /tests/VRTE_QT/VRTE_STM_SOTA_QT_PRP/STM_SOTA_StartUpdateSession.py