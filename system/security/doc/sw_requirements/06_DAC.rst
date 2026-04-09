.. _06_DAC:

06. DAC (Discretionary Access Control)
=======================

The following chapter describes file access control requirements for `system security`.

.. req-sw:: Rootless Application Execution.
   :id: REQ_SW_SYSTEM_SECURITY_DAC_01
   :da_safety_integrity: ASIL B
   :derives: CB_732511, CB_507493, CB_507491, CB_276459
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Verify that no application process is running with UID 0 (root) by executing "pidin users" 
                                and confirming no entries show root-owned application processes.
   :da_cfr_index: Low
   :da_req_category: REQ

   The ECU shall run all its applications rootless.

   Description:
   Running applications without root privileges reduces the attack surface and limits the potential
   damage caused by compromised processes. This ensures that no single application has unrestricted
   access to system resources, enhancing the overall security posture of the ECU.

.. req-sw:: UID and GID Assignment for Kernel, Drivers and BSP Applications.
   :id: REQ_SW_SYSTEM_SECURITY_DAC_02
   :da_safety_integrity: ASIL B
   :derives: CB_732511
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Verify that kernel, driver and BSP application processes are assigned UID and GID 
                                values in the range 1 to 1000 by executing "pidin users" and 
                                confirming the respective entries.
   :da_cfr_index: Low
   :da_req_category: REQ

   The ECU shall run with UID and GID ranging from 1 to 1000 assigned for kernel, drivers and BSP applications.

   Description:
   Reserving the UID/GID range 1 to 1000 for kernel, driver and BSP applications ensures a clear and
   auditable separation of system-level processes from higher-layer software components, supporting
   the principle of least privilege.

.. req-sw:: UID and GID Assignment for VRTE Middleware and Platform Applications.
   :id: REQ_SW_SYSTEM_SECURITY_DAC_03
   :da_safety_integrity: ASIL B
   :derives: CB_732511
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Verify that VRTE middleware application processes are assigned UID and GID 
                                values in the range 2000 to 5000 by executing "pidin users" and 
                                confirming the respective entries.
   :da_cfr_index: Low
   :da_req_category: REQ

   VRTE middleware applications shall be assigned UID and GID ranging from 2000 to 5000.

   Description:
   Allocating the UID/GID range 2000 to 5000 exclusively for VRTE middleware applications ensures
   clear process identity separation between middleware components and other software layers,
   enabling fine-grained access control enforcement.

.. req-sw:: UID and GID Assignment for Platform Applications (Non VRTE).
   :id: REQ_SW_SYSTEM_SECURITY_DAC_04
   :da_safety_integrity: ASIL B
   :derives: CB_732511
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Verify that platform application processes are assigned UID and GID 
                                values in the range 6000 to 7000 by executing "pidin users" and 
                                confirming the respective entries.
   :da_cfr_index: Low
   :da_req_category: REQ

   Platform applications shall be assigned UID and GID ranging from 6000 to 7000.

   Description:
   Reserving the UID/GID range 6000 to 7000 for platform applications provides a well-defined identity
   boundary for platform-level software, supporting access control policies and system auditability.

.. req-sw:: UID and GID Assignment for AOS and ASW Applications.
   :id: REQ_SW_SYSTEM_SECURITY_DAC_05
   :da_safety_integrity: ASIL B
   :derives: CB_732511
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Verify that AOS and ASW application processes are assigned UID and GID 
                                values in the range 10000 to 20000 by executing "pidin users" and 
                                confirming the respective entries.
   :da_cfr_index: Low
   :da_req_category: REQ

   AOS and ASW applications shall be assigned UID and GID ranging from 10000 to 20000.

   Description:
   Allocating the UID/GID range 10000 to 20000 for AOS and ASW applications ensures that adaptive
   operating system and application software components are clearly distinguishable from other
   software layers, enabling targeted access control and privilege management.

.. req-sw:: UID and GID Assignment for Customer Project Applications.
   :id: REQ_SW_SYSTEM_SECURITY_DAC_06
   :da_safety_integrity: ASIL B
   :derives: CB_732511
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Verify that customer project application processes are assigned UID and GID 
                                values in the range 21000 to 22000 by executing "pidin users" and 
                                confirming the respective entries.
   :da_cfr_index: Low
   :da_req_category: REQ

   Customer project applications shall be assigned UID and GID ranging from 21000 to 22000.

   Description:
   Reserving the UID/GID range 21000 to 22000 for customer project applications provides a dedicated
   and auditable identity space for customer-specific software, ensuring isolation from platform and
   middleware components and supporting the principle of least privilege.
