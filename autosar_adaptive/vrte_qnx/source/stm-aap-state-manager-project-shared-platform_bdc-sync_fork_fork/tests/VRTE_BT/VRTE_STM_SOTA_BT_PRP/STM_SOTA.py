#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2023"

from pathlib import Path
import pytest
import sys

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from stm_test_tools import binary_test

class STM_SOTA_BT_PRP(binary_test.TestCase):
    SMS_CONTROLLER_ID = 'state_machine_controller_proxy_exe/RootSwComponentPrototype_controller_proxy/SwComponentPrototype_SMM/RP_SMS_Controller'
    SMS_CONTROLLER_ID_ONE_SHOT = 'state_machine_one_shot_proxy_exe/RootSwComponentPrototype_one_shot_proxy/SwComponentPrototype_SMM/RP_SMS_Controller'
    SMS_AGENT_01_ID = 'state_machine_agent_01_proxy_exe/RootSwComponentPrototype_agent_01_proxy/SwComponentPrototype_SMM/RP_SMS_Agent_01'
    SMS_AGENT_01_ID_ONE_SHOT = 'state_machine_one_shot_agent1_proxy_exe/RootSwComponentPrototype_one_shot_agent1_proxy/SwComponentPrototype_SMM/RP_SMS_Agent_01'
    SMS_AGENT_02_ID = 'state_machine_agent_02_proxy_exe/RootSwComponentPrototype_agent_02_proxy/SwComponentPrototype_SMM/RP_SMS_Agent_02'
    SMS_AGENT_02_ID_ONE_SHOT = 'state_machine_one_shot_agent2_proxy_exe/RootSwComponentPrototype_one_shot_agent2_proxy/SwComponentPrototype_SMM/RP_SMS_Agent_02'

    def test_simple_agent_rename(self):
        '''
        This test covers a complete simple update procedure.
        The update only consists of a new configuration (Agent_02 is being renamed to Agent_0B)
        '''

        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')

        # StartUpdateSession
        # ----------------------------------------------------------------------
        self.start_app(binary_test.ExampleApp.UCM_MOCK)

        # Make sure it fails before UpdateAllowed = true (SWS_SM_00630)
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 5') # STATUS_REJECTED

        # After update is allowed, the start update request shall succeed (SWS_SM_00631)
        self.start_app(binary_test.ExampleApp.UPALLOWED_PROXY, args=[""])
        self.assert_execute(f'echo "true" > {self.np_base}/UpdateAllowed')
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('Persisted update flag set to "true"') # SWS_SM_EXT_00002
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0') # STATUS_SUCCESS

        # Check that a second StartUpdateSession() call fails (SWS_SM_00209):
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 9') # STATUS_NOT_ALLOWED_MULTIPLE_UPDATE_SESSIONS

        # Check that the controller interface now rejects a restart request:
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT, '107'])
        self.assert_trace('<EV_EH_SET_SM_UPDATE_IN_PROGRESS><Controller;107>')
        self.assert_trace('RequestState response from SMM is 15')  # EV_EH_SET_SM_UPDATE_IN_PROGRESS is mapped to '15' in state_machine_service_impl.hpp

        # Check that the controller still accepts other requests (stop all agents):
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT, '100'])
        self.assert_trace('<EV_EH_SET_SM_STATE_SUCCESS><Controller;100>')
        self.assert_trace('RequestState response from SMM is 0')

        # Check that the controller still accepts other requests (start all agents):
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT, '101'])
        self.assert_trace('<EV_EH_SET_SM_STATE_SUCCESS><Controller;101>')
        self.assert_trace('RequestState response from SMM is 0')

        # Check that Agent_02 interface is still reachable (we send trigger 2002 in order to switch it from S_On to S_Calibrate)
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT_A2, args=[self.SMS_AGENT_02_ID_ONE_SHOT, '2002'])
        self.assert_trace('RequestState response from SMM is 0')

        # PrepareUpdate(FG2, FG3)
        # ----------------------------------------------------------------------

        # We do not care about the order in which the FGs are set to off.
        trace_index = self.next_trace_idx

        self.assert_execute(f'echo "FG2;FG3" > {self.np_base}/PrepareUpdate')

        # SWS_SM_00633, SWS_SM_00206
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;Off>', start_index=trace_index) # FG1 is part of the same agent
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG2;Off>', start_index=trace_index)
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG3;Off>', start_index=trace_index)

        # Check that the agent state machine was shut down (SWS_SM_00634, SWS_SM_00636)
        self.assert_trace('<EV_EH_SET_SM_STATE_SUCCESS><Agent_02;PrepareUpdateTrigger>')

        self.assert_trace('UpdateRequest::PrepareUpdate() result = 0') # SWS_SM_00636

        # Check that SMS stopped the corresponding interfaces:
        self.assert_trace('Stopping SMS interface for Agent_02')

        # Check that Agent_02 interface is not reachable anymore.
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT_A2, args=[self.SMS_AGENT_02_ID_ONE_SHOT, '2002'])
        self.assert_trace('Expected to get one instance. Got 0')

        # Check that the controller does not accept any other requests after PrepareUpdate (SWS_SM_00632):
        self.start_app(binary_test.ExampleApp.SMS_MOCK_CONTR, args=[self.SMS_CONTROLLER_ID])
        self.assert_execute(f'echo "101" > {self.np_base}/RequestState')
        self.assert_trace('"Controller" is blocked during this SOTA update.')
        self.assert_trace('RequestState(101) returned: 15')

        # Replace the configuration file (rename A1 to A2)
        # ----------------------------------------------------------------------
        self.assert_execute('mv /opt/vrte/stm-project/etc/ecu-cfg/cfg001 /opt/vrte/stm-project/etc/ecu-cfg/cfg001.orig')
        self.assert_execute('mv /opt/vrte/stm-project/etc/ecu-cfg/cfg004 /opt/vrte/stm-project/etc/ecu-cfg/cfg001')


        # VerifyUpdate(FG2, FG3)
        # ----------------------------------------------------------------------

        self.assert_execute(f'echo "FG2;FG3" > {self.np_base}/VerifyUpdate')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;On>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG2;On>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG3;On>')
        self.assert_trace('Processing requests for Agent_0B - S_On - VerifyUpdateTrigger - S_On') # SWS_SM_00638
        self.assert_trace('<EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_0B;START_AND_BLOCK>')
        self.assert_trace('UpdateRequest::VerifyUpdate() result = 0') # SWS_SM_00640

        # Check that Agent_0B interface is reachable but blocked. (SWS_SM_00649)
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT_A2, args=[self.SMS_AGENT_02_ID_ONE_SHOT, '2002'])
        self.assert_trace('RequestState(2002) returned: 15')

        # Check that Agent_0B interface is reachable but blocked. (SWS_SM_00637)
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT, '101'])
        self.assert_trace('RequestState(101) returned: 15')

        # StopUpdateSession (SWS_SM_00205)
        # ----------------------------------------------------------------------

        self.assert_execute(f'echo "1" > {self.np_base}/StopUpdateSession')
        self.assert_trace('Broadcasting <EV_SMM_UPDATE_SESSION_INACTIVE>')

        # SWS_SM_EXT_00646
        self.assert_trace('Processing requests for Controller - S_Full - AfterUpdateTrigger - S_Full')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG1;On>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG2;On>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG3;On>')

        self.assert_trace('UpdateRequest::StopUpdateSession() result = 0')

        # Check that the controller interface now accepts a shutdown request again (SWS_SM_00647):
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT, '110'])
        self.assert_trace('Success processing requests for Controller - S_Shutdown - 110')
        #self.assert_shutdown()

    def test_prepare_rollback(self):
        '''
        Test PrepareRollback
        '''

        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')

        self.start_app(binary_test.ExampleApp.UCM_MOCK)

        # PrepareRollback shall fail before Update is active
        self.assert_execute(f'echo "FG2;FG3" > {self.np_base}/PrepareRollback')
        self.assert_trace('UpdateRequest::PrepareRollback() result = 5') # STATUS_REJECTED

        # StartUpdateSession
        # ----------------------------------------------------------------------

        # After update is allowed, the start update request shall succeed
        self.start_app(binary_test.ExampleApp.UPALLOWED_PROXY, args=[""])
        self.assert_execute(f'echo "true" > {self.np_base}/UpdateAllowed')
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0') # STATUS_SUCCESS

        # PrepareRollback(FG2, FG3) (SWS_SM_00208)
        # ----------------------------------------------------------------------

        # We do not care about the order in which the FGs are set to off.
        trace_index = self.next_trace_idx

        self.assert_execute(f'echo "FG2;FG3" > {self.np_base}/PrepareRollback')

        # SWS_SM_00642
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;Off>', start_index=trace_index) # FG1 is part of the same agent
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG2;Off>', start_index=trace_index)
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG3;Off>', start_index=trace_index)

        # Check that the agent state machine was shut down (SWS_SM_00643)
        self.assert_trace('<EV_EH_SET_SM_STATE_SUCCESS><Agent_02;PrepareRollbackTrigger>')

        # SWS_SM_00645
        self.assert_trace('UpdateRequest::PrepareRollback() result = 0')

        # Check that the controller does not accept any other requests after PrepareRollback (SWS_SM_00641):
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT, '101'])
        self.assert_trace('"Controller" is blocked during this SOTA update.')
        self.assert_trace('RequestState(101) returned: 15')


    @pytest.mark.glob(configset = 'cfg004')
    def test_overall_timeout(self):
        '''
        Test that after the SOTA timeout hits, we are able to trigger a shutdown again.
        '''

        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')

        # StartUpdateSession
        # ----------------------------------------------------------------------
        self.start_app(binary_test.ExampleApp.UCM_MOCK)

        # After update is allowed, the start update request shall succeed
        self.start_app(binary_test.ExampleApp.UPALLOWED_PROXY, args=[""])
        self.assert_execute(f'echo "true" > {self.np_base}/UpdateAllowed')
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0') # STATUS_SUCCESS

        # Check that the controller interface now rejects a restart request:
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT, '107'])
        self.assert_trace('<EV_EH_SET_SM_UPDATE_IN_PROGRESS><Controller;107>')
        self.assert_trace('RequestState response from SMM is 15')  # EV_EH_SET_SM_UPDATE_IN_PROGRESS is mapped to '15' in state_machine_service_impl.hpp

        # Wait for the timeout (SWS_SM_EXT_00073)
        self.assert_trace('Update session timed out.', is_error_trace=True)

        # Check that the controller interface now accepts a shutdown request:
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT, '107'])
        self.assert_trace('Success processing requests for Controller - S_Shutdown - 107')
        #self.assert_shutdown()


    @pytest.mark.glob(configset = 'cfg005')
    def test_failed_fg_state_changes(self):
        '''
        Test that PREPARE_UPDATE_FAILED(7) is returned, when PrepareUpdate fails due to failing to change an FG state.
        Test that PREPARE_ROLLBACK_FAILED(8) is returned, when PrepareRollback fails due to failing to change an FG state.
        '''

        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')

        # StartUpdateSession
        # ----------------------------------------------------------------------
        self.start_app(binary_test.ExampleApp.UCM_MOCK)

        # After update is allowed, the start update request shall succeed
        self.start_app(binary_test.ExampleApp.UPALLOWED_PROXY, args=[""])
        self.assert_execute(f'echo "true" > {self.np_base}/UpdateAllowed')
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0') # STATUS_SUCCESS

        # PrepareUpdate
        # ----------------------------------------------------------------------
        # Should fail due to failing to change an FG state
        self.assert_execute(f'echo "FG2;FG3" > {self.np_base}/PrepareUpdate')
        self.assert_trace('PrepareUpdate(FG2;FG3) returned: 7')  # SWS_SM_00635

        # PrepareRollback
        # ----------------------------------------------------------------------
        # Should fail due to failing to change an FG state
        self.assert_execute(f'echo "FG2;FG3" > {self.np_base}/PrepareRollback')
        self.assert_trace('PrepareRollback(FG2;FG3) returned: 8')  # SWS_SM_00644

    def test_verify_update_fails(self):
        '''
        Test that VERIFY_UPDATE_FAILED(6) is returned, when VerifyUpdate fails due to failing to change an FG state.
        '''

        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')

        # StartUpdateSession
        # ----------------------------------------------------------------------
        self.start_app(binary_test.ExampleApp.UCM_MOCK)
        self.start_app(binary_test.ExampleApp.UPALLOWED_PROXY, args=[""])
        self.assert_execute(f'echo "true" > {self.np_base}/UpdateAllowed')
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0') # STATUS_SUCCESS

        # PrepareUpdate(FG2, FG3)
        # ----------------------------------------------------------------------
        self.assert_execute(f'echo "FG2;FG3" > {self.np_base}/PrepareUpdate')
        self.assert_trace('UpdateRequest::PrepareUpdate() result = 0')

        # Replace the configuration file
        # ----------------------------------------------------------------------
        self.assert_execute('mv /opt/vrte/stm-project/etc/ecu-cfg/cfg001 /opt/vrte/stm-project/etc/ecu-cfg/cfg001.orig')
        self.assert_execute('mv /opt/vrte/stm-project/etc/ecu-cfg/cfg005 /opt/vrte/stm-project/etc/ecu-cfg/cfg001')

        # VerifyUpdate(FG2, FG3)
        # ----------------------------------------------------------------------
        self.assert_execute(f'echo "FG2;FG3" > {self.np_base}/VerifyUpdate')
        self.assert_trace('UpdateRequest::VerifyUpdate() result = 6') # SWS_SM_00639
	
    def test_controller_blocked_in_nm_changes(self):
        '''
        This test covers the partial and full blocking of the controller during an update session when a NM handle state
        change take place.
        This test will only consider the prepare update stage of an update session.
        '''
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')

        # Start UCM and NM mock apps
        # ----------------------------------------------------------------------
        self.start_app(binary_test.ExampleApp.UCM_MOCK)

        # Update is allowed, start update request success
        self.start_app(binary_test.ExampleApp.UPALLOWED_PROXY, args=[""])
        self.assert_execute(f'echo "true" > {self.np_base}/UpdateAllowed')
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0') # STATUS_SUCCESS

        # Check that the controller still accepts nm handle state changes that does not restart/shutdown the machine
        # and in machines that are not involved in the update session:
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT, '113'])
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 113')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Controller;113>')
        self.assert_trace('Success processing requests for Controller - S_Agent01_Off - 113')
        self.assert_trace('Broadcasting <EV_NM_NOTIFY_NMH_STATE><60000;kNoCom>')
        self.assert_trace('setSmState Controller - S_Startup')
        self.assert_trace('Success processing requests for Controller - S_Startup - NM_NetworkHandle_PN1/noCom')

        # Check that the controller rejects nm handle state changes that trigger a restart/shutdown the machine
        # during an active update session:
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT, '114'])
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 114')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Controller;114>')
        self.assert_trace('Success processing requests for Controller - S_PN1_On - 114')
        self.assert_trace('Broadcasting <EV_NM_NOTIFY_NMH_STATE><60000;kFullCom>')
        self.assert_trace('RequestState response from SMM is 15')  # EV_EH_SET_SM_UPDATE_IN_PROGRESS is mapped to '15' in state_machine_service_impl.hpp
        # Turn off PN1 to avoid  heavy load in SMM during update
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT, '115'])
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 115')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Controller;115>')
        self.assert_trace('Success processing requests for Controller - S_PN1_Off - 115')

        # PrepareUpdate(FG2, FG3)
        # ----------------------------------------------------------------------

        # We do not care about the order in which the FGs are set to off.
        trace_index = self.next_trace_idx

        self.assert_execute(f'echo "FG2;FG3" > {self.np_base}/PrepareUpdate')

        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;Off>', start_index=trace_index) # FG1 is part of the same agent
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG2;Off>', start_index=trace_index)
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG3;Off>', start_index=trace_index)

        self.assert_trace('UpdateRequest::PrepareUpdate() result = 0')

        # Check that SMS stopped the corresponding interfaces:
        self.assert_trace('Stopping SMS interface for Agent_02')

        # Check that the controller blocks NM handle state changes during an active update session
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT, '113'])
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 113')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Controller;113>')
        self.assert_trace('Success processing requests for Controller - S_Agent01_Off - 113')
        self.assert_trace('Broadcasting <EV_NM_NOTIFY_NMH_STATE><60000;kNoCom>')
        self.assert_trace('State Machine: Controller is involved in the current SOTA, state change request will not be processed')

        # Replace the configuration file (rename A2 to AB)
        # ----------------------------------------------------------------------
        self.assert_execute('mv /opt/vrte/stm-project/etc/ecu-cfg/cfg001 /opt/vrte/stm-project/etc/ecu-cfg/cfg001.orig')
        self.assert_execute('mv /opt/vrte/stm-project/etc/ecu-cfg/cfg004 /opt/vrte/stm-project/etc/ecu-cfg/cfg001')


        # VerifyUpdate(FG2, FG3)
        # ----------------------------------------------------------------------

        self.assert_execute(f'echo "FG2;FG3" > {self.np_base}/VerifyUpdate')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;On>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG2;On>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG3;On>')
        self.assert_trace('Success processing requests for Agent_0B - S_On - VerifyUpdateTrigger')
        #Network handle state is still kFullCom and shall trigger a state change at Agent_0B
        self.assert_trace('State Machine: Agent_0B is involved in the current SOTA, state change request will not be processed')


    def test_resetmachine_and_continueupdate(self):
        '''
        This test covers the reset machine complete sequence including restart in an ongoing update session
        '''

        # Step 1
        #----------------------------------
        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH', start_index=0)
        self.assert_trace('No update session detected. Requesting Controller InitMode.')
        self.assert_trace('No active update session detected.')
        self.assert_trace('OfferService successful')
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        
        # Step 2
        #----------------------------------
        self.start_app(binary_test.ExampleApp.UPALLOWED_PROXY, args=[""])
        self.assert_process('ara-updateallowed')
        self.assert_execute(f'echo "true" > {self.np_base}/UpdateAllowed')
        self.assert_trace('UpdateAllowed field has been updated to kUpdateAllowed')

        # Step 3
        #----------------------------------
        self.start_app(binary_test.ExampleApp.UCM_MOCK)
        self.assert_process('ara-urproxyapp')
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('Persisted update flag set to "true"') # SWS_SM_00204
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0') # STATUS_SUCCESS

        # Step 4
        #----------------------------------
        self.assert_execute(f'echo "1" > {self.np_base}/ResetMachine')
        self.assert_trace('UpdateRequest::ResetMachine() received')  # SWS_SM_91016, SWS_SM_00202
        self.assert_trace('Broadcasting <EV_EH_RESET_MACHINE>')
        self.assert_trace('SMM about to start ResetMachine procedure...')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><MachineFG;Restart>')

        # Step 5
        #----------------------------------
        # NOTE: terminating the processes is not working yet. This is no blocker, since it only means, that the
        #       the processes will not terminate via SIGTERM, but via SIGKILL. The purpose of this BT is still fully
        #       reached. This issue will be addressed with the ticket 73092 
        # self.assert_kill_process(binary_test.ExampleApp.UCM_MOCK.value.binary_name)
        # self.assert_kill_process(binary_test.ExampleApp.UPALLOWED_PROXY.value.binary_name)

        # Step 6
        #----------------------------------
        self.restart()
        self.assert_restart()

        # Step 7
        #----------------------------------   
        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH', start_index=0) # stm daemon was started
        self.assert_trace('Update session active at startup phase. Shutdown/Restart will be prevented.') # SMM detected update session
        self.assert_trace('SMM about to start ContinueUpdate procedure...') # SMM will request ContinueUpdate
        self.assert_trace('Processing requests for Controller - S_Startup - ContinueUpdate - S_Startup') 
        self.assert_trace('Ongoing update session detected.') # UpdateRequest detected update session
        self.assert_trace('OfferService successful') # UpdateRequest servicer offered
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')  # ContinueUpdate finalized and Startup finished
        self.assert_trace('Starting up with an already running update session.')  # UpdateRequest ready to get any further UCM call

        # Step 8
        #---------------------------------- 
        self.start_app(binary_test.ExampleApp.UCM_MOCK)
        self.assert_process('ara-urproxyapp')
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 9') # SWS_SM_00209: STATUS_NOT_ALLOWED_MULTIPLE_UPDATE_SESSIONS

        # Step 9
        #---------------------------------- 
        self.assert_execute(f'echo "1" > {self.np_base}/StopUpdateSession')
        self.assert_trace('Broadcasting <EV_SMM_UPDATE_SESSION_INACTIVE>')
        self.assert_trace('Processing requests for Controller - S_Startup - AfterUpdateTrigger - S_Full') # SWS_SM_EXT_00646
        self.assert_trace('UpdateRequest::StopUpdateSession() result = 0')


        # Step 10
        #---------------------------------- 
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT, '110'])
        self.assert_trace('Requesting state transition EV_EH_SET_SM_STATE Controller;110')
        self.assert_trace('Processing Controller ActionList for nextState: S_Shutdown')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><MachineFG;Shutdown>')


    def test_verify_reject_update_request(self):
        '''
        This test shall execute verify that the PrepareUpdate, VerifyUpdate, and PrepareRollback functions reject 
        any calls containing a FunctionGroup parameter listed in the rejectUpdateFGList
        '''

        # Step 1
        #----------------------------------
        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH', start_index=0)
        self.assert_trace('No update session detected. Requesting Controller InitMode.')
        self.assert_trace('No active update session detected.')
        self.assert_trace('OfferService successful')
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')

        # Step 2
        #----------------------------------
        # NOTE: Start update session
        self.start_app(binary_test.ExampleApp.UCM_MOCK)
        self.start_app(binary_test.ExampleApp.UPALLOWED_PROXY, args=[""])
        self.assert_execute(f'echo "true" > {self.np_base}/UpdateAllowed')
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0') # STATUS_SUCCESS
        
        # Step 3
        #----------------------------------
        # NOTE: Rejecting FunctionGrup in 'PrepareUpdate'   
        self.assert_execute(f'echo "PlatformFG;DefaultFG" > {self.np_base}/PrepareUpdate')
        self.assert_trace('UpdateRequest::PrepareUpdate(PlatformFG,DefaultFG) received')
        self.assert_trace('"PlatformFG" is not allowed in Update.', is_error_trace=True)
        self.assert_trace('UpdateRequest::PrepareUpdate() result = 7 (Contains rejected FGs)') # SWS_SM_EXT_00077
        
        # Step 4
        #----------------------------------
        # NOTE: Rejecting FunctionGrup in 'VerifyUpdate'
        self.assert_execute(f'echo "PlatformFG;DefaultFG" > {self.np_base}/VerifyUpdate')
        self.assert_trace('UpdateRequest::VerifyUpdate(PlatformFG,DefaultFG) received')
        self.assert_trace('"PlatformFG" is not allowed in Update.', is_error_trace=True)
        self.assert_trace('UpdateRequest::VerifyUpdate() result = 6 (Contains rejected FGs)') # SWS_SM_EXT_00077
        
        # Step 5
        #----------------------------------
        # NOTE: Rejecting FunctionGrup in 'PrepareRollback'
        self.assert_execute(f'echo "PlatformFG;DefaultFG" > {self.np_base}/PrepareRollback')
        self.assert_trace('UpdateRequest::PrepareRollback(PlatformFG,DefaultFG) received')
        self.assert_trace('"PlatformFG" is not allowed in Update.', is_error_trace=True)
        self.assert_trace('UpdateRequest::PrepareRollback() result = 8 (Contains rejected FGs)') # SWS_SM_EXT_00077
        
        # Step 6
        #---------------------------------- 
        self.assert_execute(f'echo "1" > {self.np_base}/StopUpdateSession')
        self.assert_trace('Broadcasting <EV_SMM_UPDATE_SESSION_INACTIVE>')
        self.assert_trace('Processing requests for Controller - S_Startup - AfterUpdateTrigger - S_Full') # SWS_SM_EXT_00646
        self.assert_trace('UpdateRequest::StopUpdateSession() result = 0')

        # Step 7
        #---------------------------------- 
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT, '110'])
        self.assert_trace('Requesting state transition EV_EH_SET_SM_STATE Controller;110')
        self.assert_trace('Processing Controller ActionList for nextState: S_Shutdown')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><MachineFG;Shutdown>')
        
        # TODO: Remove this line once the issue is fixed.
        self.assert_trace('Ignoring SIGTERM signal because request shutdown has been not received yet', is_error_trace=True)


if __name__ == "__main__":
    binary_test.run()