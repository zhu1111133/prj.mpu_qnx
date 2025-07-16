#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import utils
import pytest

class STM_PHM_RecoveryHandler_QT_PRP(utils.TestCase):
    def test_recoverhandler_defaultfgoff(self):
        '''
        PHM Recovery handler DefaultFG Off
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.PHMRECOVERY_MOCK, args=['DefaultFG'])
        self.assert_trace('CPhmRecoveryAction::RecoveryHandler: got result for event "DefaultFG;Off"')

    def test_recoverhandler_defaultfgofftwice(self):
        '''
        PHM Recovery handler DefaultFG Off twice
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.PHMRECOVERY_MOCK, args=['DefaultFG'])
        self.assert_trace('CPhmRecoveryAction::RecoveryHandler: got result for event "DefaultFG;Off"')
        self.start_app(utils.ExampleApp.PHMRECOVERY_MOCK, args=['DefaultFG'])
        self.assert_trace('CPhmRecoveryAction::RecoveryHandler: timeout for event "DefaultFG;Off"')

    def test_recoverhandler_machinefgoff(self):
        '''
        PHM Recovery handler MachineFG
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.PHMRECOVERY_MOCK, args=['MachineFG'])
        self.assert_trace('Execution error for "MachineFG" is not handled')

    def test_recoverhandler_wrongfgfgoff(self):
        '''
        PHM Recovery handler WrongFG
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.PHMRECOVERY_MOCK, args=['WrongFG'])
        self.assert_trace('Could not find function group "WrongFG"')

if __name__ == "__main__":
    utils.run()
