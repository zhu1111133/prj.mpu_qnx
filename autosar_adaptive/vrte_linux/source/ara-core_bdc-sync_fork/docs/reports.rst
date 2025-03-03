#######
Reports
#######

.. toctree::
   :maxdepth: 1

   quality_doc/QG_reports.rst

*******************
Requirements Status
*******************

Autosar Requirements
====================

.. needpie:: AdaptivePlatformCore Requirements
   :labels: verified, accepted, in clarification, new/changed, implemented, rejected, obsolete 
   :explode: 0.2, 0.2, 0.2, 0.2, 0.2, 0.2, 0.2
   :colors: coral, gold, mediumblue, midnightblue, darkgreen, grey, crimson

   type == 'sw_req' and status == 'verified'
   type == 'sw_req' and status == 'accepted'
   type == 'sw_req' and status == 'in clarification'
   type == 'sw_req' and status == 'new/changed'
   type == 'sw_req' and status == 'implemented'
   type == 'sw_req' and status == 'rejected'
   type == 'sw_req' and status == 'obsolete'

Autosar Extension Requirements
==============================

.. needpie:: Autosar Extension Requirements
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


******************************
Software Test Execution Status
******************************

.. needpie:: Test specifications (Types)
   :labels: BinaryTests, ComponentTests, UnitTests
   :explode: 0.2, 0.2, 0.2
   :colors: lightblue, turquoise, lightgreen

   type == 'test_spec' and 'TS_BINARY' in id
   type == 'test_spec' and 'TS_COMPONENT' in id
   type == 'test_spec' and 'TS_CLASS' in id

.. needpie:: Results (Types)
   :labels: BinaryTestCaseResults, ComponentTestsCaseResults, UnitTestsCaseResults
   :explode: 0.2, 0.2, 0.2
   :colors: lightblue, turquoise, lightgreen

   type == 'testcase' and 'BT_' in id
   type == 'testcase' and 'SCT_' in id
   type == 'testcase' and 'UT_' in id

.. needpie:: Test results (Status)
   :labels: passed, failure
   :explode: 0.0, 0.2
   :colors: green, red

   type == 'testcase' and result == 'passed'
   type == 'testcase' and result == 'failure'
