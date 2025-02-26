#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import utils

class STM_SOTA_UpdateTimeout_QT_PRP(utils.TestCase):
    def test_verify_that_in_a_non_terminated_update_session_a_osm_state_change_back_from_update_to_run_will_be_performed_according_to_the_configured_timeout_value(self):

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('Shutdown is prevented')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')
        self.assert_trace('Timeout thread timed out (name: "Prevent_Shutdown_Timeout")')
        self.assert_trace('Broadcasting <EV_OSM_RUN_ENTERED>')

if __name__ == "__main__":
    utils.run()
