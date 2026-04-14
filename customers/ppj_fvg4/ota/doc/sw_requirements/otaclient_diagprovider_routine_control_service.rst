.. _otaclient_diagprovider_routine_control_service:

OTA DIA Routine control Service
==========================================
RoutineControl (0x31) Service
The routine control service 0x31 is used by the tester to start, stop, and request results for calibration routines in ECU memory.
The following chapter describes all requirements for `OTA dia routine control service`.

    .. table:: FOTA RIDs

      +------------+----------------------------------------------------------+--------+-------------------------------------------------+
      | RIDs       | Requirement ID                                           | Length | Description                                     |
      +============+==========================================================+========+=================================================+
      | FF01       | REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_01     | 1      | Programming dependency check                    |
      +------------+----------------------------------------------------------+--------+-------------------------------------------------+
      | DD03       | REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_02     | 1      | Software install                                |
      +------------+----------------------------------------------------------+--------+-------------------------------------------------+
      | DD04       | REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_08     | 1      | Partition switch                                |
      +------------+----------------------------------------------------------+--------+-------------------------------------------------+
      | DD0F       | REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_09     | 1      | Prevent partition switch                        |
      +------------+----------------------------------------------------------+--------+-------------------------------------------------+
      
    .. note::
       This is only the table of RIDs during FOTA, not the full list of requirements in this document.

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
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_02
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
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_02_1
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
                              b)prepare software package with correct SW but incorrect signature or incorrect encryption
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
                             c)Send invalid message length
                             d)NRC 13 (Response code : 7F 31 13) is expected

   The SW shall send NRC 13 for any invalid length with routine control request.

   .. code-block:: text
   
      Example:
      Send: 31 01 DD
      Recv: 7F 31 13 

.. req-sw:: RoutineControl service for diagnostics NRC - Request out of range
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
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Enter programming session by 10 02
                              c)Send invalid RID.
                              d)NRC 31(Response code : 7F 31 31) is expected.

   The SW shall send NRC 31 for any invalid RID with routine control request.

   .. code-block:: text
   
      Example:
      Send: 31 01 11 22
      Recv: 7F 31 31

.. req-sw:: RoutineControl service for diagnostics NRC - Security access denied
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
                              c)Send 31 01 + RID
                              d)NRC 33(Response code : 7F 31 33) is expected

   The SW shall send NRC 33 if current secure level not match the RID allowed secure level(s).

   .. code-block:: text
   
      Example:
      Send: 10 02
      Recv: 50 02
      Send: 31 01 DD 03
      Recv: 7F 31 33

.. req-sw:: RoutineControl service for diagnostics NRC - Service not supported in active session
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_07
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
                              b)Send 31 01 + RID
                              d)NRC 7F(Response code : 7F 31 7F) is expected

   The SW shall send NRC 7F if current session not equal to RID allowed session(s).

   .. code-block:: text
   
      Example:
      Send: 10 01
      Recv: 50 01
      Send: 31 01 DD 03
      Recv: 7F 31 7F

.. req-sw:: RoutineControl service for partition switch
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_08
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
   :da_verification_criteria: a)ECU power up, establish DoIP connection and read current partition by DID 0xF0F0
                              b)Enter programming session by 10 02
                              c)Secure access unlock by 27
                              d)Send 31 01 DD 04 to trigger partition switch
                              e)Positive response is expected
                              f)Send 31 03 DD 04 to get partition switch result
                              g)Positive response is expected
                              h)Send 11 03 trigger ECU request
                              i)Read current partition by DID 0xF0F0, partition should change to opposite partition vaue

   The SW shall send a positive response for the subfunction 01 (StartRoutine) and subfunction 03 (RequestResult) when a valid routine identifier is provided and the routine is successfully stopped.
   This RID used to trigger the SW partition switch.

   .. code-block:: text
      
      ECU power up
      Send: 22 F0 F0
      Recv: 62 F0 F0 + current partition value
      Send: 10 02
      Recv: 50 02
      Send: 27 unlock
      Recv: 67
      Send: 31 01 DD 04
      Recv: 71 01 DD 04 + response code
         response code:
            0x00 - indicate success
            0x01 - indicate fail
            0x02 - pending
      Send: 31 03 DD 04
      Recv: 71 03 DD 04 + response code
         response code:
            0x00 - switch success
            0x01 - switch fail
            0x02 - switch ongoing
      Send: 11 03
      Recv: 51 03
      Send: 22 F0 F0
      Recv: 62 F0 F0 + current partition value(0x41/0x42), should be opposite partition value.

.. req-sw:: RoutineControl service for prevent partition switch after SW install
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_09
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
   :da_verification_criteria: a)ECU power up, establish DoIP connection and read current partition by DID 0xF0F0
                              b)Enter programming session by 10 02
                              c)Secure access unlock
                              d)download the software package by 34/36/37 or 38/36/37
                              e)Send 31 01 DD 0F
                              f)positive response is expected
                              g)Send 31 01 DD 03 to trigger SW install
                              h)positive response is expected
                              i)SW install success and read current partition by DID 0xF0F0, partition should not changed

   The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.

   .. code-block:: text

      Send: 22 F0 F0
      Recv: 62 F0 F0 + current partition value
      Send: 10 02
      Recv: 50 02
      Send: 27 unlock
      Recv: 67
      Download SW package
      Send: 31 01 DD 0F
      Recv: 71 01 DD 0F + response code
         response code:
            0x00 - indicate success
            0x01 - indicate fail
      Send: 31 03 DD 03
      Recv: 71 03 DD 03 00
      SW install success
      Send: 11 03
      Recv: 51 03
      Send: 22 F0 F0
      Recv: 62 F0 F0 + current partition value(0x41/0x42), partition value should not change