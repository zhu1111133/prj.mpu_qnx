.. test_spec:: stateMachineManagerStartup
   :id: TS_COMPONENT_STATE_MACHINE_MANAGER_STARTUP
   :status: accepted
   :tests: SC_STM_SMM
   :tags: test_equi_class

   **Test Environment**

      **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**
      This testcase verifies the State Machine Manager implementation for startup case scenario.

      Consider the following state transition diagram for Controller configured for the test suite:
      
      +---------+---------------------+--------------------------------------+
      | trigger | current State       | nextState                            |
      +=========+=====================+======================================+
      | 100     | S_Startup           | S_Agents_Off                         |
      +---------+---------------------+--------------------------------------+
      | 101     | S_Startup           | S_Full                               |
      +---------+---------------------+--------------------------------------+
      | 100     | S_Full              | S_Agents_Off                         |
      +---------+---------------------+--------------------------------------+
      | 101     | S_Agents_Off        | S_Full                               |
      +---------+---------------------+--------------------------------------+
      | 102     | S_Agents_Off        | S_AgentNoParameter                   |
      +---------+---------------------+--------------------------------------+
      | 103     | S_AgentNoParameter  | S_AgentRunningNoParameter            |
      +---------+---------------------+--------------------------------------+
      | 104     | S_Agents_Off        | S_AgentHasParameter                  |
      +---------+---------------------+--------------------------------------+
      | 105     | S_AgentHasParameter | S_AgentRunningHasParameterCalibrate  |
      +---------+---------------------+--------------------------------------+
      | 106     | S_Startup           | S_RequestCanceled                    |
      +---------+---------------------+--------------------------------------+
      | 107     | S_Startup           | S_Shutdown                           |
      +---------+---------------------+--------------------------------------+
      | 108     | S_Startup           | S_SyncBug                            |
      +---------+---------------------+--------------------------------------+
      | 109     | S_Startup           | S_AgentStopStart                     |
      +---------+---------------------+--------------------------------------+
      | 110     | S_Full              | S_Shutdown                           |
      +---------+---------------------+--------------------------------------+
      | 111     | S_Startup           | S_AgentStopWaitStart                 |
      +---------+---------------------+--------------------------------------+
      | 112     | S_Startup           | S_TimeoutExceeded                    |
      +---------+---------------------+--------------------------------------+
      | 113     | S_Startup           | S_Agent01_Off                        |
      +---------+---------------------+--------------------------------------+
      | 114     | S_Startup           | S_PN1_On                             |
      +---------+---------------------+--------------------------------------+
      | 115     | S_PN1_On            | S_PN1_Off                            |
      +---------+---------------------+--------------------------------------+

      Consider the following configuration snippet for S_Startup and S_Full Controller states:
      
      +-------------------+---------------------+
      | StateMachineState | FunctionGroupState  |
      +===================+=====================+
      | S_Startup         | MachineFG/Startup   |
      +-------------------+---------------------+
      |                   | SYNC                |
      +-------------------+---------------------+
      |                   | Agent_01/start      |
      +-------------------+---------------------+
      |                   | SYNC                |
      +-------------------+---------------------+
      |                   | Agent_02/start      |
      +-------------------+---------------------+
      | S_Full            | Agent_01/start      |
      +-------------------+---------------------+
      |                   | SYNC                |
      +-------------------+---------------------+
      |                   | Agent_02/start      |
      +-------------------+---------------------+

      Description: Find the Controller state machine and verify if it was initialized successfully
      
      Expected result: Controller current state is set to S_Startup

   **Test Steps**

   .. uml:: ../../../tests/VRTE_CT/statemachinemanager_CT/docs/stateMachineManagerStartup.puml


.. test_spec:: stateMachineManagerErrorCodes
   :id: TS_COMPONENT_STATE_MACHINE_MANAGER_ERROR_CODES
   :status: accepted
   :tests: SC_STM_SMM
   :tags: test_equi_class

   **Test Environment**

         **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**
      This testcase verifies the State Machine Manager implementation for error case scenario.
      Please see `TS_COMPONENT_STATE_MACHINE_MANAGER_STARTUP` for startup and state transition tables
      
      Description: Verify negative scenarios of state machine manager
      
      Expected result: Appropriate error codes events are sent
         - EV_EH_SET_SM_STATE_INVALID_VALUE for inexistent StateMachine or inexistent trigger for correct StateMachine
         - EV_EH_SET_SM_STATE_TRANSITION_NOT_ALLOWED for unconfigured transition
         - EV_EH_SET_SM_STATE_TRANSITION_FAILED for simulated NOK setSmState() response

   **Test Steps**
   .. uml:: ../../../tests/VRTE_CT/statemachinemanager_CT/docs/stateMachineManagerErrorCodes.puml

