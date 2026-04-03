.. _otaclient_diagprovider_routine_control_service:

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


.. req-sw:: RoutineControl service for FOTA status change (RID 02A0)
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_07
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a) Send 31 01 02 A0 00 (BackToIdle)
                                 - Expected positive response: 71 01 02 A0 20 00
                              b) Send 31 01 02 A0 01 (CancelFOTASequence)
                                 - Expected positive response: 71 01 02 A0 20 00
                              c) Send 31 01 02 A0 02 (ChangeToCopyingInProgress from InstallationInProgress)
                                 - Expected positive response: 71 01 02 A0 20 02
                              d) Send 31 01 02 A0 03 (ChangeToActivationComplete)
                                 - Expected positive response: 71 01 02 A0 20 0B
                              e) Send 31 01 02 A0 04 (ChangeToCopyingInProgress from Idle)
                                 - Expected positive response: 71 01 02 A0 20 02
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) with routine identifier 0x02A0,
   allowing the tester to request a FOTA status change. The routineInfo byte in the response indicates whether
   the change request was accepted. The statusFlag byte reflects the resulting FOTA status after the request.

   The request and response message format is as below:

   .. code-block:: text

      e.g.:
      ChangeRequest: 0x00 (BackToIdle)
      routineInfo:   0x20 (Successful)
      statusFlag:    0x00 (Idle)

      Request code:
         | RC    | RCTP  | RID_HB | RID_LB | CR    |
         | 31    | 01    | 02     | A0     | 00    |

         Byte Description:
            RC     - RoutineControl Request SID (0x31)
            RCTP   - routineControlType / subFunction (0x01 = StartRoutine)
            RID_HB - routineIdentifier high byte (0x02)
            RID_LB - routineIdentifier low byte  (0xA0)
            CR     - ChangeRequest
               0x00 = BackToIdle
               0x01 = CancelFOTASequence
               0x02 = ChangeToCopyingInProgress (from InstallationInProgress)
               0x03 = ChangeToActivationComplete
               0x04 = ChangeToCopyingInProgress (from Idle)

      Response code:
         | RCPR  | RCTP  | RID_HB | RID_LB | RI    | SF    |
         | 71    | 01    | 02     | A0     | 20    | 00    |

         Byte Description:
            RCPR   - RoutineControl Response SID (0x71)
            RCTP   - routineControlType (0x01)
            RID_HB - routineIdentifier high byte (0x02)
            RID_LB - routineIdentifier low byte  (0xA0)
            RI     - routineInfo (indicates whether the change request was accepted)
               0x20 = Successful
               0x21 = Failure
               0x22 = Inprogress
            SF     - statusFlag (current FOTA status after the request)
               0x00 = Idle
               0x01 = InstallationInProgress
               0x02 = CopyingInProgress
               0x03 = VehicleConditionCheckInProgress
               0x04 = ReadyForActivation
               0x05 = SwitchInProgress
               0x06 = RebootInProgress
               0x07 = ComponentVersionCheckInProgress
               0x0A = ConfigurationInstallInProgress
               0x0B = ActivationComplete
               0x80 = ErrorDetected
               0x81 = CancelInProgress
               0x82 = UpdateErrorDetected
               0x83 = RollBackInProgress
               0x84 = RollbackComplete


.. req-sw:: RoutineControl service for FOTA system reset (RID 02A4)
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_08
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a) Send 31 01 02 A4 while current FOTA status is Idle
                                 - Expected positive response: 71 01 02 A4 20 00
                              b) Send 31 01 02 A4 while current FOTA status is CopyingInProgress
                                 - Expected positive response: 71 01 02 A4 20 00
                              c) During RID 02A4 execution, late asynchronous FOTA status updates shall not overwrite
                                 the final status to UpdateErrorDetected (0x82)
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) with routine identifier 0x02A4,
   allowing the tester to request a FOTA system reset to Idle.

   For non-Idle states, the SW shall process the intermediate cancellation/reset flow first and return the final
   response only after the Nissan reset/reprogramming response is received.

   The routineInfo byte in the response indicates whether the system reset request was accepted.
   The statusFlag byte reflects the resulting FOTA status after RID 02A4 completion.

   The request and response message format is as below:

   .. code-block:: text

      e.g.:
      Request:      31 01 02 A4
      routineInfo:  0x20 (Successful)
      statusFlag:   0x00 (Idle)

      Request code:
         | RC    | RCTP  | RID_HB | RID_LB |
         | 31    | 01    | 02     | A4     |

         Byte Description:
            RC     - RoutineControl Request SID (0x31)
            RCTP   - routineControlType / subFunction (0x01 = StartRoutine)
            RID_HB - routineIdentifier high byte (0x02)
            RID_LB - routineIdentifier low byte  (0xA4)

      Response code:
         | RCPR  | RCTP  | RID_HB | RID_LB | RI    |
         | 71    | 01    | 02     | A4     | 20    |

         Byte Description:
            RCPR   - RoutineControl Response SID (0x71)
            RCTP   - routineControlType (0x01)
            RID_HB - routineIdentifier high byte (0x02)
            RID_LB - routineIdentifier low byte  (0xA4)
            RI     - routineInfo (indicates whether the system reset request was accepted)
               0x20 = Successful
               0x21 = Failure
               0x22 = Inprogress


