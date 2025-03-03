#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import utils
class STM_PHM_Deadline_Supervision_Failure_QT_PRP(utils.TestCase):
    def test_deadline_supervision_failure(self):
        '''
        Test if the period of 2 deadline supervision checkpoints is between MIN_DEADLINE = 0.009s and MAX_DEADLINE = 50s
        MIN_DEADLINE and MAX_DEADLINE is in configuration file in the path: 
        tests/VRTE_QT/config/VRTEonQNX/arxml_class1_qemu_qnx_ar-21-11/saf-aap-platform-health-management/PlatformHealthManagementContribution_demoApps.arxml
        tests/VRTE_QT/config/VRTEonLinux/arxml_class1_qemu_qnx_ar-21-11/saf-aap-platform-health-management/PlatformHealthManagementContribution_demoApps.arxml

        '''
        MAX_DEADLINE = 50
        MIN_DEADLINE = 0.009
        trace_checkpoint_start = 'Report Checkpoint se0_stm_main::Checkpoints::se0_stm_main_start'
        trace_checkpoint_final = 'Report Checkpoint se0_stm_main::Checkpoints::se0_stm_main_final'
        self.assert_trace(trace_checkpoint_start)
        self.assert_trace(trace_checkpoint_final)
        self.assert_period_between_traces(trace_checkpoint_start, trace_checkpoint_final, MIN_DEADLINE, MAX_DEADLINE)
        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')

if __name__ == "__main__":
    utils.run()
