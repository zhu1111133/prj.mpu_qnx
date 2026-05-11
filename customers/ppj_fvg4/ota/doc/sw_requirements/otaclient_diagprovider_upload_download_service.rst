.. _otaclient_diagprovider_upload_download_service :

OTA DIA Upload download - 34/36/37/38
==================================

The following chapter describes all requirements for `OTA dia upload download service`.

.. req-sw:: Functionality of diagprovider - diagnostic service - Request download
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_01
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276528
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 34 00 44 + 4 bytes start address + 4 bytes Length
                              d)Positive response is expected
   
   The Exe_OTAClient process shall use DiagProvider to handle the request download service.
   DiagProvider shall notify FunctionManager to prepare for the download.
   
   .. code-block:: text
   
      Response code : 74 40 00 40 00 02
      Byte Description:
         01 - Response SID (74)
         02 - Data formate id (40)      
         03 - maxNumberOfBlockLength = 0x00400002

.. req-sw:: Functionality of diagprovider - diagnostic service - Transfer data
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_02
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276528
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 34 00 44 + 4 bytes start address + 4 bytes Length
                              d)Send 36 + block index + data(update.zip data stream, length less than 4MB)
                              e)Positive response is expected

   The Exe_OTAClient process shall use DiagProvider to handle the data transfer service.
   DiagProvider shall notify FunctionManager to store the received data in to the EMMC file system.
   
   .. code-block:: text
   
      Response code : 76 xx
      Byte Description:
         01 - Response SID (76)
         02 - block index (xx)      

.. req-sw:: Functionality of diagprovider - diagnostic service - Transfer exit
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_03
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276528
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 34 00 44 + 4 bytes start address + 4 bytes Length
                              d)Send software package via 36 + data(update.zip data stream, length less than 4MB)
                              e)Send 37
                              f)Positive response is expected

   
   The Exe_OTAClient process shall use DiagProvider to support the $37 service to handle the transfer exit service.
   DiagProvider shall notify FunctionManager to stop the ota container storage.
   
   .. code-block:: text
   
      Response code : 77
      Byte Description:
         01 - Response SID (77)

.. req-sw:: Functionality of diagprovider - diagnostic service - Transfer exit incorrect sequence
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_03_1
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 34 00 44 + 4 bytes start address + 4 bytes Length
                              d)Send 37 without sending 36 or sending 36 with incorrect size of data
                              e)Negative response is expected

   The Exe_OTAClient process shall use DiagProvider to support the $37 service to handle the transfer exit service.
   DiagProvider shall give negative response when the transfer exit service is requested without a preceding data transfer or with incorrect data size.
   
   .. code-block:: text
   
      Response code : 7F 37 24
      Byte Description:
         01 - Response SID (7F)
         02 - Service ID (37)
         03 - NRC(incorrect sequence) (24)

.. req-sw:: Functionality of diagprovider - diagnostic service - Request file transfer generic
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_04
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
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send a valid 38 request (e.g. 38 01 / 38 03 / 38 04 / 38 06) with correct parameters
                              d)Verify that $38 service is accepted and a positive response (78 xx ...) or applicable NRC is returned

   The Exe_OTAClient process shall use DiagProvider to support the $38 service to handle the file transfer service.

   The requestFileTransfer service is used by the client to initiate a file data transfer from either the client to the server or from the server to the client (download or upload). Additionally, this service has capabilities to retrieve information about the file system.
   This service is intended as an alternative solution to the RequestDownload and RequestUpload service supporting data upload and download functionality if a server implements a file system for data storage. When configuring a download or upload process to or from a file system, the RequestFileTransfer service shall be used replacing the RequestDownload or RequestUpload. The actual data transfer and termination of the data transfer are implemented by using the TransferData and RequestTransferExit as used with the RequestDownload or RequestUpload service. This service also includes functionality for deleting files or directories on the server's file system. For this use case the TransferData and RequestTransferExit service are not applicable.
   After the server has received the RequestFileTransfer request message the server shall take all necessary actions to receive or transmit data before it sends a positive response message.
   

.. req-sw:: Functionality of diagprovider - diagnostic service - Request file transfer mode add file
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_05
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
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 38 01 with below fixed format (details in below)
                              d)Positive response is expected

   The Exe_OTAClient process shall use DiagProvider to support the Service 01 mode of $38 service which is used to handle the Add file request.
   DiagProvider shall notify FunctionManager to prepare for the Add file.

   The request and response message format is as below:
   
   .. code-block:: text
      
      e.g: 
      file path: /ota/bsw/update.zip
      compressed, no encryption
      compressed file size: 310099033 bytes, 0x127BBC59
      uncompressed file size: 310013432 bytes, 0x127A6DF8

      Request code: 
         | RFT | MOOP |  FPL  |                           FP                             | DFI | FSL |    FSUC     |     FSC     |
         | 38  |  01  | 00 13 | 2f 6f 74 61 2f 62 73 77 2f 75 70 64 61 74 65 2e 7a 69 70 | 10  | 04  | 12 7A 6D F8 | 12 7B BC 59 |
         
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
         |  78  |  01  |  04  |  00 01 00 02 |  10   |

         Byte Description:
            RRFT  - RequestFileTransfer Response SID
            MOOP  - modeOfOperation
            LFID  - lengthFormatIdentifier
            MNROB - maxNumberOfBlockLength
            DFI   - dataFormatIdentifier

