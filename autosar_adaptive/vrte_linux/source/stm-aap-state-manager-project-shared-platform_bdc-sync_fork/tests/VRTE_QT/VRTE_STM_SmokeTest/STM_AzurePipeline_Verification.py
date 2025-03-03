#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import utils

class STM_AzurePipeline_Verification(utils.TestCase):
    '''
    Testcase that shall check whether the pytatoo framework and our
    TestCase base class both work as expected.
    '''

    def test_pipeline1(self):
        '''
        Start the image and check DLT trace
        '''

        # Make sure we receive the very first trace of the stm
        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH')

    def test_pipeline2(self):
        '''
        Shutdown system
        '''

        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH')
        self.shutdown()
        self.assert_shutdown()

    def test_pipeline3(self):
        '''
        Shutdown system after startup finished.
        This should be late enough so that rb-dltd has enough time to send the final trace
        to the DltClient before
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.shutdown()
        self.assert_shutdown()


    def test_pipeline4(self):
        '''
        Restart system multiple times.
        '''

        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH')

        self.restart()
        self.assert_restart()

        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH')

        self.restart()
        self.assert_restart()

        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH')

        self.restart()
        self.assert_restart()

        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH')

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
        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')

        # -----------------------------------------------------------------------
        self.start_app(utils.ExampleApp.EXAMPLE_APP)

        # Check that ExampleApp is connecting to STM interfaces.
        # StateMachineStateProxy
        self.assert_trace('ConnectSync<ara::sm::machine_state::proxy::TriggerInOut_StateMachineStateProxy>()')
        self.assert_trace('Connected to')

        # ComponentStateRequestProxy
        self.assert_trace('ConnectSync<ara::sm::proxy::TriggerOut_ComponentStateRequestProxy>()')
        self.assert_trace('Connected to')

        # StateDefaultFGProxy
        self.assert_trace('ConnectSync<ara::sm::default_fg::proxy::TriggerInOut_StateDefaultFGProxy>()')
        self.assert_trace('Connected to')

        # OsmStateProxy
        self.assert_trace('ConnectSync<ara::sm::proxy::TriggerOut_OsmStateProxy>()')
        self.assert_trace('Connected to')

        # GenericProxy
        self.assert_trace('ConnectSync<bosch::vrte::sm::proxy::TriggerIn_GenericProxy>()')
        self.assert_trace('Connected to')

        # -----------------------------------------------------------------------

        self.start_app(utils.ExampleApp.DIAG_MOCK, args=["Active"])
        # No ConnectSync() calls in DiagnosticConversation

        # -----------------------------------------------------------------------

        self.start_app(utils.ExampleApp.UCM_MOCK)
        self.assert_trace('ConnectSync<ara::sm::update_request::proxy::UpdateRequestProxy>()')
        self.assert_trace('Connected to')

        # -----------------------------------------------------------------------

        self.start_app(utils.ExampleApp.DIAGMONITOR_MOCK)
        self.assert_trace('ConnectSync<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::proxy::CRbDiagMonitorProxy>(FNV1A32("rb_stm$rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_diag/RP_DiagnosticMonitor_DefaultFG"))')
        self.assert_trace('Connected to')
        self.assert_trace('ConnectSync<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::proxy::CRbDiagMonitorProxy>(FNV1A32("rb_stm$rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_diag/RP_DiagnosticMonitor_MachineStateFG"))')
        self.assert_trace('Connected to')
        self.assert_trace('ConnectSync<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::proxy::CRbDiagMonitorProxy>(FNV1A32("rb_stm$rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_diag/RP_DiagnosticMonitor_CM"))')
        self.assert_trace('Connected to')

        # -----------------------------------------------------------------------

        self.start_app(utils.ExampleApp.PHMRECOVERY_MOCK)
        # No ConnectSync() calls in PHM Recovery Mock app

        # -----------------------------------------------------------------------

        self.start_app(utils.ExampleApp.ECURESET_MOCK)
        self.assert_trace('ConnectSync<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::ServiceHandlerProxy>()')
        self.assert_trace('Connected to')

if __name__ == "__main__":
    utils.run()
