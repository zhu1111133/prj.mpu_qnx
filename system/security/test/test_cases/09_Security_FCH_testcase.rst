.. _09_Security_FCH_testcase:

`System Security - Front Camera Head (FCH) Authentication Test Cases`
======================================================================

This module contains the review test cases pertaining to SW::SYSTEM::SECURITY FCH Authentication
requirements.

Review
~~~~~~

.. test-case:: FCH EEPROM Data Integrity and Consistency Verification and Key Storage - Review
   :id: TEST_CASE_SYSTEM_SECURITY_FCH_REVIEW_01
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_FCH_REVIEW_01
   :da_status: Approved
   :tags: SYSTEM_SECURITY_FCH
   :verifies: REQ_SW_SYSTEM_SECURITY_FCH_13
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``security_app_fch_authentication.cpp`` and
                     ``security_app_fch_authentication.hpp`` for the version under review.
                  1. Ensure the platform keyimage layout documentation is available, confirming
                     the EEPROM ECDSA public key slot.
                  2. Confirm access to the KMS configuration for the EEPROM ECDSA private key.
                  3. Identify the RAM data structure holding the UID and sensor certificate
                     obtained during the sensor authentication step.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``security_app_fch_authentication.cpp`` to confirm that the EEPROM RO
                 section ECDSA-256 signature is verified using a keyimage-fetched public key, and
                 that the post-verification consistency check compares the UID and sensor
                 certificate read from EEPROM against RAM-held values from the sensor
                 authentication step (not from any persistent storage).
   :owner: NJN6KOR

   **Test Steps**:

     1. Open ``security_app_fch_authentication.cpp`` and locate the EEPROM verification
        function (e.g., ``fch_verify_eeprom_data``).
     2. Verify that the EEPROM RO section is read in full over I²C and the ECDSA-256 signature
        verification is performed using the public key fetched at runtime from keyimage
        (e.g., via ``fch_load_eeprom_pub_key_from_keyimage()``) and is **not** hardcoded.
     3. Confirm that the KMS configuration contains the EEPROM ECDSA private key entry.
     4. Verify that after signature verification passes, the UID and sensor certificate (public
        key / serial number) are read from the EEPROM.
     5. Confirm the fetched UID and sensor certificate are compared against values held in the
        RAM context from the sensor authentication step of the same power cycle.
     6. Confirm that EEPROM verification is invoked on every power cycle by reviewing the
        call site of the verification function.
     7. Confirm no MISRA C/C++ violations and no static analysis defects (Coverity/QAC)
        are present in the EEPROM verification code path.

BSW_HoL
~~~~~~~

.. test-case:: FCH EEPROM Data Integrity and Consistency Pass - BSW_HoL
   :id: TEST_CASE_SYSTEM_SECURITY_FCH_BSW_HOL_01
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_FCH_BSW_HOL_01
   :da_status: Approved
   :tags: SYSTEM_SECURITY_FCH
   :da_feature_name: PDS_MPC4_FCH_Authentication_FNID_TBD
   :verifies: REQ_SW_SYSTEM_SECURITY_FCH_13
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: BSW_HoL
   :da_test_platform: BSW_HoL
   :test_env: BSW_HoL
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. The board is powered off. A valid FCH sensor and its corresponding (correctly
                     paired) EEPROM are connected.
                  2. Security manager trace output (slog2info or equivalent) is available.
                  3. The platform keyimage containing the EEPROM ECDSA public key is flashed.
   :expected_result: PASS
   :test_input: Valid FCH sensor + paired EEPROM
   :instruction: Power cycle the ECU with a valid FCH sensor and its corresponding EEPROM.
                 Allow sensor authentication to complete, then trigger EEPROM data verification.
                 Verify in security manager logs that both the integrity check (ECDSA signature)
                 and the consistency check (UID and sensor certificate match) pass and the system
                 proceeds with normal operation.
   :owner: NJN6KOR

   **Test Steps**:

     1. Power cycle the ECU with the valid FCH sensor and its corresponding EEPROM connected.
     2. Allow the sensor authentication sequence to complete. Confirm in security manager logs
        that sensor certificate verification succeeds and the UID and sensor certificate are
        stored in RAM.
     3. Observe the EEPROM verification log output and confirm:

        a. ECDSA-256 signature verification of the EEPROM RO section succeeds.
        b. The UID read from EEPROM matches the UID received during sensor authentication.
        c. The sensor certificate (public key / serial number) read from EEPROM matches the
           sensor certificate received during sensor authentication.

     4. Confirm the security manager logs successful integrity and consistency verification.
     5. Confirm the system proceeds with normal operation (no Stage 1 reaction is triggered).


