.. _otaclient_diagprovider_routine_control_service:

OTA DIA Routine control Service
==========================================
RoutineControl (0x31) Service
The routine control service 0x31 is used by the tester to start, stop, and request results for calibration routines in ECU memory.
The following chapter describes all requirements for `OTA dia routine control service`.

.. req-sw:: RoutineControl service for programming dependency check
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_01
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
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_02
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

   Implementation note (secureboot):

   .. code-block:: text

      secureboot disabled  ->  signature verify step is skipped; positive response is returned directly.
      secureboot enabled   ->  signature data (384 bytes RSA3K) is verified against the downloaded package.

   .. code-block:: text

      Send: 31 01 DD 02 XX XX XX ... (384 byte of RSA3K data)
      Recv: 71 01 DD 02 00

.. req-sw:: RoutineControl service for software install
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_03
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

   Implementation note (secureboot path selection):

   .. code-block:: text

      secureboot disabled  ->  install triggered with /ota/bsw/update.zip     (SW_PACKAGE_PATH)
      secureboot enabled   ->  install triggered with /ota/bsw/update_dec.zip  (SECURE_DECRYPT_CONTAINER_PATH)

   .. code-block:: text

      Send: 31 01 DD 03
      Recv: 71 01 DD 03 00

.. req-sw:: RoutineControl service for diagnostics-Invalid subfunction
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_04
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
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_05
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
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_06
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
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_07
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
                              f) After any 31 01 02 A0 XX (Start), send 31 03 02 A0 (RequestResults)
                                 - Expected positive response: 71 03 02 A0 RI SF
                                   where RI and SF mirror the routineInfo and statusFlag bytes
                                   from the most recent 31 01 02 A0 response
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

      Response code (31 03 – RequestResults):
         | RCPR  | RCTP  | RID_HB | RID_LB | RI    | SF    |
         | 71    | 03    | 02     | A0     | XX    | YY    |

         Byte Description:
            RI (XX) - mirrors the cached routineInfo from the most recent 31 01 02 A0 response.
            SF (YY) - mirrors the cached statusFlag from the most recent 31 01 02 A0 response.
               The SW stores both bytes in DiagProvider::m_rid_02A0_LastIndicates and
               m_rid_02A0_LastStatus (defaults: 0x21 / 0x00) and returns them verbatim.

      Implementation note:
         - The last RoutineInfo and statusFlag from any 31 01 02 A0 execution are cached in
           DiagProvider::m_rid_02A0_LastIndicates and DiagProvider::m_rid_02A0_LastStatus.
         - 31 03 02 A0 (RequestResults) replays these two cached bytes without re-executing
           the FOTA status change logic.
         - ChangeRequest 0x02 (ChangeToCopyingInProgress from InstallationInProgress) and
           ChangeRequest 0x04 (ChangeToCopyingInProgress from Idle) trigger a software install.
           When secureboot is enabled (hobotboot.secureboot=1), the install uses
           SECURE_DECRYPT_CONTAINER_PATH (/ota/bsw/update_dec.zip); otherwise
           SW_PACKAGE_PATH (/ota/bsw/update.zip) is used.


