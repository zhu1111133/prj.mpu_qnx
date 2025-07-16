.. test_spec:: AliveSupervision_IsRunningWithTwoClientsForFourCycles_AtLeastFourCheckpointsReportedAndNoErrorLogsArePrinted
   :id: TS_COMPONENT_SUPERVISIONHANDLER_FOUR_CLIENTS_PASS
   :status: draft
   :tags: test_req_based, test_interface
   :tests: SC_STM_SUPERVISION_HANDLER,
           SC_PLUGIN_INTERFACE_PHMREPORTER
           
   .. warning:: Add SWS_SM_EXT_00053 back, once the CT is fixed and set to status accepted. #67679

   **Test Design**

      | The componenttest performs tests for the alive supervision.
      | Start the Alive-Supervision with two registered clients
      | Expected result: "alive" checkpoint is periodically reported to the PHM.

   **Test Details**

   .. uml::

      participant SH_Component_Test as SH_CT
      participant PHM as PHM
      box StateManagement #LightBlue
      participant HeartbeatTimer as TM
      participant SH as SH #LightGreen
      participant AliveSupervision as AS #LightGreen
      participant EH as EH
      participant OSM as OSM
      participant SM as SM
      end box

      group Test execution
      SH_CT -> EH: registerClient(SH)

      SH_CT -> EH: registerClient(OSM, true)
      EH ->> SH: EV_EH_CLIENT_REGISTERED, OSM
      SH ->> AS: EV_EH_CLIENT_REGISTERED, OSM

      SH_CT -> EH: registerClient(SM, true)
      EH ->> SH: EV_EH_CLIENT_REGISTERED, SM
      SH ->> AS: EV_EH_CLIENT_REGISTERED, SM

      SH_CT -> EH: run()
      SH_CT -> OSM: run()
      SH_CT -> SM: run()

      SH_CT -> SH: run()

      SH ->> AS: EV_SH_HEARTBEAT_TIMER_EXPIRED

      loop 4 times
      AS -> AS: Start heartbeat timer

      AS ->> EH: EV_SH_ALIVE_TOKEN

      EH ->> OSM: EV_SH_ALIVE_TOKEN
      EH ->> SM: EV_SH_ALIVE_TOKEN

      OSM ->> EH: EV_SH_ALIVE_TOKEN_RESPONSE, OSM
      EH ->> SH: EV_SH_ALIVE_TOKEN_RESPONSE, OSM
      SH ->> AS: EV_SH_ALIVE_TOKEN_RESPONSE, OSM

      SM ->> EH: EV_SH_ALIVE_TOKEN_RESPONSE, SM
      EH ->> SH: EV_SH_ALIVE_TOKEN_RESPONSE, SM
      SH ->> AS: EV_SH_ALIVE_TOKEN_RESPONSE, SM

      AS -> SH: reportAliveSupervisionHeartbeat()
      SH -> PHM: reportCheckpoint()
         note left #LightGreen
            Check if reportCheckpoint() is called at least 4 times
         end note

      SH_CT -> SH_CT: std::this_thread::sleep_for(HEARTBEAT_PERIOD_TIME)

      TM ->> AS: EV_SH_HEARTBEAT_TIMER_EXPIRED
      end
      end group

