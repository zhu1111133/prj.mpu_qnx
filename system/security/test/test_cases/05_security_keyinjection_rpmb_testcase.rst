.. _05_Security_Keyinjection_RPMB_test:

`System Security - RPMB Key Injection Test Cases`
=================================================

This module contains the review test cases pertaining to SW::SYSTEM::SECURITY RPMB Key Injection
requirements.

Review

.. test-case:: RPMB Data Encryption via AES CBC-256 - Review
   :id: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_REVIEW_01
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_REVIEW_01
   :da_status: approved
   :tags: SYSTEM_SECURITY_RPMB_KEY_INJECT
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :verifies: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_03
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``security_app_rpmb_keyinjection.cpp`` for the version under review.
                  2. Ensure the ``hb_st_key_manager.h`` API documentation is available for reference.
                  3. Confirm access to the ``KeyInjectHandle::InjectKeyIntoRPMB`` function implementation.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``InjectKeyIntoRPMB`` in ``security_app_rpmb_keyinjection.cpp`` to confirm that
                 symmetric keys are encrypted using AES CBC-256 mode via the device-KEK before being
                 written to RPMB secure storage.
   :owner: BWW2KOR

   **Test Steps**:

     1. Open ``security_app_rpmb_keyinjection.cpp`` and locate the ``InjectKeyIntoRPMB`` function.
     2. Confirm that for symmetric keys the ``hb_key_meta_data`` structure has
      ``key_st_type = 0b1`` (device-KEK-encrypted key) prior to the storage call.
     3. Verify that the implementation has no MISRA C/C++ violations and no static analysis defects reported by Coverity/QAC.


.. test-case:: RPMB Data Integrity via HMAC-SHA256 - Review
   :id: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_REVIEW_02
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_REVIEW_02
   :da_status: approved
   :tags: SYSTEM_SECURITY_RPMB_KEY_INJECT
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :verifies: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_04
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``security_app_rpmb_keyinjection.cpp`` and the
                     ``hb_st_key_manager`` library documentation for the version under review.
                  2. Confirm access to the RPMB driver / TEE TA documentation describing the
                     HMAC-SHA256 replay protection mechanism used by the RPMB partition.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the ``InjectKeyIntoRPMB`` implementation and the underlying ``hb_st_key_manager``
                 API documentation to confirm that HMAC-SHA256 is used by the secure storage Trusted
                 Application to ensure authenticity and integrity of data written to and read from RPMB.
   :owner: BWW2KOR

   **Test Steps**:

     1. Open the ``hb_st_key_manager`` API documentation and OPTEE RPMB documentation and verify that the ``hb_st_key_store`` function
        internally computes an HMAC-SHA256 over the key data and metadata before committing the record to the RPMB partition.


.. test-case:: RPMB Secure Storage Path Convention - Review
   :id: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_REVIEW_03
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_REVIEW_03
   :da_status: approved
   :tags: SYSTEM_SECURITY_RPMB_KEY_INJECT
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :verifies: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_05
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``security_app_rpmb_keyinjection.hpp`` and
                     ``security_app_rpmb_keyinjection.cpp`` for the version under review.
                  2. Confirm the supported Key ID values: 1 (RPMB_AES256), 2 (RPMB_ECDSA256_PUB),
                     3 (RPMB_RSA2048_PUB).
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``security_app_rpmb_keyinjection.hpp`` and ``security_app_rpmb_keyinjection.cpp``
                 to confirm that each injected key is stored under the path
                 ``/storage/secure/RB_SEC_STORAGE_`` concatenated with the numeric Key ID value.
   :owner: BWW2KOR

   **Test Steps**:

     1. Open ``security_app_rpmb_keyinjection.hpp`` and verify that the macro ``STORAGE_PREFIX`` is
        defined as ``"/storage/secure/RB_SEC_STORAGE_"``.
     2. Open ``security_app_rpmb_keyinjection.cpp`` and locate the ``InjectKeyIntoRPMB`` function.
     3. Verify that the key file path is constructed as
        ``std::string key_file_name = STORAGE_PREFIX + std::to_string(keyid)`` using the Key ID
        extracted from the payload..
     4. Verify that ``key_file_name`` is passed unchanged as the first argument to ``hb_st_key_store``
        and to the read-back ``hb_st_key_import`` call, confirming no additional path transformation
        is applied before the storage operation.

