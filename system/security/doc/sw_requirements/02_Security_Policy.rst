.. _02_Security_Policy:

02. Security Policy
===================

The following chapter describes security policies requirements for `system security`.

.. req-sw:: Activation of Mandatory Access Control.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_01
   :da_safety_integrity: QM
   :derives: CB_276418, CB_507493, CB_507491, CB_276459
   :da_general_comment: Reviewed with VMT2KOR and KDD6KOR.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Execute "secpol -Q" command on target which should outputs 32bit policy ID. This validates security policy is pushed and active in the system.
   :da_cfr_index: Low

   :da_req_category: REQ

   The operating system shall support and enable Mandatory Access Control (MAC) mechanisms to enforce fine-grained access control policies.

   Description:
   Enabling Mandatory Access Control (MAC) in the operating system provides a robust security mechanism to restrict unauthorized access to system resources and prevent potential security breaches.
   By enforcing fine-grained access control policies, MAC enhances the overall security posture of the automotive system, mitigating the risk of unauthorized access, data breaches, and malicious activities.

.. req-sw:: Least Privileges.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_02
   :da_safety_integrity: QM
   :derives: CB_276418
   :da_general_comment: Reviewed with VMT2KOR and KDD6KOR.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 1. Verification shall be done by comparing policies from code against on the policies on the target.
                              2. Execute "secpol -c" command on target which should outputs the list of processes and their privileges.
                                 This should be compared with the expected privileges defined in the security policy.
   :da_cfr_index: Low
   :da_req_category: REQ

   Each software binary within the operating system shall adhere to the principle of least privileges, 
   ensuring that it operates with the minimum permissions necessary to fulfill its designated functions.

   Note: The policies files are located in the following folder "system/security/security_policy"

.. req-sw:: Not using procmgr_ability function.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_03
   :da_safety_integrity: QM
   :derives: 
   :da_general_comment: Reviewed with VMT2KOR and KDD6KOR. Rejected after review with UGA5KOR.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: The software code shall be reviewed to check no secpol operations are done using function procmgr_ability().
   :da_cfr_index: Low
   :da_req_category: REQ

   Only the security policy shall define the privileges of processes. It must be ensured that no
   privileges are changed via the Process Manager functions (e.g. procmgr_ability).

   Description:
   procmg_ability() calls and the security policy
   https://www.qnx.com/developers/docs/8.0/com.qnx.doc.security.system/topic/manual/procmgr_ability.html

.. req-sw:: Storing compiled security policy file.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_04
   :da_safety_integrity: QM
   :derives: CB_276418
   :da_general_comment: Reviewed with VMT2KOR and KDD6KOR.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 1. Execute "secpol -Q" command on target which should outputs 32bit policy ID and term "immutable". This term immutable says its read-only and cannot be changed on target.
                              2. Execute "ls -i proc/boot/secpol.bin" to verify the secpol.bin is part of image file system(IFS) and proc is partition considered as IFS.
   :da_cfr_index: Low
   :da_req_category: REQ

   The binary of security policy file SHALL be stored in the IFS.

   Description:
   Storing the policy file in the IFS makes the file read-only. Otherwise, the policy file (and associated binaries)
   can get corrupted, which can stop the QOS from booting. Secure boot or another equivalent mechanism can also be
   used to check the integrity of data when loading the IFS into memory.

.. req-sw:: secpolgenerate utility.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_05
   :da_safety_integrity: QM
   :derives: CB_276418
   :da_general_comment: Reviewed with VMT2KOR and KDD6KOR.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 1. Flash debug and release software.
                              2. Unlock SSH using RBEOL diagnostics service.
                              3. Execute "pidin | grep secpolgenerate" command to verify if secpolgenerate utility is running on target.
                              4. Execute "find / \( -path /dev -o -path /proc \) -prune -o -name "libsecpol-gen.so" -print" to find the file available on the target.
   :da_cfr_index: Low
   :da_req_category: REQ

   The secpolgenerate utility and libsecpol-gen.so library shall never be used in a production environment.

   Description:
   This implies that only a static policy is used in a production environment. The library libsecpol.so provides
   support for the secpol API that interacts with a real security policy when running a system securely. Similarly,
   libsecpol-gen.so.1 provides support for the secpol API that interacts with a mock security policy during system
   development and is intentionally insecure. Therefore, avoid storing libsecpol-gen.so.1 alongside secpolgenerate
   in a production IFS.

.. req-sw:: procnto option.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_06
   :da_safety_integrity: QM
   :derives: CB_276418
   :da_general_comment: Reviewed with VMT2KOR and KDD6KOR. The requirment shall be handled in BSP requirements.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Obsolete
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Execute "pidin ar | grep procnto" command to verify the procnto is running with -bl option.
   :da_cfr_index: Low
   :da_req_category: REQ

   The procnto option -bl SHALL be used to avoid errors caused by calls to 
   procmgr_ability() when a process attempts to configure locked abilities.

   Description:
   Abilities can be modified within a process or outside the process using a security policy. If a process attempts to
   configure those abilities, which are locked by the security policy, the call to procmgr_ability() fails with unknown results.
   The -bl option on a production system avoids processes from failing when they attempt to configure locked abilities.
   It is possible to miss or assign extra privileges to processes when configuring security policies.
   The following recommendations enable developers to configure a security policy with an optimal set of process privileges.

.. req-sw:: secpol functions.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_07
   :da_safety_integrity: QM
   :derives: CB_276418
   :da_general_comment: Reviewed with VMT2KOR and KDD6KOR.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: The software code shall be reviewed to verify not to use following functions.
   :da_cfr_index: Low
   :da_req_category: REQ

   The software applications shall not call following functions,
   1. secpol_find_blob()
   2. secpol_find_custom_blob()
   3. secpol_reset()
   4. secpol_find_entry()
   5. secpol_crc32()

   Description:
   These functions are not qualified for use in application development. They are reserved for use only by tools, 
   such as secpolgenerate, for generating policies.
