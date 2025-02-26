.. test_spec:: verify_that_a_new_component_is_registered_at_statemanagement_during_runtime
   :id: TS_BINARY_OSM_STATE_CHANGE_TIMEOUT
   :status: accepted
   :tests: SWS_SM_EXT_00041, SWS_SM_EXT_00042, SWS_SM_EXT_00043, SWS_SM_EXT_00020,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_OSMSTATENOTIFIER,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHMRECOVERYACTION,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_TRIGGERIN_GENERIC,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_DIAGCONVERSATION,
           PUB_ARA_STM_TRIGGEROUT_OSM_STATE_NOTIFIER,
           PUB_ARA_STM_TRIGGERIN_INTERNAL_STATE_REQUEST,
           PUB_ARA_DIA_CONVERSATION_ACTIVITY_STATUS



   =========
   Test case
   =========
   
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **OSM SYSTEM STATE CHANGES TIMEOUTS**                                                                                                                |
   +======================================================================================================================================================+
   | **ACTOR:** Adaptive Application, ExampleComponent                                                                                                    |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The Application requests **MemoryTest** state for Component.                                                                                      |
   | #. The STM receives the **MemoryTest** state request for Component.                                                                                  |
   | #. The STM sends Component to **MemoryTest** state.                                                                                                  |
   | #. The Component accept request and responds its new state as **MemoryTest**.                                                                        |
   | #. The Component set Env variable COMPONENTSTATENOCONFIRM is set 1                                                                                   |
   | #. The STM finalizes Component state change request procedure successfully                                                                           |   
   | #. The Application requests **Shutdown** state for Component.                                                                                        |
   | #. The STM receives the **Shutdown** state request for Component.                                                                                    |
   | #. The STM sends Component to **Shutdown** state.                                                                                                    |
   | #. The Component accept request and but not responds to **EV_CM_ALL_COMP_OSM_PREPARE_SHUTDOWN**.                                                     |
   | #. The OSM doesn't receive event "cm::EV_CM_ALL_COMP_OSM_PREPARE_SHUTDOWN"                                                                           |
   | #. After 30 seconds, OSM forced to change from PREPARE_SHUTDOWN to SHUTDOWN successfully                                                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. OSM state is **RUN**.                                                                                                                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   
   ============
   Test Design
   ============

      This test verifies that OSM enforces a Shutdown  after a given timeout in case a Component does not respond to kOff

      Used Methods to determine the test content:

      - Requirement based Test

   ==========
   Test setup
   ==========

      **Test case name : VRTE_STM_OSM_State_Change_Timeout_QT_PRP**

      .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============

      .. literalinclude:: /tests/VRTE_QT/VRTE_STM_OSM_State_Change_Timeout_QT_PRP/STM_OSM_State_Change_Timeout_QT_PRP.py

   ================
   Expected results
   ================

      OSM doesn't receive event "cm::EV_CM_ALL_COMP_OSM_PREPARE_SHUTDOWN".
      After ``timeoutvalue`` 30 seconds, OSM forced to change from PREPARE_SHUTDOWN to SHUTDOWN.
