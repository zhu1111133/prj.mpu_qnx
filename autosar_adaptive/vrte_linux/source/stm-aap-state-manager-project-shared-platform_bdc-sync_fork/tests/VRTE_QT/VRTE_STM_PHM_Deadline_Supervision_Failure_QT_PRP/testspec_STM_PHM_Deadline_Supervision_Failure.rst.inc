.. test_spec:: deadline_supervision_failure
   :id: TS_BINARY_DEADLINE_SUPERVISION_FAILURE
   :status: accepted
   :tests: SWS_SM_EXT_00055,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHM_REPORTER,
           PUB_ARA_PHM_REPORT_CHECKPOINT
 

   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **TEST 001 TEST DEADLINE SUPERVISION CHECKPOINTS PERIOD **                                                                                           |
   +======================================================================================================================================================+
   | **ACTOR:** STM                                                                                                                                       |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. Calculate period between 2 deadline supervision checkpoints                                                                                       |
   | #. Check whether the period is satisfied between **MIN = 0.009s, MAX = 5s**                                                                          |
   | #. If the period does not satisfy deadline limitation requirement, assert fail testcase                                                              |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. No pre-condition is needed                                                                                                                        |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   
   ==========
   Test setup
   ==========

      **Test case name : STM_PHM_Deadline_Supervision_Failure_QT_PRP**

      .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============

        .. literalinclude:: /tests/VRTE_QT/VRTE_STM_PHM_Deadline_Supervision_Failure_QT_PRP/STM_PHM_Deadline_Supervision_Failure_QT_PRP.py

