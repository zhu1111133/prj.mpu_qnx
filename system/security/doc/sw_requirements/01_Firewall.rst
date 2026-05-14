.. _01_Firewall:

01. Firewall
============

The following chapter describes packetfilter(firewall) requirements.

.. req-sw:: Activation of Packet Filter Firewall.
   :id: REQ_SW_SYSTEM_SECURITY_FIREWALL_01
   :da_safety_integrity: QM
   :derives: CB_276417
   :da_general_comment: Reviewed with VMT2KOR and KDD6KOR.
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

.. req-sw:: Blocking unwanted incoming and outgoing traffic.
   :id: REQ_SW_SYSTEM_SECURITY_FIREWALL_02
   :da_safety_integrity: QM
   :derives: CB_276417, CB_507493, CB_507491, CB_276459
   :da_general_comment: Reviewed with VMT2KOR and KDD6KOR.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Enable the manually modified ruleset to block the traffic(SSH) and load the updated configuration.
   :da_cfr_index: Low
   :da_req_category: REQ

   The firewall configuration shall provide a framework to block unwanted incoming and outgoing traffic according to ruleset.


.. req-sw:: Dedicated firewall configurations for debug and release software variant.
   :id: REQ_SW_SYSTEM_SECURITY_FIREWALL_03
   :da_safety_integrity: QM
   :derives: CB_276417
   :da_general_comment: Required Regression. Reviewed with VMT2KOR and KDD6KOR.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: In release software, unsuccessful establish SSH or Doip connection if Ethernet is available in the system.
                              In development/debug software, successful establish SSH or Doip connection if Ethernet is available in the system.
   :da_test_platform: BSW_HoL
   :da_cfr_index: Low
   :da_req_category: REQ

   The software shall provide a framework for loading individual firewall configurations for debug and release variant in the QNX file system.

   Note: Refer column "Debug only?" for the definition of debug and release ports in following sharepoint link.
   https://bosch.sharepoint.com/:x:/r/sites/msteams_54deef82/Shared%20Documents/General/10_Technical_Materials/01_Security/Requirements%20-%20Firewall%20Ethernet%20Interface%20and%20Port%20Management%20Table.xlsx?d=w62055ba44c64425096e9e95c23738f8f&csf=1&web=1&e=eGfauj


.. req-sw:: Dedicated firewall configurations plant.
   :id: REQ_SW_SYSTEM_SECURITY_FIREWALL_04
   :da_safety_integrity: QM
   :derives: CB_276417
   :da_general_comment: Reviewed with VMT2KOR and KDD6KOR.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: In release software, execute "./etc/init.d/firewallplant.sh enable" to load plant firewall configuration and enable SSH.
                              execute "./etc/init.d/firewallplant.sh disable" to load release firewall configuration back and disable SSH. 
   :da_test_platform: BSW_HoL
   :da_cfr_index: Low
   :da_req_category: REQ

   The software shall provide plant firewall configurations in release variant to enable SSH for both vehicle and debug ethernet interfaces in the QNX file system.

   Note: plant firewall configuration is available only in platform and the configuration shall be as same as release firewall
   configuration except SSH port is open in plant firewall configuration.