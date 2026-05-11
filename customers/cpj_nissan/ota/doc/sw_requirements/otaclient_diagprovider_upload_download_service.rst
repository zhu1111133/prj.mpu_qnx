.. _otaclient_diagprovider_upload_download_service :

OTA DIA Upload download - 34/36/37/38
==================================

The following chapter describes all requirements for `OTA dia upload download service`.

.. req-sw:: Functionality of diagprovider - diagnostic service - $34
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU runs normally
                              b)Enter 10 02 to enter into program session
                              c)Enter 34 00 44 + 4 bytes start address + 4 bytes Length
                              d)Positive response should be given by ECU
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL

   The software shall support the $34 service to handle the request download service.

   When secureboot is detected (``hobotboot.secureboot=1`` in system cmdline), the SW shall
   save the incoming package to ``/ota/bsw/update_enc_signed.zip`` instead of the default
   ``/ota/bsw/update.zip``.

   The response message format is as below:
   
   .. code-block:: text
   
      Response code : 74 40 00 01 00 02
      Byte Description:
         01 - Response SID (74)
         02 - Data formate id (40)      
         03 - maxNumberOfBlockLength = [data#1 ... data#4] = 0x00-0xFF ... 0x00-0xFF

   Implementation note (file path selection by secureboot):

   .. code-block:: text

      secureboot disabled  ->  save to /ota/bsw/update.zip
      secureboot enabled   ->  save to /ota/bsw/update_enc_signed.zip

.. req-sw:: Functionality of diagprovider - diagnostic service - $36
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU runs normally
                              b)Enter 10 02 to enter into program session
                              c)Enter 34 00 44 + 4 bytes start address + 4 bytes Length
                              d)Enter 36 + block index + data(update.zip data stream, length less than 10K since VRTE limitation)
                              e)Positive response should be given by ECU
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL

   The software shall support the $36 service to handle the data transfer service.
   The response message format is as below:
   
   .. code-block:: text
   
      Response code : 76 xx
      Byte Description:
         01 - Response SID (76)
         02 - block index (xx)      

.. req-sw:: Functionality of diagprovider - diagnostic service - $37
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU runs normally
                              b)Enter 10 02 to enter into program session
                              c)Enter 34 00 44 + 4 bytes start address + 4 bytes Length
                              d)Enter 36 + data(update.zip data stream, length less than 10K since VRTE limitation)
                              e)Enter 37
                              f)Positive response should be given by ECU
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL

   
   The software shall support the $37 service to handle the transfer exit service.
   The response message format is as below:
   
   .. code-block:: text
   
      Response code : 77
      Byte Description:
         01 - Response SID (77)

.. req-sw:: Functionality of diagprovider - diagnostic service - $38
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: No
   :da_cfr_index: Low
   :da_test_platform: No

   The software shall support the $38 service to handle the file transfer.

   The requestFileTransfer service is used by the client to initiate a file data transfer from either the client to the server or from the server to the client (download or upload). Additionally, this service has capabilities to retrieve information about the file system.
   This service is intended as an alternative solution to the RequestDownload and RequestUpload service supporting data upload and download functionality if a server implements a file system for data storage. When configuring a download or upload process to or from a file system, the RequestFileTransfer service shall be used replacing the RequestDownload or RequestUpload. The actual data transfer and termination of the data transfer are implemented by using the TransferData and RequestTransferExit as used with the RequestDownload or RequestUpload service. This service also includes functionality for deleting files or directories on the server's file system. For this use case the TransferData and RequestTransferExit service are not applicable.
   After the server has received the RequestFileTransfer request message the server shall take all necessary actions to receive or transmit data before it sends a positive response message.
   

.. req-sw:: Functionality of diagprovider - diagnostic service - $38 - Mode 0x01
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_05
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU runs normally
                              b)Enter 10 02 to enter into program session
                              c)Enter 38 01 with below format
                              d)Positive response should be given by ECU
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL

   The software shall support the $38 service 01 mode to handle the Add file request.

   The request and response message format is as below:
   
   .. code-block:: text
      
      e.g. (plain package – secureboot disabled):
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

   .. code-block:: text

      e.g. (encrypted package – secureboot enabled):
      file path: /ota/bsw/update_enc_signed.zip
      compressed, encrypted + signed
      compressed file size: 310099033 bytes, 0x127BBC59
      uncompressed file size: 310013432 bytes, 0x127A6DF8

      Note: DFI = 0x11 indicates compressed + encrypted content.
      The path /ota/bsw/update_enc_signed.zip is selected automatically
      by the ECU when secureboot is enabled (hobotboot.secureboot=1).

      Request code: 
         | RFT | MOOP |  FPL  |                                              FP                                                        | DFI | FSL |    FSUC     |     FSC     |
         | 38  |  01  | 00 1C | 2f 6f 74 61 2f 62 73 77 2f 75 70 64 61 74 65 5f 65 6e 63 5f 73 69 67 6e 65 64 2e 7a 69 70 | 11  | 04  | 12 7A 6D F8 | 12 7B BC 59 |

         Byte Description (differences from plain case):
            FPL  - 0x001C = 28 bytes (length of "/ota/bsw/update_enc_signed.zip")
            FP   - /ota/bsw/update_enc_signed.zip
            DFI  - 0x11   (compressed + encrypted, vs 0x10 for plain compressed)

      Response code : 
         | RRFT | MOOP | LFID |    MNROB     |  DFI  |
         |  78  |  01  |  04  |  00 01 00 02 |  11   |