.. test_spec:: AliveSupervision_IsRunningWhileTheFirstOfTwoClientsIsForcefullyStoppedAfterTwoCycles_CheckpointReportingStopsAfterTwoOrThreeCyclesAndErrorLogsPrinted
   :id: TS_COMPONENT_SUPERVISIONHANDLER_FIRST_CLIENT_STOPPED
   :status: draft
   :tags: test_req_based, test_fault_inj, test_interface
   :tests: SC_STM_SUPERVISION_HANDLER,
           SC_PLUGIN_INTERFACE_PHMREPORTER

   .. warning:: Add SWS_SM_EXT_00053 back, once the CT is fixed and set to status accepted. #67679

   **Test Design**

      | The componenttest performs tests for the alive supervision.
      | Start the Alive-Supervision with two registered clients and forcefully stop the first client.
      | Expected result: Alive-Supervision stops the reporting of the "alive" checkpoint to the PHM due to missing component

   **Test Details**

   .. uml::

      participant SH_Component_Test as SH_CT
      participant PHM as PHM
      box StateManagement #LightBlue
      participant HeartbeatTimer as TM
      participant SH as SH #LightGreen
      participant AliveSupervision as AS #LightGreen
      participant EH as EH
      participant OSM as OSM
      participant SM as SM
      end box

      group Test execution
      note left of OSM
      first client
      end note

      note right of SM
      second client
      end note

      SH_CT -> EH: registerClient(SH)

      SH_CT -> EH: registerClient(OSM, true)
      EH ->> SH: EV_EH_CLIENT_REGISTERED, OSM
      SH ->> AS: EV_EH_CLIENT_REGISTERED, OSM

      SH_CT -> EH: registerClient(SM, true)
      EH ->> SH: EV_EH_CLIENT_REGISTERED, SM
      SH ->> AS: EV_EH_CLIENT_REGISTERED, SM

      SH_CT -> EH: run()
      SH_CT -> OSM: run()
      SH_CT -> SM: run()

      SH_CT -> SH: run()

      SH ->> AS: EV_SH_HEARTBEAT_TIMER_EXPIRED

      loop 2 times
      AS -> AS: Start heartbeat timer

      AS ->> EH: EV_SH_ALIVE_TOKEN

      EH ->> OSM: EV_SH_ALIVE_TOKEN
      EH ->> SM: EV_SH_ALIVE_TOKEN

      OSM ->> EH: EV_SH_ALIVE_TOKEN_RESPONSE, OSM
      EH ->> SH: EV_SH_ALIVE_TOKEN_RESPONSE, OSM
      SH ->> AS: EV_SH_ALIVE_TOKEN_RESPONSE, OSM

      SM ->> EH: EV_SH_ALIVE_TOKEN_RESPONSE, SM
      EH ->> SH: EV_SH_ALIVE_TOKEN_RESPONSE, SM
      SH ->> AS: EV_SH_ALIVE_TOKEN_RESPONSE, SM

      AS -> SH: reportAliveSupervisionHeartbeat()
      SH -> PHM: reportCheckpoint()

      SH_CT -> SH_CT: std::this_thread::sleep_for(HEARTBEAT_PERIOD_TIME)

      TM ->> AS: EV_SH_HEARTBEAT_TIMER_EXPIRED
      end

      SH_CT -> OSM: ignoreEvents()

      TM ->> AS: EV_SH_HEARTBEAT_TIMER_EXPIRED

      AS -> AS: Start heartbeat timer

      AS ->> EH: EV_SH_ALIVE_TOKEN

      EH ->> OSM: EV_SH_ALIVE_TOKEN
      EH ->> SM: EV_SH_ALIVE_TOKEN

      SM ->> EH: EV_SH_ALIVE_TOKEN_RESPONSE, SM

      note left of OSM #LightGreen
         Missing EV_SH_ALIVE_TOKEN_RESPONSE from OSM
      end note

      EH ->> SH: EV_SH_ALIVE_TOKEN_RESPONSE, SM
      SH ->> AS: EV_SH_ALIVE_TOKEN_RESPONSE, SM

      TM ->> AS: EV_SH_HEARTBEAT_TIMER_EXPIRED

      AS -> LOG: LOG_DEBUG("One or more heartbeats detected since system start")

      note left of PHM #LightGreen
         Due to the missing EV_SH_ALIVE_TOKEN_RESPONSE
         event from OSM the method reportCheckpoint()
         is no longer periodically called at the PHM
         with each heartbeat period
      end note
      end group

