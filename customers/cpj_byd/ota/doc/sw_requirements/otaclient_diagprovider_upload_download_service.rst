.. _byd_otaclient_diagprovider_upload_download_service :

OTA DIA Upload download - 34/36/37/38
==================================

The following chapter describes all requirements for `OTA dia upload download service`.

.. req-sw:: Functionality of diagprovider - diagnostic service - Request file transfer generic
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_01
   :da_safety_integrity: QM
   :derives: CB_846343, CB_846344
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ
   :da_verification_criteria: Review

   The software shall support the $38 service to handle the file transfer.

   The requestFileTransfer service is used by the client to initiate a file data transfer from either the client to the server or from the server to the client (download or upload). Additionally, this service has capabilities to retrieve information about the file system.
   This service is intended as an alternative solution to the RequestDownload and RequestUpload service supporting data upload and download functionality if a server implements a file system for data storage. When configuring a download or upload process to or from a file system, the RequestFileTransfer service shall be used replacing the RequestDownload or RequestUpload. The actual data transfer and termination of the data transfer are implemented by using the TransferData and RequestTransferExit as used with the RequestDownload or RequestUpload service. This service also includes functionality for deleting files or directories on the server's file system. For this use case the TransferData and RequestTransferExit service are not applicable.
   After the server has received the RequestFileTransfer request message the server shall take all necessary actions to receive or transmit data before it sends a positive response message.
   

.. req-sw:: Functionality of diagprovider - diagnostic service - Request file transfer mode replace file
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_02
   :da_safety_integrity: QM
   :derives: CB_846343
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 38 03 with fixed format (details in below)
                              d)Positive response is expected

   The software shall support the $38 service 03 mode to handle the Replace file request.

   The request and response message format is as below:
   
   .. code-block:: text
      
      e.g: 
      file path: /ota/bsw/update.zip
      compressed, no encryption
      compressed file size: 310099033 bytes, 0x127BBC59
      uncompressed file size: 310013432 bytes, 0x127A6DF8

      Request code: 
         | RFT | MOOP |  FPL  |                           FP                             | DFI | FSL |    FSUC     |
         | 38  |  03  | 00 13 | 2f 6f 74 61 2f 62 73 77 2f 75 70 64 61 74 65 2e 7a 69 70 | 10  | 04  | 12 7A 6D F8 |
         
         Byte Description:
            RFT  - RequestFileTransfer Request SID
            MOOP - modeOfOperation
            FPL  - filePathAndNameLength
            FP   - filePathAndName
            DFI  - dataFormatIdentifier
            FSL  - fileSizeParameterLength
            FSUC - fileSizeUnCompressed
            FSC  - fileSizeCompressed

      Response code : 
         | RRFT | MOOP | LFID |    MNROB     |  DFI  |
         |  78  |  03  |  04  |  00 40 00 02 |  10   |

         Byte Description:
            RRFT  - RequestFileTransfer Response SID
            MOOP  - modeOfOperation
            LFID  - lengthFormatIdentifier
            MNROB - maxNumberOfBlockLength
            DFI   - dataFormatIdentifier


.. req-sw:: Functionality of diagprovider - diagnostic service - Request file transfer mode resume file
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_03
   :da_safety_integrity: QM
   :derives: CB_846344
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 38 06 with fixed format (details in below)
                              d)Positive response is expected

   The software shall support the $38 service 06 mode to handle the Resume file request.

   The request and response message format is as below:
   
   .. code-block:: text
      
      e.g: 
      file path: /ota/bsw/update.zip
      compressed, no encryption
      compressed file size: 310099033 bytes, 0x127BBC59
      uncompressed file size: 310013432 bytes, 0x127A6DF8
      filePosition: 24162305
      
      Request code: 
         | RFT | MOOP |  FPL  |                           FP                             | DFI | FSL |    FSUC     |
         | 38  |  06  | 00 13 | 2f 6f 74 61 2f 62 73 77 2f 75 70 64 61 74 65 2e 7a 69 70 | 10  | 04  | 12 7A 6D F8 |
         
         Byte Description:
            RFT  - RequestFileTransfer Request SID
            MOOP - modeOfOperation
            FPL  - filePathAndNameLength
            FP   - filePathAndName
            DFI  - dataFormatIdentifier
            FSL  - fileSizeParameterLength
            FSUC - fileSizeUnCompressed
            FSC  - fileSizeCompressed

      Response code : 
         | RRFT | MOOP | LFID |    MNROB     |  DFI  |              FPOS             |-------FMD5-----------|
         | 78   |  06  |  04  |  00 40 00 02 |  10   |  00 00 00 00 00 01 70 B0 01   | XX1 XX2 XX3...XX16   |

         Byte Description:
            RRFT  - RequestFileTransfer Response SID
            MOOP  - modeOfOperation
            LFID  - lengthFormatIdentifier
            MNROB - maxNumberOfBlockLength
            FPOS  - filePosition
            FMD5  - file MD5 value