.. req-sw:: RoutineControl service for FOTA system reset (RID 02A4)
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_08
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

   Internal processing flow:

   .. code-block:: text

      Case 1: Current state is Idle
         Tester 02A4 -> DiagProvider (already Idle, no cancel needed)
            -> send NissanDiagReprogrammingReq to NSM
            -> NSM: kIdle -> kIdle (no-op, success)
            -> DiagProvider responds 71 01 02 A4 20 00

      Case 2: Current state is non-Idle (e.g. CopyingInProgress, ErrorDetected)
         Tester 02A4 -> DiagProvider
            -> Step 1: send FuncCancelAsRevertReq to FunctionManager
            -> Step 2: FuncIdle acks DiagProvider immediately (DiagUpgradeStartRes)
            -> Step 3: FuncIdle forwards FuncCancelAsRevertReq to UCMMRequester
            -> Step 4: UCMMRequester calls UCMM Revert()
               - If Revert succeeds: set kRevertSucceed
               - If Revert fails (e.g. NotAbleToRevertPackages after cold boot): set kRevertFailed
            -> Step 5: UCMMRequester calls UCMM Finish() to reset UCMM back to idle state
               (without Finish(), UCMM stays busy and subsequent TransferVehiclePackage fails with ServiceBusy)
            -> Step 6: UCMMRequester sends FuncCancelAsRevertRes to FuncIdle
            -> Step 7: DiagProvider receives FM ack, sets force-idle hold flag
               (blocks any async FOTA status updates like kUpdateErrorDetected during 02A4)
            -> Step 8: DiagProvider sends NissanDiagReprogrammingReq to NSM
            -> Step 9: NSM: current state -> kIdle (kDiagnosticReprogrammingRequest)
            -> Step 10: DiagProvider responds 71 01 02 A4 20 00, clears force-idle hold


.. req-sw:: RoutineControl service for switch A/B bank (RID 02A2)
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_09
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
                              d) After sending 31 01 02 A2 XX (Start), send 31 03 02 A2 (RequestResults)
                                 - Expected positive response: 71 03 02 A2 RI BN
                                   where RI and BN mirror the routineInfo and bankNumber bytes
                                   from the most recent 31 01 02 A2 response
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) with routine identifier 0x02A2,
   allowing the tester to switch the active A/B flash bank. On success, the FOTA status shall transition to
   SwitchInProgress (0x05). The routineInfo byte indicates the result and the bankNumber byte reflects the
   active bank actually set.

   Internal processing flow:

   .. code-block:: text

      Tester 02A2 -> DiagRoutine::Start()
         -> DiagProvider::diagRid02A2SwitchAbBankStart()
            -> Step 1: send NissanSwitchRequestReq to NSM (EventNissanStateMgr)
            -> Step 2: NissanStateMachine::SwitchRequest() receives msg
            -> Step 3: handleEvent(kSwitchRequest) -> processEventInternal()
            -> Step 4: Guard check: checkVehicleConditionCached()
               - Returns m_vehicleConditionMet (cached by cyclic monitor thread)
               - If false -> guard fails -> NRC22
               - If true  -> transition kReadyForActivation -> kSwitchInProgress
            -> Step 5: switchInProgressHandler() executes
            -> Step 6: NissanSwitchRequestRes sent back to DiagProvider
            -> Step 7: DiagProvider calls ota_tool to set boot chain
            -> Step 8: DiagProvider responds 71 01 02 A2 20 XX

   Vehicle condition monitoring (background):

   .. code-block:: text

      When NSM enters kVehicleConditionCheckInProgress or kReadyForActivation,
      a cyclic monitor thread is started:

         vehicleConditionMonitorThread() runs every 1s:
            -> checkVehicleCondition() sends DiagGetVehicleStatusReq to FunctionManager
            -> FunctionManager starts VehicleDataRequester query thread
            -> Queries MCU: Vehicle Speed, Vehicle State, SW Version
            -> Returns DiagGetVehicleStatusRes (pass/fail)
            -> Updates m_vehicleConditionMet (cached flag)

         If in kVehicleConditionCheckInProgress and condition met:
            -> handleEvent(kVehicleConditionMet)
            -> transition to kReadyForActivation
            -> readyForActivationHandler() starts new monitor thread

         If in kReadyForActivation and condition degraded:
            -> handleEvent(kVehicleConditionNotMet)
            -> transition back to kVehicleConditionCheckInProgress

   Bug fixes applied:

   .. code-block:: text

      Fix 1 - Guard deadlock (GetVehicleStatus timeout):
         Problem: checkVehicleCondition() was used as the guard for kSwitchRequest.
                  It sends DiagGetVehicleStatusReq and waits for response on the
                  same NSM message handler thread -> deadlock -> 5s timeout.
         Fix:     Added checkVehicleConditionCached() that reads m_vehicleConditionMet
                  (atomic bool updated by the cyclic monitor thread).
                  Guard for kSwitchRequest now uses the cached version.

      Fix 2 - Monitor thread race condition:
         Problem: When monitor thread A transitions kVehicleConditionCheckInProgress
                  -> kReadyForActivation, readyForActivationHandler() starts new
                  thread B. Thread A then exits the while loop and sets
                  m_vehicleMonitorRunning = false, killing thread B.
         Fix:     Added m_monitorGeneration counter. Each thread captures its
                  generation at start. On exit, only clears m_vehicleMonitorRunning
                  if generation still matches (no newer thread was started).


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

      Response code (31 03 – RequestResults):
         | RCPR  | RCTP  | RID_HB | RID_LB | RI    | BN    |
         | 71    | 03    | 02     | A2     | XX    | YY    |

         Byte Description:
            RI (XX) - mirrors the cached routineInfo from the most recent 31 01 02 A2 response.
            BN (YY) - mirrors the cached bankNumber from the most recent 31 01 02 A2 response.
               The SW stores both bytes in DiagProvider::m_rid_02A2_LastIndicates and
               m_rid_02A2_LastBank (defaults: 0x21 / 0x01) and returns them verbatim.

      Implementation note:
         - The result of the most recent 31 01 02 A2 (StartRoutine) — set via
           diagNissanSwitchRequestCallback() — is cached in DiagProvider::m_rid_02A2_LastIndicates
           and DiagProvider::m_rid_02A2_LastBank.
         - 31 03 02 A2 (RequestResults) replays these two cached bytes without re-executing
           the bank-switch logic.


