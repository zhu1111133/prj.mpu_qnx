RoutineControl (0x31) Service The routine control service 0x31 is used by the tester to start, stop, and request results for routines in ECU memory.
The following chapter describes all requirements for CPJ_CHERY Diagnostic routine Control.
Here request is send via doip to mpu and routed to mcu and then mcu performs the routine control.
And response is send back to mpu and then to doip tester.

.. req-sw:: CPJ_CHERY RoutineControl service for RID 0203 - StartRoutine
   :id: REQ_SW_CPJ_CHERY_OV_DIA_ROUTINE_CONTROL_01
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with CHEN Qingyang
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Send 31 01 02 03
                              d)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.
    Request code : 31 01 02 03
    Response code : 71 01 02 03 + 1 byte routine result

    The routine result byte shall be:
    0x00: the check is successful
    0x01: other failure causes
    0x02: the voltage is abnormal
    0x03: the vehicle speed is abnormal
    0x04: an engine (or motor) running excep-tion occurs
    0x05: the gear is not in the P state
    0x06: Ota process is running
    0x07~0xFF: reserved

    The current response will be 0x00.
