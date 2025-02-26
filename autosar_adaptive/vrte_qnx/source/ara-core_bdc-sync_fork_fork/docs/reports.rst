##################
Additional Reports
##################

*****************************
Extension Requirements Status
*****************************

.. needpie:: AdaptivePlatformCore Extension Requirements
   :labels: verified, accepted, in clarification, new/changed, implemented, rejected, obsolete 
   :explode: 0.2, 0.2, 0.2, 0.2, 0.2, 0.2, 0.2
   :colors: coral, gold, mediumblue, midnightblue, darkgreen, grey, crimson

   "SWS_AUTOSAR_CORETYPES_EXT" in id and type == 'sw_req' and status == 'verified'
   "SWS_AUTOSAR_CORETYPES_EXT" in id and type == 'sw_req' and status == 'accepted'
   "SWS_AUTOSAR_CORETYPES_EXT" in id and type == 'sw_req' and status == 'in clarification'
   "SWS_AUTOSAR_CORETYPES_EXT" in id and type == 'sw_req' and status == 'new/changed'
   "SWS_AUTOSAR_CORETYPES_EXT" in id and type == 'sw_req' and status == 'implemented'
   "SWS_AUTOSAR_CORETYPES_EXT" in id and type == 'sw_req' and status == 'rejected'
   "SWS_AUTOSAR_CORETYPES_EXT" in id and type == 'sw_req' and status == 'obsolete'

*******************************
Software-Test Execution Metrics
*******************************

.. needpie:: Test Specifications
   :labels: BinaryTests, ComponentTests, UnitTests
   :explode: 0.2, 0.2, 0.2
   :colors: lightblue, turquoise, lightgreen

   type == 'test_spec' and 'TS_BT' in id
   type == 'test_spec' and 'TS_CT' in id
   type == 'test_spec' and 'TS_UT' in id

.. needpie:: Test Results 
   :labels: BinaryTestResults, ComponentTestResults, UnitTestResults
   :explode: 0.2, 0.2, 0.2
   :colors: lightblue, turquoise, lightgreen

   type == 'testcase' and 'BT_' in id
   type == 'testcase' and 'CT_' in id
   type == 'testcase' and 'UT_' in id

.. needpie:: Test Result Status
   :labels: passed, failure
   :explode: 0.0, 0.2
   :colors: green, red

   type == 'testcase' and result == 'passed'
   type == 'testcase' and result == 'failure'
