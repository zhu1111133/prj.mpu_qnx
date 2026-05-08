.. _otaclient_diagprovider_read_data_by_identifier:

OTA DIA Read data by identifier
=================================

The ReadDataByIdentifier service allows the tester to request data record values from the ECU identified by recordDataIdentifiers.
The tester request message contains recordDataIdentifier(2 byte) value that identify data record maintained by the ECU.
Upon receiving a ReadDataByIdentifier request, the ECU will access the data elements of the records specified by the recordDataIdentifier parameter(s) and
transmit their value in one single ReadDataByIdentifier positive response containing the associated dataRecord parameter(s).

The following chapter describes all requirements for `OTA dia read data by identifier`.

.. req-sw:: read data by identifier service of DID F0F0
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_RDBI_01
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
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_RDBI_02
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
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_RDBI_03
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
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_RDBI_04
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


.. req-sw:: Diagnostic Read data by identifier service
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_RDBI_05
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
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_RDBI_06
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
  :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_RDBI_07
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

.. req-sw:: read data by identifier service of DID F0A1 - Resume Flag and Address
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_RDBI_08
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up
                              b)Enter into programming session
                              c)Enter 22 F0 A1
                              d)Expected response is 62 F0 A1 XX YY ZZZZZZZZ TTTTTTTT (18 bytes payload)
   :da_cfr_index: Low

   The SW shall send positive response containing the resume download status information.
   The resumeIdentifier indicates whether a file download is in progress and can be resumed.
   The addressOrFileAndLengthFormatIdentifier indicates the byte length of infoField and remainedSize fields.
   The infoField is 8 bytes whose content depends on the download service type that was last used:

   - If the last download used service **38** (RequestTransferFile): infoField shall be the fixed ASCII string ``TECU.bin``
     (8 bytes: 54 45 43 55 2E 62 69 6E = ``0x544543552E62696E`` as big-endian UInt64).
   - If the last download used service **34** (RequestDownload): infoField shall be the memoryAddress
     received in the $34 request (8 bytes).

   The remainedSize indicates the number of bytes remaining to complete the file download.

   The request and response message format is as below:

   .. code-block:: text

      e.g. (service 38 flow):
      resumeIdentifier: 0x01 (download in progress)
      addressOrFileAndLengthFormatIdentifier: 0x88 (8 bytes infoField + 8 bytes size)
      infoField: 54 45 43 55 2E 62 69 6E ("TECU.bin")
      remainedSize: 285936728 bytes remaining

      e.g. (service 34 flow):
      resumeIdentifier: 0x01 (download in progress)
      addressOrFileAndLengthFormatIdentifier: 0x88 (8 bytes infoField + 8 bytes size)
      infoField: memoryAddress from $34 request (8 bytes)
      remainedSize: 285936728 bytes remaining

      Request code:
         | RDBI  | DID_HB | DID_LB |
         |  22   |   F0   |   A1   |

         Byte Description:
            RDBI   - ReadDataByIdentifier Request SID
            DID_HB - dataIdentifier high byte
            DID_LB - dataIdentifier low byte

      Response code (service 38 flow):
         | RDBIPR | DID_HB | DID_LB | RI | AFLFID |   MAFI_B1 ... MAFI_B8 ("TECU.bin")    |           RS_B1 ... RS_Bn              |
         |   62   |   F0   |   A1   | 01 |   88   | 54  45  43  55  2E  62  69  6E         | 00  00  00  00  11  0B  0C  58         |

      Response code (service 34 flow):
         | RDBIPR | DID_HB | DID_LB | RI | AFLFID |   MAFI_B1 ... MAFI_B8 (memoryAddress)  |           RS_B1 ... RS_Bn              |
         |   62   |   F0   |   A1   | 01 |   88   | 00  00  00  00  01  70  B0  01         | 00  00  00  00  11  0B  0C  58         |

         Byte Description:
            RDBIPR          - ReadDataByIdentifier Response SID (62h)
            DID_HB          - dataIdentifier high byte (F0h)
            DID_LB          - dataIdentifier low byte (A1h)
            RI              - resumeIdentifier (00h = no resume, 01h = resume available)
            AFLFID          - addressOrFileAndLengthFormatIdentifier (88h = 8 byte address + 8 byte size)
            MAFI_B1..MAFI_Bn - memoryAddressOrFileInfo (8 bytes):
                               * service 38: fixed ASCII "TECU.bin" = ``0x544543552E62696E`` (big-endian UInt64)
                               * service 34: memoryAddress (8 bytes, file position / bytes already downloaded)
            RS_B1..RS_Bn    - remainedSize (8 bytes, compressed file size minus file position)

      Note:
         - RI = 0x00: No file download in progress. INFO and RS fields are all zeros.
         - RI = 0x01: File download in progress, can be resumed.
           INFO (service 38) = fixed ASCII "TECU.bin" = ``0x544543552E62696E`` (big-endian UInt64).
           INFO (service 34) = memoryAddress received in the $34 request.
           RS = total compressed file size minus filePosition on disk.
         - AFLFID is hardcoded to 0x88 (8 bytes for infoField, 8 bytes for remainedSize).
         - Total payload size: 1 (RI) + 1 (AFLFID) + 8 (INFO) + 8 (RS) = 18 bytes.

