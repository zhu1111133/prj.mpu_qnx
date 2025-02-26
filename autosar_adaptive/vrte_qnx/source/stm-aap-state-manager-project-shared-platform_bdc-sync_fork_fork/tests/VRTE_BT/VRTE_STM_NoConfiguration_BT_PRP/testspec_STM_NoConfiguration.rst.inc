.. test_spec:: validate_stm_at_startup
   :id: TS_BINARY_NO_CONFIGURATION
   :status: accepted
   :tags: test_req_based
   :tests: SWS_SM_00001, SWS_SM_00005, SWS_SM_00003,  SWS_SM_EXT_00053,SWS_SM_EXT_00050,
           SB_LIB_STM_GENERIC,
           SB_EXE_STM-SHUTDOWN_OS,
           SB_EXE_STM,
           PUB_ARA_STM_SETSTATE

**Test Design**

      | This test checks if loading configuration via ECUCFG is working correctly. 
      | StateManagement is starting and configuration is not available at all
      | Expected result: No configuration found, thus StateManagements restarts

   **Test Details**

   .. uml::
      participant DummyApp

      box StateManagement #LightBlue
      participant Main
      participant PluginManager
      participant CfgManager
      participant EH
      participant SM
      end box

      participant ECUCFG
      participant EXM

      DummyApp -[#Black]> DummyApp : run()
      group Test execution
      Main -[#Black]> Main: Read log-level from configuration from file
      Main -[#Black]> Main: rb-stm-aap-state-manager-project - GIT-HASH
      Main -[#Black]> Main: Plugins will be loaded in: /opt/vrte/stm-project/lib
      PluginManager -[#Black]> PluginManager : Load plugins from /opt/vrte/stm-project/lib
      PluginManager -[#Black]> PluginManager : Load all available fsm, \n fg and interface plugins locaded at the given path
      CfgManager -[#Black]> CfgManager : Getting configurations from config file
      CfgManager -[#Black]> CfgManager : Reload data from ECUCFG successfully
      Main -[#Black]> EXM : ExecutionState::kRunning successfully
      Main -[#Black]> Main : List number of Function Groups found and their configured states
      Main -[#Black]> EXM : Set Fg states to the configured in config file
      note over Main
      STM will request EXM via FGM to set configured
      FGs (one at the time) to their initial configured value,
      "e.g. <EV_EH_SET_FG_STATE><PlatformFG;On>"
      end note

      EH -[#Black]> EH : Broadcasting <EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT>
      EH -[#Black]> EH : Broadcasting <EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS>
      SM -[#Black]> EH : Sending event <EV_EH_SET_FG_STATE><PlatformFG;On> \n to FGM in order to activate function group "PlatformFG"
      SM -[#Black]> SM: Function group "DefaultFG"is waiting for sync point\n {"PlatformFG";0}
      EH -[#Black]>DummyApp : Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><PlatformFG;On>
      SM -[#Black]> SM:  Sync point function group "PlatformFG" reached successfully
      EH -[#Black]>DummyApp : StartupFinished Reached. Sending \n notification (<EV_SMM_SM_STARTUP_FINISHED>) to clients now
      Main -[#Black]>DummyApp : Heartbeat (initial)
      note across : Remove all configuration files \n rm -rf /opt/vrte/stm-project/etc/ecu-cfg/*/stm*.bin && sync
      note across : Restart the complete machine \n e.g. qnx systems "/sbin/shutdown -b"
      DummyApp -[#Black]> DummyApp : run()

      Main -[#Black]> Main: Reading log-level from configuration failed. Using default value
      Main -[#Black]> Main: rb-stm-aap-state-manager-project - GIT-HASH
      Main -[#Black]> Main: Plugins will be loaded in: /opt/vrte/stm-project/lib
      PluginManager -[#Black]> PluginManager : Load plugins from /opt/vrte/stm-project/lib
      PluginManager -[#Black]> PluginManager : Load all available fsm, \n fg and interface plugins locaded at the given path
      CfgManager -[#Black]> CfgManager : Getting configurations from config file
      CfgManager -[#Black]> CfgManager : Reload data from ECUCFG failed
      CfgManager -[#Black]> CfgManager : ExecutionState::kRunning not reported because config cannot be loaded
      Main -[#Black]>DummyApp : Heartbeat (initial)
      end group