.. test_spec:: stateMachineManagerTransitionCanceled
   :id: TS_COMPONENT_STATE_MACHINE_MANAGER_TRANSITION_CANCELED
   :status: accepted
   :tests: SC_STM_SMM
   :tags: test_equi_class

   **Test Environment**

         **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**
      This testcase verifies the State Machine Manager implementation for canceled transition scenario.
      Please see TS_COMPONENT_STATE_MACHINE_MANAGER_STARTUP for startup and state transition tables    

      Description: Verify transition canceled scenario. Test does not include checking all FG state transition under the StateMachine transition ActionItemList and only focuses on the cancellation and handling of two succeeding same transition requests
      
      Expected result: Transition gets canceled and the second request is processed successfully

   **Test Steps**

   .. uml:: ../../../tests/VRTE_CT/statemachinemanager_CT/docs/stateMachineManagerTransitionCanceled.puml
   
.. test_spec:: stateMachineErrorRecovery
   :id: TS_COMPONENT_STATE_MACHINE_MANAGER_ERROR_RECOVERY
   :status: accepted
   :tags: test_req_based
   :tests: SC_STM_SMM, 
           SWS_SM_00601, 
           SWS_SM_00602, 
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHMRECOVERYACTION,
           SC_PLUGIN_INTERFACE_RECOVERY_ACTION,
           PUB_ARA_STM_RECOVERYHANDLER

   **Test Environment**

      **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**

      This testcase verifies the State Machine Manager implementation for error recovery scenario.
      
      Please see TS_COMPONENT_STATE_MACHINE_MANAGER_STARTUP for startup and state transition tables    
      
      Description: Verify transition error recovery scenario
      
      Expected result: Error recovery succeeds upon getting the event for error recovery for a FG that is configured within a state machine.

   **Test Steps**

   .. uml:: ../../../tests/VRTE_CT/statemachinemanager_CT/docs/stateMachineErrorRecovery.puml


.. test_spec:: stateMachineErrorRecoveryWrongFG
   :id: TS_COMPONENT_STATE_MACHINE_MANAGER_ERROR_RECOVERY_WRONG_FG
   :status: accepted
   :tests: SC_STM_SMM,
           SC_PLUGIN_INTERFACE_RECOVERY_ACTION,
           PUB_ARA_STM_RECOVERYHANDLER

   **Test Environment**

      **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**

      This testcase verifies the State Machine Manager implementation for the scenario where wrong FGs are coming for error recovery actions.
      The State Machine Manager should send a failed event back and stop the alive supervision.

      Please see TS_COMPONENT_STATE_MACHINE_MANAGER_STARTUP for startup and state transition tables    
      
      Description: Not configured FG is included in the error recovery action data

      Expected Result: SMM should respond with EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED and then stop the alive supervision.

   **Test Steps**

   .. uml:: ../../../tests/VRTE_CT/statemachinemanager_CT/docs/stateMachineErrorRecoveryWrongFG.puml


.. test_spec:: stateMachineErrorRecoveryWrongFGExpectPhmToGetResponse
   :id: TS_COMPONENT_STATE_MACHINE_MANAGER_ERROR_RECOVERY_WRONG_FG_PHM_INTERACTION
   :status: accepted
   :tests: SC_STM_SMM, 
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHMRECOVERYACTION, 
           SC_PLUGIN_INTERFACE_RECOVERY_ACTION,
           PUB_ARA_STM_RECOVERYHANDLER

   **Test Environment**

      **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**

      This testcase verifies the State Machine Manager implementation where we simulate requests comming from the PHM for a not configured FG scenario.

      Please see TS_COMPONENT_STATE_MACHINE_MANAGER_STARTUP for startup and state transition tables    

      Description: PHM sends a not configured FG through the RecoveryHandler

      Expected Result: SMM should respond with EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED and then stop the alive supervision since this would mean that PHM is corrupted. PHM is expected to get the response coming from the SMM.

   **Test Steps**

   .. uml:: ../../../tests/VRTE_CT/statemachinemanager_CT/docs/stateMachineErrorRecoveryWrongFGExpectPhmToGetResponse.puml


