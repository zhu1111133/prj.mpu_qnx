.. _byd_otaclient_diagprovider_routine_control_service:

OTA DIA Routine control Service
==========================================
RoutineControl (0x31) Service
The routine control service 0x31 is used by the tester to start, stop, and request results for calibration routines in ECU memory.
The following chapter describes all requirements for `OTA dia routine control service`.

.. req-sw:: RoutineControl service for request software install
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up(MCU and MPU)
                              b)Enter 10 02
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
         02 & 03 - RID 2 byte (FF 12)
         04      - request software install result (0x00=Successful; Other values=Failed)

.. req-sw:: RoutineControl service for check software install progress
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up(MCU and MPU)
                              b)Enter 10 02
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
         02 & 03 - RID 2 byte (FF 13)
         04      - check software install progress (0xFF = Failed; 0x00-0x64 = progress percentage)

.. req-sw:: RoutineControl service for check software install status
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up(MCU and MPU)
                              b)Enter 10 02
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
         02 & 03 - RID 2 byte (FF 14)
         04      - check software install result (0x00 = Successful;0x01 = In progress; 0x02: Backup software sync successfully; Other values = Failed)

.. req-sw:: RoutineControl service for File MD5 validation
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up(MCU and MPU)
                              b)Enter 10 02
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
         02 & 03 - RID 2 byte (FF 11)
         04      - check software install result (0x00 = Successful; Other values = Failed)

.. req-sw:: RoutineControl service for update preCondition check
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_05
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up(MCU and MPU)
                              b)Enter 10 02
                              c)Send 31 01 02 03
                              d)positive response is expected
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.

   .. code-block:: text

      Send: 31 01 02 03
      Recv: 71 01 02 03 XX
      Byte Description:
         01      - Response SID (71)
         02      - subfunction (01)
         02 & 03 - RID 2 byte (02 03)
         04      - check software install result (0x00 = Successful; Other values = Failed)

.. req-sw:: RoutineControl service for digital signature
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_06
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up(MCU and MPU)
                              b)Enter 10 02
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
         02 & 03 - RID 2 byte (02 04)
         04      - check software install result (0x00 = Successful; Other values = Failed)

.. req-sw:: RoutineControl service for encryption factor distribution
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_07
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up(MCU and MPU)
                              b)Enter 10 02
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
         02 & 03 - RID 2 byte (FF 15)
         04      - check software install result (0x00 = Successful; Other values = Failed)