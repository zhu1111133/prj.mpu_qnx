RoutineControl (0x31) Service The routine control service 0x31 is used by the tester to start, stop, and request results for routines in ECU memory.
The following chapter describes all requirements for CPJ_CHERY Diagnostic routine Control.
Here request is send via doip to mpu and routed to mcu and then mcu performs the routine control.
And response is send back to mpu and then to doip tester.

        .. table:: List of RIDs

            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | RIDs        | Subfunction           | Requirement ID                                | Description                                  |
            +=============+=======================+===============================================+==============================================+
            | 0203        | StartRoutine          | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_01      | checkProgrammingPreconditions                |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | 4081        | StartRoutine          | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_02      | SVC EOL StartRoutine                         |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | 4081        | StopRoutine           | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_03      | SVC EOL StopRoutine                          |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | 4081        | RequestRoutineResults | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_04      | SVC EOL RequestRoutineResults                |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | 4084        | StartRoutine          | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_05      | SVC IOCAL StartRoutine                       |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | 4084        | StopRoutine           | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_06      | SVC IOCAL StopRoutine                        |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | 4084        | RequestRoutineResults | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_07      | SVC IOCAL RequestRoutineResults              |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | 4082        | StartRoutine          | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_08      | SVC aftersales EOL StartRoutine              |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | 4082        | StopRoutine           | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_09      | SVC aftersales EOL StopRoutine               |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | 4082        | RequestRoutineResults | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_10      | SVC aftersales EOL RequestRoutineResults     |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | 800B        | StartRoutine          | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_11      | Front camera EOL StartRoutine                |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | 800B        | StopRoutine           | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_12      | Front camera EOL StopRoutine                 |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | 800B        | RequestRoutineResults | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_13      | Front camera EOL RequestRoutineResults       |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | 800C        | StartRoutine          | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_14      | Front camera IOCAL StartRoutine              |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | 800C        | StopRoutine           | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_15      | Front camera IOCAL StopRoutine               |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+
            | 800C        | RequestRoutineResults | REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_16      | Front camera IOCAL RequestRoutineResults     |
            +-------------+-----------------------+-----------------------------------------------+----------------------------------------------+


.. req-sw:: CPJ_CHERY RoutineControl service for RID 0203 - StartRoutine
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_01
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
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

    The value is handled by MCU side.


.. req-sw:: CPJ_CHERY RoutineControl service for RID 4081 - SVC EOL StartRoutine
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_02
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Security level 1 unlock
                              d)Send 31 01 40 81 + 3 Bytes routineControlOptionRecord
                              e)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully stopped.
    Request code : 31 01 40 81 + 3 Bytes routineControlOptionRecord
    Response code : 71 01 40 81 + 4 Bytes routineStatusRecord

    The value is handled by MCU side.


.. req-sw:: CPJ_CHERY RoutineControl service for RID 4081 - SVC EOL StopRoutine
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_03
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Security level 1 unlock
                              d)Send 31 02 40 81
                              e)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 02 (StopRoutine) when a valid routine identifier is provided and the routine is successfully performed.
    Request code : 31 02 40 81
    Response code : 71 02 40 81 + 1 Byte routineStatusRecord

    The value is handled by MCU side.


.. req-sw:: CPJ_CHERY RoutineControl service for RID 4081 - SVC EOL RequestRoutineResults
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_04
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Security level 1 unlock
                              d)Send 31 02 40 81
                              e)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 03 (RequestRoutineResults) when a valid routine identifier is provided and the routine is successfully performed.
    Request code : 31 03 40 81
    Response code : 71 03 40 81 + 5 Bytes routineStatusRecord

    The value is handled by MCU side.


.. req-sw:: CPJ_CHERY RoutineControl service for RID 4084 - SVC IOCAL StartRoutine
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_05
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Security level 1 unlock
                              d)Send 31 02 40 84 + 2 Bytes routineControlOptionRecord
                              e)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully performed.
    Request code : 31 01 40 84 + 2 Bytes routineControlOptionRecord
    Response code : 71 01 40 84 + 3 Bytes routineStatusRecord

    The value is handled by MCU side.


.. req-sw:: CPJ_CHERY RoutineControl service for RID 4084 - SVC IOCAL StopRoutine
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_06
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Security level 1 unlock
                              d)Send 31 02 40 84
                              e)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 02 (StopRoutine) when a valid routine identifier is provided and the routine is successfully performed.
    Request code : 31 02 40 84
    Response code : 71 02 40 84 + 1 Byte routineStatusRecord

    The value is handled by MCU side.