.. test_spec:: stateMachineManagerNetworkStateChange
   :id: TS_COMPONENT_STATE_MACHINE_MANAGER_NETWORK_STATE_CHANGE
   :status: accepted
   :tests: SC_STM_SMM, SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_NETWORK_STATE

   **Test Environment**

      **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**
      This testcase verifies the State Machine Manager implementation for network state change scenario

      Description: Verify NM network state change
      Expected result: SMM is able to trigger a network state change

      Please see TS_COMPONENT_STATE_MACHINE_MANAGER_STARTUP for startup and state transition tables

      This test uses the configuration found in cfg001. :ref:`cfg001 configuration<cfg001_machine_configuration>`

      Consider the following truncated configuration for Controller:

      Current Controller state: S_Startup

      Controller transition table:

      +---------+---------------+-------------+
      | trigger | current State | next State  |
      +=========+===============+=============+
      | 100     | S_Startup     | S_Agents_Off|
      +---------+---------------+-------------+
      | 100     | S_Agents_Off  | S_Full      |
      +---------+---------------+-------------+

      Controller StateMachine States AcitonItemList:

      +--------------+-------------------------------+
      | State        | ActionItemList                |
      +==============+===============================+
      | S_Agents_Off | NM_NetworkHandle_PN1/noCom    |
      +--------------+-------------------------------+
      | S_Full       | NM_NetworkHandle_PN1/fullCom  |
      +--------------+-------------------------------+

      SERVICE-INSTANCE-ID-TO-NM-NETWORK-HANDLE-MAPPING

      +------------+-----------------------------------------------------------------------------+
      | InstanceID | NM-NETWORK-HANDLE                                                           |
      +============+=============================================================================+
      | 60000      | /RB/VRTE/Machines/FlexibleSafety/NM_Instantiation_PN1/NM_NetworkHandle_PN1  |
      +------------+-----------------------------------------------------------------------------+
   

   **Test steps**

   .. uml:: ../../../tests/VRTE_CT/statemachinemanager_CT/docs/stateMachineManagerNetworkStateChange.puml

.. test_spec:: stateMachineManagerNetworkStateChangeErrorCodes
   :id: TS_COMPONENT_STATE_MACHINE_MANAGER_NETWORK_STATE_CHANGE_ERROR_CODES
   :status: accepted
   :tests: SC_STM_SMM, SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_NETWORK_STATE

   **Test Environment**

      **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**
      This testcase verifies the State Machine Manager implementation for an error case in a network state change scenario

      Description: SMS error codes when NM event is handled
      Expected result: SMM is not broadcasting SMS error codes when we handle an NM notification

      Please see TS_COMPONENT_STATE_MACHINE_MANAGER_STARTUP for startup and state transition tables

      Also consider the following additional Controller lookUpTable configuration:

      +------------------------------+---------------+-------------+
      | trigger                      | current State | next State  |
      +==============================+===============+=============+
      | NM_NetworkHandle_PN1/fullCom | S_PN1_On      | S_Shutdown  |
      +------------------------------+---------------+-------------+
      | NM_NetworkHandle_PN1/fullCom | S_PN1_Off     | S_Startup   |
      +------------------------------+---------------+-------------+

   **Test steps**

   .. uml:: ../../../tests/VRTE_CT/statemachinemanager_CT/docs/stateMachineManagerNetworkStateChangeErrorCodes



