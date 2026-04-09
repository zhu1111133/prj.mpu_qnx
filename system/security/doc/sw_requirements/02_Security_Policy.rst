.. _02_Security_Policy:

02. Security Policy
===================

The following chapter describes security policies requirements for `system security`.

.. req-sw:: Activation of Mandatory Access Control.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_01
   :da_safety_integrity: ASIL B
   :derives: CB_276418, CB_507493, CB_507491, CB_276459
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Debugger_SoL
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   :da_req_category: REQ

   The operating system shall support and enable Mandatory Access Control (MAC) mechanisms to enforce fine-grained access control policies.

   Description:
   Enabling Mandatory Access Control (MAC) in the operating system provides a robust security mechanism to restrict unauthorized access to system resources and prevent potential security breaches.
   By enforcing fine-grained access control policies, MAC enhances the overall security posture of the automotive system, mitigating the risk of unauthorized access, data breaches, and malicious activities.

.. req-sw:: Least Privileges.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_02
   :da_safety_integrity: ASIL B
   :derives: CB_276418
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Debugger_SoL
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   :da_req_category: REQ

   Each software binary within the operating system shall adhere to the principle of least privileges, 
   ensuring that it operates with the minimum permissions necessary to fulfill its designated functions.

.. req-sw:: Least Privileges.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_03
   :da_safety_integrity: ASIL B
   :derives: CB_276418
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Debugger_SoL
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   :da_req_category: REQ

   if a software binary spawns another function (e.g. AOS and exmd middleware), it shall assign a type with least privileges as well, 
   maintaining a consistent approach to privilege management throughout the software ecosystem.

.. req-sw:: White List-based Security Policy.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_04
   :da_safety_integrity: ASIL B
   :derives: CB_276418
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Debugger_SoL
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   :da_req_category: REQ

   The ruleset governing the security policy for Mandatory Access Control (MAC) mechanisms within the operating system shall be based on a white list approach.

   Description:
   This approach entails defining explicit permissions for authorized actions and resources, thereby
   allowing only approved activities and access while denying all others, enhancing security by
   minimizing the attack surface and reducing the risk of unauthorized access or exploitation. Only
   the privileged and unprivileged abilities that are actually required for a functional scope may be
   assigned to a type

.. req-sw:: Ability Subranges.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_05
   :da_safety_integrity: ASIL B
   :derives: CB_276418
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Debugger_SoL
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_req_category: REQ

   Abilities that can be more precisely specified by a subrange shall be further restricted by these subranges.

   Description:
   If the subrange is dependent on constraints that are not under the control of its own type, the
   options and constraints shall be shown in order to hand over this task to the integrator.

   Link: https://www.qnx.com/developers/docs/8.0/com.qnx.doc.security.system/topic/manual/abilities.html

