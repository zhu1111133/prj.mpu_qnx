.. test_spec:: recoverhandler_defaultfgoff
   :id: TS_BINARY_DYNAMIC_PHM_RECOVERYHANDLER_DEFAULTFG_OFF
   :status: accepted
   :tests: SWS_SM_00402, SWS_SM_00401, SWS_SM_EXT_00052,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHMRECOVERYACTION,
           PUB_ARA_STM_RECOVERYHANDLER
 

   =========
   Test case
   =========

   +---------------------------------------------------------------------------------------------------------------+
   | **Test 001 RecoverHandler_DefaultFGOff**                                                                      |
   +===============================================================================================================+
   | **ACTOR:** phmrecoverymockapp - Use phmrecoverymockapp to trigger a State change Request                      |
   +---------------------------------------------------------------------------------------------------------------+
   | **USE CASE**   This test verifies that a FunctionGroup State change request via PHM is performed              |
   +---------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                               |
   +---------------------------------------------------------------------------------------------------------------+
   | #. Request a FunctionGroup State change for "DefaultFG" from phmrecoverymockapp via PhmRecovery Interface     |
   | #. State will be changed from FunctionGroup state Run to Off                                                  |
   +---------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                            |
   +---------------------------------------------------------------------------------------------------------------+
   | #. DefaultFG state is in RUN state.                                                                           |
   | #. StartupFinished Reached.                                                                                   |
   +---------------------------------------------------------------------------------------------------------------+


.. test_spec:: recoverhandler_defaultfgofftwice
   :id: TS_BINARY_DYNAMIC_PHM_RECOVERYHANDLER_DEFAULTFG_OFF_TWICE
   :status: accepted
   :tests: SWS_SM_00402, SWS_SM_00401, SWS_SM_EXT_00052,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHMRECOVERYACTION
 

   =========
   Test case
   =========

   +---------------------------------------------------------------------------------------------------------------+
   | **Test 002 RecoverHandler_DefaultFGOffTwice**                                                                 |
   +===============================================================================================================+
   | **ACTOR:** phmrecoverymockapp - Use phmrecoverymockapp to trigger a State change Request                      |
   +---------------------------------------------------------------------------------------------------------------+
   | **USE CASE**  This test verifies that a FunctionGroup State change request via PHM is performed once but not  | 
   | twice                                                                                                         |
   +---------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                               |
   +---------------------------------------------------------------------------------------------------------------+
   | #. Request a FunctionGroup State change for "DefaultFG" from phmrecoverymockapp via PhmRecovery Interface     |
   | #. State will be changed from FunctionGroup state Run to Off                                                  |
   | #. Request a FunctionGroup State change for "DefaultFG" from phmrecoverymockapp via PhmRecovery Interface     |
   | #. State is Off, cannot be changed, runs into timeout                                                         |
   +---------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                            |
   +---------------------------------------------------------------------------------------------------------------+
   | #. DefaultFG state is in RUN state.                                                                           |
   | #. StartupFinished Reached.                                                                                   |
   +---------------------------------------------------------------------------------------------------------------+


.. test_spec:: recoverhandler_machinefgoff
   :id: TS_BINARY_DYNAMIC_PHM_RECOVERYHANDLER_MACHINEFG_OFF
   :status: accepted
   :tests: SWS_SM_00402, SWS_SM_00401, SWS_SM_EXT_00052,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHMRECOVERYACTION
 

   =========
   Test case
   =========

   +---------------------------------------------------------------------------------------------------------------+
   | **Test 003 RecoverHandler_MachineFGOff**                                                                      |
   +===============================================================================================================+
   | **ACTOR:** phmrecoverymockapp - Use phmrecoverymockapp to trigger a State change Request                      |
   +---------------------------------------------------------------------------------------------------------------+
   | **USE CASE** This test verifies that a FunctionGroup State change request via PHM is not performed for        |
   | "MachineFG"                                                                                                   |
   +---------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                               |
   +---------------------------------------------------------------------------------------------------------------+
   | #. Request a FunctionGroup State change for "MachineFG" from phmrecoverymockapp via PhmRecovery Interface     |
   | #. State will not be changed                                                                                  |
   +---------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                            |
   +---------------------------------------------------------------------------------------------------------------+
   | #. MachineFG state is in RUN state.                                                                           |
   | #. StartupFinished Reached.                                                                                   |
   +---------------------------------------------------------------------------------------------------------------+


.. test_spec:: recoverhandler_wrongfgfgoff
   :id: TS_BINARY_DYNAMIC_PHM_RECOVERYHANDLER_WGRONG_FG_OFF
   :status: accepted
   :tests: SWS_SM_00402, SWS_SM_00401, SWS_SM_EXT_00052,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHMRECOVERYACTION
 

   =========
   Test case
   =========

   +---------------------------------------------------------------------------------------------------------------+
   | **Test 004 RecoverHandler_WrongFGFGOff**                                                                      |
   +===============================================================================================================+
   | **ACTOR:** phmrecoverymockapp - Use phmrecoverymockapp to trigger a State change Request                      |
   +---------------------------------------------------------------------------------------------------------------+
   | **USE CASE** This test verifies that a FunctionGroup State change request via PHM is not performed for        |
   | "WrongFG"                                                                                                     |
   +---------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                               |
   +---------------------------------------------------------------------------------------------------------------+
   | #. Request a FunctionGroup State change for "WrongFG" from phmrecoverymockapp via PhmRecovery Interface       |
   | #. State will not be changed because component does not exists                                                |
   +---------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                            |
   +---------------------------------------------------------------------------------------------------------------+
   | #. StartupFinished Reached.                                                                                   |
   +---------------------------------------------------------------------------------------------------------------+

   ==========
   Test setup
   ==========

      **Test case name : STM_PHM_RecoveryHandler_QT_PRP**

      .. literalinclude:: /tests/Readme.md
      
   ==============
   Test execution
   ==============

      **STM_PHM_RecoveryHandler_QT_PRP.py :**

        .. literalinclude:: /tests/VRTE_QT/VRTE_STM_PHM_RecoveryHandler_QT_PRP/STM_PHM_RecoveryHandler_QT_PRP.py
