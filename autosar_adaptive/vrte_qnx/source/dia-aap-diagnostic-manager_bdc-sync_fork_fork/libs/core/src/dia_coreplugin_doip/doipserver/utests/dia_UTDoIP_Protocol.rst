..
   (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ATTENTION: This file is NOT automatically generated! Please edit it manually.



dia_UTDoIP_Protocol
===================

.. test_spec:: DoIP_Protocol_UT::bAcceptNextConnectionTCP_Multicast_Broadcast
   :id: TS_UT_DoIP_Protocol_UT_bAcceptNextConnectionTCP_Multicast_Broadcast
   :status: accepted
   :tests: DoIP-031, [[tr_link_pubif_testspec()]]
   :tags: test_req_based

   Test Design
   -----------

   Goal
   ~~~~

   Test that TCP connection ignores packets with multi- or broadcast address as the source IP address.

   Procedure
   ~~~~~~~~~

   Set multi- or broadcast address for client IP address.

   Verification
   ~~~~~~~~~~~~

   Verify that the function returns false

   Test Steps
   ----------

   1. Set multi- or broadcast address for client IP address.
   2. Call bAcceptNextConnectionTCP() and verify that the function returns false.

.. test_spec:: DoIP_Protocol_UT::bReadNextFrameUDP_Multicast_Broadcast
   :id: TS_UT_DoIP_Protocol_UT_bReadNextFrameUDP_Multicast_Broadcast
   :status: accepted
   :tests: DoIP-031, [[tr_link_pubif_testspec()]]
   :tags: test_req_based

   Test Design
   -----------

   Goal
   ~~~~

   Test that UDP connection ignores packets with multi- or broadcast address as the source IP address.

   Procedure
   ~~~~~~~~~

   Set multi- or broadcast address for client IP address.

   Verification
   ~~~~~~~~~~~~

   Verify that the function returns false

   Test Steps
   ----------

   1. Set multi- or broadcast address for client IP address.
   2. Call bReadNextFrameUDP() and verify that the function returns false.
