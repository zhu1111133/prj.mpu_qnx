# @copyright 2023 ETAS GmbH. All rights reserved.
'''
InitMonitorTest
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.

import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
from pathlib import PurePosixPath
import unittest
import pytest
import lib.utils as utils
from time import sleep
from lib.udstest import UdsTestCase, tests

processNameRbdiagEventmanagementTestApp = 'RbdiagEventmanagementTestApp'

class InitMonitorTest(UdsTestCase):

   @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
   @tests('SWS_DM_01095')
   def test_initMonitor_for_controlDTCSetting(self):
      '''
      Test Design
      -----------

      Goal
      ~~~~
      Test that when controlDtcSetting(off) called then for all DTCs the InitMonitor callback of the ara::diag::Monitor interface shall be called exactly one time with parameter set to kDisabled.

      Procedure
      ~~~~~~~~~
      Get the current number of times initMonitor call back for controlDtcSetting(off) is logged.
      Call the controlDtcSetting(off) service.
      Read initMonitor notification logged in monitor application after the controlDtcSetting(off) call.
      Test that for all the DTCs, the initMonitor notifications are called exactly once with reason kDisabled.

      Verification
      ~~~~~~~~~~~~
      Verify that for all the DTCs, the initMonitor notifications are called exactly once with reason kDisabled.

      '''
      test_step = 'Diagnostic_Session_Control-default'
      self.assertTrue( utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

      log_file = PurePosixPath(f'/tmp/{processNameRbdiagEventmanagementTestApp}.log')
      initMonitorControlDtcList = ["monitor_bcdefa is called for reason 3 !", "monitor_efabcd is called for reason 3 !", "monitor_bbccdd is called for reason 3 !", "monitor_121212 is called for reason 3 !", "monitor_cdefab is called for reason 3 !", "monitor_123456 is called for reason 3 !", "monitor_321654 is called for reason 3 !", "monitor_abcdef is called for reason 3 !", "monitor_654321 is called for reason 3 !", "monitor_fabcde is called for reason 3 !", "monitor_ccddbb is called for reason 3 !", "monitor_112233 is called for reason 3 !"]

      test_step = 'wait for 1s delay to make sure log is updated'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, 1, testerPresent=False), msg=test_step)

      countBeforeControlDtcOff = []
      for initMonitor in initMonitorControlDtcList :
         countBeforeControlDtcOff.append(utils.search_for_string(self.ssh_client, log_file, string=initMonitor))

      test_step = 'Diagnostic_Session_Control-programming'
      self.assertTrue(
         utils.VRTE_DiagnosticSession(self.dc, session=0x02),
         msg=test_step
      )

      test_step = 'Change_ControlDTCSetting_off'
      self.assertTrue(
         utils.VRTE_ControlDTCSetting(self.dc, '02', 'FF FF FF'),
         msg=test_step
      )

      test_step = 'wait for 1s delay to make sure log is updated'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, 1, testerPresent=False), msg=test_step)

      countAfterControlDtcOff = []
      for initMonitor in initMonitorControlDtcList :
         countAfterControlDtcOff.append(utils.search_for_string(self.ssh_client, log_file, string=initMonitor))

      test_step = 'Check the initMonitor call delegation based on memId'
      for i in range(len(initMonitorControlDtcList)) :
         test_result='\"' + processNameRbdiagEventmanagementTestApp + '\": The initMonitor call for all monitors of each memory not called as expected!'
         self.assertEqual(countAfterControlDtcOff[i], (countBeforeControlDtcOff[i] +1), msg=test_result)

      test_step = 'Change_ControlDTCSetting_on'
      self.assertTrue(
         utils.VRTE_ControlDTCSetting(self.dc, '01', 'FF FF FF'),
         msg=test_step
      )

      test_step = 'Diagnostic_Session_Control-default'
      self.assertTrue( utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

   @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
   @tests('SWS_DM_00562')
   def test_initMonitor_for_clearDTC(self):
      '''
      Test Design
      -----------

      Goal
      ~~~~
      Test that when clearDTC with memory selection is called then for all DTCs assigned to that event memory the InitMonitor callback of the ara::diag::Monitor interface shall be called exactly one time.

      Procedure
      ~~~~~~~~~
      Get the current number of times initMonitor call back for clearDTC (for memory selection 00) is logged.
      Call the clearDTC service for memory selection user defined memory 00.
      Read initMonitor notification logged in monitor application after the clearDTC call (for memory selection 00).
      Test that for only the DTCs belonging to user defined memory 00, the initMonitor notifications are called exactly once with reason kClear.

      Verification
      ~~~~~~~~~~~~
      Verify that only for the DTCs belonging to user defined memory 00, the initMonitor notifications are called exactly once.

      '''
      initMonitorExcludeList = ["monitor_123456 is called for reason 0 !", "monitor_abcdef is called for reason 0 !", "monitor_cdefab is called for reason 0 !", "monitor_ccddbb is called for reason 0 !", "monitor_654321 is called for reason 0 !", "monitor_321654 is called for reason 0 !", "monitor_112233 is called for reason 0 !", "monitor_fabcde is called for reason 0 !", "monitor_121212 is called for reason 0 !"]

      test_step = 'Diagnostic_Session_Control-default'
      self.assertTrue( utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

      log_file = PurePosixPath(f'/tmp/{processNameRbdiagEventmanagementTestApp}.log')
      initMonitorClearList = ["monitor_bcdefa is called for reason 0 !", "monitor_efabcd is called for reason 0 !", "monitor_bbccdd is called for reason 0 !"]

      test_step = 'wait for 1s delay to make sure log is updated'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, 1, testerPresent=False), msg=test_step)

      countBeforeClear = []
      for initMonitor in initMonitorClearList:
         countBeforeClear.append(utils.search_for_string(self.ssh_client, log_file, string=initMonitor))

      excludeListCountBeforeCall = utils.search_for_strings(self.ssh_client, log_file, strings=initMonitorExcludeList)

      test_step = 'Clear_Diagnostic_Information'
      self.assertTrue(
         utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF 00'),
         msg=test_step
      )

      test_step = 'wait for 1s delay to make sure log is updated'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, 1, testerPresent=False), msg=test_step)

      countAfterClear = []
      for initMonitor in initMonitorClearList:
         countAfterClear.append(utils.search_for_string(self.ssh_client, log_file, string=initMonitor))

      excludeListCountAfterCall = utils.search_for_strings(self.ssh_client, log_file, strings=initMonitorExcludeList)

      test_step = 'Check the initMonitor call delegation based on memId'
      test_result='\"' + processNameRbdiagEventmanagementTestApp + '\": The initMonitor call for unintended monitor gets the call!'
      self.assertEqual(excludeListCountAfterCall, excludeListCountBeforeCall, msg=test_result)
      for i in range(len(initMonitorClearList)) :
         test_result='\"' + processNameRbdiagEventmanagementTestApp + '\": The initMonitor call for all monitors of user defined memory 00 not called as expected!'
         self.assertEqual(countAfterClear[i], (countBeforeClear[i] +1), msg=test_result)
if __name__ == '__main__':
   unittest.main()
