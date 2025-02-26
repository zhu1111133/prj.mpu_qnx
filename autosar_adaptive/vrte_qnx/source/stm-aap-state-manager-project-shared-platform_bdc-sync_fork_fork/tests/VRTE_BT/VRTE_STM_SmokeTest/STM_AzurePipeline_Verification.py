#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2023"

from pathlib import Path
import sys

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from stm_test_tools import binary_test

class STM_AzurePipeline_Verification(binary_test.TestCase):
    '''
    Testcase that shall check whether the pytatoo framework and our
    TestCase base class both work as expected.
    '''

    def test_pipeline1(self):
        '''
        Start the image and check DLT trace
        '''

        # Make sure we receive the very first trace of the stm
        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH', start_index=0)

    def test_pipeline2(self):
        '''
        Shutdown system
        '''

        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH', start_index=0)
        self.shutdown()
        self.assert_shutdown()

    def test_pipeline3(self):
        '''
        Shutdown system after startup finished.
        This should be late enough so that rb-dltd has enough time to send the final trace
        to the DltClient before
        '''

        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>', start_index=0)
        self.shutdown()
        self.assert_shutdown()

    def test_pipeline4(self):
        '''
        Restart system multiple times.
        '''

        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH', start_index=0)

        self.restart()
        self.assert_restart()

        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH', start_index=0)

        self.restart()
        self.assert_restart()

        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH', start_index=0)

        self.restart()
        self.assert_restart()

        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH', start_index=0)

    def test_pipeline5(self):
        '''
        - Check uname -a and list the content of /opt/vrte.
        - Start running all test apps.
        - Check that test apps connect to STM interfaces successfully.
        '''

        self.assert_execute('uname -a', print_stdout=True)
        self.assert_execute('find /opt/vrte/', print_stdout=True)
        self.assert_execute('ulimit -a', print_stdout=True)

        # EXAMPLE_APP requires STM to run.
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>', start_index=0)

        # -----------------------------------------------------------------------
        self.start_app(binary_test.ExampleApp.EXAMPLE_APP)

        # Check that ExampleApp is connecting to STM interfaces.

        # ComponentStateRequestProxy
        if self.cm_activated:
            self.assert_trace('ConnectSync<ara::sm::proxy::TriggerOut_ComponentStateRequestProxy>()')
            self.assert_trace('Connected to')

        # # StateDefaultFGProxy
        # self.assert_trace('ConnectSync<ara::sm::default_fg::proxy::TriggerInOut_StateDefaultFGProxy>()')
        # self.assert_trace('Connected to')

        # GenericProxy
        if self.cm_activated:
            self.assert_trace('ConnectSync<bosch::vrte::sm::proxy::TriggerIn_GenericProxy>()')
            self.assert_trace('Connected to')

        # -----------------------------------------------------------------------

        self.start_app(binary_test.ExampleApp.DIAG_MOCK, args=["Active"])
        # No ConnectSync() calls in DiagnosticConversation

        # -----------------------------------------------------------------------

        self.start_app(binary_test.ExampleApp.UCM_MOCK)
        self.assert_trace('ConnectSync<ara::sm::update_request::proxy::UpdateRequestProxy>()')
        self.assert_trace('Connected to')

        # -----------------------------------------------------------------------

        self.start_app(binary_test.ExampleApp.DIAGMONITOR_MOCK)
        self.assert_trace('ConnectSync<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::proxy::CRbDiagMonitorProxy>(FNV1A32("rb_stm$rb_dm/rb_dm_RootSwComponent/dia_vrteplugin_rbdiag_eventmanagement/STM_DefaultFGStateTransitionFault_Event__rCRbDiagMonitor"))')
        self.assert_trace('Connected to')
        self.assert_trace('ConnectSync<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::proxy::CRbDiagMonitorProxy>(FNV1A32("rb_stm$rb_dm/rb_dm_RootSwComponent/dia_vrteplugin_rbdiag_eventmanagement/STM_MachineFGStateTransitionFault_Event__rCRbDiagMonitor"))')
        self.assert_trace('Connected to')
        if self.cm_activated:
            self.assert_trace('ConnectSync<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::proxy::CRbDiagMonitorProxy>(FNV1A32("rb_dm/rb_dm_RootSwComponent/dia_vrteplugin_rbdiag_eventmanagement/STM_ComponentStateTransitionFault_Event__rCRbDiagMonitor"))')
            self.assert_trace('Connected to')

        # -----------------------------------------------------------------------

        self.start_app(binary_test.ExampleApp.PHMRECOVERY_MOCK,args=['/RB/VRTE/Mode_Declaration_Groups/DefaultFG'])
        # No ConnectSync() calls in PHM Recovery Mock app

        # -----------------------------------------------------------------------

        self.start_app(binary_test.ExampleApp.ECURESET_MOCK)
        self.assert_trace('ConnectSync<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::ServiceHandlerProxy>()')
        self.assert_trace('Connected to')

if __name__ == "__main__":
    binary_test.run()