.. req-sw:: Functionality of diagprovider - diagnostic service - Transfer data
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_04
   :da_safety_integrity: QM
   :derives: CB_846345
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 38 06 with fixed format
                              d)Send 36 + block index + data(update.zip data stream, 4M, customer requirement)
                              e)Positive response is expected

   The software shall support the $36 service to handle the data transfer service.
   The response message format is as below:
   
   .. code-block:: text
   
      Response code : 76 xx
      Byte Description:
         01 - Response SID (76)
         02 - block index (xx)      

.. req-sw:: Functionality of diagprovider - diagnostic service - Transfer exit
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_05
   :da_safety_integrity: QM
   :derives: CB_846466
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 38 06 with fixed format
                              d)Send 36 + data(update.zip data stream, length less than 10K since VRTE limitation)
                              e)Send 37
                              f)Positive response is expected

   
   The software shall support the $37 service to handle the transfer exit service.
   The response message format is as below:
   
   .. code-block:: text
   
      Response code : 77
      Byte Description:
         01 - Response SID (77)

.. req-sw:: Diagnostic Request file transfer service NRC - Invalid message length or format
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_07
   :da_safety_integrity: QM
   :derives: CB_846456
   :da_general_comment: Reviewed with peer developer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send RequestFileTransfer with truncated payload (e.g. omit the file path bytes)
                              d)NRC 13(Response code : 7F 38 13) is expected.

   The Exe_OTAClient process shall use DiagProvider to support the $38 service to handle the file transfer service.
   DiagProvider shall give a NRC 13 for the 'Invalid message length', when the RequestFileTransfer message does not contain all mandatory parameters or the payload length field is inconsistent with the actual payload.

   .. code-block:: text

      Example:
      Send: 38 01 00
      Recv: 7F 38 13

.. req-sw:: Diagnostic Request file transfer service NRC - Upload Download Not Accepted
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_8
   :da_safety_integrity: QM
   :derives: CB_846470
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Invalidate file system preconditions
                              d)Send 38 06 request
                              e)NRC 22(Response code : 7F 38 70) is expected.

   The Exe_OTAClient process shall use DiagProvider to support the $38 service to handle the file transfer service.
   DiagProvider shall give a NRC 70 for the 'Upload Download Not Accepted', when RequestFileTransfer preconditions are not satisfied.

   .. code-block:: text

      Example:
      Send: 38 06 00 02 2F 6F (storage not ready)
      Recv: 7F 38 70

.. req-sw:: Diagnostic Request file transfer service NRC - Request out of range
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_9
   :da_safety_integrity: QM
   :derives: CB_846469
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 38 with unsupported modeOfOperation or an invalid combination of parameters
                              d)NRC 31(Response code : 7F 38 31) is expected.

   VRTE shall give a NRC 31 for the 'Request out of range', when received any unsupported modeOfOperation or an invalid combination of parameters in Upload/Download request.

   .. code-block:: text

      Example:
      Send: 38 09 00 01 2F
      Recv: 7F 38 31

.. req-sw:: Diagnostic Request file transfer service NRC - Request sequence error
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_10
   :da_safety_integrity: QM
   :derives: CB_846471
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)download the software package by 38/36/37
                              c)Send 38 06 with fixed format
                              d)NRC 24(Response code : 7F 38 24) is expected.

   VRTE shall give a NRC 24 for the 'Request sequence error', when received a 38 06 request again after the file has already transferred successfully.

   .. code-block:: text

      Example:
      Send: 38 06 00 13 2f 6f 74 61 2f 62 73 77 2f 75 70 64 61 74 65 2e 7a 69 70 10 04 12 7A 6D F8
      Recv: 7F 38 24

