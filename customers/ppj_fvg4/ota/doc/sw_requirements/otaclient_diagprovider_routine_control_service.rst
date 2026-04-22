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
   :derives: CB_276524
   :da_general_comment:
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Set Vehicle Speed signal under threshold 5kph and set Gear Position signal to Parking
                              d)Send 31 01 FF 01
                              e)positive response with result 0x00 is expected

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
   :derives: CB_276524, CB_276544, CB_276532
   :da_general_comment:
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Set Vehicle Speed signal above threshold 5kph or set Gear Position signal to other than Parking
                              d)Send 31 01 FF 01
                              e)Negative response with result 0x01 is expected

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

.. req-sw:: RoutineControl service for programming dependency check programming counter fail
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_01_2
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment:
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Set programming counter above threshold 3000
                              d)Send 31 01 FF 01
                              e)Negative response with result 0x02 is expected

   The SW shall send a negative response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is not successfully stopped.

   .. code-block:: text

      Send: 31 01 FF 01
      Recv: 71 01 FF 01 02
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
   :derives: CB_276524
   :da_general_comment:
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)prepare correct software package
                              b)ECU power up and establish DoIP connection
                              c)Request system to enter OTA mode
                              d)pass the valid kms key if flashing secure container
                              e)download the software package by 34/36/37 or 38/36/37
                              f)Send 31 01 DD 03
                              g)positive response with result 0x00 is expected

   The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.

   .. code-block:: text

      Send: 31 01 DD 03
      Recv: 71 01 DD 03 00
      Byte Description:
         01      - Response SID (71)
         02      - subfunction (01)
         02 & 03 - RID 2 byte (FF 01)
         04      - Vehicle Status Fail result
            Successful = 0x00,
            InstallationFail = 0x01,
            SecurityVerifyFail = 0x02, 

.. req-sw:: RoutineControl service for software install Signature verification fail
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_02_1
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544, CB_276531
   :da_general_comment:
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)prepare software package with incorrect secure header
                              b)ECU power up and establish DoIP connection
                              c)Request system to enter OTA mode
                              d)pass the valid kms key
                              e)download the software package by 34/36/37 or 38/36/37
                              f)Send 31 01 DD 03
                              g)negative response with result 0x02 is expected

   The SW shall send a negative response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is not successfully stopped.

   .. code-block:: text

      Send: 31 01 DD 03
      Recv: 71 01 DD 03 02
      Byte Description:
         01      - Response SID (71)
         02      - subfunction (01)
         02 & 03 - RID 2 byte (FF 01)
         04      - Vehicle Status Fail result
            Successful = 0x00,
            InstallationFail = 0x01,
            SecurityVerifyFail = 0x02, 

.. req-sw:: RoutineControl service for diagnostics NRC - Invalid subfunction
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_03
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment:
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria:
                              a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send invalid subfunction
                              d)NRC 12 (Response code : 7F 31 12) is expected
   
   The SW shall send NRC 12 for any invalid subfunction with routine control request.

   .. code-block:: text
   
      Example:
      Send: 31 05 DD 03
      Recv: 7F 31 12


.. req-sw:: RoutineControl service for diagnostics NRC - Invalid message length
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_04
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276544
   :da_general_comment:
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria:
                             a)ECU power up and establish DoIP connection
                             b)Request system to enter OTA mode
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
   :derives: CB_276524, CB_276544
   :da_general_comment:
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Send invalid RID.
                              d)NRC 31(Response code : 7F 31 31) is expected.

   The SW shall send NRC 31 for any invalid RID with routine control request.

   .. code-block:: text
   
      Example:
      Send: 31 01 11 22
      Recv: 7F 31 31

.. req-sw:: RoutineControl service for partition switch
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_06
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276526, CB_276534, CB_276537
   :da_general_comment:
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up, establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Read current partition by DID 0xF0F0
                              d)Send 31 01 DD 04 to trigger partition switch
                              e)Positive response is expected
                              f)Send 31 03 DD 04 to get partition switch result
                              g)Positive response is expected
                              h)Send 11 03 trigger ECU request, then establish DoIP connection and request system to enter OTA mode
                              i)Read current partition by DID 0xF0F0, partition should change to opposite partition value

   The SW shall send a positive response for the subfunction 01 (StartRoutine) and subfunction 03 (RequestResult) when a valid routine identifier is provided and the routine is successfully stopped.
   This RID used to trigger the SW partition switch.

   .. code-block:: text
      
      ECU power up
      Send: 22 F0 F0
      Recv: 62 F0 F0 + current partition value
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
      Enter OTA mode
      Send: 22 F0 F0
      Recv: 62 F0 F0 + current partition value(0x41/0x42), should be opposite partition value.

.. req-sw:: RoutineControl service for prevent partition switch after SW install
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_07
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276534
   :da_general_comment:
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up, establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Read current partition by DID 0xF0F0
                              d)download the software package by 34/36/37 or 38/36/37
                              e)Send 31 01 DD 0F
                              f)positive response is expected
                              g)Send 31 01 DD 03 to trigger SW install
                              h)positive response is expected
                              i)SW install success and read current partition by DID 0xF0F0, partition should not changed

   The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.

   .. code-block:: text

      ECU power up
      Send: 22 F0 F0
      Recv: 62 F0 F0 + current partition value
      Download SW package
      Send: 31 01 DD 0F
      Recv: 71 01 DD 0F + response code
         response code:
            0x00 - indicate success
            0x01 - indicate fail
      Send: 31 01 DD 03
      Recv: 71 01 DD 03 00
      SW install success
      Send: 11 03
      Recv: 51 03
      Enter OTA mode
      Send: 22 F0 F0
      Recv: 62 F0 F0 + current partition value(0x41/0x42), partition value should not change