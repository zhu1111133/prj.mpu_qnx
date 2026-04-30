.. _otaclient_diagprovider_read_data_by_identifier:

OTA DIA Read data by identifier
=================================

The ReadDataByIdentifier service allows the tester to request data record values from the ECU identified by recordDataIdentifiers.
The tester request message contains recordDataIdentifier(2 byte) value that identify data record maintained by the ECU.
Upon receiving a ReadDataByIdentifier request, the ECU will access the data elements of the records specified by the recordDataIdentifier parameter(s) and
transmit their value in one single ReadDataByIdentifier positive response containing the associated dataRecord parameter(s).

The following chapter describes all requirements for `OTA dia read data by identifier`.

    .. table:: OTA readable DIDs

      +------------+----------------------------------------------+--------+-------------------------------------------------+
      | DIDs       | Requirement ID                               | Length | Description                                     |
      +============+==============================================+========+=================================================+
      | F0F0       | REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_RDBI_01    | 1      | Read Current partition                          |
      +------------+----------------------------------------------+--------+-------------------------------------------------+
      | F0F2       | REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_RDBI_02    | 2      | Read Reprogramming Status                       |
      +------------+----------------------------------------------+--------+-------------------------------------------------+
      | 198D       | REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_RDBI_03    | 15     | Read SW version info                            |
      +------------+----------------------------------------------+--------+-------------------------------------------------+
      | F184       | REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_RDBI_04    | 10     | Read Fingerprint data                           |
      +------------+----------------------------------------------+--------+-------------------------------------------------+

    .. note::
       This is only the table of readable DIDs during FOTA, not the full list of requirements in this document.

.. req-sw:: read data by identifier service of DID F0F0 for current partition
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_RDBI_01
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276526
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 22 F0 F0
                              d)Expected response is 62 F0 F0 41/42

   The Exe_OTAClient process shall use DiagProvider to handle the read data by identifier service of DID F0F0 for current partition. 
   The Exe_OTAClient process shall use BootChainProvider to read the current partition and share to the DiagProvider.

   .. code-block:: text

      Response code : 62 F0 F0 XX
      Byte Description:
         01    - Response SID (62h)
         02,03 - DID 2 byte (F0 F0)
         04    - current partition(partition A = 0x41;partition B = 0x42)


.. req-sw:: read data by identifier service of DID F0F2 for reprogramming status
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_RDBI_02
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 22 F0 F2
                              d)Expected response is 62 F0 F2 xx xx

   The Exe_OTAClient process shall use DiagProvider to handle the read data by identifier service of DID F0F2 for reprogramming status. 
   The Exe_OTAClient process shall use FunctionManager to read the reprogramming status and share to the DiagProvider.

   .. code-block:: text

      Response code : 62 F0 F2 XX XX
      Byte Description:
         01      - Response SID (62h)
         02 & 03 - DID 2 byte (F0 F2)
         04      - software reprogramming status
                     kUpdateSucceed        = 0x00,
                     kInstalling           = 0x01,      
                     kInstallFailed        = 0x02,  
                     kInstallSucceed       = 0x03,  
                     kVerifying            = 0x04,
                     kVerifyFailed         = 0x05,
                     kPartitionSyncing     = 0x06,
                     kPartitionSyncFailed  = 0x07,
                     kPartitionSyncSucceed = 0x08,
                     kReverting            = 0x09,
                     kRevertFailed         = 0x0A,
                     kRevertSucceed        = 0x0B,
                     kOtherFailures        = 0xFE,
                     kInvalid              = 0xFF,
         05    - software reprogramming progress in percent (example: 100% = 0x64)


.. req-sw:: read data by identifier service of DID F0F2 for the case of install failed
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_RDBI_02_1
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)Prepare software package which contains invalid software to cause install failed status                        
                              b)ECU power up and establish DoIP connection
                              c)Request system to enter OTA mode
                              d)Download the software package by 34/36/37 or 38/36/37
                              e)Request installation by sending 31 01 DD 03
                              f)Send 22 F0 F2 sequentially while installation, install failed status is expected

   The Exe_OTAClient process shall use DiagProvider to handle the read data by identifier service of DID F0F2 for reprogramming status. 
   The Exe_OTAClient process shall use FunctionManager to handle the reprogramming failure and feedback to the DiagProvider.

   .. code-block:: text

      Response code : 62 F0 F2 02 XX
      Byte Description:
         01      - Response SID (62h)
         02 & 03 - DID 2 byte (F0 F2)
         04      - software reprogramming status
                     kUpdateSucceed        = 0x00,
                     kInstalling           = 0x01,      
                     kInstallFailed        = 0x02,  
                     kInstallSucceed       = 0x03,  
                     kVerifying            = 0x04,
                     kVerifyFailed         = 0x05,
                     kPartitionSyncing     = 0x06,
                     kPartitionSyncFailed  = 0x07,
                     kPartitionSyncSucceed = 0x08,
                     kReverting            = 0x09,
                     kRevertFailed         = 0x0A,
                     kRevertSucceed        = 0x0B,
                     kOtherFailures        = 0xFE,
                     kInvalid              = 0xFF,
         05    - software reprogramming progress in percent (example: 100% = 0x64)

