.. test_spec:: DisableRapidShutdownBroadcastingEvent
   :id: TS_COMPONENT_ECURESETREQUEST_DISABLE_RAPID_SHUTDOWN
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_SEH_RR,
           SC_PLUGIN_INTERFACE_ECURESET_REQUEST,
           SWS_SM_00107,
           PUB_ARA_STM_ENABLERAPIDSHUTDOWN


   **Test Design**

      | This tests cover the logic for the enable rapid shutdown feature where we verify that the after run delay is not considered based on 
      the value of enable rapid shutdown during restart.
      | The interaction between EcuResetRequest and OSM will be verified 
      | Expected result: EnableRapidShutdown flag is set

   **Test Details**

   .. uml::

      participant "ExtIf" order 1
      box StateManagement #LightBlue
      participant EcuResetRequest_CT order 2
      participant EcuResetRequest order 3
      participant OSM order 4
      participant FSM order 5
      participant Persistency order 6
      participant EH order 7
      participant SEH order 8
      end box

      EcuResetRequest_CT -[#Black]> EH : run()
      EcuResetRequest_CT -[#Black]> ExtIf : registerAtEH()


      group Test execution
      EcuResetRequest -[#Black]> EcuResetRequest : EnableRapidShutdown(false)
      EcuResetRequest -[#Black]> EH : EV_EH_ECUERS_REQUEST("0")

      note right
      event/data received:
      event:EV_EH_ECUERS_REQUEST
      data:"0"
      EcuResetRequest tries to change
      the value of the EnableRapidShutdown flag
      end note

      EH -[#Black]> OSM : EV_EH_ECUERS_REQUEST("0")

      note right
      event/data received:
      event:EV_EH_ECUERS_REQUEST
      data:"0"
      OSM sends the event to the FSM
      end note

      OSM -[#Black]> FSM : EV_EH_ECUERS_REQUEST("0")
      FSM -[#Black]> OSM : EV_OSM_ECUERS_ACCEPTED("0")

      note right
      Change of EnableRapidShutdown
      flag can happen
      end note

      OSM -[#Black]> EH : EV_OSM_ECUERS_ACCEPTED("0")

      note right
      event/data received:
      event:EV_OSM_ECUERS_ACCEPTED
      data:"0"
      EH gets the accept event
      and broadcasts to EcuResetRequest
      end note

      EH -[#Black]> EcuResetRequest : EV_OSM_ECUERS_ACCEPTED("0")
      EH -[#Black]> ExtIf : EV_OSM_ECUERS_ACCEPTED("0")

      EcuResetRequest_CT -[#Black]> ExtIf : waitForResponse()
      ExtIf -[#Black]> EcuResetRequest_CT : EV_OSM_ECUERS_ACCEPTED("0")
      end group



.. test_spec:: EnableRapidShutdownBroadcastingEvent
   :id: TS_COMPONENT_ECURESETREQUEST_ENABLE_RAPID_SHUTDOWN
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_SEH_RR,
           SC_PLUGIN_INTERFACE_ECURESET_REQUEST,
           SWS_SM_00106,
           PUB_ARA_STM_ENABLERAPIDSHUTDOWN


   **Test Design**

      | This tests cover the logic for the enable rapid shutdown feature where we verify that the after run delay is not considered based on 
      the value of enable rapid shutdown during restart.
      | The interaction between EcuResetRequest and OSM will be verified 
      | Expected result: EnableRapidShutdown flag is set

   **Test Details**

   .. uml::

      participant "ExtIf" order 1
      box StateManagement #LightBlue
      participant EcuResetRequest_CT order 2
      participant EcuResetRequest order 3
      participant OSM order 4
      participant FSM order 5
      participant Persistency order 6
      participant EH order 7
      participant SEH order 8
      end box

      EcuResetRequest_CT -[#Black]> EH : run()
      EcuResetRequest_CT -[#Black]> ExtIf : registerAtEH()

      group Test execution
      EcuResetRequest -[#Black]> EcuResetRequest : EnableRapidShutdown(true)
      EcuResetRequest -[#Black]> EH : EV_EH_ECUERS_REQUEST("1")

      note right
      event/data received:
      event:EV_EH_ECUERS_REQUEST
      data:"1"
      EcuResetRequest tries to change
      the value of the EnableRapidShutdown flag
      end note

      EH -[#Black]> OSM : EV_EH_ECUERS_REQUEST("1")

      note right
      event/data received:
      event:EV_EH_ECUERS_REQUEST
      data:"1"
      OSM sends the event to the FSM
      end note

      OSM -[#Black]> FSM : EV_EH_ECUERS_REQUEST("1")
      FSM -[#Black]> OSM : EV_OSM_ECUERS_ACCEPTED("1")

      note right
      Change of EnableRapidShutdown
      flag can happen
      end note

      OSM -[#Black]> EH : EV_OSM_ECUERS_ACCEPTED("1")

      note right
      event/data received:
      event:EV_OSM_ECUERS_ACCEPTED
      data:"1"
      EH gets the accept event
      and broadcasts to EcuResetRequest
      end note

      EH -[#Black]> EcuResetRequest : EV_OSM_ECUERS_ACCEPTED("1")
      EH -[#Black]> ExtIf : EV_OSM_ECUERS_ACCEPTED("1")

      EcuResetRequest_CT -[#Black]> ExtIf : waitForResponse()
      ExtIf -[#Black]> EcuResetRequest_CT : EV_OSM_ECUERS_ACCEPTED("1")
      end group


.. test_spec:: SendResetRequestError
   :id: TS_COMPONENT_ECURESETREQUEST_RESET_REQUEST_FAIL
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface, test_fault_inj
   :tests: SC_STM_SEH_RR,
           SC_PLUGIN_INTERFACE_ECURESET_REQUEST,
           SWS_SM_00101,
           PUB_ARA_STM_REQUESTRESET,
           PUB_ARA_STM_EXECUTERESET

   **Test Design**

      | This tests cover the logic if ECUResetRequest can be processed.
      | Expected result: ResetRequest is declined by STM

   **Test Details**

   .. uml::

      participant "ExtIf" order 1
      box StateManagement #LightBlue
      participant EcuResetRequest_CT order 2
      participant EcuResetRequest order 3
      participant OSM order 4
      participant FSM order 5
      participant Persistency order 6
      participant EH order 7
      participant SEH order 8
      end box

      EcuResetRequest_CT -[#Black]> EH : run()
      EcuResetRequest_CT -[#Black]> ExtIf : registerAtEH()

      group Test execution
      OSM             -[#Black]> OSM : EmtryInit()
      note left
      OSM state: INIT
      end note

      group softReset, hardReset, keyOffOnReset
      EcuResetRequest -[#Black]> EH  : ResetRquest(softReset | hardReset | keyOffOn)      EV_EH_ECURR_REQUEST("0" | "1" | "2")
      EH              -[#Black]> SEH : EV_EH_ECURR_REQUEST("0")
      SEH             -[#Black]> OSM : EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET("")
      note left
      OSM state: INIT
      Reject reset request
      end note
      OSM             -[#Black]> SEH : EV_OSM_REQUEST_RESET_NOK("")

      SEH             -[#Black]> EH  : EV_EH_ECURR_REJECTED("")
      EH              -[#Black]> EcuResetRequest : EV_EH_ECURR_REJECTED("")
      note left
      EcuResetRequest.m_respAccepted = False
      end note

      EH                  -[#Black]> ExtIf : EV_EH_ECURR_REJECTED("")
      EcuResetRequest_CT  -[#Black]> ExtIf : waitForEvent(EV_EH_ECURR_REJECTED, "")
      ExtIf               -[#Black]> EcuResetRequest_CT: True
      end group

      group customReset
      EcuResetRequest     -[#Black]> EH  : ResetRequest(customReset) EV_EH_ECURR_REQUEST("3")
      EH                  -[#Black]> SEH : EV_EH_ECURR_REQUEST("3")
      SEH                 -[#Black]> EH  : EV_EH_ECURR_REJECTED("CustomResetTypeNotSupported")
      EH                  -[#Black]> EcuResetRequest : EV_EH_ECURR_REJECTED("")
      note left
      EcuResetRequest.m_respAccepted = False
      end note
      EH                  -[#Black]> ExtIf : EV_EH_ECURR_REJECTED("CustomResetTypeNotSupported")
      EcuResetRequest_CT  -[#Black]> ExtIf : waitForEvent(EV_EH_ECURR_REJECTED, "CustomResetTypeNotSupported")
      ExtIf               -[#Black]> EcuResetRequest_CT: True
      end group
      end group

.. test_spec:: SendResetRequestSuccess
   :id: TS_COMPONENT_ECURESETREQUEST_RESET_REQUEST_PASS
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_SEH_RR,
           SC_PLUGIN_INTERFACE_ECURESET_REQUEST,
           SWS_SM_00101,
           PUB_ARA_STM_REQUESTRESET,
           PUB_ARA_STM_EXECUTERESET

   **Test Design**

      | This tests cover the logic if ECUResetRequest can beprocessed.
      | Expected result: ResetRequest is accepted by STM

   **Test Details**

   .. uml::

      participant "ExtIf" order 1
      box StateManagement #LightBlue
      participant EcuResetRequest_CT order 2
      participant EcuResetRequest order 3
      participant OSM order 4
      participant FSM order 5
      participant Persistency order 6
      participant EH order 7
      participant SEH order 8
      end box

      EcuResetRequest_CT -[#Black]> EH : run()
      EcuResetRequest_CT -[#Black]> ExtIf : registerAtEH()

      group Test execution
      OSM                 -[#Black]> OSM : EmtryInit()
      note left
      OSM state: INIT
      end note
      EH                  -[#Black]> OSM : EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS("")
      OSM                 -[#Black]> OSM : EntryRun()
      note left
      OSM state: RUN
      end note

      group softReset, hardReset, keyOffOnReset
      EcuResetRequest     -[#Black]> EH  : ResetRquest(softReset | hardReset | keyOffOn)      EV_EH_ECURR_REQUEST("0" | "1" | "2")
      EH                  -[#Black]> SEH : EV_EH_ECURR_REQUEST("0" | "1" | "2")
      SEH                 -[#Black]> OSM : EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET("")
      note left
      OSM state: RUN
      Accept reset request
      end note
      OSM                 -[#Black]> OSM : EntryDiagnosticReset()
      note left
      OSM state: DiagnosticReset
      end note 
      OSM                 -[#Black]> SEH : EV_OSM_REQUEST_RESET_OK("")

      SEH                 -[#Black]> EH  : EV_EH_ECURR_ACCEPTED("")
      EH                  -[#Black]> EcuResetRequest : EV_EH_ECURR_ACCEPTED("")
      note left
      EcuResetRequest.m_respAccepted = True
      end note

      EH                  -[#Black]> ExtIf : EV_EH_ECURR_ACCEPTED("")
      EcuResetRequest_CT  -[#Black]> ExtIf : waitForEvent(EV_EH_ECURR_ACCEPTED, "")
      ExtIf               -[#Black]> EcuResetRequest_CT: True
      end group

      group customReset
      EcuResetRequest     -[#Black]> EH  : ResetRequest(customReset) EV_EH_ECURR_REQUEST("3")
      EH                  -[#Black]> SEH : EV_EH_ECURR_REQUEST("3")
      SEH                 -[#Black]> EH  : EV_EH_ECURR_REJECTED("CustomResetTypeNotSupported")
      EH                  -[#Black]> EcuResetRequest : EV_EH_ECURR_REJECTED("")
      note left
      EcuResetRequest.m_respAccepted = True
      end note
      EH                  -[#Black]> ExtIf : EV_EH_ECURR_REJECTED("CustomResetTypeNotSupported")
      EcuResetRequest_CT  -[#Black]> ExtIf : waitForEvent(EV_EH_ECURR_REJECTED, "CustomResetTypeNotSupported")
      ExtIf               -[#Black]> EcuResetRequest_CT: True
      end group
      end group

