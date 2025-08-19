.. test_spec:: adaptive_application_requests_osm_state_change_and_gets_notification
   :id: TS_BINARY_TRIGGER_STATE_CHANGES_VIA_EXTERNAL_EVENT_OSM_STATE_CHANGE
   :status: accepted
   :tests: SWS_SM_00020, SWS_SM_00021, SWS_SM_91001, SWS_SM_91007, SWS_SM_91002, SWS_SM_91008, SWS_SM_EXT_00019, SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_TRIGGERIN_GENERIC


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **TEST 001 ADAPTIVE APPLICATION REQUESTS OSM STATE CHANGE AND GETS NOTIFICATION**                                                                    |
   +======================================================================================================================================================+
   | **ACTOR:** Adaptive Application                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The Application requests **DIAGNOSTIC** OSM State.                                                                                                |
   | #. The STM receives the **DIAGNOSTIC** OSM State request.                                                                                            |
   | #. The STM enters **DIAGNOSTIC** OSM state.                                                                                                          |
   | #. The STM notifies the Application that OSM state has changed to **DIAGNOSTIC**.                                                                    |
   | #. The Application requests **RUN** OSM state.                                                                                                       |
   | #. The STM receives the **RUN** OSM state request.                                                                                                   |
   | #. The STM enters **RUN** OSM state.                                                                                                                 |
   | #. The STM notifies the Application that OSM state has changed to **RUN**.                                                                           |
   | #. The Application requests **CALIBRATE** OSM State.                                                                                                 |
   | #. The STM receives the **CALIBRATE** OSM State request.                                                                                             |
   | #. The STM enters **CALIBRATE** OSM state.                                                                                                           |
   | #. The STM notifies the Application that OSM state has changed to **CALIBRATE**.                                                                     |
   | #. The Application requests **RUN** OSM state.                                                                                                       |
   | #. The STM receives the **RUN** OSM state request.                                                                                                   |
   | #. The STM enters **RUN** OSM state.                                                                                                                 |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. OSM state is **RUN**.                                                                                                                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+


.. test_spec:: adaptive_application_requests_a_component_state_and_component_state_is_changed
   :id: TS_BINARY_TRIGGER_STATE_CHANGES_VIA_EXTERNAL_EVENT_COMPONENT_STATE_CHANGE
   :status: accepted
   :tests: SWS_SM_00020, SWS_SM_00021, SWS_SM_91001, SWS_SM_91007, SWS_SM_91002, SWS_SM_91008, SWS_SM_EXT_00019, SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_TRIGGERIN_GENERIC


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **TEST 002 ADAPTIVE APPLICATION REQUESTS A COMPONENT STATE AND COMPONENT STATE IS CHANGED**                                                          |
   +======================================================================================================================================================+
   | **ACTOR:** Adaptive Application and Component                                                                                                        |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The Application requests **Off** state for Component.                                                                                             |
   | #. The STM receives the **Off** state request for Component.                                                                                         |
   | #. The STM sends Component to **Off** state.                                                                                                         |
   | #. The Component accept request and responds its new state as **Off**.                                                                               |
   | #. The STM finalizes Component state change request procedure successfully                                                                           |
   | #. The Application requests **On** state for Component.                                                                                              |
   | #. The STM receives the **On** State request for Component.                                                                                          |
   | #. The STM sends Component to **On** state.                                                                                                          |
   | #. The Component accept request and responds its new state as **On**.                                                                                |
   | #. The STM finalizes Component state change request procedure successfully                                                                           |
   | #. The Application requests **Update** state for Component.                                                                                          |
   | #. The STM receives the **Update** state request for Component.                                                                                      |
   | #. The STM sends Component to **Update** state.                                                                                                      |
   | #. The Component accept request and responds its new state as **Update**.                                                                            |
   | #. The STM finalizes Component state change request procedure successfully                                                                           |
   | #. The Application requests **MemoryTest** state for Component.                                                                                      |
   | #. The STM receives the **MemoryTest** state request for Component.                                                                                  |
   | #. The STM sends Component to **MemoryTest** state.                                                                                                  |
   | #. The Component accept request and responds its new state as **MemoryTest**.                                                                        |
   | #. The STM finalizes Component state change request procedure successfully                                                                           |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. OSM state is **RUN**.                                                                                                                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+

   ==========
   Test setup
   ==========

   .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============

      **STM_Trigger_StateChanges_via_External_Event_QT_PRP.py :**

        .. literalinclude:: /tests/VRTE_QT/VRTE_STM_Trigger_StateChanges_via_External_Event_QT_PRP/STM_Trigger_StateChanges_via_External_Event_QT_PRP.py