.. req-sw:: RoutineControl service for switch boot chain to opposite bank (RID C002)
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_10
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a) With current active bank = Bank A, send 31 01 C0 02 (no payload)
                                 - SW reads current bank (A), switches to Bank B
                                 - Expected positive response: 71 01 C0 02 20
                              b) With current active bank = Bank B, send 31 01 C0 02 (no payload)
                                 - SW reads current bank (B), switches to Bank A
                                 - Expected positive response: 71 01 C0 02 20
                              c) If the current active bank cannot be determined or the switch fails,
                                 expected response: 71 01 C0 02 21
                              d) After sending 31 01 C0 02 (Start), send 31 03 C0 02 (RequestResults)
                                 - Expected positive response: 71 03 C0 02 XX
                                   where XX mirrors the routineInfo byte from the most recent
                                   31 01 C0 02 response (0x20 if switch succeeded, 0x21 if failed)
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) with routine identifier 0xC002,
   triggering an automatic switch of the active boot chain to the **opposite** bank.
   The request carries no application payload; the SW internally reads the current active bank
   (via DiagGetActiveBootChainReq) and calls ``ota_tool -s <opposite>`` to perform the switch.
   The routineInfo byte in the response indicates whether the switch succeeded; the resulting bank
   is not reflected in the response payload.

   The request and response message format is as below:

   .. code-block:: text

      e.g.:
      Current bank = A -> switch to B:
      Send: 31 01 C0 02
      Recv: 71 01 C0 02 20

      Request code:
         | RC    | RCTP  | RID_HB | RID_LB |
         | 31    | 01    | C0     | 02     |

         Byte Description:
            RC     - RoutineControl Request SID (0x31)
            RCTP   - routineControlType / subFunction (0x01 = StartRoutine)
            RID_HB - routineIdentifier high byte (0xC0)
            RID_LB - routineIdentifier low byte  (0x02)
            (no application payload bytes)

      Response code:
         | RCPR  | RCTP  | RID_HB | RID_LB | RI    |
         | 71    | 01    | C0     | 02     | 20    |

         Byte Description:
            RCPR   - RoutineControl Response SID (0x71)
            RCTP   - routineControlType (0x01)
            RID_HB - routineIdentifier high byte (0xC0)
            RID_LB - routineIdentifier low byte  (0x02)
            RI     - routineInfo (result of the switch request)
               0x20 = Successful (bank switched to opposite)
               0x21 = Failure    (current bank unknown, or ota_tool call failed)
               0x22 = Inprogress

      Response code (31 03 – RequestResults):
         | RCPR  | RCTP  | RID_HB | RID_LB | RI    |
         | 71    | 03    | C0     | 02     | XX    |

         Byte Description:
            RI (XX) - mirrors the cached routineInfo from the most recent 31 01 C0 02 response.
               The SW stores the result in DiagProvider::m_rid_C002_LastResult
               (default 0x21) and returns it verbatim.

      Implementation note:
         - Current bank is read via DiagGetActiveBootChainReq / diagGetActiveBootChainReq().get().
         - out.bootchain returns "A" or "B"; any other value (empty/unknown) results in RI = 0x21.
         - The result of the most recent 31 01 C0 02 execution is cached in
           DiagProvider::m_rid_C002_LastResult and replayed verbatim by 31 03 C0 02.

