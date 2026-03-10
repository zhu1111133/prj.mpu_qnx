.. _otaclient_diagprovider_routine_control_service_nissan:

OTA DIA Routine control Service
==========================================
RoutineControl (0x31) Service
The routine control service 0x31 is used by the tester to start, stop, and request results for calibration routines in ECU memory.
The following chapter describes all requirements for `OTA dia routine control service`.

.. req-sw:: RoutineControl service for programming dependency check
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up(MCU and MPU)
                              b)Enter 10 02
                              c)Send 31 01 FF 01
                              d)positive response is expected
   :da_cfr_index: Low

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

.. req-sw:: RoutineControl service for signature verify
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)ECU power up(MCU and MPU)
                              b)Enter 10 02
                              c)Send 31 01 DD 02 XX XX XX ... (384 byte of RSA3K data)
                              d)positive response is expected
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.

   .. code-block:: text

      Send: 31 01 DD 02 XX XX XX ... (384 byte of RSA3K data)
      Recv: 71 01 DD 02 00

.. req-sw:: RoutineControl service for software install
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_03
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
                              d)Send 31 01 DD 03
                              e)positive response is expected
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.

   .. code-block:: text

      Send: 31 01 DD 03
      Recv: 71 01 DD 03 00

.. req-sw:: RoutineControl service for diagnostics-Invalid subfunction
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria:
                              a)ECU power up((MCU and MPU))
                              b)Send invalid subfunction(example 05)
                              c)NRC 12 (Response code : 7F 31 12) is expected
   :da_cfr_index: Low

   .. code-block:: text
   
      Example:
      Send: 31 05 DD 03
      Recv: 7F 31 12 // NRC 12 - SubFunction Not supported


.. req-sw:: RoutineControl service for diagnostics-Invalid message length
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_05
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria:
                             a)ECU power up
                             b)Send invalid message length(31 01 DD)
                             C)NRC 13 (Response code : 7F 31 13) is expected
   :da_cfr_index: Low

   .. code-block:: text
   
      Example:
      Send: 31 01 DD
      Recv: 7F 31 13 // NRC 13 - Incorrect Message Length or Invalid Format


.. req-sw:: RoutineControl service for diagnostics : Invalid message length
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_06
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria:
                             a)ECU power up
                             b)Send invalid message length(31 01 DD 03 01)
                             C)NRC 13 (Response code : 7F 31 13) is expected
   :da_cfr_index: Low

   .. code-block:: text
   
      Example:
      Send: 31 01 DD 03 01
      Recv: 7F 31 13 // NRC 13 - Incorrect Message Length or Invalid Format