.. test_spec:: stateMachineManagerContinueUpdate
   :id: TS_COMPONENT_STATE_MACHINE_MANAGER_CONTINUE_UPDATE
   :status: accepted
   :tests: SC_STM_SMM
   :tags: test_equi_class, test_interface

   **Test Environment**

      **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**

      This testcase verifies the State Machine Manager implementation when during startup an update session is detected.

      This test uses the configuration found in cfg001. :ref:`cfg001 configuration<cfg001_machine_configuration>`

      Description: Find the Controller state machine and verify if it was initialized successfully in update session mode
      
      Expected result: Controller current state is set to S_ContinueUpdate

   **Test Steps**

   1. **Test step**
      - SMM is started. Persistency mock returns update_session equals to true 
      - **Expected Results**

         - SMM starts Controller transition to state marked as ContinueUpdate, which is S_Startup
         - MachineFG::Startup is reached (successful response from FGM for GetInitialMachineStateTransitionResult mocked)
         - Agent_01 is transit to S_On (successful responses from FGM for DefaultFG and PlatformFG mocked)
         - Agent_02 is transit to S_On (successful responses from FGM for FG1, FG2 and FG3 mocked)
         - NM_NetworkHandle_PN1 is kFullCom (successful response from NM for NM_Instantiation_PN1 mocked)
         - Controller reaches state S_Startup as ContinueUpdate state and is set to initialized


.. test_spec:: stateMachineManagerPrepareUpdate
   :id: TS_COMPONENT_STATE_MACHINE_MANAGER_PREPARE_UPDATE
   :status: accepted
   :tests: SC_STM_SMM
   :tags: test_equi_class, test_interface

   **Test Environment**

      **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**

      This testcase verifies that the State Machine Manager implementation moves the impactedByUpdate StateMachines to PrepareUpdate state when UCM requests PrepareUpdate.

      This test uses the configuration found in cfg001. :ref:`cfg001 configuration<cfg001_machine_configuration>`

      Description: SMM receives PrepareUpdate call from UpdateRequest plugin
      
      Expected result: SMM transits all impactedByUpdate StateMachines to state marked as PrepareUpdate

   **Test Steps**

   1. **Test step**
      - SMM is started. Persistency mock returns update_session equals to true 
      - **Expected Results**

         - SMM starts Controller transition to state marked as ContinueUpdate, which is S_Startup
         - MachineFG::Startup is reached (successful response from FGM for GetInitialMachineStateTransitionResult mocked)
         - Agent_01 is transit to S_On (successful responses from FGM for DefaultFG and PlatformFG mocked)
         - Agent_02 is transit to S_On (successful responses from FGM for FG1, FG2 and FG3 mocked)
         - NM_NetworkHandle_PN1 is kFullCom (successful response from NM for NM_Instantiation_PN1 mocked)
         - Controller reaches state S_Startup as ContinueUpdate state and is set to initialized

   2. **Test step**
      - Mocking PrepareUpdate incoming call with FunctionGroups DefaultFG and PlatformFG
      - **Expected Results**

         - SMM recognizes that DefaultFG and PlatformFG are mapped to Agent_01
         - SMM transits Agent_01 to state marked as PrepareUpdate
         - All FunctionGroup transitions are successful (successful responses from FGM for DefaultFG and PlatformFG mocked)
         - Agent_01 final state is S_Off

.. test_spec:: stateMachineManagerVerifyUpdate
   :id: TS_COMPONENT_STATE_MACHINE_MANAGER_VERIFY_UPDATE
   :status: accepted
   :tests: SC_STM_SMM
   :tags: test_equi_class, test_interface

   **Test Environment**

      **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**

      This testcase verifies that the State Machine Manager implementation moves the impactedByUpdate StateMachines to VerifyUpdate state when UCM requests VerifyUpdate.

      This test uses the configuration found in cfg001. :ref:`cfg001 configuration<cfg001_machine_configuration>`

      Description: SMM receives VerifyUpdate call from UpdateRequest plugin
      
      Expected result: SMM transits all impactedByUpdate StateMachines to state marked as VerifyUpdate

   **Test Steps**

   1. **Test step**
      - SMM is started. Persistency mock returns update_session equals to true 
      - **Expected Results**

         - SMM starts Controller transition to state marked as ContinueUpdate, which is S_Startup
         - MachineFG::Startup is reached (successful response from FGM for GetInitialMachineStateTransitionResult mocked)
         - Agent_01 is transit to S_On (successful responses from FGM for DefaultFG and PlatformFG mocked)
         - Agent_02 is transit to S_On (successful responses from FGM for FG1, FG2 and FG3 mocked)
         - NM_NetworkHandle_PN1 is kFullCom (successful response from NM for NM_Instantiation_PN1 mocked)
         - Controller reaches state S_Startup as ContinueUpdate state and is set to initialized

   2. **Test step**
      - Mocking VerifyUpdate incoming call with FunctionGroups DefaultFG and PlatformFG
      - **Expected Results**

         - SMM recognizes that DefaultFG and PlatformFG are mapped to Agent_01
         - SMM transits Agent_01 to state marked as VerifyUpdate
         - All FunctionGroup transitions are successful (successful responses from FGM for DefaultFG and PlatformFG mocked)
         - Agent_01 final state is S_On