.. req-sw:: Initialization of Default Rules as empty set.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_06
   :da_safety_integrity: ASIL B
   :derives: CB_276418
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Debugger_SoL
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_req_category: REQ

   The type 'default_rules' in the QNX security policy shall be defined as an empty set to ensure
   that no type is given privileges to other types by default.

   Description:
   In the QNX security policy (https://www.qnx.com/developers/docs/8.0/com.qnx.doc.security.system/topic/manual/secpol_language.html) 
   the following line has to be define: allow default self:ability {};

.. req-sw:: Definition and Enforcement of Process Abilities.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_07
   :da_safety_integrity: ASIL B
   :derives: CB_276418
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Debugger_SoL
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_req_category: REQ

   Only the security policy shall define the privileges of processes. It must be ensured that no
   privileges are changed via the Process Manager functions (e.g. procmgr_ability)
   Description:
   procmg_ability() calls and the security policy
   (https://www.qnx.com/developers/docs/8.0/com.qnx.doc.security.system/topic/manual/procmgr_ability.html)

.. req-sw:: Prohibition of Critical Static and Custom Abilities Usage.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_08
   :da_safety_integrity: ASIL B
   :derives: CB_276418
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Debugger_SoL
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_req_category: REQ

   The usage of critical static and custom abilities within the operating system is prohibited. 
   The following list of critical static and custom abilities are not permitted to be used:
   able_create
   able_priv
   chroot
   fork
   mac_policy
   XPROCESS_Able
   XPROCESS_Debug
   XPROCESS_Mem_Read
   XPROCESS_Query
   XPROCESS_ThreadCTL
   Prot_write_and_exec
   Untrusted_exec
   network/ipsec
   network/admin
   iofunc/chown
   iofunc/exec
   iofunc/read
   vfs/mount-blk

.. req-sw:: Prohibition of new Custom Abilities.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_09
   :da_safety_integrity: ASIL B
   :derives: CB_276418
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Debugger_SoL
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_req_category: REQ

   Binaries within the operating system are prohibited from creating new custom abilities. Only the
   static and custom abilities defined in the QNX documentation shall be permitted for usage.

   Description:
   Prohibiting software binaries from creating new custom abilities helps maintain the integrity and
   security of the automotive system by preventing unauthorized modifications to the QNX abilities
   framework. By restricting the usage of abilities to those defined in the QNX documentation, this
   requirement ensures a standardized and controlled environment, reducing the risk of potential
   vulnerabilities and exploits.

.. req-sw:: Provision of Minimum Rule Set MAC (MAC Dependency Information).
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_10
   :da_safety_integrity: ASIL B
   :derives: CB_276418
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Debugger_SoL
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_req_category: REQ

   The software binaries within the operating system shall be accompanied by a comprehensive list
   of the minimum set of rules required for creating a type in the security policy specifically
   tailored to each binary.


   Description:
   This requirement ensures that integrators and customer project teams have access to essential
   information regarding abilities, resource paths, public/private channels, and other relevant
   parameters necessary for defining the security policy type associated with each binary. By
   documenting essential parameters in a structured format, this requirement enhances transparency,
   facilitates automation, and promotes consistency in security policy management. The following
   references contain all the parameters defined by QNX in order to provide complete documentation.

   References:
   - https://www.qnx.com/developers/docs/8.0/com.qnx.doc.security.system/topic/manual/using_security_policies.html
   - https://www.qnx.com/developers/docs/8.0/com.qnx.doc.neutrino.utilities/topic/s/secpol.html
   - https://www.qnx.com/developers/docs/8.0/com.qnx.doc.security.system/topic/manual/secpol_language.html

.. req-sw:: Storing compiled security policy file.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_11
   :da_safety_integrity: ASIL B
   :derives: CB_276418
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Review.
   :da_cfr_index: Low
   :da_req_category: REQ

   The binary security policy file SHALL be stored in the IFS.

   Description:
   Storing the policy file in the IFS makes the file read-only. Otherwise, the policy file (and associated binaries)
   can get corrupted, which can stop the QOS from booting. Secure boot or another equivalent mechanism can also be
   used to check the integrity of data when loading the IFS into memory.

.. req-sw:: secpolgenerate utility.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_12
   :da_safety_integrity: ASIL B
   :derives: CB_276418
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Review.
   :da_cfr_index: Low
   :da_req_category: TPI

   The secpolgenerate utility and libsecpol-gen.so library SHALL never be used in a production environment.

   Description:
   This implies that only a static policy is used in a production environment. The library libsecpol.so provides
   support for the secpol API that interacts with a real security policy when running a system securely. Similarly,
   libsecpol-gen.so.1 provides support for the secpol API that interacts with a mock security policy during system
   development and is intentionally insecure. Therefore, avoid storing libsecpol-gen.so.1 alongside secpolgenerate
   in a production IFS.

.. req-sw:: Ranges for process privileges.
   :id: REQ_SW_SYSTEM_SECURITY_POLICY_13
   :da_safety_integrity: ASIL B
   :derives: CB_276418
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Review.
   :da_cfr_index: Low
   :da_req_category: TPI

   The secpolgenerate utility and libsecpol-gen.so library SHALL never be used in a production environment.

   Description:
   This implies that only a static policy is used in a production environment. The library libsecpol.so provides
   support for the secpol API that interacts with a real security policy when running a system securely. Similarly,
   libsecpol-gen.so.1 provides support for the secpol API that interacts with a mock security policy during system
   development and is intentionally insecure. Therefore, avoid storing libsecpol-gen.so.1 alongside secpolgenerate
   in a production IFS.