.. _10_Compiler_Security_Flags:

10. Compiler Security Flags
===========================

The definition of compiler security flags requirements are defined in the following docupedia link:
https://inside-docupedia.bosch.com/confluence2/spaces/MPC4/pages/792367114/Compiler+Defenses

The following chapter describes compiler security flags requirements for `system security`.

.. req-sw:: compiler options.
   :id: REQ_SW_SYSTEM_SECURITY_COMPILER_FLAGS_01
   :da_safety_integrity: QM
   :derives: CB_930592, CB_507493, CB_507491, CB_276459
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Draft
   :da_test_platform: Review
   :da_verification_criteria: Code Review
   :da_cfr_index: Low
   :da_req_category: REQ

   The software intended to run on the ECU shall be compiled with following compiler flags enabled.
   1. -fPIE (default) and -pie for Position Independent Executables (PIE)
   2. -fpic (default) and -fPIC for Position Independent Code (PIC)
   3. -fstack-protector-strong for Stack buffer overflow Protection

.. req-sw:: Preprocessor option.
   :id: REQ_SW_SYSTEM_SECURITY_COMPILER_FLAGS_02
   :da_safety_integrity: QM
   :derives: CB_930592
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Draft
   :da_test_platform: Review
   :da_verification_criteria: Code Review
   :da_cfr_index: Low
   :da_req_category: REQ

   The software intended to run on the ECU shall be compiled with following preprocessor flag "-D_FORTIFY_SOURCE=2" enabled. 

   Description:
   Enables fortified C library functions with enhanced compile-time and runtime checks to validate buffer boundaries and prevent unsafe memory operations.
   At level 2, stricter bounds checking is applied (including structure member validation) to detect buffer overflows and out-of-bounds access early.

.. req-sw:: Linker Options.
   :id: REQ_SW_SYSTEM_SECURITY_COMPILER_FLAGS_03
   :da_safety_integrity: QM
   :derives: CB_930592
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Draft
   :da_test_platform: Review
   :da_verification_criteria: Code Review
   :da_cfr_index: Low
   :da_req_category: REQ

   The software intended to run on the ECU shall be compiled with following linker flags enabled.
   1. -pie (default) to enable positional independent executable
   2. -Wl,-z,relro (partial relero) to 
   3. -Wl,-z,defs

   Description:
   partial relero marks read-only segments as read-only after relocation processing, preventing modification of critical sections like the Global Offset Table (GOT) 
   and Procedure Linkage Table (PLT) to mitigate GOT/PLT overwrite attacks.
   -Wl,-z,defs to ensure all symbols are defined at link time, preventing undefined symbol vulnerabilities that could lead to runtime errors or security issues.
