.. _otaclient_diagprovider_read_data_by_identifier:

OTA DIA Read data by identifier
=================================

The ReadDataByIdentifier service allows the tester to request data record values from the ECU identified by recordDataIdentifiers.
The tester request message contains recordDataIdentifier(2 byte) value that identify data record maintained by the ECU.
Upon receiving a ReadDataByIdentifier request, the ECU will access the data elements of the records specified by the recordDataIdentifier parameter(s) and
transmit their value in one single ReadDataByIdentifier positive response containing the associated dataRecord parameter(s).

The following chapter describes all requirements for `OTA dia read data by identifier`.

.. req-sw:: read data by identifier service of DID F0F0
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_RDBI_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up
                              b)Enter into Default/Extended session/programming session
                              c)Enter 22 F0 F0
                              d)Expected response is 62 F0 F0 41/42
   :da_cfr_index: Low

   The SW shall send positive response. The response message format is as below:

   .. code-block:: text

      Response code : 62 F0 F0
      Byte Description:
         01    - Response SID (62h)
         02,03 - DID 2 byte (F0 F0)
         04    - current partition(partition A = 41;partition B = 42)


.. req-sw:: read data by identifier service of DID F0F2
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_RDBI_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up
                              b)Enter into Default/Extended session/programming session
                              c)Enter 22 F0 F2
                              d)Expected response is 62 F0 F2 xx xx
   :da_cfr_index: Low

   The SW shall send positive response. The response message format is as below:

   .. code-block:: text

      Response code : 62 F0 F2
      Byte Description:
         01      - Response SID (62h)
         02 & 03 - DID 2 byte (F0 F2)
         04      - software reprogramming status
            kInstallSucceed = 0x00
            kOtherFailures = 0x01
            kInstalling = 0x02 
            kVerifying = 0x03
            kInstallFailed = 0x04
            kVerifyFailed = 0x05
            kInvalid = 0xFF,  
         05    - software reprogramming progress in percent 

.. req-sw:: read data by identifier service of DID F011
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_RDBI_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up
                              b)Enter into Default/Extended session/programming session
                              c)Enter 22 F0 11
                              d)Expected response is 62 F0 11 xx xx xx xx xx xx xx xx xx xx
   :da_cfr_index: Low

   The SW shall send positive response. The response message format is as below:

   .. code-block:: text

      Response code : 62 F0 11
      Byte Description:
         01      - Response SID (62h)
         02 & 03 - DID 2 byte (F0 11)
         04 - 13 - Public srv data (ASCII), 10 bytes long

.. req-sw:: read data by identifier service of DID 198D
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_RDBI_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up
                              b)Enter into Default/Extended session/programming session
                              c)Enter 22 19 8D
                              d)Expected response is 62 19 8D xx xx xx xx xx xx xx xx xx xx xx xx xx xx xx
   :da_cfr_index: Low

   The SW shall send positive response. The response message format is as below:

   .. code-block:: text

      Response code : 62 19 8D
      Byte Description:
         01      - Response SID (62h)
         02 & 03 - DID 2 byte (19 8D)
         04 - 18 - SW version info, 15 bytes long


   .. req-sw:: read data by identifier service of DID F184
      :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_RDBI_08
      :da_safety_integrity: QM
      :derives:
      :da_general_comment: No
      :da_test_platform: BSW_HoL
      :da_safety_relevance: No
      :da_security_relevance: No
      :da_status: Submitted
      :da_verification_criteria: a) ECU power up
                                 b) Enter into Default/Extended session/programming session
                                 c) Enter 22 F1 84
                                 d) Expected response is 62 F1 84 xx xx xx xx xx xx xx xx xx xx
      :da_cfr_index: Low

      The SW shall send positive response. The response message format is as below:

      .. code-block:: text

         Response code : 62 F1 84
         Byte Description:
            01      - Response SID (62h)
            02 & 03 - DID 2 byte (F1 84)
            04 - 13 - Fingerprint data (ASCII), 10 bytes long


.. req-sw:: Diagnostic Read data by identifier service
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_RDBI_05
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up
                              b)Send invalid DID.
                              d)NRC 31(Response code : 7F 22 31) is expected.
   :da_cfr_index: Low

   The SW shall send NRC 31 for any invalid DID's are sent.

   .. code-block:: text
   
      Example:
      Send: 22 01 02
      Recv: 7F 22 31 // NRC 13 - Incorrect message length or invalid format

.. req-sw:: Diagnostic Read data by identifier service for diagnostics
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_RDBI_06
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria:
                              a)ECU power up
                              b)Send invalid length(1 byte)
                              c)NRC 13(Response code : 7F 22 13) is expected.
   :da_cfr_index: Low

   The SW shall send NRC 13 for invalid length for diagnostic read data by identifier request.
   
   .. code-block:: text
   
      Example:
      Send: 22 01
      Recv: 7F 22 13 // NRC 13 - Incorrect message length or invalid format

.. req-sw:: Diagnostic Read data by identifier service - invalid length
  :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_RDBI_07
  :da_safety_integrity: QM
  :derives:
  :da_general_comment: No
  :da_test_platform: BSW_HoL
  :da_safety_relevance: No
  :da_security_relevance: No
  :da_status: Submitted
  :da_verification_criteria: a) ECU power up
                             b) Send invalid length (3 bytes)
                             c) NRC 13 (Response code: 7F 22 13) is expected
  :da_cfr_index: Low

   The SW shall send Negative Response Code 13 when the length of the diagnostic read data by identifier request is invalid.
   
   .. code-block:: text
   
      Example:
      Send: 22 01 02 03
      Recv: 7F 22 13 // NRC 13 - Incorrect message length or invalid format
