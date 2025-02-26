#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import utils

class STM_Dynamic_Component_Registration_And_Handling(utils.TestCase):
    def test_new_component_is_registered_during_runtime(self):
        '''
        Check that components can register and unregister dynamically.
        '''

        self.assert_trace('StartupFinished Reached')

        self.start_app(utils.ExampleApp.EXAMPLE_APP)

        self.assert_trace('New component connected (name: "ExampleComponent", state: "kInit", id:1)')

        self.assert_kill_process(utils.ExampleApp.EXAMPLE_APP.value.binary_name)

        self.assert_trace('Disconnect component with connection id: 1')

if __name__ == "__main__":
    utils.run()
