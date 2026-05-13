.. _07_ASLR:

07. Address Space Layout Randomization (ASLR)
=============================================

The following chapter describes Address Space Layout Randomization (ASLR) requirements for `system security`.

.. req-sw:: Enable Address Space Layout Randomization.
   :id: REQ_SW_SYSTEM_SECURITY_ASLR_01
   :da_safety_integrity: QM
   :derives: CB_595878, CB_507493, CB_507491, CB_276459
   :da_general_comment: Reviewed with VMT2KOR and KDD6KOR.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Verify ASLR is enabled by checking the system configuration and observing 
                                that process memory layouts differ across multiple executions 
                                of the same binary using "ps -ef | grep procnto" or equivalent QNX tools.
   :da_cfr_index: Low
   :da_req_category: REQ

   The software shall enable Address Space Layout Randomization (ASLR) in the operating system to randomize process memory layouts at load time.

   Description:
   ASLR randomizes the memory addresses used by processes at load time, making it significantly
   harder for an attacker to predict target memory locations and exploit memory corruption
   vulnerabilities such as buffer overflows or return-oriented programming (ROP) attacks.
   Enabling ASLR is a fundamental exploit mitigation technique for hardening the ECU against
   memory-based attacks.

.. req-sw:: Position Independent Executables and Code.
   :id: REQ_SW_SYSTEM_SECURITY_ASLR_02
   :da_safety_integrity: QM
   :derives: CB_595878
   :da_general_comment: Reviewed with VMT2KOR and KDD6KOR.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Code Review
   :da_cfr_index: Low
   :da_req_category: REQ

   The software shall ensure that all executable binaries intended to run on the ECU are built as Position Independent Executables (PIE) and 
   Position Independent Code (PIC).

   Description:
   PIE and PIC are prerequisites for ASLR to be fully effective on executable binaries. Without PIE,
   the main executable is loaded at a fixed address, negating the benefits of ASLR for the binary
   itself. Building all binaries as PIE/PIC ensures that the full benefit of memory layout
   randomization is realized across all process components.

.. req-sw:: Randomization of Memory Regions.
   :id: REQ_SW_SYSTEM_SECURITY_ASLR_03
   :da_safety_integrity: QM
   :derives: CB_595878
   :da_general_comment: Reviewed with VMT2KOR and KDD6KOR.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Verify that executable code, data segments, stack, and heap memory regions 
                                are randomized across process executions by comparing the memory maps of the same process 
                                across multiple runs using "pidin -p <PID> mem" and confirming differing base addresses.
                                Execute "ps -ef" command to list down the process IDs and use the respective PID for 
                                "pidin -p <PID> mem" command to check memory layout randomization across multiple runs.
   :da_cfr_index: Low
   :da_req_category: REQ

   The software shall ensure that executable code, data segments, stack, and heap memory regions are randomized across process executions.

   Description:
   Comprehensive randomization of all memory regions — including the code segment, data segment,
   stack, and heap — ensures that an attacker cannot reliably predict the location of any memory
   region. Partial randomization (e.g., only stack or heap) leaves exploitable fixed-address regions.
   Full randomization across all segments is required to provide effective protection against
   memory-based attacks.