.. req-sw:: RoutineControl service for switch A/B bank (RID 02A2)
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_09
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a) Send 31 01 02 A2 01 (select Bank A)
                                 - Expected positive response: 71 01 02 A2 20 01
                              b) Send 31 01 02 A2 02 (select Bank B)
                                 - Expected positive response: 71 01 02 A2 20 02
                              c) If the boot chain set fails, expected response: 71 01 02 A2 21 XX
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) with routine identifier 0x02A2,
   allowing the tester to switch the active A/B flash bank. On success, the FOTA status shall transition to
   SwitchInProgress (0x05). The routineInfo byte indicates the result and the bankNumber byte reflects the
   active bank actually set.

   The request and response message format is as below:

   .. code-block:: text

      e.g.:
      Select Bank B:
      Send: 31 01 02 A2 02
      Recv: 71 01 02 A2 20 02

      Request code:
         | RC    | RCTP  | RID_HB | RID_LB | BN    |
         | 31    | 01    | 02     | A2     | 01    |

         Byte Description:
            RC     - RoutineControl Request SID (0x31)
            RCTP   - routineControlType / subFunction (0x01 = StartRoutine)
            RID_HB - routineIdentifier high byte (0x02)
            RID_LB - routineIdentifier low byte  (0xA2)
            BN     - bankNumber (input bank to switch to)
               0x01 = Bank A
               0x02 = Bank B

      Response code:
         | RCPR  | RCTP  | RID_HB | RID_LB | RI    | BN    |
         | 71    | 01    | 02     | A2     | 20    | 01    |

         Byte Description:
            RCPR   - RoutineControl Response SID (0x71)
            RCTP   - routineControlType (0x01)
            RID_HB - routineIdentifier high byte (0x02)
            RID_LB - routineIdentifier low byte  (0xA2)
            RI     - routineInfo (result of the switch request)
               0x20 = Successful
               0x21 = Failure
               0x22 = Inprogress
            BN     - bankNumber (active bank after the switch)
               0x01 = Bank A
               0x02 = Bank B


.. req-sw:: RoutineControl service for set boot chain (RID C002)
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_10
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a) Send 31 01 C0 02 01 (select Bank A)
                                 - Expected positive response: 71 01 C0 02 20
                              b) Send 31 01 C0 02 02 (select Bank B)
                                 - Expected positive response: 71 01 C0 02 20
                              c) If the boot chain set fails, expected response: 71 01 C0 02 21
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) with routine identifier 0xC002,
   allowing the tester to set the active boot chain. The routineInfo byte indicates the result only;
   the active bank after the operation is not reflected in the response.

   The request and response message format is as below:

   .. code-block:: text

      e.g.:
      Select Bank B:
      Send: 31 01 C0 02 02
      Recv: 71 01 C0 02 20

      Request code:
         | RC    | RCTP  | RID_HB | RID_LB | BN    |
         | 31    | 01    | C0     | 02     | 01    |

         Byte Description:
            RC     - RoutineControl Request SID (0x31)
            RCTP   - routineControlType / subFunction (0x01 = StartRoutine)
            RID_HB - routineIdentifier high byte (0xC0)
            RID_LB - routineIdentifier low byte  (0x02)
            BN     - bankNumber (input bank to set)
               0x01 = Bank A
               0x02 = Bank B

      Response code:
         | RCPR  | RCTP  | RID_HB | RID_LB | RI    |
         | 71    | 01    | C0     | 02     | 20    |

         Byte Description:
            RCPR   - RoutineControl Response SID (0x71)
            RCTP   - routineControlType (0x01)
            RID_HB - routineIdentifier high byte (0xC0)
            RID_LB - routineIdentifier low byte  (0x02)
            RI     - routineInfo (result of the set boot chain request)
               0x20 = Successful
               0x21 = Failure
               0x22 = Inprogress

