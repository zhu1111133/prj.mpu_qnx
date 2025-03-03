#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "DENSO Corporation, 2022"

import utils

class STM_FunctionGroupChangeBasedOnNm(utils.TestCase):
    def test_notify_clients_based_on_the_arxml_configuration(self):
        '''
        Check case when we receive a notification from NM mock and trigger a
        FG state change based on NM ARXML parsed configuration
        '''
        self.assert_trace('NetworkCurrentState notification for instanceID: [IPC]827409721 arrived...')
        self.assert_trace('NetworkCurrentState notification is kFullCom')
        self.assert_trace('Getting NetworkHandle by InstanceId: 60000')
        self.assert_trace('Found a network handle: NM_NetworkHandle_PN1')
        self.assert_trace('Getting FunctionGroupState by given NetworkHandle: NM_NetworkHandle_PN1')
        self.assert_trace('FunctionGroup found: DefaultFG;On')
        self.assert_trace('Broadcasting <EV_NM_NOTIFY_NMH_STATE><DefaultFG;On>')
        self.assert_trace('Skip: Trying to request the same FG state that you are in: DefaultFG;On')

if __name__ == "__main__":
    utils.run()
