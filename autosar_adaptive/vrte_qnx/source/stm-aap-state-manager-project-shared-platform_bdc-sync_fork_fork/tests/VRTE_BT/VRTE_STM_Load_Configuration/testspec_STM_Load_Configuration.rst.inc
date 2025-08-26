.. test_spec:: load_non_default_configuration_values
   :id: TS_BINARY_LOAD_CONFIGURATION_NON_DEFAULT
   :status: accepted
   :tags: test_req_based
   :tests: SB_EXE_STM

**Test Design**

      | This test checks if loading configuration via ECUCFG is working correctly. 
      | StateManagement is starting and loading configuration. Configuration values are available
      | Expected result: Configuration values are received from ECUCFG

   **Test Details**

   .. uml::
        box StateManagement #LightBlue
        participant Main
        participant CfgManager
        end box
        participant ECUCFG

        group Test execution
        Main -[#Black]> CfgManager: loadStmConfiguration
        CfgManager -[#Black]> CfgManager : Getting configurations from config file
        CfgManager -[#Black]> ECUCFG : Get STM configuration
        note left
        loadFunctionGroupInfo
        loadStmConfiguration
        loadAliveSupervision
        end note
        CfgManager -[#Black]> CfgManager : Loading "shutdownPreventionTimeout" from the configuration
        CfgManager -[#Black]> CfgManager : Loading ecuresetResponseTimeoutDuration value from the configuration file
        CfgManager -[#Black]> CfgManager : Loading fgmResponseTimeoutDuration value from the configuration file
        CfgManager -[#Black]> CfgManager : Loading "prepareShutDownToShutdownTimeoutDuration" from the configuration
        CfgManager -[#Black]> CfgManager : Loading "afterRunTimer" from the configuration
        CfgManager -[#Black]> CfgManager : Loading "eventLoopTimeout" from the configuration
        CfgManager -[#Black]> CfgManager : Loading "rejectUpdateFGList" from the configuration
        CfgManager -[#Black]> CfgManager : Loading "startupTimeout" from the configuration
        end group
        Main -[#Black]> Main : Create and start STM subcomponents
        Main -[#Black]> Main : StartupFinished Reached



.. test_spec:: load_default_configuration_values
   :id: TS_BINARY_LOAD_CONFIGURATION_DEFAULT
   :status: accepted
   :tags: test_req_based
   :tests: SB_EXE_STM

**Test Design**

      | This test checks if loading configuration via ECUCFG is working correctly. 
      | StateManagement is starting and loading configuration. Configuration values are not available
      | Expected result: Configuration default values are received from ECUCFG

   **Test Details**

   .. uml::
        box StateManagement #LightBlue
        participant Main
        participant CfgManager
        end box

        participant ECUCFG

        note over ECUCFG,Main 
        Use configuration cfg002, wich removes all timeout 
        configurations and rejected function groups from SOTA update
        end note

        group Test execution
        Main -[#Black]> CfgManager: loadStmConfiguration
        CfgManager -[#Black]> CfgManager : Getting configurations from config file
        CfgManager -[#Black]> ECUCFG : Get STM configuration
        note left
        loadFunctionGroupInfo
        loadStmConfiguration
        loadAliveSupervision
        end note
        CfgManager -[#Black]> CfgManager : "shutdownPreventionTimeout" value not available from ecu cfg. Using default value
        CfgManager -[#Black]> CfgManager : Loading ecuresetResponseTimeoutDuration value from the default value
        CfgManager -[#Black]> CfgManager : Loading fgmResponseTimeoutDuration value from the default value
        CfgManager -[#Black]> CfgManager : "prepareShutDownToShutdownTimeoutDuration" value not available from ecu cfg. Using default value
        CfgManager -[#Black]> CfgManager : "afterRunTimer" value not available from ecu cfg. Using default value
        CfgManager -[#Black]> CfgManager : "eventLoopTimeout" value not available from ecu cfg. Using default value
        CfgManager -[#Black]> CfgManager : "rejectUpdateFGList" value not available from ecu cfg
        CfgManager -[#Black]> CfgManager : "startupTimeout" value not available from ecu cfg. Using default value
        end group
        Main -[#Black]> Main : Create and start STM subcomponents
        Main -[#Black]> Main : StartupFinished Reached   