.. test_spec:: stateMachineManagerPrepareRollback
   :id: TS_COMPONENT_STATE_MACHINE_MANAGER_PREPARE_ROLLBACK
   :status: accepted
   :tests: SC_STM_SMM
   :tags: test_equi_class, test_interface

   **Test Environment**

      **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**

      This testcase verifies that the State Machine Manager implementation moves the impactedByUpdate StateMachines to PrepareRollback state when UCM requests PrepareRollback.

      This test uses the configuration found in cfg001. :ref:`cfg001 configuration<cfg001_machine_configuration>`

      Description: SMM receives PrepareRollback call from UpdateRequest plugin
      
      Expected result: SMM transits all impactedByUpdate StateMachines to state marked as PrepareRollback

   **Test Steps**

   1. **Test step**
      - SMM is started. Persistency mock returns update_session equals to true 
      - **Expected Results**

         - SMM starts Controller transition to state marked as ContinueUpdate, which is S_Startup
         - MachineFG::Startup is reached (successful response from FGM for GetInitialMachineStateTransitionResult mocked)
         - Agent_01 is transit to S_On (successful responses from FGM for DefaultFG and PlatformFG mocked)
         - Agent_02 is transit to S_On (successful responses from FGM for FG1, FG2 and FG3 mocked)
         - NM_NetworkHandle_PN1 is kFullCom (successful response from NM for NM_Instantiation_PN1 mocked)
         - Controller reaches state S_Startup as ContinueUpdate state and is set to initialized

   2. **Test step**
      - Mocking PrepareRollback incoming call with FunctionGroups DefaultFG and PlatformFG
      - **Expected Results**

         - SMM recognizes that DefaultFG and PlatformFG are mapped to Agent_01
         - SMM transits Agent_01 to state marked as PrepareRollback
         - All FunctionGroup transitions are successful (successful responses from FGM for DefaultFG and PlatformFG mocked)
         - Agent_01 final state is S_Off


.. test_spec:: stateMachineManagerResetMachine
   :id: TS_COMPONENT_STATE_MACHINE_MANAGER_RESET_MACHINE
   :status: accepted
   :tests: SC_STM_SMM
   :tags: test_equi_class, test_interface

   **Test Environment**

      **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**

      This testcase verifies that the State Machine Manager implementation transits the Controller to the state marked as RestartState when UCM calls ResetMachine.

      This test uses the configuration found in cfg001. :ref:`cfg001 configuration<cfg001_machine_configuration>`

      Description: SMM receives ResetMachine call from UpdateRequest plugin
      
      Expected result: SMM transits the Controller to state marked as RestartState

   **Test Steps**

   1. **Test step**
      - SMM is started. Persistency mock returns update_session equals to true 
      - **Expected Results**

         - SMM starts Controller transition to state marked as ContinueUpdate, which is S_Startup
         - MachineFG::Startup is reached (successful response from FGM for GetInitialMachineStateTransitionResult mocked)
         - Agent_01 is transit to S_On (successful responses from FGM for DefaultFG and PlatformFG mocked)
         - Agent_02 is transit to S_On (successful responses from FGM for FG1, FG2 and FG3 mocked)
         - NM_NetworkHandle_PN1 is kFullCom (successful response from NM for NM_Instantiation_PN1 mocked)
         - Controller reaches state S_Startup as ContinueUpdate state and is set to initialized

   2. **Test step**
      - Mocking ResetMachine incoming call
      - **Expected Results**

         - SMM starts Controller transition to state marked as RestartState, which is S_Restart
         - SMM stops Agent_01 and Agent_02. Notification of both agents is state S_Off.
            - All FunctionGroup transitions are successful (successful responses from FGM for DefaultFG and PlatformFG mocked)
         - NM_NetworkHandle_PN1 is kNoCom (successful response from NM for NM_Instantiation_PN1 mocked)
         - MachineFG::Restart is reached (successful response from FGM for MachineFG mocked)
         - MachineFG::RestartOS is reached (successful response from FGM for MachineFG mocked)
         - Controller reaches state S_Restart as RestartState state