.. req-sw:: Diagnostic Request file transfer service NRC - Security Access Denied
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_11
   :da_safety_integrity: QM
   :derives: CB_846658
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Enter programming session by 10 02
                              c)Send 38 06 with fixed format
                              d)NRC 33(Response code : 7F 36 33) is expected.

   The SW shall send NRC 33 for the 'Security Access Denied', when received a 38 service without security access

   .. code-block:: text
   
      Example:
      Send: 38 06 00 13 2f 6f 74 61 2f 62 73 77 2f 75 70 64 61 74 65 2e 7a 69 70 10 04 12 7A 6D F8
      Recv: 7F 38 33

.. req-sw:: RoutineControl service for diagnostics NRC - Service not supported in active session
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_12
   :da_safety_integrity: QM
   :derives: CB_846662
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Enter default session by 10 01
                              c)Send 38 06 with fixed format
                              d)NRC 7F(Response code : 7F 36 7F) is expected.

   The SW shall send NRC 7F for 'Service not supported in active session', when received a 38 service not suupported in the current session.

   .. code-block:: text

.. req-sw:: Diagnostic Transfer data service NRC - Invalid message length or format
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_13
   :da_safety_integrity: QM
   :derives: CB_846461
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 36 request without payload data
                              d)NRC 13(Response code : 7F 36 13) is expected.

   VRTE shall give a NRC 13 for the 'Invalid message length or format', when received any unsupported message length or format in Upload/Download request.

   .. code-block:: text

      Example:
      Send: 36 01
      Recv: 7F 36 13

.. req-sw:: Diagnostic Transfer data service NRC - Request sequence error
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_14
   :da_safety_integrity: QM
   :derives: CB_846849
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 36 before a successful RequestDownload/RequestFileTransfer handshake
                              d)NRC 24(Response code : 7F 36 24) is expected.

   VRTE shall give a NRC 24 for the 'Request sequence error', when received a 36 request before a successful RequestDownload/RequestFileTransfer handshake.

   .. code-block:: text

      Example:
      Send: 36 01 00
      Recv: 7F 36 24

.. req-sw:: Diagnostic Transfer data service NRC - Wrong block sequence counter
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_15
   :da_safety_integrity: QM
   :derives: CB_846853
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send TransferData with an unexpected block sequence counter
                              d)NRC 73(Response code : 7F 36 73) is expected.

   The Exe_OTAClient process shall use DiagProvider to support the $36 service to handle the data transfer service.
   DiagProvider shall give a NRC 73 for the 'Wrong block sequence counter', when the TransferData block sequence counter does not match the expected value.

   .. code-block:: text

      Example:
      Send: 36 05 <payload> (duplicate counter)
      Recv: 7F 36 73

.. req-sw:: Diagnostic Transfer data service NRC - Service not supported in active session
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_16
   :da_safety_integrity: QM
   :derives: CB_846854
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Enter default session by 10 01
                              c)Send 36 01 with fixed format
                              d)NRC 7F(Response code : 7F 36 7F) is expected.

   The SW shall send NRC 7F for 'Service not supported in active session', when received a 36 service not suupported in the current session.

.. req-sw:: Diagnostic Transfer exit service NRC - Invalid message length or format
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_17
   :da_safety_integrity: QM
   :derives: CB_846467
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send RequestTransferExit with unexpected additional payload
                              d)NRC 13(Response code : 7F 37 13) is expected.

   VRTE shall give a NRC 13 for the 'Invalid message length or format', when received RequestTransferExit with unexpected additional payload in Upload/Download request.

   .. code-block:: text

      Example:
      Send: 37 00
      Recv: 7F 37 13

.. req-sw:: Diagnostic Transfer exit service NRC - Request sequence error
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_18
   :da_safety_integrity: QM
   :derives: CB_847158
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 37 without completing a preceding TransferData sequence
                              d)NRC 24(Response code : 7F 37 24) is expected.

   VRTE shall give a NRC 24 for the 'Request sequence error', when received a 37 request without completing a preceding TransferData sequence.

   .. code-block:: text

      Example:
      Send: 37
      Recv: 7F 37 24

.. req-sw:: Diagnostic Transfer exit service NRC - Service not supported in active session
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_19
   :da_safety_integrity: QM
   :derives: CB_847159
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Enter default session by 10 01
                              c)Send 37 01 with fixed format
                              d)NRC 7F(Response code : 7F 37 7F) is expected.

   The SW shall send NRC 7F for 'Service not supported in active session', when received a 37 service not suupported in the current session.
