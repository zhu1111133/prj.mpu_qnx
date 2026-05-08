.. _byd_otaclient_diagprovider_routine_control_service:

OTA DIA Routine control Service
==========================================
RoutineControl (0x31) Service
The routine control service 0x31 is used by the tester to start, stop, and request results for calibration routines in ECU memory.
The following chapter describes all requirements for `OTA dia routine control service`.

.. req-sw:: RoutineControl service for request software install
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_01
   :da_safety_integrity: QM
   :derives: CB_702114
   :da_general_comment: Reviewed with peer developer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Agreed
   :da_verification_criteria: a)ECU power up(MCU and MPU)
                              b)Enter 10 02 and unlock
                              c)Send 31 01 FF 12
                              d)positive response is expected
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.

   .. code-block:: text

      Send: 31 01 FF 12
      Recv: 71 01 FF 12 00
      Byte Description:
         01      - Response SID (71)
         02      - subfunction (01)
         03 & 04 - RID 2 byte (FF 12)
         05      - request software install result (0x00=Successful; Other values=Failed)

.. req-sw:: RoutineControl service for check software install progress
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_02
   :da_safety_integrity: QM
   :derives: CB_633054
   :da_general_comment: Reviewed with peer developer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Agreed
   :da_verification_criteria: a)ECU power up(MCU and MPU)
                              b)Enter 10 02 and unlock
                              c)download the software package by 34/36/37 or 38/36/37
                              d)Send 31 01 FF 13
                              e)positive response is expected
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.

   .. code-block:: text

      Send: 31 01 FF 13
      Recv: 71 01 FF 13 XX
      Byte Description:
         01      - Response SID (71)
         02      - subfunction (01)
         03 & 04 - RID 2 byte (FF 13)
         05      - check software install progress (0xFF = Failed; 0x00-0x64 = progress percentage)

.. req-sw:: RoutineControl service for check software install status
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_03
   :da_safety_integrity: QM
   :derives: CB_702115
   :da_general_comment: Reviewed with peer developer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Agreed
   :da_verification_criteria: a)ECU power up(MCU and MPU)
                              b)Enter 10 02 and unlock
                              c)Send 31 01 FF 14
                              d)positive response is expected
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.

   .. code-block:: text

      Send: 31 01 FF 14
      Recv: 71 01 FF 14 XX
      Byte Description:
         01      - Response SID (71)
         02      - subfunction (01)
         03 & 04 - RID 2 byte (FF 14)
         05      - check software install result (0x00 = Successful;0x01 = In progress; 0x02: Backup software sync successfully; Other values = Failed)

.. req-sw:: RoutineControl service for File MD5 validation
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_04
   :da_safety_integrity: QM
   :derives: CB_846313
   :da_general_comment: Reviewed with peer developer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Agreed
   :da_verification_criteria: a)ECU power up(MCU and MPU)
                              b)Enter 10 02 and unlock
                              c)Send 31 01 FF 11 X1 X2 X3 X4 ... X16
                              d)positive response is expected
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.

   .. code-block:: text

      Send: 31 01 FF 11 X1 X2 X3 X4 ... X16
      Recv: 71 01 FF 11 XX
      Byte Description:
         01      - Response SID (71)
         02      - subfunction (01)
         03 & 04 - RID 2 byte (FF 11)
         05      - check software install result (0x00 = Successful; Other values = Failed)

.. req-sw:: RoutineControl service for digital signature
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_06
   :da_safety_integrity: QM
   :derives: CB_846317
   :da_general_comment: Reviewed with peer developer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Agreed
   :da_verification_criteria: a)ECU power up(MCU and MPU)
                              b)Enter 10 02 and unlock
                              c)Send 31 01 02 04 X1 X2 X3 X4 ... X256
                              d)positive response is expected
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.

   .. code-block:: text

      Send: 31 01 02 04 X1 X2 X3 X4 ... X256
      Recv: 71 01 02 04 XX
      Byte Description:
         01      - Response SID (71)
         02      - subfunction (01)
         03 & 04 - RID 2 byte (02 04)
         05      - check software install result (0x00 = Successful; Other values = Failed)

.. req-sw:: RoutineControl service for encryption factor distribution
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_07
   :da_safety_integrity: QM
   :derives: CB_846326
   :da_general_comment: Reviewed with peer developer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Agreed
   :da_verification_criteria: a)ECU power up(MCU and MPU)
                              b)Enter 10 02 and unlock
                              c)Send 31 01 FF 15 X1 X2 X3 X4 ... X16
                              d)positive response is expected
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.

   .. code-block:: text

      Send: 31 01 FF 15 X1 X2 X3 X4 ... X16
      Recv: 71 01 FF 15 XX
      Byte Description:
         01      - Response SID (71)
         02      - subfunction (01)
         03 & 04 - RID 2 byte (FF 15)
         05      - check software install result (0x00 = Successful; Other values = Failed)

.. req-sw:: RoutineControl service for diagnostics NRC - Invalid subfunction
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_08
   :da_safety_integrity: QM
   :derives: CB_846328
   :da_general_comment: Reviewed with peer developer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria:
                              a)ECU power up and establish DoIP connection
                              b)Enter programming session by 10 02 and unlock
                              c)Send invalid subfunction
                              d)NRC 12 (Response code : 7F 31 12) is expected
   
   The SW shall send NRC 12 for any invalid subfunction with routine control request.

   .. code-block:: text
   
      Example:
      Send: 31 05 FF 15
      Recv: 7F 31 12


.. req-sw:: RoutineControl service for diagnostics NRC - Invalid message length
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_09
   :da_safety_integrity: QM
   :derives: CB_846333
   :da_general_comment: Reviewed with peer developer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria:
                             a)ECU power up and establish DoIP connection
                             b)Enter programming session by 10 02 and unlock
                             c)Send invalid message length
                             d)NRC 13 (Response code : 7F 31 13) is expected

   The SW shall send NRC 13 for any invalid length with routine control request.

   .. code-block:: text
   
      Example:
      Send: 31 01 FF
      Recv: 7F 31 13 

.. req-sw:: RoutineControl service for diagnostics NRC - Request out of range
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_10
   :da_safety_integrity: QM
   :derives: CB_846336
   :da_general_comment: Reviewed with peer developer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Enter programming session by 10 02 and unlock
                              c)Send invalid RID.
                              d)NRC 31(Response code : 7F 31 31) is expected.

   The SW shall send NRC 31 for any invalid RID with routine control request.

   .. code-block:: text
   
      Example:
      Send: 31 01 DD 04
      Recv: 7F 31 31

.. req-sw:: RoutineControl service for diagnostics NRC - Security Access Denied
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_11
   :da_safety_integrity: QM
   :derives: CB_846337
   :da_general_comment: Reviewed with peer developer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Enter programming session by 10 02
                              c)Send valid RID.
                              d)NRC 33(Response code : 7F 31 33) is expected.

   The SW shall send NRC 33 for any valid RID without security access.

   .. code-block:: text
   
      Example:
      Send: 31 01 FF 15
      Recv: 7F 31 33

.. req-sw:: RoutineControl service for diagnostics NRC - Service not supported in active session
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_12
   :da_safety_integrity: QM
   :derives: CB_846340
   :da_general_comment: Reviewed with peer developer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Enter default session by 10 01
                              c)Send valid RID.
                              d)NRC 7F(Response code : 7F 31 7F) is expected.

   The SW shall send NRC 7F for any invalid RID with routine control request.

   .. code-block:: text
