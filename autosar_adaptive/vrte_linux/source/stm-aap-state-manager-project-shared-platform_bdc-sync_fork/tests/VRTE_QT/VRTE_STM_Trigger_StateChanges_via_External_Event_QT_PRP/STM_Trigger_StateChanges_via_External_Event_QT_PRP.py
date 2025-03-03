#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2023"

import utils

class STM_Trigger_StateChanges_via_External_Event_QT_PRP(utils.TestCase):
    def test_adaptive_application_requests_osm_state_change_and_gets_notification(self):
        '''
        Adaptive application request OSM state changes and get notifications
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.EXAMPLE_APP)

        # Trigger state Diagnostic to OSM
        self.assert_execute(f'echo "Diagnostic" > {self.np_base}/osm_state')
        self.assert_trace('Received OSM state request and created event : <EV_EH_OSM_REQUEST_STATE_DIAGNOSTIC>')
        self.assert_trace('Exit RUN state')
        self.assert_trace('Enter DIAGNOSTIC state')
        self.assert_trace('OSM DIAGNOSTIC state entry')
        self.assert_trace('Notifying clients on OSM state change : <EV_OSM_STATE_DIAGNOSTIC_REACHED>')
        # Trace log of example app
        self.assert_trace('Setting OSM state to "Diagnostic"', start_index = 0)
        self.assert_trace('Notifier received (OsmStateType: "OsmDiagnosticReached"', start_index = 0)

        # Trigger state Run to OSM
        self.assert_execute(f'echo "Run" > {self.np_base}/osm_state')
        self.assert_trace('Received OSM state request and created event : <EV_EH_OSM_REQUEST_STATE_RUN>')
        self.assert_trace('Exit DIAGNOSTIC state')
        self.assert_trace('OSM RUN state entry')
        self.assert_trace('Notifying clients on OSM state change : <EV_OSM_RUN_REACHED>')
        # Trace log of example app
        self.assert_trace('Setting OSM state to "Run"', start_index = 0)
        self.assert_trace('Notifier received (OsmStateType: "OsmRunReached"', start_index = 0)

        # Trigger state Calibrate to OSM
        self.assert_execute(f'echo "Calibrate" > {self.np_base}/osm_state')
        self.assert_trace('Received OSM state request and created event : <EV_EH_OSM_REQUEST_STATE_CALIBRATE>')
        self.assert_trace('Exit RUN state')
        self.assert_trace('Enter CALIBRATE state')
        self.assert_trace('OSM CALIBRATE state entry')
        self.assert_trace('Notifying clients on OSM state change : <EV_OSM_STATE_CALIBRATE_REACHED>')
        # Trace log of example app
        self.assert_trace('Setting OSM state to "Calibrate"', start_index = 0)
        self.assert_trace('Notifier received (OsmStateType: "OsmCalibrateReached"', start_index = 0)

        # Trigger state Run to OSM
        self.assert_execute(f'echo "Run" > {self.np_base}/osm_state')
        self.assert_trace('Received OSM state request and created event : <EV_EH_OSM_REQUEST_STATE_RUN>')
        self.assert_trace('Exit CALIBRATE state')
        self.assert_trace('OSM RUN state entry')
        self.assert_trace('Notifying clients on OSM state change : <EV_OSM_RUN_REACHED>')
        # Trace log of example app
        self.assert_trace('Setting OSM state to "Run"', start_index = 0)
        self.assert_trace('Notifier received (OsmStateType: "OsmRunReached"', start_index = 0)

    def test_adaptive_application_requests_a_component_state_and_component_state_is_changed(self):
        '''
        Adaptive appllication request a Component state changes and Component state is changed
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.EXAMPLE_APP)

        # Trigger state Off to Component
        self.assert_execute(f'echo "Off" > {self.np_base}/cm_state')
        self.assert_trace('Received CM state request and created event : <EV_EH_EXAMPLE_COMPONENT_REQUEST_OFF>')
        self.assert_trace('Requesting component state change (component: "ExampleComponent", state: "kOff", mode: 1)')
        self.assert_trace('Got ComponentStateStatus update of component "ExampleComponent" with state "kOff" with status')
        self.assert_trace('Component state changed (name: "ExampleComponent", state: "kOff"')
        self.assert_trace('ExampleComponent: state: "kOff"')
        self.assert_trace('ExampleComponent: State change successfull.')
        # Trace log of example app
        self.assert_trace('ComponentStateRequest received (component: "ExampleComponent", state: kOff, mode: kVoluntary)', start_index=0)

        # Trigger state On to Component
        self.assert_execute(f'echo "On" > {self.np_base}/cm_state')
        self.assert_trace('Received CM state request and created event : <EV_EH_EXAMPLE_COMPONENT_REQUEST_ON>')
        self.assert_trace('Requesting component state change (component: "ExampleComponent", state: "kOn", mode: 1)')
        self.assert_trace('Got ComponentStateStatus update of component "ExampleComponent" with state "kOn" with status')
        self.assert_trace('Component state changed (name: "ExampleComponent", state: "kOn"')
        self.assert_trace('ExampleComponent: state: "kOn"')
        self.assert_trace('ExampleComponent: State change successfull.')
        # Trace log of example app
        self.assert_trace('ComponentStateRequest received (component: "ExampleComponent", state: kOn, mode: kVoluntary)', start_index=0)

        # Trigger state Update to Component
        self.assert_execute(f'echo "Update" > {self.np_base}/cm_state')
        self.assert_trace('Received CM state request and created event : <EV_EH_EXAMPLE_COMPONENT_REQUEST_UPDATE>')
        self.assert_trace('Requesting component state change (component: "ExampleComponent", state: "kUpdate", mode: 1)')
        self.assert_trace('Got ComponentStateStatus update of component "ExampleComponent" with state "kUpdate" with status')
        self.assert_trace('Component state changed (name: "ExampleComponent", state: "kUpdate"')
        self.assert_trace('ExampleComponent: state: "kUpdate"')
        self.assert_trace('ExampleComponent: State change successfull.')
        # Trace log of example app
        self.assert_trace('ComponentStateRequest received (component: "ExampleComponent", state: kUpdate, mode: kVoluntary)', start_index=0)

        # Trigger state MemoryTest to Component
        self.assert_execute(f'echo "MemoryTest" > {self.np_base}/cm_state')
        self.assert_trace('Received CM state request and created event : <EV_EH_EXAMPLE_COMPONENT_REQUEST_MEMORY_TEST>')
        self.assert_trace('Requesting component state change (component: "ExampleComponent", state: "kMemory_Test", mode: 1)')
        self.assert_trace('Got ComponentStateStatus update of component "ExampleComponent" with state "kMemory_Test" with status')
        self.assert_trace('Component state changed (name: "ExampleComponent", state: "kMemory_Test"')
        self.assert_trace('ExampleComponent: state: "kMemory_Test"')
        self.assert_trace('ExampleComponent: State change successfull.')
        # Trace log of example app
        self.assert_trace('ComponentStateRequest received (component: "ExampleComponent", state: kMemory_Test, mode: kVoluntary)', start_index=0)

if __name__ == "__main__":
    utils.run()