.. req-sw:: read data by identifier service of DID F0A0 - FOTA Status
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_RDBI_09
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a) Enter 22 F0 A0
                              b) Expected response is 62 F0 A0 XX (1 byte payload)
   :da_cfr_index: Low

   The SW shall send a positive response containing the current FOTA status.
   The statusFlag byte reflects the internal FOTA state maintained by DiagProvider.

   Special behavior: if the current FOTA status is Idle (0x00) and the diagnostic session is
   the FOTA session (0x42), the SW shall automatically transition the FOTA status to
   InstallationInProgress (0x01) and notify NissanStateManager before returning the response.

   The request and response message format is as below:

   .. code-block:: text

      e.g.:
      statusFlag: 0x01 (InstallationInProgress)

      Request code:
         | RDBI  | DID_HB | DID_LB |
         |  22   |   F0   |   A0   |

         Byte Description:
            RDBI   - ReadDataByIdentifier Request SID
            DID_HB - dataIdentifier high byte
            DID_LB - dataIdentifier low byte

      Response code:
         | RDBIPR | DID_HB | DID_LB | SF    |
         |   62   |   F0   |   A0   | 01    |

         Byte Description:
            RDBIPR - ReadDataByIdentifier Response SID (62h)
            DID_HB - dataIdentifier high byte (F0h)
            DID_LB - dataIdentifier low byte  (A0h)
            SF     - statusFlag (current FOTA status)
               0x00 = Idle
               0x01 = InstallationInProgress
               0x02 = CopyingInProgress
               0x03 = VehicleConditionCheckInProgress
               0x04 = ReadyForActivation
               0x05 = SwitchInProgress
               0x06 = RebootInProgress
               0x07 = ComponentVersionCheckInProgress
               0x0A = ConfigurationInstallInProgress
               0x0B = ActivationComplete
               0x80 = ErrorDetected
               0x81 = CancelInProgress
               0x82 = UpdateErrorDetected
               0x83 = RollBackInProgress
               0x84 = RollbackComplete

.. req-sw:: read and write data by identifier service of DID FD01 - Digest Hash Value
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_RDBI_10
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a) Enter programming session
                              b) Send 2E FD 01 <32-byte digest value>
                              c) Expected positive response is 6E FD 01
                              d) Send 22 FD 01
                              e) Expected positive response is 62 FD 01 <32-byte digest value>
   :da_cfr_index: Low

   The SW shall support both WriteDataByIdentifier and ReadDataByIdentifier for DID FD01.
   DID FD01 represents the digest hash value of the file written through service 36 with file name update.zip.

   For write (2E FD01), the SW shall accept a 32-byte binary digest from the diagnostic tester,
   convert it to a 64-character hexadecimal text string, and store it in persistence slot DID_FD01.

   For read (22 FD01), the SW shall read the 64-character hexadecimal text string from persistence slot DID_FD01,
   convert it back to 32-byte binary digest data, and return it in the positive response payload.

   The request and response message format is as below:

   .. code-block:: text

      e.g.:
      Digest (32-byte binary):
      00 11 22 33 44 55 66 77 88 99 AA BB CC DD EE FF
      00 10 20 30 40 50 60 70 80 90 A0 B0 C0 D0 E0 F0

      Persisted DID_FD01 (64-char hex text):
      00112233445566778899AABBCCDDEEFF00102030405060708090A0B0C0D0E0F0

      Write request code:
         | WDBI  | DID_HB | DID_LB |                        DIGEST_B1 ... DIGEST_B32                        |
         |  2E   |   FD   |   01   | 00 11 22 33 44 55 66 77 88 99 AA BB CC DD EE FF 00 10 ... E0 F0        |

         Byte Description:
            WDBI               - WriteDataByIdentifier Request SID
            DID_HB             - dataIdentifier high byte
            DID_LB             - dataIdentifier low byte
            DIGEST_B1..B32     - 32-byte digest hash value (binary)

      Write positive response code:
         | WDBIPR | DID_HB | DID_LB |
         |   6E   |   FD   |   01   |

         Byte Description:
            WDBIPR - WriteDataByIdentifier Positive Response SID (6Eh)
            DID_HB - dataIdentifier high byte (FDh)
            DID_LB - dataIdentifier low byte  (01h)

      Read request code:
         | RDBI  | DID_HB | DID_LB |
         |  22   |   FD   |   01   |

         Byte Description:
            RDBI   - ReadDataByIdentifier Request SID
            DID_HB - dataIdentifier high byte
            DID_LB - dataIdentifier low byte

      Read positive response code:
         | RDBIPR | DID_HB | DID_LB |                        DIGEST_B1 ... DIGEST_B32                        |
         |   62   |   FD   |   01   | 00 11 22 33 44 55 66 77 88 99 AA BB CC DD EE FF 00 10 ... E0 F0        |

         Byte Description:
            RDBIPR             - ReadDataByIdentifier Response SID (62h)
            DID_HB             - dataIdentifier high byte (FDh)
            DID_LB             - dataIdentifier low byte  (01h)
            DIGEST_B1..B32     - 32-byte digest hash value (binary)

      Note:
         - DID_FD01 persistence slot value is hexadecimal text with fixed length 64 characters.
         - DIGEST_B1..B32 in diagnostic messages is binary payload (32 bytes), not ASCII text.
         - The digest value corresponds to update.zip file download data handled through service 36.
