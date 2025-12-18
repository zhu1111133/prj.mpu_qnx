.. _ota_dia_upload_download_service :

OTA DIA Upload download - 34/36/37
==================================

The following chapter describes all requirements for `OTA dia upload download service`.

.. req-sw:: Functionality of diagprovider - diagnostic service - $34
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_01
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
   The response message format is as below:
   
   .. code-block:: text
   
      Response code : 74 40 00 01 00 02
      Byte Description:
         01 - Response SID (74)
         02 - Data formate id (40)      
         03 - maxNumberOfBlockLength = [data#1 ... data#4] = 0x00-0xFF ... 0x00-0xFF

.. req-sw:: Functionality of diagprovider - diagnostic service - $36
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_02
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
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_UPLOAD_DOWNLOAD_03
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
