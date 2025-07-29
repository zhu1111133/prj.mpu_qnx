#!/usr/bin/env python3
import utils

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

class STM_OSM_State_Change_Timeout_QT_PRP(utils.TestCase):
    def test_verify_that_a_new_component_is_registered_at_statemanagement_during_runtime(self):

        self.assert_trace('StartupFinished Reached')
        self.start_app(utils.ExampleApp.EXAMPLE_APP, env={'COMPONENTSTATENOCONFIRM':'1'})

        # Trigger requests **MemoryTest** state for Component
        self.assert_execute(f'echo "MemoryTest" > {self.np_base}/cm_state')
        self.assert_trace('Setting "ExampleComponent" to state "MemoryTest"')

        # Trigger requests **Shutdown** state for Component
        # OSM doesn't receive event "cm::EV_CM_ALL_COMP_OSM_PREPARE_SHUTDOWN".
        # After 30 seconds, OSM forces to change from PREPARE_SHUTDOWN to SHUTDOWN
        self.assert_execute(f'echo "Shutdown" > {self.np_base}/machinestate_state')
        self.log.info('Start waiting 30 seconds for OSM forced to change from PREPARE_SHUTDOWN to SHUTDOWN')
        self.assert_trace('OsmState: Notifier received (OsmStateType: "OsmShutdownReachedTrue")', timeout=90)

        # Verify log in STM without order
        self.assert_trace('OSM PREPARE_SHUTDOWN state entry', start_index=0)
        self.assert_trace('Timeout thread started (timeout: 30000 ms, name: "Prepare_Shutdown_Timeout")', start_index=0)
        self.assert_trace('Timeout thread timed out (name: "Prepare_Shutdown_Timeout")', start_index=0)
        self.assert_trace('PREPARE_SHUTDOWN timeout activated (30000 ms). Trying to proceed to SHUTDOWN state by sending EV_OSM_FSM_PREPARE_SHUTDOWN_TIMEOUT.', start_index=0)
        self.assert_trace('Reach PREPARE_SHUTDOWN state', start_index=0)
        self.assert_trace('PONR = TRUE', start_index=0)
        self.assert_trace('OSM SHUTDOWN state entry', start_index=0)

        # Verify log in ExampleApp without order
        self.assert_trace('OsmState: Notifier received (OsmStateType: "OsmPrepareShutdownEntered")', start_index=0)
        self.assert_trace('ComponentStateRequest received (component: "ExampleComponent", state: kOff, mode: kVoluntary)', start_index=0)
        self.assert_trace('OsmState: Notifier received (OsmStateType: "OsmShutdownEntered")', start_index=0)
        self.assert_trace('StateMachineState: Notifier received (FGStateinResult: "Shutdown", FGError: 0)', start_index=0)

        self.assert_shutdown()

if __name__ == "__main__":
    utils.run()
