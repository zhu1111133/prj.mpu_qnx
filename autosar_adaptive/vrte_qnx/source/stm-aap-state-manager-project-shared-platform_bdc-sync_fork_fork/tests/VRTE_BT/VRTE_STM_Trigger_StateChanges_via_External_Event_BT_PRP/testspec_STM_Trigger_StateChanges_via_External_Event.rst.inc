.. test_spec:: adaptive_application_requests_osm_state_change_and_gets_notification
   :id: TS_BINARY_TRIGGER_STATE_CHANGES_VIA_EXTERNAL_EVENT_OSM_STATE_CHANGE
   :status: accepted
   :tags: test_req_based
   :tests: SWS_SM_00020,
           SWS_SM_00021,
           SWS_SM_91001,
           SWS_SM_91007,
           SWS_SM_91002

Note: PUB_ARA_STM_TRIGGEROUT_OSM_STATE_NOTIFIER does no longer exists.

**Test Design**

      | This test checks if OperationalStateManger is performing tranistions based on external triggers
      | DummyApp requests different OSM states at StateManagement
      | Expected result: All requests are accepted, OSM states change accordingly and result is reported on notifier interface

   **Test Details**

   .. uml::
   
      participant DummyApp order 1
      box StateManagement #LightBlue
      participant OSM_triggerin_IF order 2
      participant OSM_notifier_IF order 3
      participant OSM order 5
      end box

      STM -[#Black]> STM: 'StartupFinished Reached'

      group Test execution
      DummyApp -[#black]> OSM_triggerin_IF: Diagnostic
      OSM_triggerin_IF -[#black]> OSM: Diagnostic
      OSM -[#black]> OSM: Exit Run
      OSM -[#black]> OSM: enter Diagnostic
      OSM -[#black]> OSM_notifier_IF: Diagnostic

      DummyApp -[#black]> OSM_triggerin_IF: Run
      OSM_triggerin_IF -[#black]> OSM: Run
      OSM -[#black]> OSM: Exit Run
      OSM -[#black]> OSM: enter Run
      OSM -[#black]> OSM_notifier_IF: Run
 
      DummyApp -[#black]> OSM_triggerin_IF: Calibrate
      OSM_triggerin_IF -[#black]> OSM: Calibrate
      OSM -[#black]> OSM: Exit Calibrate
      OSM -[#black]> OSM: enter Calibrate
      OSM -[#black]> OSM_notifier_IF: Calibrate

      DummyApp -[#black]> OSM_triggerin_IF: Run
      OSM_triggerin_IF -[#black]> OSM: Run
      OSM -[#black]> OSM: Exit Run
      OSM -[#black]> OSM: enter Run
      OSM -[#black]> OSM_notifier_IF: Run
      end group