.. req-sw:: RoutineControl service for self check / digest verify (RID FF06)
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_11
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a) Write a valid 32-byte SHA-256 digest via 2E FD01, then send 31 01 FF 06
                                 - Expected positive response: 71 01 FF 06 20 00 (hash matched)
                              b) Write a wrong 32-byte value via 2E FD01 (does not match actual file), then send 31 01 FF 06
                                 - Expected positive response: 71 01 FF 06 20 01 (hash mismatch)
                              c) When SW_PACKAGE_PATH file is absent or unreadable, send 31 01 FF 06
                                 - Expected positive response: 71 01 FF 06 21 01 (error / cannot compute)
   :da_cfr_index: Low

   The SW shall compute the SHA-256 hash of the software package file using the Poco SHA2Engine library,
   convert the digest to a 64-character uppercase hex string, and compare it with the value stored in
   persistence slot ``DID_FD01`` (written by service 2E FD01).

   The file path used for hashing depends on the secureboot state:

   .. code-block:: text

      secureboot disabled  ->  hash /ota/bsw/update.zip      (SW_PACKAGE_PATH)
      secureboot enabled   ->  hash /ota/bsw/update_dec.zip  (SECURE_DECRYPT_CONTAINER_PATH)

   The computed hash shall be printed via Log_Debug for traceability.

   The two-byte result field in the response encodes both the operation outcome and the comparison result:
   a ``routineInfo`` byte (0x20 = operation succeeded, 0x21 = operation failed / error) and a ``result`` byte
   (0x00 = matched, 0x01 = not matched).

   The request and response message format is as below:

   .. code-block:: text

      e.g.:
      Hash matched:
      Send: 31 01 FF 06
      Recv: 71 01 FF 06 20 00

      Request code:
         | RC    | RCTP  | RID_HB | RID_LB |
         | 31    | 01    | FF     | 06     |

         Byte Description:
            RC     - RoutineControl Request SID (0x31)
            RCTP   - routineControlType / subFunction (0x01 = StartRoutine)
            RID_HB - routineIdentifier high byte (0xFF)
            RID_LB - routineIdentifier low byte  (0x06)

      Response code:
         | RCPR  | RCTP  | RID_HB | RID_LB | RI    | RS    |
         | 71    | 01    | FF     | 06     | 20    | 00    |

         Byte Description:
            RCPR   - RoutineControl Response SID (0x71)
            RCTP   - routineControlType (0x01)
            RID_HB - routineIdentifier high byte (0xFF)
            RID_LB - routineIdentifier low byte  (0x06)
            RI     - routineInfo (operation outcome)
               0x20 = Successful (hash computed and compared without error)
               0x21 = Failure    (file unreadable, hash empty, or stored digest invalid)
            RS     - result (comparison result, valid only when RI = 0x20)
               0x00 = Passed  (computed SHA-256 matches DID_FD01 stored digest)
               0x01 = Failed  (computed SHA-256 does NOT match DID_FD01 stored digest)

      Implementation note:
         - The file path is selected at runtime via ota_is_secureboot():
              secureboot disabled  ->  SW_PACKAGE_PATH            (/ota/bsw/update.zip)
              secureboot enabled   ->  SECURE_DECRYPT_CONTAINER_PATH (/ota/bsw/update_dec.zip)
         - SHA-256 is computed with Poco::SHA2Engine256 via Poco::DigestStream and Poco::FileInputStream.
         - The digest is converted to 64 uppercase hex characters before comparison.
         - The stored digest in slot "DID_FD01" is also a 64-character uppercase hex string written by 2E FD01.
         - If RI = 0x21, RS is always 0x01 (error sentinel).