.. req-sw:: CPJ_CHERY RoutineControl service for RID 4084 - SVC IOCAL RequestRoutineResults
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_07
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Security level 1 unlock
                              d)Send 31 03 40 84
                              e)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 03 (RequestRoutineResults) when a valid routine identifier is provided and the routine is successfully performed.
    Request code : 31 03 40 84
    Response code : 71 03 40 84 + 5 Bytes routineStatusRecord

    The value is handled by MCU side.


.. req-sw:: CPJ_CHERY RoutineControl service for RID 4082 - SVC aftersales EOL StartRoutine
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_08
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Security level 1 unlock
                              d)Send 31 01 40 82 + 2 Bytes routineControlOptionRecord
                              e)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully performed.
    Request code : 31 01 40 82 + 2 Bytes routineControlOptionRecord
    Response code : 71 01 40 82 + 3 Bytes routineStatusRecord

    The value is handled by MCU side.


.. req-sw:: CPJ_CHERY RoutineControl service for RID 4082 - SVC aftersales EOL StopRoutine
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_09
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Security level 1 unlock
                              d)Send 31 02 40 82
                              e)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 02 (StopRoutine) when a valid routine identifier is provided and the routine is successfully performed.
    Request code : 31 02 40 82
    Response code : 71 02 40 82 + 1 Byte routineStatusRecord

    The value is handled by MCU side.


.. req-sw:: CPJ_CHERY RoutineControl service for RID 4082 - SVC aftersales EOL RequestRoutineResults
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_10
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Security level 1 unlock
                              d)Send 31 03 40 82
                              e)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 03 (RequestRoutineResults) when a valid routine identifier is provided and the routine is successfully performed.
    Request code : 31 03 40 82
    Response code : 71 03 40 82 + 9 Bytes routineStatusRecord

    The value is handled by MCU side.


.. req-sw:: CPJ_CHERY RoutineControl service for RID 800B - Front camera EOL StartRoutine
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_11
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Security level 1 unlock
                              d)Send 31 01 80 0B + 12 Bytes routineControlOptionRecord
                              e)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully performed.
    Request code : 31 01 80 0B + 12 Bytes routineControlOptionRecord
    Response code : 71 01 80 0B + 1 Bytes routineStatusRecord

    The value is handled by MCU side.


.. req-sw:: CPJ_CHERY RoutineControl service for RID 800B - Front camera EOL StopRoutine
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_12
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Security level 1 unlock
                              d)Send 31 02 80 0B
                              e)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 02 (StopRoutine) when a valid routine identifier is provided and the routine is successfully performed.
    Request code : 31 02 80 0B
    Response code : 71 02 80 0B + 1 Byte routineStatusRecord

    The value is handled by MCU side.


.. req-sw:: CPJ_CHERY RoutineControl service for RID 800B - Front camera EOL RequestRoutineResults
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_13
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Security level 1 unlock
                              d)Send 31 03 80 0B
                              e)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 03 (RequestRoutineResults) when a valid routine identifier is provided and the routine is successfully performed.
    Request code : 31 03 80 0B
    Response code : 71 03 80 0B + 3 Bytes routineStatusRecord

    The value is handled by MCU side.


.. req-sw:: CPJ_CHERY RoutineControl service for RID 800C - Front camera IOCAL StartRoutine
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_14
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Security level 1 unlock
                              d)Send 31 01 80 0C
                              e)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 01 (StartRoutine) when a valid routine identifier is provided and the routine is successfully performed.
    Request code : 31 01 80 0C
    Response code : 71 01 80 0C + 1 Bytes routineStatusRecord

    The value is handled by MCU side.


.. req-sw:: CPJ_CHERY RoutineControl service for RID 800C - Front camera IOCAL StopRoutine
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_15
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Security level 1 unlock
                              d)Send 31 02 80 0C
                              e)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 02 (StopRoutine) when a valid routine identifier is provided and the routine is successfully performed.
    Request code : 31 02 80 0C
    Response code : 71 02 80 0C + 1 Bytes routineStatusRecord

    The value is handled by MCU side.


.. req-sw:: CPJ_CHERY RoutineControl service for RID 800C - Front camera IOCAL RequestRoutineResults
   :id: REQ_SW_CPJ_CHERY_DIAG_ROUTINE_CONTROL_16
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Routine Control
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 to enter into extended session
                              c)Security level 1 unlock
                              d)Send 31 03 80 0C
                              e)positive response is expected
   :da_cfr_index: Low

    The SW shall send a positive response for the subfunction 03 (RequestRoutineResults) when a valid routine identifier is provided and the routine is successfully performed.
    Request code : 31 03 80 0C
    Response code : 71 03 80 0C + 7 Bytes routineStatusRecord

    The value is handled by MCU side.