.. req-sw:: Functionality of diagprovider - diagnostic service - $38 - Mode 0x03
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_06
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU runs normally
                              b)Enter 10 02 to enter into program session
                              c)Enter 38 03 with below format
                              d)Positive response should be given by ECU
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL

   The software shall support the $38 service 03 mode to handle the Replace file request.

   The request and response message format is as below:
   
   .. code-block:: text
      
      e.g. (plain package – secureboot disabled):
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

   .. code-block:: text

      e.g. (encrypted package – secureboot enabled):
      file path: /ota/bsw/update_enc_signed.zip
      compressed, encrypted + signed
      compressed file size: 310099033 bytes, 0x127BBC59
      uncompressed file size: 310013432 bytes, 0x127A6DF8

      Note: DFI = 0x11 indicates compressed + encrypted content.
      The path /ota/bsw/update_enc_signed.zip is selected automatically
      by the ECU when secureboot is enabled (hobotboot.secureboot=1).

      Request code: 
         | RFT | MOOP |  FPL  |                                              FP                                           | DFI | FSL |    FSUC     |     FSC     |
         | 38  |  03  | 00 1C | 2f 6f 74 61 2f 62 73 77 2f 75 70 64 61 74 65 5f 65 6e 63 5f 73 69 67 6e 65 64 2e 7a 69 70 | 11  | 04  | 12 7A 6D F8 | 12 7B BC 59 |

         Byte Description (differences from plain case):
            FPL  - 0x001C = 28 bytes (length of "/ota/bsw/update_enc_signed.zip")
            FP   - /ota/bsw/update_enc_signed.zip
            DFI  - 0x11   (compressed + encrypted, vs 0x10 for plain compressed)

      Response code : 
         | RRFT | MOOP | LFID |    MNROB     |  DFI  |
         |  78  |  03  |  04  |  00 01 00 02 |  11   |


.. req-sw:: Functionality of diagprovider - diagnostic service - $38 - Mode 0x06
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_07
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU runs normally
                              b)Enter 10 02 to enter into program session
                              c)Enter 38 06 with below format
                              d)Positive response should be given by ECU
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL

   The software shall support the $38 service 06 mode to handle the Resume file request.

   The request and response message format is as below:
   
   .. code-block:: text
      
      e.g. (plain package – secureboot disabled):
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

   .. code-block:: text

      e.g. (encrypted package – secureboot enabled):
      file path: /ota/bsw/update_enc_signed.zip
      compressed, encrypted + signed
      compressed file size: 310099033 bytes, 0x127BBC59
      uncompressed file size: 310013432 bytes, 0x127A6DF8
      filePosition: 24162305

      Note: DFI = 0x11 indicates compressed + encrypted content.
      The path /ota/bsw/update_enc_signed.zip is selected automatically
      by the ECU when secureboot is enabled (hobotboot.secureboot=1).

      Request code: 
         | RFT | MOOP |  FPL  |                                              FP                                           | DFI | FSL |    FSUC     |     FSC     |
         | 38  |  06  | 00 1C | 2f 6f 74 61 2f 62 73 77 2f 75 70 64 61 74 65 5f 65 6e 63 5f 73 69 67 6e 65 64 2e 7a 69 70 | 11  | 04  | 12 7A 6D F8 | 12 7B BC 59 |

         Byte Description (differences from plain case):
            FPL  - 0x001C = 28 bytes (length of "/ota/bsw/update_enc_signed.zip")
            FP   - /ota/bsw/update_enc_signed.zip
            DFI  - 0x11   (compressed + encrypted, vs 0x10 for plain compressed)

      Response code : 
         | RRFT | MOOP | LFID |    MNROB     |              FPOS             |
         | 78   |  06  |  04  |  00 01 00 02 |  00 00 00 00 00 01 70 B0 01   |
