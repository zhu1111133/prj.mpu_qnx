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
   :derives:
   :da_general_comment:
   :da_feature_name:
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a) ECU power up and establish DoIP connection
                              b) Enter into Programming session(10 02)
                              c) Secure Access unlock
                              d) Send 2E F1 84 <10 byte fingerprint data>
                              e) Expected response is 6E F1 84

   The SW shall send positive response. The response message format is as below:

   .. code-block:: text

      Response code : 6E F1 84
      Byte Description:
         01    - Response SID (6Eh)
         02,03 - DID 2 byte (F1 84)

.. req-sw:: write data by identifier service - invalid length
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_WDBI_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_feature_name:
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a) ECU power up and establish DoIP connection
                              b) Enter into Programming session(10 02)
                              c) Send invalid length for fingerprint DID
                              d) NRC 13 (Response code: 7F 2E 13) is expected

   The SW shall send NRC 13 for invalid length with write data by identifier service.

   .. code-block:: text

      Example:
      Send: 2E F1 84 + <invalid length data>
      Recv: 7F 2E 13

.. req-sw:: write data by identifier service - Request out of range
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_WDBI_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_feature_name:
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a) ECU power up and establish DoIP connection
                              b) Enter into Programming session(10 02)
                              c) Send 2E with unknown DID
                              d) NRC 31 (Response code: 7F 2E 31) is expected

   The SW shall send NRC 31 for unknown DID with write data by identifier service.

   .. code-block:: text

      Example:
      Send: 10 02
      Recv: 50 02   
      Send: 2E F1 94
      Recv: 7F 2E 31

.. req-sw:: write data by identifier service - Security access denied
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_WDBI_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_feature_name:
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a) ECU power up and establish DoIP connection
                              b) Enter into Programming session(10 02)
                              c) Send 2E + fingerprint DID
                              d) NRC 33 (Response code: 7F 2E 33) is expected

   The SW shall send NRC 33 for unsupported secure level with write data by identifier service.

   .. code-block:: text

      Example:
      Send: 10 02
      Recv: 50 02      
      Send: 2E F1 84 + <data>
      Recv: 7F 2E 33

.. req-sw:: write data by identifier service - Service not supported in active session
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_WDBI_05
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_feature_name:
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a) ECU power up and establish DoIP connection
                              b) Enter into default session(10 01)
                              c) Send write fingerprint DID
                              d) NRC 7F (Response code: 7F 2E 7F) is expected

   The SW shall send NRC 13 for invalid length with write data by identifier service.

   .. code-block:: text

      Example:
      Send: 10 01
      Recv: 50 01      
      Send: 2E F1 84 <data>
      Recv: 7F 2E 7F