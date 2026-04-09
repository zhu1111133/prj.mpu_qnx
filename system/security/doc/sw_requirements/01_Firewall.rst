.. _01_Firewall:

01. Firewall
============

The following chapter describes packetfilter(firewall) requirements.

.. req-sw:: Activation of Packet Filter Firewall.
   :id: REQ_SW_SYSTEM_SECURITY_FIREWALL_01
   :da_safety_integrity: ASIL B
   :derives: CB_276417
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Execute pfctl commands such as "pfctl -e" and "pfctl -sr" to verify the stateful packet firewall is active and properly configured.
   :da_cfr_index: Low
   :da_req_category: REQ

   The operating system within the automotive system shall support and activate a stateful packet firewall.

   Description:
   Supporting and activating a stateful packet firewall is essential for safeguarding the automotive
   system against network-based threats and unauthorized access. By inspecting and filtering
   network traffic based on the context of active connections.

.. req-sw:: White List-based Firewall Ruleset.
   :id: REQ_SW_SYSTEM_SECURITY_FIREWALL_02
   :da_safety_integrity: ASIL B
   :derives: CB_276417
   :da_general_comment:
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Execute pfctl commands such as "pfctl -e" and "pfctl -sr" to verify the stateful packet firewall is active and properly configured.
                              Execute pfctl commands such as "pfctl -F all" and "pfctl -sr" to verify the stateful packet firewall is not active.
   :da_cfr_index: Low
   :da_req_category: REQ

   The software shall implement a white list-based firewall ruleset to govern network communication, 
   allowing only necessary communication to be permitted.

.. req-sw:: Blocking unwanted incoming and outgoing traffic.
   :id: REQ_SW_SYSTEM_SECURITY_FIREWALL_03
   :da_safety_integrity: ASIL B
   :derives: CB_276417, CB_507493, CB_507491, CB_276459
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Enable the manually modified ruleset to block the traffic(SSH) and load the updated configuration.
   :da_cfr_index: Low
   :da_req_category: REQ

   The firewall configuration shall provide a framework to block unwanted incoming and outgoing traffic according to ruleset.

.. req-sw:: Provision of necessary Network connections.
   :id: REQ_SW_SYSTEM_SECURITY_FIREWALL_04
   :da_safety_integrity: ASIL B
   :derives: CB_276417
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Execute pfctl commands such as "pfctl -e" and "pfctl -sr" to verify the stateful packet firewall is 
                              active and properly configured.
   :da_cfr_index: Low
   :da_req_category: REQ

   The software binaries within the operating system shall be accompanied by a comprehensive list of the created sockets 
   required for network communication and associated IP addresses, ports and subnets.

.. req-sw:: Dedicated firewall configurations for debug and release software variant.
   :id: REQ_SW_SYSTEM_SECURITY_FIREWALL_05
   :da_safety_integrity: ASIL B
   :derives: CB_276417
   :da_general_comment: Required Regression.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: In release software, unsuccessful establish SSH or Doip connection if Ethernet is available in the system.
                              In development/debug software, successful establish SSH or Doip connection if Ethernet is available in the system.
   :da_test_platform: BSW_HoL
   :da_cfr_index: Low
   :da_req_category: REQ

   The software shall provide a framework for loading individual firewall configurations for debug and release variant in the QNX file system.

   Note: Refer column "Debug only?" for the definition of debug and release ports in following docupedia page,
   https://inside-docupedia.bosch.com/confluence2/spaces/MPC4/pages/801872043/Firewall+Ethernet+Interface+and+Port+Management
