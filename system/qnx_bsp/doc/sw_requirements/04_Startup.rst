.. _04_Startup:

04. Startup
=========================

The following chapter describes all requirements for `startup`.

.. req-sw:: init_qnx.rc
   :id: REQ_SW_QNXBSP_STARTUP_01
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :derives: CB_838350, CB_838384
   :da_status: Submitted
   :da_verification_criteria: Verification through code review
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   init_qnx.rc shall function as the foundational system orchestrator responsible for the sequential and concurrent startup, 
   initial configuration, and essential resource management of all primary QNX Neutrino operating system components, 
   including kernel modules, device drivers, and core system services, to achieve a fully operational and stable computing environment. 
   It shall ensure that all essential OS processes are launched, monitored (implicitly by init if they crash), 
   and their interdependencies are met during the boot sequence.

.. req-sw:: security policy
   :id: REQ_SW_QNXBSP_STARTUP_02
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_generic_comment: Security policy will be considered in security requirement.
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start. 
                              2)Connect QNX console by UART serial port or ethernet SSH port. 
                              3)Using command "pidin -f_an" that all applications started from initqnx.rc have a type.
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   The startup script shall first of all push the security policy using secpolpush without argument, 
   which defaults to the default security policy location /proc/boot/secpol.bin

.. req-sw:: slogger2
   :id: REQ_SW_QNXBSP_STARTUP_03
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start. 
                              2)Connect QNX console by UART serial port or ethernet SSH port. 
                              3)Using command "pidin -fan" that pid of process bin/slogger2 should be seen
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   The driver slogger2 shall be started in initqnx.rc

.. req-sw:: pipe service
   :id: REQ_SW_QNXBSP_STARTUP_04
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start. 
                              2)Connect QNX console by UART serial port or ethernet SSH port. 
                              3)Using command "pidin -fan" that pid of process bin/slogger2 should be seen
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   The system shall include a dedicated pipe service, executed via /sbin/pipe, 
   whose primary function is to create and manage the /dev/pipe named pipe, 
   ensuring its availability for inter-process communication.

.. req-sw:: boardinfo
   :id: REQ_SW_QNXBSP_STARTUP_05
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Verification through code review
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   The system shall  execute  /sbin/boardinfo to retrive the boardinformation