.. req-sw:: RoutineControl service for package integrity check (RID C000)
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_12
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a) Ensure ``SW_PACKAGE_PATH`` points to an existing valid zip package, then send 31 01 C0 00
                                 - Expected positive response: 71 01 C0 00 20
                              b) If ``SW_PACKAGE_PATH`` is missing, unreadable, or not a valid zip file, send 31 01 C0 00
                                 - Expected positive response: 71 01 C0 00 21
                              c) After sending 31 01 C0 00 (Start), send 31 03 C0 00 (RequestResults)
                                 - Expected positive response: 71 03 C0 00 XX
                                   where XX mirrors the routineInfo byte from the most recent 31 01 C0 00 response
                                   (0x20 if the last Start passed, 0x21 if the last Start failed)
   :da_cfr_index: Low

   The SW shall validate whether the software package file at ``SW_PACKAGE_PATH`` is a real zip file and can be opened.
   The validation includes a full per-entry CRC-32 check by decompressing each entry in-memory (no extraction to disk).
   The validation result shall be returned by the routineInfo byte in the positive response.

   The SW shall cache the result of the most recent ``31 01 C0 00`` (StartRoutine) and return the same result
   when ``31 03 C0 00`` (RequestResults) is received, so that the tester can re-read the outcome without
   re-triggering the full integrity check.

   The SW shall print debug logs for traceability, including the file path and the header-check result.

   **Routine Overview**

   .. code-block:: text

      @startuml FOTA_RID_C000_ZipCheck_Diagram
      !pragma layout smetana
      top to bottom direction
      left to right direction

      title RID C000 – Package ZIP Format Check

      package VRTE #AAFFAA {
          package DoIP #AAFFAA {
          }
      }

      package Exe_OTAClient #AAFFAA {
          class DiagDownloadRid {
              +Start()
          }

          class DiagProvider #Yellow {
              +diag_RID_C000_Start()
              --
              -sizeValid    : bool
              -isValidMagic : bool
              -eocdFound    : bool
              -crcAllOk     : bool
          }

          class OtaPersistence {
              +getFileDownloadedSize() : UInt64
          }

          class SwPackageFile {
              ..SW_PACKAGE_PATH..
              ../ota/bsw/update.zip..
          }

          DoIP            -->  DiagDownloadRid : 31 01 C0 00
          DiagDownloadRid -->  DiagProvider    : diag_RID_C000_Start()
          DiagProvider    -->  OtaPersistence  : getFileDownloadedSize()
          DiagProvider    -->  SwPackageFile   : ifstream binary read
          DiagProvider    -->  DiagDownloadRid : 71 01 C0 00 RI
      }

      note bottom of DiagProvider
        4-stage check (no extraction to disk):

        1. sizeValid     : actualFileSize == getFileDownloadedSize()
        2. isValidMagic  : bytes[0..3] == PK\x03\x04
        3. eocdFound     : PK\x05\x06 found in last 65 557 bytes,
                           EOCD parsed -> cdOffset, totalEntries
        4. crcAllOk      : for each CD entry:
                             verify PK\x01\x02 magic at cdOffset
                             seek to local header (PK\x03\x04)
                             open Poco::Zip::ZipInputStream on the entry:
                               STORED (method=0): verify CRC-32 over raw bytes
                               DEFLATE (method=8): zlib-decompress in-memory,
                                 compute CRC-32 over uncompressed bytes
                             compare computed CRC-32 vs value stored in CD entry

        All 4 pass  ->  RI = 0x20 (Successful)
        Any fail    ->  RI = 0x21 (Failure)
      end note

      @enduml

   .. code-block:: text

      e.g.:
      Send: 31 01 C0 00
      Recv: 71 01 C0 00 20

      Request code:
         | RC    | RCTP  | RID_HB | RID_LB |
         | 31    | 01    | C0     | 00     |

         Byte Description:
            RC     - RoutineControl Request SID (0x31)
            RCTP   - routineControlType / subFunction (0x01 = StartRoutine)
            RID_HB - routineIdentifier high byte (0xC0)
            RID_LB - routineIdentifier low byte  (0x00)

      Response code (31 01 – StartRoutine):
         | RCPR  | RCTP  | RID_HB | RID_LB | RI    |
         | 71    | 01    | C0     | 00     | 20    |

         Byte Description:
            RCPR   - RoutineControl Response SID (0x71)
            RCTP   - routineControlType (0x01)
            RID_HB - routineIdentifier high byte (0xC0)
            RID_LB - routineIdentifier low byte  (0x00)
            RI     - routineInfo (result of zip format check)
               0x20 = Successful (file exists, can be opened, and zip header is valid)
               0x21 = Failure    (file not found, cannot be opened, or invalid zip header)
               0x22 = Inprogress

      Response code (31 03 – RequestResults):
         | RCPR  | RCTP  | RID_HB | RID_LB | RI    |
         | 71    | 03    | C0     | 00     | XX    |

         Byte Description:
            RI (XX) - mirrors the cached routineInfo from the most recent 31 01 C0 00 response.
               The SW stores the result from DiagProvider::diag_RID_C000_Start() in
               m_rid_C000_LastResult (default Failure / 0x21) and returns it verbatim.

      Implementation note:
         - Check 1 – file size: actual file size must equal the size recorded at download time.
         - Check 2 – ZIP magic: bytes 0–3 of the file must be ``PK\x03\x04`` (local file header signature).
         - Check 3 – EOCD + Central Directory + per-entry CRC-32 (no extraction to disk):
            a. Searches backward in the last 65 557 bytes for the EOCD signature ``PK\x05\x06``.
            b. Parses the EOCD to locate the Central Directory offset and total entry count.
            c. Walks every Central Directory entry; verifies ``PK\x01\x02`` magic at each entry.
            d. For each entry, seeks to the Local File Header (``PK\x03\x04``) and opens a
               ``Poco::Zip::ZipInputStream`` on the entry (using ``Poco::Zip::ZipLocalFileHeader``).
               The stream decompresses the entry in-memory via zlib (DEFLATE, method=8) or reads
               raw bytes (STORED, method=0), computing CRC-32 over the **uncompressed** data.
               Draining the stream to EOF triggers Poco's built-in CRC-32 verification.
            e. After draining, ``ZipInputStream::crcValid()`` is checked; any mismatch —
               including corruption of even a single byte of the compressed payload —
               causes the check to fail with a ``Poco::Zip::ZipException``.
         - All four checks must pass for RI = 0x20 (Successful).
         - No files are extracted to disk; decompression is performed in-memory solely for
           CRC-32 verification (Poco ZipInputStream + zlib InflatingInputStream).
         - The result is cached in DiagProvider::m_rid_C000_LastResult and replayed verbatim
           by 31 03 C0 00 (RequestResults).