.. test-case:: FCH EEPROM–Sensor Mismatch Consistency Failure - BSW_HoL
   :id: TEST_CASE_SYSTEM_SECURITY_FCH_BSW_HOL_02
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_FCH_BSW_HOL_02
   :da_status: Approved
   :tags: SYSTEM_SECURITY_FCH
   :da_feature_name: PDS_MPC4_FCH_Authentication_FNID_TBD
   :verifies: REQ_SW_SYSTEM_SECURITY_FCH_14
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: BSW_HoL
   :da_test_platform: BSW_HoL
   :test_env: BSW_HoL
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. A valid FCH sensor is connected and will be used for sensor authentication.
                  2. An EEPROM from a **different** FCH sensor is connected in place of the
                     paired EEPROM.
                  3. Security manager trace output (slog2info or equivalent) is available.
                  4. The platform keyimage containing the EEPROM ECDSA public key is flashed.
   :expected_result: PASS
   :test_input: Valid FCH sensor + EEPROM from a different sensor
   :instruction: Power cycle the ECU with a valid FCH sensor and a mismatched EEPROM. Allow
                 sensor authentication to complete, then trigger EEPROM data verification.
                 Verify that ECDSA signature verification succeeds but the consistency check
                 fails due to UID or sensor certificate mismatch, and that the Stage 1 system
                 reaction is triggered.
   :owner: NJN6KOR

   **Test Steps**:

     1. Power cycle the ECU with the valid FCH sensor and the mismatched EEPROM connected.
     2. Allow the sensor authentication sequence to complete. Confirm the sensor certificate
        verification succeeds and the UID and sensor certificate are stored in RAM.
     3. Observe the EEPROM verification log output and confirm:

        a. ECDSA-256 signature verification of the EEPROM RO section succeeds (the EEPROM
           itself is not tampered — it belongs to a different legitimate sensor).
        b. The UID or sensor certificate read from the EEPROM does **not** match the values
           held in RAM from the sensor authentication step.

     4. Confirm the security manager logs ``SA_FCH_ERR_EEPROM_MISMATCH`` (or equivalent
        consistency failure error code).
     5. Confirm the Stage 1 system reaction is triggered and further processing is aborted.


.. test-case:: FCH EEPROM Verification Executed on Every Power Cycle - BSW_HoL
   :id: TEST_CASE_SYSTEM_SECURITY_FCH_BSW_HOL_03
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_FCH_BSW_HOL_03
   :da_status: Approved
   :tags: SYSTEM_SECURITY_FCH
   :da_feature_name: PDS_MPC4_FCH_Authentication_FNID_TBD
   :verifies: REQ_SW_SYSTEM_SECURITY_FCH_15
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: BSW_HoL
   :da_test_platform: BSW_HoL
   :test_env: BSW_HoL
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. A valid FCH sensor and its corresponding (correctly paired) EEPROM are
                     connected.
                  2. Security manager trace output (slog2info or equivalent) is available.
                  3. The platform keyimage containing the EEPROM ECDSA public key is flashed.
   :expected_result: PASS
   :test_input: Valid FCH sensor + paired EEPROM, multiple power cycles
   :instruction: Power cycle the ECU at least three times with the same valid sensor and paired
                 EEPROM. Verify that EEPROM data integrity and consistency verification is
                 executed and logged on every power cycle without exception.
   :owner: NJN6KOR

   **Test Steps**:

     1. Power cycle the ECU (cycle 1). Confirm in security manager logs that EEPROM
        integrity and consistency verification is executed and passes.
     2. Power cycle the ECU again (cycle 2). Confirm EEPROM verification is executed and
        passes again.
     3. Power cycle the ECU a third time (cycle 3). Confirm EEPROM verification is executed
        and passes again.
     4. Verify that the verification log entry (including ECDSA result and consistency result)
        appears on each of the three power cycles with no cycle skipping verification.
     5. Confirm results are consistently logged across all cycles.
