.. test_spec:: validate_stm_at_startup
   :id: TS_BINARY_SMOKETEST
   :status: accepted
   :tests: SWS_SM_00001, SWS_SM_00005, SWS_SM_00203, SWS_SM_EXT_00038, SWS_SM_EXT_00034, SWS_SM_EXT_00053,SWS_SM_EXT_00050,
           SB_LIB_STM_GENERIC,
           SB_EXE_RB-STM-SHUTDOWN_OS,
           SB_EXE_RB-STM,
           SB_EXE_STM-SHUTDOWN_OS,
           PUB_ARA_STM_GETINITIALMACHINESTATETRANSITIONRESULT,
           PUB_ARA_STM_REPORTEXECUTIONSTATE   


   =========
   Test case
   =========
   
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **ECU RESET REQUEST AND EXECUTE**                                                                                                                    |
   +======================================================================================================================================================+
   | **ACTOR:** STM                                                                                                                                       |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE:** STM starts the system correctly                                                                                                        |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. System is started.                                                                                                                                |
   | #. Shared libraries are loaded.                                                                                                                      |
   | #. Reported execution state kRunning to the ExM.                                                                                                     |
   | #. Initial State Machine Transition is successfull.                                                                                                  |
   | #. STM sends SM_STARTUP_FINISHED                                                                                                                     |
   | #. Initial and first periodic heartbeat after 5 seconds is reported (Alive-Supervision)                                                              |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | None                                                                                                                                                 |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+

   ==========
   Test setup
   ==========

      **Test case name : STM_SmokeTest**

      .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============

      .. literalinclude:: /tests/VRTE_QT/VRTE_STM_SmokeTest/STM_SmokeTest.py
