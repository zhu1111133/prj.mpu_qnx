.. _otaclient_diagprovider_write_data_by_identifier:

OTA DIA Write data by identifier
====================================================

The WriteDataByIdentifier service allows the tester to write data record values to the ECU identified by recordDataIdentifiers.
The tester request message contains recordDataIdentifier (2 byte) value that identifies the data record maintained by the ECU.
Upon receiving a WriteDataByIdentifier request, the ECU will update the data elements of the records specified by the recordDataIdentifier parameter(s) and
transmit a positive response containing the associated dataRecord parameter(s).

The following chapter describes all requirements for `OTA dia write data by identifier`.

.. req-sw:: write data by identifier service of Fingerprint DID F184
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_WDBI_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a) ECU power up
                              b) Enter into Default/Extended session/programming session
                              c) Enter 2E F1 84 <10 byte fingerprint data>
                              d) Expected response is 6E F1 84
   :da_cfr_index: Low

   The SW shall send positive response. The response message format is as below:

   .. code-block:: text

      Response code : 6E F1 84
      Byte Description:
         01    - Response SID (6Eh)
         02,03 - DID 2 byte (F1 84)

.. req-sw:: write data by identifier service of Fingerprint DID - invalid length
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_WDBI_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a) ECU power up
                              b) Send invalid length for fingerprint DID
                              c) NRC 13 (Response code: 7F 2E 13) is expected
   :da_cfr_index: Low

   The SW shall send NRC 13 for invalid length for fingerprint DID write data by identifier request.

   .. code-block:: text

      Example:
      Send: 2E F1 84 <invalid length data>
      Recv: 7F 2E 13 // NRC 13 - Incorrect message length or invalid format
