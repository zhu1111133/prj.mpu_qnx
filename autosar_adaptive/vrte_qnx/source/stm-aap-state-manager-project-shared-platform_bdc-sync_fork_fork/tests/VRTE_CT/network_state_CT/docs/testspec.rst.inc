.. test_spec:: NetworkStateProxy_Bradcasting_events_to_EH
   :id: TS_COMPONENT_NETWORKSTATE_NETWORKSTATEPROXY_BRADCASTING_EVENTS_TO_EH
   :status: accepted
   :tags: test_req_based, test_interface
   :tests: SC_PLUGIN_INTERFACE_NETWORK_STATE,
           SWS_SM_EXT_00049,
           SWS_SM_00300,
           SWS_SM_00302,
           SWS_SM_00301
		   
   **Test Design**

      | This tests networkhandle state change request.
      | Networkhandle state change is requested and will succeed
      | Expected result: the networkhandle state is changed

   **Test Details**

   .. uml::

      participant "ExtIf" order 1
      box StateManagement #LightBlue
      participant NetworkState_CT order 2
      participant NM order 3
      participant NetworkStatePlugin order 4
      participant EH order 5
      end box

      NetworkState_CT -[#Black]> EH : run()
      NetworkState_CT -[#Black]> ExtIf : registerAtEH()

      group Test execution
      NetworkState_CT -[#Black]> EH : EV_NM_GET_NMH_STATE("60000;kFullCom")
      note right
      simulating GET response 
      from NetworkManagement 
      for NmNetworkHandle 
      with InstanceId 60000
      end note

      EH -[#Black]> NetworkStatePlugin : EV_NM_GET_NMH_STATE("60000;kFullCom")
      EH -[#Black]> ExtIf : EV_NM_GET_NMH_STATE("60000;kFullCom")
      note right
      event/data received:
      Expected event: EV_NM_GET_NMH_STATE
      data:[<instance_id>:<networkstatetype>]
      Default case in switch is entered
      end note

      ExtIf -[#Black]> NetworkState_CT : EV_NM_GET_NMH_STATE("60000;kFullCom")

      NetworkState_CT -[#Black]> EH : EV_NM_SET_NMH_STATE("60000;kFullCom")
      EH -[#Black]> NetworkStatePlugin : EV_NM_SET_NMH_STATE("60000;kFullCom")
      NetworkStatePlugin -[#Black]> NetworkStatePlugin : extractNetworkStateType()
      NetworkStatePlugin -[#Black]> NetworkStatePlugin : setNetworkState()
      group loop
      NetworkStatePlugin -[#Black]> NetworkStatePlugin : getNetworkState()
      group break
      NetworkStatePlugin -[#Black]> EH : EV_NM_SET_NMH_STATE_SUCCESS(60000;kFullCom)
      note right
      Network State was 
      set succesfully and
      timeout was not reached
      end note
      end group
      end group

      EH -[#Black]> NM : EV_NM_SET_NMH_STATE_SUCCESS(60000;kFullCom)
      NetworkState_CT -[#Black]> ExtIf : waitForResponse()
      note right
      Set expected event/data based on persisted information
      Expected event: EV_NM_SET_NMH_STATE_SUCCESS
      data:[<instance_id>:<networkstatetype>]
      end note

      EH -[#Black]> ExtIf : EV_NM_SET_NMH_STATE_SUCCESS(60000;kFullCom)
      note right
      event/data received:
      Expected event: EV_NM_SET_NMH_STATE_SUCCESS
      data:[<instance_id>:<networkstatetype>]
      Compare received event/data with
      what expected to decide response
      end note

      ExtIf -[#Black]> NetworkState_CT : EV_NM_SET_NMH_STATE_SUCCESS(60000;kFullCom)
      end group


.. test_spec:: NetworkStateProxy_Bradcasting_events_to_EH_Failed
   :id: TS_COMPONENT_NETWORKSTATE_NETWORKSTATEPROXY_BRADCASTING_EVENTS_TO_EH_FAILED
   :status: accepted
   :tags: test_req_based, test_interface, test_fault_inj, test_boundary
   :tests: SC_PLUGIN_INTERFACE_NETWORK_STATE,
           SWS_SM_EXT_00049,
           SWS_SM_00300,
           SWS_SM_00302,
           SWS_SM_00301

   **Test Design**

      | This tests networkhandle state change request.
      | Networkhandle state change is requested and will fail
      | Expected result: the networkhandle state is not changed

   **Test Details**

   .. uml::

      participant "ExtIf" order 1
      box StateManagement #LightBlue
      participant NetworkState_CT order 2
      participant NM order 3
      participant NetworkStatePlugin order 4
      participant EH order 5
      end box

      NetworkState_CT -[#Black]> EH : run()
      NetworkState_CT -[#Black]> ExtIf : registerAtEH()
         
      group Test execution
      NetworkState_CT -[#Black]> EH : EV_NM_SET_NMH_STATE("60000;kFullCom")
      EH -[#Black]> NetworkStatePlugin : EV_NM_SET_NMH_STATE("60000;kFullCom")
      NetworkStatePlugin -[#Black]> NetworkStatePlugin : extractNetworkStateType()
      NetworkStatePlugin -[#Black]> NetworkStatePlugin : setNetworkState()
      group loop
      NetworkStatePlugin -[#Black]> NetworkStatePlugin : getNetworkState()
      group break
      NetworkStatePlugin -[#Black]> EH : EV_NM_SET_NMH_STATE_FAILED(60000;kFullCom)
      note right
      Timeout was reached
      end note
      end group
      end group

      EH -[#Black]> NM : EV_NM_SET_NMH_STATE_FAILED(60000;kFullCom)
      NetworkState_CT -[#Black]> ExtIf : waitForResponse()
      note right
      Set expected event/data based on persisted information
      Expected event: EV_NM_SET_NMH_STATE_FAILED
      data:[<instance_id>:<networkstatetype>]
      end note

      EH -[#Black]> ExtIf : EV_NM_SET_NMH_STATE_FAILED(60000;kFullCom)
      note right
      event/data received:
      Expected event: EV_NM_SET_NMH_STATE_FAILED
      data:[<instance_id>:<networkstatetype>]
      Compare received event/data with
      what expected to decide response
      end note

      ExtIf -[#Black]> NetworkState_CT : EV_NM_SET_NMH_STATE_FAILED(60000;kFullCom)
      end group


.. test_spec:: NetworkStateProxy_RetryFindNMService
   :id: TS_COMPONENT_NETWORKSTATE_RETRY_FIND_NM_SERVICE
   :status: accepted
   :tags: test_req_based, test_interface, test_fault_inj
   :tests: SC_PLUGIN_INTERFACE_NETWORK_STATE,
           SC_STM_LOGGING,
           SWS_SM_00300,
           SWS_SM_00303

   **Test Design**

      | This tests network retry find NM service mechanism
      | When a Network state change request fail, thread for retrying start, find for corresponding NM service
      2 times after each 500ms
      | Expected result: 3 Network state change request is received, retry start.
      One request succeeds on the first retry, one request succeeds on the second rerty and one completely fail.

   **Test Details**

   .. uml::

      participant "ExtIf" order 1
      box StateManagement #LightBlue
      participant NetworkState_CT order 2
      participant NM order 3
      participant NetworkStatePlugin order 4
      participant EH order 5
      end box

      NetworkState_CT -[#Black]> EH : EV_NM_SET_NMH_STATE("60000;kFullCom")
      NetworkState_CT -[#Black]> EH : EV_NM_SET_NMH_STATE("50000;kFullCom")
      EH -[#Black]> NetworkStatePlugin : EV_NM_SET_NMH_STATE("60000;kFullCom")
      EH -[#Black]> NetworkStatePlugin : EV_NM_SET_NMH_STATE("50000;kFullCom")
      NetworkStatePlugin -[#Black]> NetworkStatePlugin : m_retryFindNMServiceThread.start()
      NetworkState_CT -[#Black]> NetworkState_CT : Add ServiceInstance 60000

      group handleRetryFindNMService
      NetworkStatePlugin -[#Black]> NetworkStatePlugin : wait 500ms
      NetworkStatePlugin -[#Black]> NetworkState_CT : Retry find eventloop for 60000
      NetworkState_CT -[#Black]> NetworkStatePlugin : Found eventloop 60000
      NetworkStatePlugin -[#Black]> NetworkStatePlugin : eventloop.push EV_NM_SET_NMH_STATE("60000;kFullCom")
      group EventLoop for 60000
      NetworkStatePlugin -[#Black]> ExtIf : waitForResponse()
      ExtIf -[#Black]> NetworkStatePlugin : EV_NM_SET_NMH_STATE_SUCCESS(60000;kFullCom)
      end group
      NetworkStatePlugin -[#Black]> NetworkState_CT : Retry for 50000
      end group

      NetworkState_CT -[#Black]> EH : EV_NM_SET_NMH_STATE("40000;kFullCom")
      EH -[#Black]> NetworkStatePlugin : EV_NM_SET_NMH_STATE("40000;kFullCom")
      NetworkState_CT -[#Black]> NetworkState_CT : Add ServiceInstance 50000

      group handleRetryFindNMService
      NetworkStatePlugin -[#Black]> NetworkStatePlugin : wait 500ms
      NetworkStatePlugin -[#Black]> NetworkState_CT : Retry for 50000
      NetworkState_CT -[#Black]> NetworkStatePlugin : Found eventloop 50000
      NetworkStatePlugin -[#Black]> NetworkStatePlugin : eventloop.push EV_NM_SET_NMH_STATE("50000;kFullCom")
      group EventLoop for 50000
      NetworkStatePlugin -[#Black]> ExtIf : waitForResponse()
      ExtIf -[#Black]> NetworkStatePlugin : EV_NM_SET_NMH_STATE_SUCCESS(50000;kFullCom)
      end group

      NetworkStatePlugin -[#Black]> NetworkState_CT : Retry for 40000
      NetworkStatePlugin -[#Black]> NetworkStatePlugin : wait 500ms
      NetworkStatePlugin -[#Black]> NetworkState_CT : Retry for 40000
      NetworkStatePlugin -[#Black]> NetworkStatePlugin : Reach max retry 40000
