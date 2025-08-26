.. test_spec:: ComponentStateChangeRequest_timeout
   :id: TS_BINARY_COMPONENT_STATE_CHANGE_TIMEOUT_ENFORCE
   :status: accepted
   :tests: SWS_SM_EXT_00018,
           SWS_SM_EXT_00021,
           SWS_SM_EXT_00025,
           SWS_SM_EXT_00030,
           SWS_SM_EXT_00031,
           SB_LIB_STM_PROJECT_PLUGIN_CM_EXAMPLECOMPONENT,
           SB_LIB_STM_PROJECT_PLUGIN_CM_LOOKUPDEFAULT,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_COMPSTATE_REQUEST,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_COMPSTATE_STATUS,
           PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
           PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_STATUS



   =========
   Test case
   =========

   +---------------------------------------------------------------------------------------------------------------+
   | **ComponentStateChange_TimeOut_Enforce**                                                                      |
   +===============================================================================================================+
   | **ACTOR:** Example Mock App - Use ExampleApp to trigger a State change Request                                |
   +---------------------------------------------------------------------------------------------------------------+
   | **USE CASE**   This test verifies that a Component State change request which is not responded by a component |
   | will be performed after a configured timeout - 5 seconds                                                      |
   +---------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                               |
   +---------------------------------------------------------------------------------------------------------------+
   | #. set environment variable to emulate "no confirmation" at ExampleApplication                                |
   | #. Request a Component State change from ExamleApp via ComponentClient Interface                              |
   | #. State will be changed from ComponentState Run to Update                                                    |
   | #. With respect to the environemnt variable - No Reaction - No State change happens for 131 seconds           |
   | #. after a timeout the requested state is enforced in Componant Manager internally to the new state.          |
   | #. Errortrace is provided                                                                                     |
   +---------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                            |
   +---------------------------------------------------------------------------------------------------------------+
   | #. OSM state is in RUN state.                                                                                 |
   | #. StartupFinished Reached.                                                                                   |
   +---------------------------------------------------------------------------------------------------------------+

   ==========
   Test setup
   ==========

      **Test case name : STM_ComponentState_Timeout_Retry_BT_PRP**

        .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============

      **STM_ComponentState_Timeout_Retry_BT_PRP.py :**

        .. literalinclude:: /tests/VRTE_BT/VRTE_STM_ComponentState_Timeout_Retry_BT_PRP/STM_ComponentState_Timeout_Retry_BT_PRP.py