.. req-sw:: Functionality of diagprovider - diagnostic service - Request file transfer mode replace file
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_06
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
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 38 03 with fixed format (details in below)
                              d)Positive response is expected

   The Exe_OTAClient process shall use DiagProvider to support the Service 03 mode of $38 service which is used to handle the Replace file request.
   DiagProvider shall notify FunctionManager to prepare for the Replace file.

   The request and response message format is as below:
   
   .. code-block:: text
      
      e.g: 
      file path: /ota/bsw/update.zip
      compressed, no encryption
      compressed file size: 310099033 bytes, 0x127BBC59
      uncompressed file size: 310013432 bytes, 0x127A6DF8

      Request code: 
         | RFT | MOOP |  FPL  |                           FP                             | DFI | FSL |    FSUC     |     FSC     |
         | 38  |  03  | 00 13 | 2f 6f 74 61 2f 62 73 77 2f 75 70 64 61 74 65 2e 7a 69 70 | 10  | 04  | 12 7A 6D F8 | 12 7B BC 59 |
         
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
         |  78  |  03  |  04  |  00 01 00 02 |  10   |

         Byte Description:
            RRFT  - RequestFileTransfer Response SID
            MOOP  - modeOfOperation
            LFID  - lengthFormatIdentifier
            MNROB - maxNumberOfBlockLength
            DFI   - dataFormatIdentifier


.. req-sw:: Functionality of diagprovider - diagnostic service - Request file transfer mode resume file
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_07
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276529
   :da_general_comment: Reviewed with AEB2KOR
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

   The Exe_OTAClient process shall use DiagProvider to support the Service 06 mode of $38 service which is used to handle the Resume file request.
   DiagProvider shall notify FunctionManager to prepare for the Resume file.

   The request and response message format is as below:
   
   .. code-block:: text
      
      e.g: 
      file path: /ota/bsw/update.zip
      compressed, no encryption
      compressed file size: 310099033 bytes, 0x127BBC59
      uncompressed file size: 310013432 bytes, 0x127A6DF8
      filePosition: 24162305
      
      Request code: 
         | RFT | MOOP |  FPL  |                           FP                             | DFI | FSL |    FSUC     |     FSC     |
         | 38  |  06  | 00 13 | 2f 6f 74 61 2f 62 73 77 2f 75 70 64 61 74 65 2e 7a 69 70 | 10  | 04  | 12 7A 6D F8 | 12 7B BC 59 |
         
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
         | RRFT | MOOP | LFID |    MNROB     |              FPOS             |
         | 78   |  06  |  04  |  00 01 00 02 |  00 00 00 00 00 01 70 B0 01   |

         Byte Description:
            RRFT  - RequestFileTransfer Response SID
            MOOP  - modeOfOperation
            LFID  - lengthFormatIdentifier
            MNROB - maxNumberOfBlockLength
            FPOS  - filePosition


.. req-sw:: Functionality of diagprovider - diagnostic service - Request file transfer mode read file
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_08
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
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 38 04 with fixed format (details in below)
                              d)Positive response is expected

   The Exe_OTAClient process shall use DiagProvider to support the Service 04 mode of $38 service which is used to handle the read file request.
   DiagProvider shall notify FunctionManager to prepare for the read file.

   The request and response message format is as below:
   
   .. code-block:: text
      
      e.g: 
      file path: /ota/bsw/log/otaclient.log
      uncompressed, no encryption
      uncompressed file size: 10MB - 10485760 bytes, 0x00A00000

      Request code: 
         | RFT | MOOP |  FPL  |                                        FP                                     |  DFI |
         | 38  |  04  | 00 1A | 2F 6F 74 61 2F 62 73 77 2F 6C 6F 67 2F 6F 74 61 63 6C 69 65 6E 74 2E 6C 6F 67 |  00  |
         
         Byte Description:
            RFT  - RequestFileTransfer Request SID
            MOOP - modeOfOperation
            FPL  - filePathAndNameLength
            FP   - filePathAndName

      Response code : 
         | RRFT | MOOP | LFID |    MNROB     |  DFI  | FSL |          FSUC           |           FSC           |
         |  78  |  04  |  04  |  00 01 00 02 |  00   | 08  | 00 00 00 00 00 0A 00 00 | 00 00 00 00 00 0A 00 00 |

         Byte Description:
            RRFT  - RequestFileTransfer Response SID
            MOOP  - modeOfOperation
            LFID  - lengthFormatIdentifier
            MNROB - maxNumberOfBlockLength
            DFI   - dataFormatIdentifier
            FSL   - fileSizeParameterLength
            FSUC  - fileSizeUnCompressed
            FSC   - fileSizeCompressed

.. req-sw:: Diagnostic Request file transfer service NRC - Invalid message length or format
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_09
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment: Reviewed with AEB2KOR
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

.. req-sw:: Diagnostic Request file transfer service NRC - Conditions not correct
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_10
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Invalidate file system preconditions (e.g. disk space not enough)
                              d)Send 38 01 request
                              e)NRC 22(Response code : 7F 38 22) is expected.

   The Exe_OTAClient process shall use DiagProvider to support the $38 service to handle the file transfer service.
   DiagProvider shall give a NRC 22 for the 'Conditions not correct', when RequestFileTransfer preconditions are not satisfied (for example insufficient free space).

   .. code-block:: text

      Example:
      Send: 38 01 00 02 2F 6F (storage not ready)
      Recv: 7F 38 22

.. req-sw:: Diagnostic Request file transfer service NRC - Request out of range
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_11
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment: Reviewed with AEB2KOR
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

.. req-sw:: Diagnostic Transfer data service NRC - Invalid message length or format
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_12
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment: Reviewed with AEB2KOR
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
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_13
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment: Reviewed with AEB2KOR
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
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_14
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment: Reviewed with AEB2KOR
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

.. req-sw:: Diagnostic Transfer exit service NRC - Invalid message length or format
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_15
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment: Reviewed with AEB2KOR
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
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_16
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment: Reviewed with AEB2KOR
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