.. test-case:: Key Payload Structure - Review
   :id: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_REVIEW_04
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_REVIEW_04
   :da_status: approved
   :tags: SYSTEM_SECURITY_RPMB_KEY_INJECT
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :verifies: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_09
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``main.cpp`` and ``security_app_rpmb_keyinjection.cpp``
                     for the version under review.
                  2. Have the IPC Frame Format (Request, MCU → MPU) specification available for
                     reference: Byte[0] = Message ID, Byte[1] = Subfunction, Byte[2-3] = Key Data
                     Length, Byte[4…N] = Payload (Key ID (1 byte) + Key Length (2 bytes) + Key Data
                     (N bytes)).
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``main.cpp`` (``KeyinjectIPCCmd`` function) and ``security_app_rpmb_keyinjection.cpp``
                 (``InitKeyInjection`` function) to confirm that the IPC RX payload at Byte[4…N]
                 is parsed as: Key ID (1 byte, ``payload_ptr[0]``), Key Length (2 bytes,
                 ``payload_ptr[1..2]`` big-endian), and Key Data (N bytes starting at
                 ``payload_ptr[3]``), and that the declared Key Length is used as the data size
                 for the injection call.
   :owner: BWW2KOR

   **Test Steps**:

     1. Open ``main.cpp`` and locate the ``KeyinjectIPCCmd`` function.
     2. Verify that the IPC RX frame is parsed as follows:

        - ``g_ipc_rx_frame[0]`` → ``messageID`` (must equal ``0x01`` for a valid request).
        - ``g_ipc_rx_frame[1]`` → ``subfunc`` (``0x01`` = inject key, ``0x03`` = query status).
        - ``g_ipc_rx_frame[2..3]`` → ``payload_len`` (Key Data Length).
        - ``g_ipc_rx_frame[4]``   → Key ID (1 byte, ``payload_ptr[0]``).
        - ``g_ipc_rx_frame[5..6]`` → Key Length (2 bytes, ``payload_ptr[1..2]``).
        - ``g_ipc_rx_frame[7…N]`` → Key Data (``payload_len`` bytes, starting at ``payload_ptr[3]``).

.. test-case:: RPMB key injection interface - Review
   :id: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_REVIEW_04
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_REVIEW_04
   :da_status: approved
   :tags: SYSTEM_SECURITY_RPMB_KEY_INJECT
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :verifies: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_01
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``security_app_rpmb_keyinjection.cpp`` for the version under review.
                  2. Ensure the ``hb_st_key_manager.h`` API documentation is available for reference.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``hb_st_key_store`` interface delivered by Horizon 
                 to confirm that the keys are written to RPMB secure storage using OPTEE module.
   :owner: BWW2KOR

   **Test Steps**:

     1. Open ``hb_st_key_manager.h`` and locate the declaration of ``hb_st_key_store``.
     2. Verify that the function accepts a storage path (``const char *``), a
        ``hb_key_meta_data`` structure, and a pointer to the raw key data with its length,
        confirming the interface is sufficient to write a keyed record to secure storage.
     3. Cross-reference the ``hb_st_key_manager`` library documentation or source to confirm
        that ``hb_st_key_store`` internally delegates to the OPTEE secure storage Trusted
        Application (TA) backed by the RPMB partition.



Debugger_HoL
~~~~~~~~~~~~

.. test-case:: Key Injection Request Routing via IPC - Debugger_HoL
   :id: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_DEBUGGER_HOL_01
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_DEBUGGER_HOL_01
   :da_status: approved
   :tags: SYSTEM_SECURITY_RPMB_KEY_INJECT
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :verifies: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_06
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Debugger_HoL
   :da_test_platform: Debugger_HoL
   :test_env: Debugger_HoL
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. The board is powered on and both MCU and MPU are running.
                  1. Debugger is attached to the MPU and trace/printf output is visible.
                  2. SEC_LVL_31 (RB Secure Access) is unlocked on the MCU side.
                  3. The Key Injection application is running on the MPU.
                  4. A valid AES256 key payload is prepared:
                     Key ID = 0x01, Key Length = 0x0020 (32 bytes), Key Data = 32 bytes of test data.
   :expected_result: PASS
   :test_input: UDS diagnostic request: 31 01 F1EC <KeyPayload>
   :instruction: Send the UDS key injection command via the diagnostic tester and verify through MPU
                 debugger trace output that the IPC RX channel used is Instance 3, Channel 0
                 (``cpu2mcu_ins3ch0``).
   :owner: BWW2KOR

   **Test Steps**:

     1. Connect the diagnostic tester to the CAN bus and the debugger to the MPU.
     2. Unlock SEC_LVL_31 via the appropriate UDS seed/key exchange.
     3. Send UDS request: ``31 01 F1EC 01 00 20 <32-bytes-of-key-data>``.
     4. Observe the MPU logs using slog2info and confirm the following log is printed by
        ``initialize_ipc_sec()``:
        ``[INFO] IPC channels initialized successfully.``
     5. Verify that ``hb_ipcfhal_getchan_byjson`` was called with channel name
        ``"cpu2mcu_ins3ch0"`` (Instance 3, Channel 0) for the RX path.
     6. Confirm that a positive UDS response ``71 01 F1EC 32 00`` is received by the tester,
        indicating the key injection command reached the MPU over the correct IPC channel.