.. test_spec:: AliveSupervision_IsRunningWhileTheSecondOfTwoClientsIsForcefullyStoppedAfterTwoCycles_CheckpointReportingStopsAfterTwoOrThreeCyclesAndErrorLogsPrinted
   :id: TS_COMPONENT_SUPERVISIONHANDLER_SECOND_CLIENT_STOPPED
   :status: draft
   :tags: test_req_based, test_fault_inj, test_interface
   :tests: SC_STM_SUPERVISION_HANDLER,
           SC_PLUGIN_INTERFACE_PHMREPORTER
   
   .. warning:: Add SWS_SM_EXT_00053 back, once the CT is fixed and set to status accepted. #67679

   **Test Design**

      | The componenttest performs tests for the alive supervision.
      | Start the Alive-Supervision with two registered clients and forcefully stop the second client.
      | Expected result: Alive-Supervision stops the reporting of the "alive" checkpoint to the PHM due to missing component

   **Test Details**

   .. uml::

      participant SH_Component_Test as SH_CT
      participant PHM as PHM
      box StateManagement #LightBlue
      participant HeartbeatTimer as TM
      participant SH as SH #LightGreen
      participant AliveSupervision as AS #LightGreen
      participant EH as EH
      participant OSM as OSM
      participant SM as SM
      end box

      group Test execution
      note left of OSM
      first client
      end note

      note right of SM
      second client
      end note

      SH_CT -> EH: registerClient(SH)

      SH_CT -> EH: registerClient(OSM, true)
      EH ->> SH: EV_EH_CLIENT_REGISTERED, OSM
      SH ->> AS: EV_EH_CLIENT_REGISTERED, OSM

      SH_CT -> EH: registerClient(SM, true)
      EH ->> SH: EV_EH_CLIENT_REGISTERED, SM
      SH ->> AS: EV_EH_CLIENT_REGISTERED, SM

      SH_CT -> EH: run()
      SH_CT -> OSM: run()
      SH_CT -> SM: run()

      SH_CT -> SH: run()

      SH ->> AS: EV_SH_HEARTBEAT_TIMER_EXPIRED

      loop 2 times
      AS -> AS: Start heartbeat timer

      AS ->> EH: EV_SH_ALIVE_TOKEN

      EH ->> OSM: EV_SH_ALIVE_TOKEN
      EH ->> SM: EV_SH_ALIVE_TOKEN

      OSM ->> EH: EV_SH_ALIVE_TOKEN_RESPONSE, OSM
      EH ->> SH: EV_SH_ALIVE_TOKEN_RESPONSE, OSM
      SH ->> AS: EV_SH_ALIVE_TOKEN_RESPONSE, OSM

      SM ->> EH: EV_SH_ALIVE_TOKEN_RESPONSE, SM
      EH ->> SH: EV_SH_ALIVE_TOKEN_RESPONSE, SM
      SH ->> AS: EV_SH_ALIVE_TOKEN_RESPONSE, SM

      AS -> SH: reportAliveSupervisionHeartbeat()
      SH -> PHM: reportCheckpoint()

      SH_CT -> SH_CT: std::this_thread::sleep_for(HEARTBEAT_PERIOD_TIME)

      TM ->> AS: EV_SH_HEARTBEAT_TIMER_EXPIRED
      end

      SH_CT -> SM: ignoreEvents()

      TM ->> AS: EV_SH_HEARTBEAT_TIMER_EXPIRED

      AS -> AS: Start heartbeat timer

      AS ->> EH: EV_SH_ALIVE_TOKEN

      EH ->> OSM: EV_SH_ALIVE_TOKEN
      EH ->> SM: EV_SH_ALIVE_TOKEN

      OSM ->> EH: EV_SH_ALIVE_TOKEN_RESPONSE, OSM

      note left of SM #LightGreen
         Missing EV_SH_ALIVE_TOKEN_RESPONSE from SM
      end note

      EH ->> SH: EV_SH_ALIVE_TOKEN_RESPONSE, OSM
      SH ->> AS: EV_SH_ALIVE_TOKEN_RESPONSE, OSM

      TM ->> AS: EV_SH_HEARTBEAT_TIMER_EXPIRED

      AS -> LOG: LOG_DEBUG("One or more heartbeats detected since system start")

      note left of PHM #LightGreen
         Due to the missing EV_SH_ALIVE_TOKEN_RESPONSE
         event from SM the method reportCheckpoint()
         is no longer periodically called at the PHM
         with each heartbeat period
      end note
      end group