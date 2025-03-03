*****************************
Configuration and Integration
*****************************

.. _configuration-workflow-reference-label:

   The table below is created out of the configuration model taken from: `configuration model <https://dev.azure.com/bosch-denso-common/VRTE-AdaptiveTooling/_git/vrte-adaptive-contributions?path=/ecucfgdsl/expected-results/stm/stm_flatcfg.fbs>`_
   and gives an overview of the Statemangement Configuration items out of the Autosar Adaptive model. Please have in mind that this only one part of the STM configuration.
   More configuration w.r.t. Statemachine Business logic and interfaces needs to be done via plugins.

+-----------------------------------------+-----------------------------------------------+-------------------------------------------------------------------------------------+
|      **Configuration Top level**        |    Configuration Sub level                    | comment , explanation                                                               |
+=========================================+===============================================+=====================================================================================+
|  - FunctionGroup                        | - FGStateInterfaceAvailable                   | - availabiltiy of a belonging FGInterace to trigger state changes from Applications |
|                                         | - maxRetries                                  | - no. of retries to set a FG into a state before error reporting appears            |
|                                         | - timeOut                                     | - currently not in use                                                              |
|                                         | - onTransitionValue                           | - currently not in use                                                              |
|                                         | - stateMachine_ARPath                         | - currently not in use                                                              |
|                                         | - stateMachine_shortName                      | - currently not in use                                                              |
|                                         | - recoveryActions                             | - mapping of PHM error event to recoveryAction                                      |
|                                         | - state                                       | - states defined for a certain FunctionGroup                                        |
|                                         | - stateTransition                             | - currently not in use                                                              |
+-----------------------------------------+-----------------------------------------------+-------------------------------------------------------------------------------------+
|   - SubSoftwareCluster                  |                                               | - SubSoftwareCluster definition                                                     |
+-----------------------------------------+-----------------------------------------------+-------------------------------------------------------------------------------------+
|   - Machine                             | - NetworkHandle                               | - networkhandles per machine                                                        |
+-----------------------------------------+-----------------------------------------------+-------------------------------------------------------------------------------------+
|   - NmHandle                            |                                               | - used in NmHandleToFunctionGroupStateMapping                                       |
+-----------------------------------------+-----------------------------------------------+-------------------------------------------------------------------------------------+
|   - AdminDataStorage                    | - instanceId                                  | - instance ID configured for a certain interface                                    |
+-----------------------------------------+-----------------------------------------------+-------------------------------------------------------------------------------------+
|   - DiagnosticAdress                    | - SWCL                                        | - Diagnostic Adress per defined SWCL                                                |
+-----------------------------------------+-----------------------------------------------+-------------------------------------------------------------------------------------+
|   - DiagnosticAdressSWC                 |                                               | - currently not in use                                                              |
+-----------------------------------------+-----------------------------------------------+-------------------------------------------------------------------------------------+
|   - NmHandleToFunctionGroupStateMapping | - fgSet                                       | - mapping of NetworkHandle to FunctionGroup                                         |
+-----------------------------------------+-----------------------------------------------+-------------------------------------------------------------------------------------+
|   - FunctionGroupStateIn                | - TargetModeDeclaration                       | - currently not in use                                                              |
+-----------------------------------------+-----------------------------------------------+-------------------------------------------------------------------------------------+
|   - NmConfig                            | - updNmCluster                                | - currently not in use                                                              |
+-----------------------------------------+-----------------------------------------------+-------------------------------------------------------------------------------------+
|   - UpdNmNode                           |                                               | - currently not in use                                                              |
+-----------------------------------------+-----------------------------------------------+-------------------------------------------------------------------------------------+
|   - GenericModuleInstantiation          | - preventShutdownTimeoutDuration              |  - Maximum time for a shutdown will prevented after Update has started              |
|                                         |                                               |    Current value is 360 minutes                                                     |
|                                         | - fgmResponseTimeoutDuration                  |  - FGM: Timeout for Function Group state change requests.                           |
|                                         |                                               |    Current value is 60 seconds                                                      |
|                                         | - prepareshutdownToShutdownTimeoutDuration    |  - Timeout for the translation state from PREPARE_SHUTDOWN to SHUTDOWN              |
|                                         |                                               |    Current value is 60 seconds                                                      |
|                                         | - afterRunTimer                               |  - Timeout for the translation state from RUN to PREPARE_SHUTDOWN                   |
|                                         |                                               |    Current value is 10 seconds                                                      |
|                                         | - ecuresetResponseTimeoutDuration             |  - ECUReset: Timeout for EcuReset request sent by the DIAG                          |
|                                         |                                               |    Current value is 10 seconds                                                      |
|                                         | - cmResponseTimeoutDuration                   |  - CM: TTimeout for component state change requests.                                |
|                                         |                                               |    Current value is 130 seconds                                                     |
|                                         | - eventLoopTimeout                            |  - Maximum amount of time to wait for an event queue of the eventloop.              |
|                                         |                                               |    Current value is 10 seconds                                                      |
|                                         | - updateRequestBaseResponseTimeout            |  - Base timeout to wait for responses of. It will be multiplied with the number of  |
|                                         |                                               |    function groups for PrepareUpdate, VerifyUpdate, PrepareRollback, and StopUpdate |
|                                         |                                               |    Current value is 10 seconds                                                      |
+-----------------------------------------+-----------------------------------------------+-------------------------------------------------------------------------------------+

+++++++++++++++++++++
Environment Variables
+++++++++++++++++++++
//todo: detailed description of Configuration via Environment variables !
There are several environment variables that can or have to be set:

* `LOAD_STM_PLUGINS_PATH` (optional)
  Absolute path to the directory in which the STM plugins are located. If not set "/opt/vrte/stm-aap-state-manager/lib" will be used.
* `STM_DISABLE_LOG` (optional)
  STM will not create traces anymore.
* `STM_LOG_TO_STDOUT` (optional)
  STM will redirect trace messages to stdout.
* `STM_MIN_LOG_LEVEL` (optional)
  Define a minimum log level to be forwarded (`verbose`, `debug`, `info`, `warn`, `error`, or `fatal`).