.. req-sw:: RoutineControl service for software package install (RID C001)
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIA_ROUTINE_CONTROL_13
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_test_platform: BSW_HoL
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a) Trigger a valid software install via 31 01 C0 01, then query 31 03 C0 01
                                 - Expected positive response: 71 03 C0 01 20 PP
                                   where 0x20 mirrors the routineInfo from the most recent 31 01 C0 01 response
                                   and PP is the current install progress percentage
                              b) If the install start fails, send 31 03 C0 01
                                 - Expected positive response: 71 03 C0 01 21 PP
                                   where 0x21 mirrors the failure routineInfo from the most recent 31 01 C0 01
   :da_cfr_index: Low

   The SW shall send a positive response for the subfunction 01 (StartRoutine) with routine identifier 0xC001,
   triggering the software package install. The routineInfo byte in the response indicates whether the install
   request was accepted.

   The SW shall cache the routineInfo result of the most recent ``31 01 C0 01`` (StartRoutine) and return that
   cached result together with the current install progress byte when ``31 03 C0 01`` (RequestResults) is received.

   The request and response message format is as below:

   .. code-block:: text

      e.g.:
      Send: 31 01 C0 01
      Recv: 71 01 C0 01 20

      Request code:
         | RC    | RCTP  | RID_HB | RID_LB |
         | 31    | 01    | C0     | 01     |

         Byte Description:
            RC     - RoutineControl Request SID (0x31)
            RCTP   - routineControlType / subFunction (0x01 = StartRoutine)
            RID_HB - routineIdentifier high byte (0xC0)
            RID_LB - routineIdentifier low byte  (0x01)
            (no application payload bytes)

      Response code (31 01 – StartRoutine):
         | RCPR  | RCTP  | RID_HB | RID_LB | RI    |
         | 71    | 01    | C0     | 01     | 20    |

         Byte Description:
            RCPR   - RoutineControl Response SID (0x71)
            RCTP   - routineControlType (0x01)
            RID_HB - routineIdentifier high byte (0xC0)
            RID_LB - routineIdentifier low byte  (0x01)
            RI     - routineInfo (result of the install request)
               0x20 = Successful
               0x21 = Failure
               0x22 = Inprogress

      Response code (31 03 – RequestResults):
         | RCPR  | RCTP  | RID_HB | RID_LB | RI    | PP    |
         | 71    | 03    | C0     | 01     | XX    | PP    |

         Byte Description:
            RI (XX) - mirrors the cached routineInfo from the most recent 31 01 C0 01 response.
               The SW stores the result in DiagProvider::m_rid_C001_LastResult
               (default 0x21) and returns it verbatim.
            PP      - current install progress percentage (0x00–0x64), read from
               DiagProvider::getInstallProgress().

      Implementation note:
         - The routineInfo result from diag_RID_C001_Start() is cached in
           DiagProvider::m_rid_C001_LastResult (set inside diag_RID_C001_Res() at the
           set_value() call, after the FunctionManager ack is received).
         - 31 03 C0 01 (RequestResults) replays the cached RI byte and appends the current
           install progress byte without re-triggering the install.
         - When secureboot is enabled (hobotboot.secureboot=1), diag_RID_C001_Start() sends
           DiagUpgradeStartReq with SECURE_DECRYPT_CONTAINER_PATH (/ota/bsw/update_dec.zip);
           otherwise SW_PACKAGE_PATH (/ota/bsw/update.zip) is used.
         - When secureboot is enabled, diag_RID_C001_Start() performs a security verification
           step (diagSecurityVerify()) before forwarding the request to FunctionManager.
           If verification fails, m_rid_C001_LastResult is set to Failure (0x21) and the
           routine returns a failure response immediately without sending DiagUpgradeStartReq.
