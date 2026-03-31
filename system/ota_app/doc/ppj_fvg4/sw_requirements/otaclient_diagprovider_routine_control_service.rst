.. _otaclient_diagprovider_routine_control_service:

OTA DIA Routine control Service
==========================================
RoutineControl (0x31) Service
The routine control service 0x31 is used by the tester to start, stop, and request results for calibration routines in ECU memory.
The following chapter describes all requirements for `OTA dia routine control service`.

.. req-sw:: RoutineControl service for programming dependency check
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_feature_name:
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Set Vehicle Speed signal and set Power mode signal
                              c)Enter programming session by 10 02
                              d)Send 31 01 FF 01
                              e)positive response is expected

   The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.

   .. code-block:: text

      Send: 31 01 FF 01
      Recv: 71 01 FF 01 00
      Byte Description:
         01      - Response SID (71)
         02      - subfunction (01)
         02 & 03 - RID 2 byte (FF 01)
         04      - programming dependency check result
            Successful = 0x00,
            VehicleStatusFail = 0x01,
            ProgramCounterFail = 0x02, 


.. req-sw:: RoutineControl service for programming dependency check vehicle status fail
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_01_1
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_feature_name:
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Set Vehicle Speed signal more than 20Km/hour and set Power mode signal
                              c)Enter programming session by 10 02
                              d)Send 31 01 FF 01
                              e)Negative response is expected

   The SW shall send a negative response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is not successfully stopped.

   .. code-block:: text

      Send: 31 01 FF 01
      Recv: 71 01 FF 01 01
      Byte Description:
         01      - Response SID (71)
         02      - subfunction (01)
         02 & 03 - RID 2 byte (FF 01)
         04      - Vehicle Status Fail result
            Successful = 0x00,
            VehicleStatusFail = 0x01,
            ProgramCounterFail = 0x02, 


.. req-sw:: RoutineControl service for software install
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_feature_name:
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Enter programming session by 10 02
                              c)download the software package by 34/36/37 or 38/36/37
                              d)Send 31 01 DD 03
                              e)positive response is expected

   The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.

   .. code-block:: text

      Send: 31 01 DD 03
      Recv: 71 01 DD 03 00

.. req-sw:: RoutineControl service for software install Signature verification fail
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_03_1
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_feature_name:
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)prepare update.zip with correct SW but incorrect signature or incorrect encryption
                              c)ECU power up and establish DoIP connection
                              d)Enter programming session by 10 02
                              e)download the software package by 34/36/37 or 38/36/37
                              f)Send 31 01 DD 03
                              g)negative response is expected

   The SW shall send a negative response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is not successfully stopped.

   .. code-block:: text

      Send: 31 01 DD 03
      Recv: 71 01 DD 03 02


.. req-sw:: RoutineControl service for diagnostics NRC - Invalid subfunction
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_feature_name:
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria:
                              a)ECU power up and establish DoIP connection
                              b)Enter programming session by 10 02
                              c)Send invalid subfunction
                              d)NRC 12 (Response code : 7F 31 12) is expected
   
   The SW shall send NRC 12 for any invalid subfunction with routine control request.

   .. code-block:: text
   
      Example:
      Send: 31 05 DD 02
      Recv: 7F 31 12


.. req-sw:: RoutineControl service for diagnostics NRC - Invalid message length
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_05
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_feature_name:
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria:
                             a)ECU power up and establish DoIP connection
                             b)Enter programming session by 10 02
                             c)Send invalid message length
                             d)NRC 13 (Response code : 7F 31 13) is expected

   The SW shall send NRC 13 for any invalid length with routine control request.

   .. code-block:: text
   
      Example:
      Send: 31 01 DD
      Recv: 7F 31 13 

.. req-sw:: RoutineControl service for diagnostics NRC - Request out of range
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_06
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_feature_name:
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Enter programming session by 10 02
                              c)Send invalid RID.
                              d)NRC 31(Response code : 7F 31 31) is expected.

   The SW shall send NRC 31 for any invalid RID with routine control request.

   .. code-block:: text
   
      Example:
      Send: 31 01 DD 04
      Recv: 7F 31 31