.. _CPJ_CHERY_Diagnostic_write_data_by_identifier:

`CPJ_CHERY Diagnostic write data by identifier`
-------------------------------------
The WriteDataByIdentifier service allows the tester to write information into the server at an internal location
specified by the provided data identifier.
The WriteDataByIdentifier service is used by the tester to write a dataRecord to a server. The data is identified
by a dataIdentifier, and may or may not be secured.

The following chapter describes all requirements for `CPJ_CHERY Diagnostic WRITE data by identifier`.

.. note::
      At present, the complete Variant Coding chain is not enabled up to the Paramify gateway in AOS.
      Upon enabling the full chain, the corresponding preconditions and valid value definitions will be shared.

    .. table:: List of DIDs

      +------------+------------------------------------+----------------+-------------------------------------------------+
      | DIDs       | Requirement ID                     | Length(Bytes)  | Description                                     |
      +============+====================================+================+=================================================+
      | F190       | REQ_SW_CPJ_CHERY_DIAG_WDBI_01      | 17             | VINDataIdentifier                               |
      +------------+------------------------------------+----------------+-------------------------------------------------+
      | F011       | REQ_SW_CPJ_CHERY_DIAG_WDBI_02      | 900            | Vehicle Configuration                           |
      +------------+------------------------------------+----------------+-------------------------------------------------+
      | 4005       | REQ_SW_CPJ_CHERY_DIAG_WDBI_03      | 1              | Production Mode                                 |
      +------------+------------------------------------+----------------+-------------------------------------------------+


.. req-sw:: CPJ_CHERY Write data by identifier service of DID F190 - VINDataIdentifier
   :id: REQ_SW_CPJ_CHERY_DIAG_WDBI_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: write DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Extended session
                              c)Unlock the security access(Level 1)
                              d)Enter 2E F1 90 + 17 Bytes VIN data
                              e)Expected response is 6E F1 90
   :da_cfr_index: Low
   :da_req_category: REQ

    The SW shall send positive response. The response message format is as below:
    Response code : 6E F1 90
    Byte Description:
    01 - Response SID (6Eh)
    02,03 - DID 2 byte (F1 90)
.. note::
    The software shall send Negative Response Code (NRC) 0x31 “Request out of range” for any value other than ASCII type.


.. req-sw:: CPJ_CHERY Write data by identifier service of DID F011 - Vehicle Configuration
   :id: REQ_SW_CPJ_CHERY_DIAG_WDBI_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: write DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Extended session
                              c)Unlock the security access(Level 1)
                              d)Enter 2E F0 11 + 900 Bytes Vehicle Configuration data
                              e)Expected response is 6E F0 11
   :da_cfr_index: Low
   :da_req_category: REQ

    The SW shall send positive response. The response message format is as below:
    Response code : 6E F0 11
    Byte Description:
    01 - Response SID (6Eh)
    02,03 - DID 2 byte (F0 11)
.. note::
    All data values can be written to DID F011.


.. req-sw:: CPJ_CHERY Write data by identifier service of DID 4005 - Production Mode
   :id: REQ_SW_CPJ_CHERY_DIAG_WDBI_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: write DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Extended session
                              c)Unlock the security access(Level 1)
                              d)Enter 2E 40 05 + 1 Byte Production Mode data
                              e)Expected response is 6E 40 05
   :da_cfr_index: Low
   :da_req_category: REQ

    The SW shall send positive response. The response message format is as below:
    Response code : 6E 40 05
    Byte Description:
    01 - Response SID (6Eh)
    02,03 - DID 2 byte (40 05)
.. note::
    The software shall send Negative Response Code (NRC) 0x31 “Request out of range” when Production Mode data is not normal mode or production mode:
    - 0x00: normal mode
    - 0x01: production mode