.. test-case:: Key Injection Response Routing via IPC - Debugger_HoL
   :id: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_DEBUGGER_HOL_02
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_DEBUGGER_HOL_02
   :da_status: approved
   :tags: SYSTEM_SECURITY_RPMB_KEY_INJECT
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :verifies: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_07
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Debugger_HoL
   :da_test_platform: Debugger_HoL
   :test_env: Debugger_HoL
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. The board is powered on and both MCU and MPU are running.
                  2. Debugger is attached to the MPU and trace/printf output is visible.
                  3. SEC_LVL_31 (RB Secure Access) is unlocked on the MCU side.
                  4. The Key Injection application is running on the MPU.
                  5. A valid AES256 key payload is prepared:
                     Key ID = 0x01, Key Length = 0x0020 (32 bytes), Key Data = 32 bytes of test data.
   :expected_result: PASS
   :test_input: UDS diagnostic requests: 31 01 F1EC <KeyPayload> followed by 31 03 F1EC
   :instruction: Send the UDS key injection command and the status query via the diagnostic tester,
                 and verify through MPU debugger trace output that the IPC TX response is sent over
                 Instance 3, Channel 1 (``cpu2mcu_ins3ch1``).
   :owner: BWW2KOR

   **Test Steps**:

     1. Connect the diagnostic tester to the CAN bus and the debugger to the MPU.
     2. Unlock SEC_LVL_31 via the appropriate UDS seed/key exchange.
     3. Send UDS routine start request: ``31 01 F1EC 01 00 20 <32-bytes-of-key-data>``.
     4. Observe the MPU logs using slog2info and confirm the following log is printed and verify that ``hb_ipcfhal_getchan_byjson`` was
        called with channel name ``"cpu2mcu_ins3ch1"`` (Instance 3, Channel 1) for the TX path
        inside ``initialize_ipc_sec()``.
     5. Confirm that ``ipc_send_keyinject`` calls ``hb_ipcfhal_send`` on the ``ipcf_generic_ch_tx``
        handle (bound to Instance 3, Channel 1) to deliver the response frame to the MCU.
     6. Verify that the MCU forwards the response and the diagnostic tester receives
        ``71 01 F1EC 32 00`` (subfunction 01, result 0x00 = E_RESP_OK).
     7. Send UDS routine results request: ``31 03 F1EC``.
     8. Verify that the tester receives ``71 03 F1EC 30 00``, confirming the status response
        was also transmitted from MPU to MCU over Instance 3, Channel 1.


