.. test_spec:: reset_request_and_execute_soft
   :id: TS_BINARY_ECU_RESETREQUEST_EXECUTE_SOFT
   :status: accepted
   :tags: test_req_based
   :tests: SWS_SM_00101,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_ECURESET_REQUEST,
           PUB_ARA_STM_REQUESTRESET,
           PUB_ARA_STM_EXECUTERESET,
           PUB_ARA_STM_ENABLERAPIDSHUTDOWN

   **Test Design**

      | This test checks if ECUResetRequests from DiagnosticManager are processed correctly . DiagnosticManager is mocked.
      | DiagnosticManager requests SoftReset from StateManagement
      | Expected result: softreset is executed without any issues

   **Test Details**

   .. uml::
   
      participant DummyApp order 1
      participant STM order 2
      participant ECUResetMock order 3
      participant EXM order 4

      DummyApp -[#Black]> DummyApp : Run()
      STM -[#Black]> STM: StartupFinished Reached
      group Test execution
      ECUResetMock -[#Black]> ECUResetMock : Start APP
      ECUResetMock -[#Black]> STM: EcuResetRequest :Soft
      STM -[#Black]> STM: RequestReset resetType: 0
      STM -[#Black]> DummyApp : Broadcasting <EV_EH_ECURR_REQUEST>
      STM -[#Black]> STM: ECU Reset Request type : SoftReset
      STM -[#Black]> DummyApp : Broadcasting <EV_EH_ECURR_ACCEPTED>
      ECUResetMock -[#Black]> STM: ExecuteReset
      STM -[#Black]> DummyApp : Broadcasting <EV_EH_ECURR_EXEC_RESET>
      STM -[#Black]> STM : Requesting reset execution of Reset type : Off
      STM -[#Black]> EXM : Set FGs to "Off"
      EXM -[#Black]> EXM : Terminate applications of requested FGs
      EXM -[#Black]> STM : Set FGs to "Off" success
      STM -[#Black]> DummyApp :Broadcasting <EV_EH_ECURR_EXEC_RESET_DONE>
      end group
  
.. test_spec:: reset_request_and_execute_hard
   :id: TS_BINARY_ECU_RESETREQUEST_EXECUTE_HARD
   :status: accepted
   :tags: test_req_based
   :tests: SWS_SM_00101,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_ECURESET_REQUEST,
           PUB_ARA_STM_REQUESTRESET,
           PUB_ARA_STM_EXECUTERESET,
           PUB_ARA_STM_ENABLERAPIDSHUTDOWN
   
**Test Design**

      | This test checks if ECUResetRequests from DiagnosticManager are processed correctly . DiagnosticManager is mocked.
      | DiagnosticManager requests HardReset from StateManagement
      | Expected result: hardreset is executed without any issues

   **Test Details**

   .. uml::
   
      participant DummyApp order 1
      participant STM order 2
      participant ECUResetMock order 3
      participant EXM order 4

      DummyApp -[#Black]> DummyApp : Run()
      STM -[#Black]> STM: StartupFinished Reached
      group Test execution
      ECUResetMock -[#Black]> ECUResetMock : Start APP
      ECUResetMock -[#Black]> STM: EcuResetRequest : Hard
      STM -[#Black]> STM: RequestReset resetType: 1
      STM -[#Black]> DummyApp : Broadcasting <EV_EH_ECURR_REQUEST>
      STM -[#Black]> STM: ECU Reset Request type : HardReset
      STM -[#Black]> DummyApp : Broadcasting <EV_EH_ECURR_ACCEPTED>
      ECUResetMock -[#Black]> STM: ExecuteReset
      STM -[#Black]> DummyApp : Broadcasting <EV_EH_ECURR_EXEC_RESET>
      STM -[#Black]> STM : Requesting reset execution of Reset type : Restart
      STM -[#Black]> EXM : Set function group "MachineFG" to state "Restart"
      STM -[#Black]> DummyApp : Broadcasting <EV_OSM_PREPARE_SHUTDOWN_ENTERED>
      STM -[#Black]> STM : PONR = TRUE
      STM -[#Black]> DummyApp : Broadcasting <EV_OSM_PREPARE_SHUTDOWN_REACHED>
      STM -[#Black]> EXM : Request FGs to "Off"
      EXM -[#Black]> EXM : Terminate applications of requested FGs
      EXM -[#Black]> STM : Set FGs to "Off" success
      EXM -[#Black]> STM : Set MachineFG to "Restart" success
      STM -[#Black]> DummyApp : Broadcasting <EV_OSM_SHUTDOWN_REACHED_TRUE>
      STM -[#Black]> EXM : Set function group "MachineFG" to state "RestartOS"
      EXM -[#Black]> EXM : Terminate applications of requested FGs
      EXM -[#Black]> EXM : Initiate a stop request for Process rb_stm
      STM -[#Black]> STM : All the objects are destroyed and plugins are unloaded
      EXM -[#Black]> EXM : System Restart
      EXM -[#Black]> STM : Run()
      DummyApp -[#Black]> DummyApp : Run()
      STM -[#Black]> STM: StartupFinished Reached
      end group
   
.. test_spec:: reset_request_and_execute_keyoffon
   :id: TS_BINARY_ECU_RESETREQUEST_EXECUTE_KEYOFF_ON
   :status: accepted
   :tags: test_req_based
   :tests: SWS_SM_00101,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_ECURESET_REQUEST,
           PUB_ARA_STM_REQUESTRESET,
           PUB_ARA_STM_EXECUTERESET,
           PUB_ARA_STM_ENABLERAPIDSHUTDOWN
   
**Test Design**

      | This test checks if ECUResetRequests from DiagnosticManager are processed correctly . DiagnosticManager is mocked.
      | DiagnosticManager requests KeyOffOnReset from StateManagement
      | Expected result: keyoffonreset is executed without any issues

   **Test Details**

   .. uml::
   
      participant DummyApp order 1
      participant STM order 2
      participant ECUResetMock order 3
      participant EXM order 4

      DummyApp -[#Black]> DummyApp : Run()
      STM -[#Black]> STM: StartupFinished Reached
      group Test execution
      ECUResetMock -[#Black]> ECUResetMock : Start APP
      ECUResetMock -[#Black]> STM: EcuResetRequest : KeyOffOnReset
      STM -[#Black]> STM: RequestReset resetType: 2
      STM -[#Black]> DummyApp : Broadcasting <EV_EH_ECURR_REQUEST>
      STM -[#Black]> STM: ECU Reset Request type : KeyOffOnReset
      STM -[#Black]> DummyApp : Broadcasting <EV_EH_ECURR_ACCEPTED>
      ECUResetMock -[#Black]> STM: ExecuteReset
      STM -[#Black]> DummyApp : Broadcasting <EV_EH_ECURR_EXEC_RESET>
      STM -[#Black]> STM : Requesting reset execution of Reset type : Restart
      STM -[#Black]> EXM : Set function group "MachineFG" to state "Restart"
      STM -[#Black]> DummyApp : Broadcasting <EV_OSM_PREPARE_SHUTDOWN_ENTERED>
      STM -[#Black]> STM : PONR = TRUE
      STM -[#Black]> DummyApp : Broadcasting <EV_OSM_PREPARE_SHUTDOWN_REACHED>
      STM -[#Black]> EXM : Request FGs to "Off"
      EXM -[#Black]> EXM : Terminate applications of requested FGs
      EXM -[#Black]> STM : Set FGs to "Off" success
      EXM -[#Black]> STM : Set MachineFG to "Restart" success
      STM -[#Black]> DummyApp : Broadcasting <EV_OSM_SHUTDOWN_REACHED_TRUE>
      STM -[#Black]> EXM : Set function group "MachineFG" to state "RestartOS"
      EXM -[#Black]> EXM : Terminate applications of requested FGs
      EXM -[#Black]> EXM : Initiate a stop request for Process rb_stm
      STM -[#Black]> STM : All the objects are destroyed and plugins are unloaded
      EXM -[#Black]> EXM : System Restart
      EXM -[#Black]> STM : Run()
      DummyApp -[#Black]> DummyApp : Run()
      STM -[#Black]> STM: StartupFinished Reached
      end group

  
.. test_spec:: reset_request_and_execute_custom
   :id: TS_BINARY_ECU_RESETREQUEST_EXECUTE_CUSTOM
   :status: accepted
   :tags: test_req_based
   :tests: SWS_SM_00101,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_ECURESET_REQUEST,
           PUB_ARA_STM_REQUESTRESET,
           PUB_ARA_STM_EXECUTERESET,
           PUB_ARA_STM_ENABLERAPIDSHUTDOWN
   
**Test Design**

      | This test checks if ECUResetRequests from DiagnosticManager are processed correctly . DiagnosticManager is mocked.
      | DiagnosticManager requests CustomReset from StateManagement
      | Expected result: customreset is rejected by StateManagement

   **Test Details**

   .. uml::
   
      participant DummyApp order 1
      participant STM order 2
      participant ECUResetMock order 3
      participant EXM order 4

      DummyApp -[#Black]> DummyApp : Run()
      STM -[#Black]> STM: StartupFinished Reached
      group Test execution
      ECUResetMock -[#Black]> ECUResetMock : Start APP
      ECUResetMock -[#Black]> STM: EcuResetRequest : CustomReset
      STM -[#Black]> STM: RequestReset resetType: 3
      STM -[#Black]> DummyApp : Broadcasting <EV_EH_ECURR_REQUEST>
      STM -[#Black]> STM: ECU Reset Request type : CustomReset
      STM -[#Black]> DummyApp : Broadcasting <EV_EH_ECURR_REJECTED>
      end group
      