.. test_spec:: stateMachineManagerStopUpdateSession
   :id: TS_COMPONENT_STATE_MACHINE_MANAGER_STOP_UPDATE_SESSION
   :status: accepted
   :tests: SC_STM_SMM
   :tags: test_equi_class, test_interface

   **Test Environment**

      **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**

      This testcase verifies that the State Machine Manager implementation transits the Controller to the state marked as AfterUpdate when UCM calls StopUpdateSession.

      This test uses the configuration found in cfg001. :ref:`cfg001 configuration<cfg001_machine_configuration>`

      Description: SMM receives StopUpdateSession call from UpdateRequest plugin
      
      Expected result: SMM transits the Controller to state marked as AfterUpdate

   **Test Steps**

   1. **Test step**
      - SMM is started. Persistency mock returns update_session equals to true 
      - **Expected Results**

         - SMM starts Controller transition to state marked as ContinueUpdate, which is S_Startup
         - MachineFG::Startup is reached (successful response from FGM for GetInitialMachineStateTransitionResult mocked)
         - Agent_01 is transit to S_On (successful responses from FGM for DefaultFG and PlatformFG mocked)
         - Agent_02 is transit to S_On (successful responses from FGM for FG1, FG2 and FG3 mocked)
         - NM_NetworkHandle_PN1 is kFullCom (successful response from NM for NM_Instantiation_PN1 mocked)
         - Controller reaches state S_Startup as ContinueUpdate state and is set to initialized

   2. **Test step**
      - Mocking ResetMachine incoming call
      - **Expected Results**

         - SMM starts Controller transition to state marked as AfterUpdate, which is S_Full
         - MachineFG::Startup is already reached
         - Agent_01 and Agent_02 are already running. No transition needed
         - NM_NetworkHandle_PN1 is kFullCom (successful response from NM for NM_Instantiation_PN1 mocked)
         - Controller reaches state S_Full as AfterUpdate state
         - Controller is not in mode activeUpdateSession

.. test_spec:: stateMachineManagerRequestUpdateSession
   :id: TS_COMPONENT_STATE_MACHINE_MANAGER_REQUEST_UPDATE_SESSION
   :status: accepted
   :tests: SC_STM_SMM
   :tags: test_equi_class, test_interface

   **Test Environment**

      **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**

      This testcase verifies that the State Machine Manager implementation is informed that an update session was granted, and protects STM against shutdown.

      This test uses the configuration found in cfg001. :ref:`cfg001 configuration<cfg001_machine_configuration>`

      Description: SMM receives RequestUpdateSession call from UpdateRequest plugin
      
      Expected result: SMM enters in update session mode protecting Controller against shutdown

   **Test Steps**

   1. **Test step**
      - SMM is started. Persistency mock returns update_session equals to false 
      - **Expected Results**

         - SMM starts Controller transition to state marked as InitialMode, which is S_Startup
         - MachineFG::Startup is reached (successful response from FGM for GetInitialMachineStateTransitionResult mocked)
         - Agent_01 is transit to S_On (successful responses from FGM for DefaultFG and PlatformFG mocked)
         - Agent_02 is transit to S_On (successful responses from FGM for FG1, FG2 and FG3 mocked)
         - NM_NetworkHandle_PN1 is kFullCom (successful response from NM for NM_Instantiation_PN1 mocked)
         - Controller reaches state S_Startup as InitialMode state and is set to initialized

   2. **Test step**
      - Mocking RequestUpdateSession incoming call
      - **Expected Results**

         - SMM acknowledge the update session and enters in update session mode (blocking shutdown requests)

   3. **Test step**
      - Mocking external application incoming request for Controller with trigger 107, which would transit the controller to a shutdown state 
      - **Expected Results**

         - Controller rejects the request with EV_EH_SET_SM_UPDATE_IN_PROGRESS
         - Controller remains in S_Startup state 

   3. **Test step**
      - Mocking external application incoming request for Controller with trigger 101, which would transit the controller to S_Full.
      - **Expected Results**

         - Controller transits to S_Full
            - MachineFG::Startup remains
            - all transitions success (mocking successful response from FGM and NM)
         - Controller is still in update session mode
