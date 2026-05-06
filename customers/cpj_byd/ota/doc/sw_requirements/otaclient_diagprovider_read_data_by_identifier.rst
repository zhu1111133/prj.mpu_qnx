.. _byd_otaclient_diagprovider_read_data_by_identifier:

OTA DIA Read data by identifier
=================================

The ReadDataByIdentifier service allows the tester to request data record values from the ECU identified by recordDataIdentifiers.
The tester request message contains recordDataIdentifier(2 byte) value that identify data record maintained by the ECU.
Upon receiving a ReadDataByIdentifier request, the ECU will access the data elements of the records specified by the recordDataIdentifier parameter(s) and
transmit their value in one single ReadDataByIdentifier positive response containing the associated dataRecord parameter(s).

The following chapter describes all requirements for `OTA dia read data by identifier`.

.. req-sw:: Diagnostic Read data by identifier service NRC - Request out of range
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_RDBI_05
   :da_safety_integrity: QM
   :derives: CB_845739
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Enter into Default session(10 01) / Programming session(10 02) / Extended session(10 03)
                              c)Send invalid DID.
                              d)NRC 31(Response code : 7F 22 31) is expected.

   The SW shall send NRC 31 for any invalid DID with diagnostic read data by identifier request.

   .. code-block:: text
   
      Example:
      Send: 22 01 02
      Recv: 7F 22 31

.. req-sw:: Diagnostic Read data by identifier service NRC - Invalid message length
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_RDBI_06
   :da_safety_integrity: QM
   :derives: CB_845739
   :da_general_comment: Reviewed with peer developer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria:
                              a)ECU power up and establish DoIP connection
                              b)Enter into Default session(10 01) / Programming session(10 02) / Extended session(10 03)
                              c)Send DID with invalid length
                              d)NRC 13(Response code : 7F 22 13) is expected.

   The SW shall send NRC 13 for invalid length with diagnostic read data by identifier request.
   
   .. code-block:: text
   
      Example 1:
      Send: 22 f0
      Recv: 7F 22 13
      Example 2:
      Send: 22 f0 f2 f3
      Recv: 7F 22 13
