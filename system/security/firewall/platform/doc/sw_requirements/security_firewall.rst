.. _security_firewall:

SECURITY Firewall Requirements
=================================

The following chapter describes packetfilter(firewall) requirements for `system security`.

.. req-sw:: Functionality of packetfilter - loading firewall configuration.
   :id: REQ_SW_SECMANAGER_SECURITY_FIREWALL_01
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide a framework for loading firewall configuration into QNX file system.

.. req-sw:: Blocking unwanted incoming and outgoing traffic.
   :id: REQ_SW_SECMANAGER_SECURITY_FIREWALL_02
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The firewall configuration shall provide a framework to block unwanted incoming and outgoing traffic according to ruleset.

.. req-sw:: Dedicated firewall configurations for debug and release modes.
   :id: REQ_SW_SECMANAGER_SECURITY_FIREWALL_03
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide a framework for loading individual firewall configurations for debug and release modes in the QNX file system.
