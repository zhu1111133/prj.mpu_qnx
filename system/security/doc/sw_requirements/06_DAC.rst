.. _06_DAC:

06. DAC (Discretionary Access Control)
======================================

Requirements of UserID and GroupID ranges are defined the following share point link:
https://bosch.sharepoint.com/:x:/r/sites/msteams_54deef82/Shared%20Documents/General/10_Technical_Materials/01_Security/Requirements%20-%20DAC%20Ranges.xlsx?d=wb61b13192dbf407eb6ead2e6a17e826c&csf=1&web=1&e=SUnY8S

.. req-sw:: UID and GID Assignment for Kernel, Drivers and BSP Applications.
   :id: REQ_SW_SYSTEM_SECURITY_DAC_01
   :da_safety_integrity: QM
   :derives: CB_732511, CB_507493, CB_507491, CB_276459
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Verify that kernel, driver applications are assigned UID and GID 
                              values in the range 1 to 1001 and 6000 to 65000 for  BSP applications by executing "pidin users" and 
                              confirming the respective entries.
   :da_cfr_index: Low
   :da_req_category: REQ

   The ECU shall run with following UID and GID ranges,
   1. 1 to 1001 for kernel, drivers applications
   2. 6000 to 6500 for BSP applications.

   Description:
   Reserving the UID/GID range 1 to 1001 for kernel, driver and 6000 to 6500 for BSP applications 
   ensures a clear and auditable separation of system-level processes from higher-layer software components, 
   supporting the principle of least privilege.

.. req-sw:: UID and GID Assignment for VRTE Middleware and Platform Applications.
   :id: REQ_SW_SYSTEM_SECURITY_DAC_02
   :da_safety_integrity: QM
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

   Note:
   The list of middleware applications shall be find here https://inside-docupedia.bosch.com/confluence2/spaces/MPC4/pages/1021687895/02.+VRTE+Security

   Description:
   Allocating the UID/GID range 2000 to 5000 exclusively for VRTE middleware applications ensures
   clear process identity separation between middleware components and other software layers,
   enabling fine-grained access control enforcement.

.. req-sw:: UID and GID Assignment for Platform Applications (Non VRTE).
   :id: REQ_SW_SYSTEM_SECURITY_DAC_03
   :da_safety_integrity: QM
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

   Platform applications shall be assigned UID and GID ranging from 6501 to 7000.

   Description:
   Reserving the UID/GID range 6501 to 7000 for platform applications provides a well-defined identity
   boundary for platform-level software, supporting access control policies and system auditability.

.. req-sw:: UID and GID Assignment for Customer Project Applications.
   :id: REQ_SW_SYSTEM_SECURITY_DAC_04
   :da_safety_integrity: QM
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