.. test-case:: Key Injection Execution After Successful Init - Debugger_HoL
   :id: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_DEBUGGER_HOL_03
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_DEBUGGER_HOL_03
   :da_status: approved
   :tags: SYSTEM_SECURITY_RPMB_KEY_INJECT
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :verifies: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_14
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Debugger_HoL
   :da_test_platform: Debugger_HoL
   :test_env: Debugger_HoL
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. The board is powered on and both MCU and MPU are running.
                  2. Debugger is attached to the MPU with ability to set breakpoints and modify
                     register/variable values at runtime.
                  3. SEC_LVL_31 (RB Secure Access) is unlocked.
                  4. The Key Injection application is running on the MPU.
                  5. A valid AES256 key payload is prepared:
                     Key ID = 0x01, Key Length = 0x0020 (32 bytes), Key Data = 32 bytes of test data.
   :expected_result: PASS
   :test_input: UDS diagnostic request: 31 01 F1EC <KeyPayload>
   :instruction: Verify that ``InjectKeyIntoRPMB`` is called only when ``InitKeyInjection`` returns
                 ``E_RESP_OK`` (0x00), and is skipped when ``InitKeyInjection`` returns a non-zero
                 error code.
   :owner: BWW2KOR

   **Test Steps**:

     **Scenario A — Successful Init (InjectKeyIntoRPMB is called):**

     1. Send UDS request: ``31 01 F1EC 01 00 20 <32-bytes-of-key-data>``.
     2. Set a debugger breakpoint at the entry of ``InjectKeyIntoRPMB`` in
        ``security_app_rpmb_keyinjection.cpp``.
     3. Confirm from logs (using slog2info) that ``InjectKeyIntoRPMB`` was invoked after
        ``InitKeyInjection`` returned ``E_RESP_OK`` (0x00).
     4. Verify the diagnostic tester receives the IPC subfunction 01 response ``71 01 F1EC 32 00``
        followed by ``71 03 F1EC 30 00`` after status query.

     **Scenario B — Failed Init (InjectKeyIntoRPMB is NOT called):**

     5. Force the return value of ``hb_st_key_init`` in source code
        ``security_app_rpmb_keyinjection.cpp``
     6. Send UDS request: ``31 01 F1EC 01 00 20 <32-bytes-of-key-data>``.
     7. Observe the MPU prints: ``"Entering InjectKeyIntoRPMB"`` is **not** printed.
     8. Verify the diagnostic tester receives the error response ``71 01 F1EC 31 03``.


.. test-case:: Key Injection IPC Response Message Format - Debugger_HoL
   :id: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_DEBUGGER_HOL_04
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_RPMB_KEY_INJECT_DEBUGGER_HOL_04
   :da_status: approved
   :tags: SYSTEM_SECURITY_RPMB_KEY_INJECT
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :verifies: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECTION_17
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Debugger_HoL
   :da_test_platform: Debugger_HoL
   :test_env: Debugger_HoL
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. The board is powered on and both MCU and MPU are running.
                  2. Debugger is attached to the MPU with ability to inspect memory/variables.
                  3. SEC_LVL_31 (RB Secure Access) is unlocked.
                  4. The Key Injection application is running on the MPU.
                  5. A valid AES256 key payload is prepared:
                     Key ID = 0x01, Key Length = 0x0020 (32 bytes), Key Data = 32 bytes of test data.
   :expected_result: PASS
   :test_input: UDS diagnostic requests: 31 01 F1EC <KeyPayload> and 31 03 F1EC
   :instruction: Monitor the IPC TX data sent from MPU to MCU via a debugger breakpoint on
                 ``ipc_send_keyinject`` and verify that the ``g_sec_rpmb_Msg`` structure contains
                 the correct ``messageID``, ``subfunc``, and ``data`` (response code) fields for
                 both subfunction 0x01 and subfunction 0x03 responses.
   :owner: BWW2KOR

   **Test Steps**:

     **Scenario A — Subfunction 0x01 response (key injection):**

     1. Send UDS request: ``31 01 F1EC 01 00 20 <32-bytes-of-key-data>``.
     2. Add prints.
     3. When the code is executed, inspect the ``g_sec_rpmb_Msg`` structure:

        - ``g_sec_rpmb_Msg.messageID`` = ``0x02`` (response from MPU to MCU).
        - ``g_sec_rpmb_Msg.subfunc``   = ``0x01`` (echoes the request subfunction).
        - ``g_sec_rpmb_Msg.data``      = ``0x00`` (``E_RESP_OK``, successful initialization).
     4. Verify the diagnostic tester receives positive UDS response ``71 01 F1EC 32 00``.

     **Scenario B — Subfunction 0x03 response (status query):**

     5. After the injection from Scenario A completes, send UDS status query: ``31 03 F1EC``.
     6. Add prints.
     7. When the code is executed, inspect ``g_sec_rpmb_Msg``:

        - ``g_sec_rpmb_Msg.messageID`` = ``0x02`` (response from MPU to MCU).
        - ``g_sec_rpmb_Msg.subfunc``   = ``0x03`` (echoes the request subfunction).
        - ``g_sec_rpmb_Msg.data``      = result code of the last ``InjectKeyIntoRPMB`` - value stored in g_respRPMB

     8. Verify the diagnostic tester receives ``71 03 F1EC 30 <result_code>`` where
        ``<result_code>`` matches ``g_sec_rpmb_Msg.data`` observed in step 7.