.. req-sw:: read data by identifier service of DID F0F2 for the case of sync Failed
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_RDBI_02_2
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)Prepare software package with supports partition sync and contains an invalid clone package                              
                              b)ECU power up and establish DoIP connection
                              c)Request system to enter OTA mode
                              d)Download the software package by 34/36/37 or 38/36/37
                              e)Request installation by sending 31 01 DD 03
                              f)Send 22 F0 F2 sequentially while installation, sync failed status is expected

   The Exe_OTAClient process shall use DiagProvider to handle the read data by identifier service of DID F0F2 for reprogramming status. 
   The Exe_OTAClient process shall use FunctionManager to handle the sync failure and feedback to the DiagProvider.

   .. code-block:: text

      Response code : 62 F0 F2 07 XX 
      Byte Description:
         01      - Response SID (62h)
         02 & 03 - DID 2 byte (F0 F2)
         04      - software reprogramming status
                     kUpdateSucceed        = 0x00,
                     kInstalling           = 0x01,      
                     kInstallFailed        = 0x02,  
                     kInstallSucceed       = 0x03,  
                     kVerifying            = 0x04,
                     kVerifyFailed         = 0x05,
                     kPartitionSyncing     = 0x06,
                     kPartitionSyncFailed  = 0x07,
                     kPartitionSyncSucceed = 0x08,
                     kReverting            = 0x09,
                     kRevertFailed         = 0x0A,
                     kRevertSucceed        = 0x0B,
                     kOtherFailures        = 0xFE,
                     kInvalid              = 0xFF,
         05    - software reprogramming progress in percent (example: 100% = 0x64)

.. req-sw:: read data by identifier service of DID F0F2 for the case of reverting failed
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_RDBI_02_3
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)Prepare software package with supports revert and contains an invalid clone package                          
                              b)ECU power up and establish DoIP connection
                              c)Request system to enter OTA mode
                              d)Download the software package by 34/36/37 or 38/36/37
                              e)Request installation by sending 31 01 DD 03
                              f)Send 22 F0 F2, revert failed status is expected

   The Exe_OTAClient process shall use DiagProvider to handle the read data by identifier service of DID F0F2 for reprogramming status. 
   The Exe_OTAClient process shall use FunctionManager to handle the reverting failure and feedback to the DiagProvider.

   .. code-block:: text

      Response code : 62 F0 F2 0A XX 
      Byte Description:
         01      - Response SID (62h)
         02 & 03 - DID 2 byte (F0 F2)
         04      - software reprogramming status
                     kUpdateSucceed        = 0x00,
                     kInstalling           = 0x01,      
                     kInstallFailed        = 0x02,  
                     kInstallSucceed       = 0x03,  
                     kVerifying            = 0x04,
                     kVerifyFailed         = 0x05,
                     kPartitionSyncing     = 0x06,
                     kPartitionSyncFailed  = 0x07,
                     kPartitionSyncSucceed = 0x08,
                     kReverting            = 0x09,
                     kRevertFailed         = 0x0A,
                     kRevertSucceed        = 0x0B,
                     kOtherFailures        = 0xFE,
                     kInvalid              = 0xFF,
         05    - software reprogramming progress in percent (example: 100% = 0x64)

.. req-sw:: read data by identifier service of DID 198D for SW version info
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_RDBI_03
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 22 19 8D
                              d)Expected response is 62 19 8D xx xx xx xx xx xx xx xx xx xx xx xx xx xx xx

   The Exe_OTAClient process shall use DiagProvider to handle the read data by identifier service of DID 198D for SW version info. 
   The SW version info is shared by the /opt/version file which will be part of the bsw image.

   .. code-block:: text

      Response code : 62 19 8D
      Byte Description:
         01      - Response SID (62h)
         02 & 03 - DID 2 byte (19 8D)
         04 - 18 - SW version info, 15 bytes long


.. req-sw:: read data by identifier service of DID F184 for fingerprint data
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_RDBI_04
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send 22 F1 84
                              d)Expected response is 62 F1 84 xx xx xx xx xx xx xx xx xx xx

   The Exe_OTAClient process shall use DiagProvider to handle the read data by identifier service of DID F184 for fingerprint data. 
   The fingerprint data is stored into the persist memory by 2E F1 84 request.

   .. code-block:: text

      Response code : 62 F1 84
      Byte Description:
         01      - Response SID (62h)
         02 & 03 - DID 2 byte (F1 84)
         04 - 13 - Fingerprint data (ASCII), 10 bytes long


.. req-sw:: Diagnostic Read data by identifier service NRC - Request out of range
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_RDBI_05
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send invalid DID.
                              d)NRC 31(Response code : 7F 22 31) is expected.

   VRTE shall give a NRC 31 for the 'Request out of range', when received any unsupported DID with diagnostic read data by identifier request.

   .. code-block:: text
   
      Example:
      Send: 22 01 02
      Recv: 7F 22 31

.. req-sw:: Diagnostic Read data by identifier service NRC - Invalid message length
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_RDBI_06
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria:
                              a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send DID with invalid length
                              d)NRC 13(Response code : 7F 22 13) is expected.

   VRTE shall give a NRC 13 for the 'Invalid message length', when received any invalid length with supported DID in diagnostic read data by identifier request.
   
   .. code-block:: text
   
      Example 1:
      Send: 22 f0
      Recv: 7F 22 13
      Example 2:
      Send: 22 f0 f2 f3
      Recv: 7F 22 13
