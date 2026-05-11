.. _otaclient_diagprovider_write_data_by_identifier:

OTA DIA Write data by identifier
====================================================

The WriteDataByIdentifier service allows the tester to write data record values to the ECU identified by recordDataIdentifiers.
The tester request message contains recordDataIdentifier (2 byte) value that identifies the data record maintained by the ECU.
Upon receiving a WriteDataByIdentifier request, the ECU will update the data elements of the records specified by the recordDataIdentifier parameter(s) and
transmit a positive response containing the associated dataRecord parameter(s).

The following chapter describes all requirements for `OTA dia write data by identifier`.

    .. table:: OTA writable DIDs

      +------------+----------------------------------------------+--------+-------------------------------------------------+
      | DIDs       | Requirement ID                               | Length | Description                                     |
      +============+==============================================+========+=================================================+
      | F184       | REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_WDBI_01    | 10     | Write Fingerprint data                          |
      +------------+----------------------------------------------+--------+-------------------------------------------------+

    .. note::
       This is only the table of writable DIDs during FOTA, not the full list of requirements in this document.

.. req-sw:: write data by identifier service of Fingerprint DID F184
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_WDBI_01
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a) ECU power up and establish DoIP connection
                              b) Request system to enter OTA mode
                              c) Send 2E F1 84 <10 byte fingerprint data>
                              d) Expected response is 6E F1 84

   The Exe_OTAClient process shall use DiagProvider to handle the write data by identifier service of DID F1 84 for Fingerprint. 
   The Exe_OTAClient process shall write the Fingerprint data into persist memory.

   .. code-block:: text

      Response code : 6E F1 84
      Byte Description:
         01    - Response SID (6Eh)
         02,03 - DID 2 byte (F1 84)

.. req-sw:: write data by identifier service - invalid length
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_WDBI_02
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a) ECU power up and establish DoIP connection
                              b) Request system to enter OTA mode
                              c) Send invalid length for fingerprint DID
                              d) NRC 13 (Response code: 7F 2E 13) is expected

   VRTE shall give a NRC 13 for the 'Invalid message length or format', when received any invalid length with supported DID in diagnostic write data by identifier request.

   .. code-block:: text

      Example:
      Send: 2E F1 84 + <invalid length data>
      Recv: 7F 2E 13

.. req-sw:: write data by identifier service - Request out of range
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_WDBI_03
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a) ECU power up and establish DoIP connection
                              b) Request system to enter OTA mode
                              c) Send 2E with unsupported DID
                              d) NRC 31 (Response code: 7F 2E 31) is expected

   VRTE shall give a NRC 31 for the 'Request out of range', when received any unsupported DID with diagnostic write data by identifier request.

   .. code-block:: text

      Example: 
      Send: 2E F1 94
      Recv: 7F 2E 31