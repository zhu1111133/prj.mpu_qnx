.. _otaclient_diagprovider_session_control_service:

OTA DIA Session control service - Program session
=================================================
The Diagnostic Session control service will switch the ECU to the requested diagnostic session.
There shall always be one diagnostic session active in ECU.
The following chapter describes all requirements for `OTA dia session control reprogram session`.

.. note::
   For first release, the session change will give response directly without any session dependence check.

.. req-sw:: Diagnostic Session Control service - Program session
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_SESSION_CONTROL_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up
                              b)Enter 10 01 to enter into default session
                              c)Enter 10 03 to enter into extend session
                              d)Enter 10 02 to enter into program session
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ

   For first release, the session change is dummy, ECU will directly give positive response.
   The SW shall send positive response and switch to requested session with the below response format. 
   The response message format is as below:
   
   .. code-block:: text
   
      Response code : 50 02 00 32 01 F4
      Byte Description:
         01 - Response SID (50h)
         02 - Echo-subfunction [Program session(02)]
         03 to 06 -  SessionParameterRecord[] = [data#1 ... data#4] = 0x00-0xFF ... 0x00-0xFF

            SessionParameterRecord[] = 
               P2Server_max(high_byte)
               P2Server_max(low_byte)
               P2*Server_max(high_byte)
               P2*Sever_max(low_byte)

            P2Server_max = 50ms
            P2*Server_max = 5s. Ths value will be multiplied with the scaling factor of 0.1 as per iso and the physical value will be reported.

            According to ISO, Resolution of P2Server_Max is 1ms
            P2*Server_Max is 10ms

            Physical value = Raw Value * Scaling Factor (Resolution)+Offset
               5000ms = RV*10+0
               RV = 5000/10 = 500
               RV = 0x01F4

.. req-sw:: Diagnostic Session Control - Subfunction Not supported
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_SESSION_CONTROL_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up
                              b)Send invalid subfunction(10 XX)
                              c)NRC 12(Response code : 7F 10 12) is expected.
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ

   .. code-block:: text
   
      Example:
      Send: 10 05
      Recv: 7F 10 12 // NRC 12 - SubFunction Not supported


.. req-sw:: Diagnostic Session Control - Invalid Length NRC
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_SESSION_CONTROL_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria:
                              a)ECU power up
                              b)Send invalid length(10)
                              c)NRC 13(Response code : 7F 10 13) is expected.
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ

   .. code-block:: text
   
      Example:
      Send: 10
      Recv: 7F 10 13 // NRC 13 - Incorrect message length or invalid format


.. req-sw:: Diagnostic Session Control - Invalid Length NRC
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_SESSION_CONTROL_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria:
                              a)ECU power up
                              b)Send invalid length(10 02 01)
                              c)NRC 13(Response code : 7F 10 13) is expected.
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ

   .. code-block:: text
   
      Example:
      Send: 10 02 01
      Recv: 7F 10 13 // NRC 13 - Incorrect message length or invalid format