#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import utils


class STM_ComponentState_Timeout_Retry(utils.TestCase):
    def test_ComponentStateChangeRequest_timeout(self):
        '''
        Check that State change request times out when ExampleApp does not respond to state change requests.
        '''

        self.assert_trace('StartupFinished Reached')

        self.start_app(utils.ExampleApp.EXAMPLE_APP, env={'COMPONENTSTATENOCONFIRM':'1'})

        self.assert_execute(f'echo "Update" > {self.np_base}/cm_state')

        self.assert_trace('ExampleComponent: Requesting state change (state: kUpdate, mode: 1)')
        self.assert_trace('Timeout thread started')
        self.assert_trace('Timeout thread timed out (name: "Component_Timeout_ExampleComponent")')
        self.assert_trace('Component state change request timed out')
        self.assert_trace('ExampleComponent: state: "kUpdate"')
        self.assert_trace('State change request failed (state: "kUpdate", status: 1)')

if __name__ == "__main__":
    utils.run()
