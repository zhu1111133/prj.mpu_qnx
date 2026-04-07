.. _08_keyimage_testcase:

`System Security - Key Image Test Cases`
=========================================

This module contains the review test cases pertaining to SW::SYSTEM::SECURITY Key Image
requirements.

Review

.. test-case:: Supported key types and lengths in Key Image configuration - Review
   :id: TEST_CASE_KEYIMAGE_REVIEW_01
   :testcase_name: TEST_CASE_KEYIMAGE_REVIEW_01
   :da_status: Approved
   :tags: SYSTEM_SECURITY_KEYIMAGE
   :verifies: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_01
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``key_image.sh`` and the ``key_image.json`` configuration file.
                  2. Ensure the generated key image binary is available.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``key_image.json`` and the generated key image binary to confirm that all
                 required key types (CA, ECC, RSA, Symmetric) and their supported lengths are
                 correctly defined and reflected in the output.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``key_image.json`` and locate the key type definitions.
     2. Verify that CA Keys are present and configured with the ``CERT_EC_P256`` length.
     3. Verify that ECC Keys are present and configured with lengths ``EC_P256``, ``EC_P384``,
        and ``EC_P521``.
     4. Verify that RSA Keys are present and configured with lengths ``RSA-2K``, ``RSA-3K``,
        and ``RSA-4K``.
     5. Verify that Symmetric Keys are present and configured with lengths ``AES_128``,
        ``AES_256``, and ``SM4_128``.
     6. Inspect the generated key image binary and confirm that the key types and lengths
        stored in it match the definitions in ``key_image.json``.


.. test-case:: Key inaccessibility to host and API-only key ID retrieval - Review
   :id: TEST_CASE_KEYIMAGE_REVIEW_02
   :testcase_name: TEST_CASE_KEYIMAGE_REVIEW_02
   :da_status: Approved
   :tags: SYSTEM_SECURITY_KEYIMAGE
   :verifies: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_02, REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_10
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of the host-side crypto module that accesses the Key Image.
                  2. Ensure the supplier-provided API documentation for ``Crypto_GetKeyIdInImage``
                     is available.
                  3. Ensure trace/print log output is available.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the host-side source code and trace logs to confirm that raw key material
                 from the Key Image is never exposed to the host and that the Key ID is retrieved
                 exclusively through the ``Crypto_GetKeyIdInImage`` API.
   :owner: TFA2KOR

   **Test Steps**:

     1. Search the host-side codebase for any direct memory-mapped or file-based reads of the
        Key Image partition; confirm no such reads exist outside the HSM-managed path.
     2. Locate all call sites that retrieve a Key ID from the Key Image and verify that each
        one exclusively calls ``Crypto_GetKeyIdInImage``.
     3. Confirm that the return value of ``Crypto_GetKeyIdInImage`` is a Key ID handle and not
        raw key material (bytes/buffer).
     4. Review trace logs from an integration run and verify that ``Crypto_GetKeyIdInImage``
        is the only API invoked for Key ID retrieval; no raw-key read calls should appear.
     5. Confirm that the retrieved Key ID is subsequently passed to a cryptographic operation
        API (e.g., sign, verify, encrypt, decrypt) rather than being used to reconstruct key bytes.
     6. Verify that there is no code path that reads or exports key bytes from the Key Image
        to host-accessible memory.


.. test-case:: Key Image storage in NOR Flash and 256 KB size constraint - Review
   :id: TEST_CASE_KEYIMAGE_REVIEW_03
   :testcase_name: TEST_CASE_KEYIMAGE_REVIEW_03
   :da_status: Approved
   :tags: SYSTEM_SECURITY_KEYIMAGE
   :verifies: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_03, REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_04
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the partition layout configuration (e.g., partition JSON or flash map).
                  2. Ensure the Key Image configuration ``key_image.json`` and the generated
                     ``keyimage.bin`` binary are accessible for inspection.
                  3. Ensure the flash hardware specification documenting NOR flash size is available.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the partition layout and generated Key Image binary to confirm that the
                 Key Image is assigned to the 32 MB NOR Flash partition and that its total size
                 does not exceed 256 KB.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open the partition layout configuration and locate the Key Image partition entry.
     2. Confirm that the Key Image partition is mapped exclusively to the 32 MB NOR Flash device
        that is accessible only by the HSM.
     3. Verify that the partition size allocated for the Key Image is 256 KB (262144 bytes).
     4. Inspect the generated ``keyimage.bin`` and confirm its total file size does not exceed
        256 KB.
     5. Review ``key_image.json`` and calculate the total key storage used for a representative
        key set (e.g., 256 × 1 KB AES keys) to confirm it fits within the 256 KB limit.
     6. Confirm that the NOR Flash partition is flagged.


.. test-case:: Key Image JSON configuration format and binary header structure - Review
   :id: TEST_CASE_KEYIMAGE_REVIEW_04
   :testcase_name: TEST_CASE_KEYIMAGE_REVIEW_04
   :da_status: Approved
   :tags: SYSTEM_SECURITY_KEYIMAGE
   :verifies: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_05, REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_06, REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_07
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the ``key_image.json`` configuration file for the version under review.
                  1. Open the Key Image generation source (``key_image.sh`` or equivalent tool)
                     to inspect how the JSON is consumed.
                  2. Ensure the generated ``keyimage.bin`` binary is accessible for hex inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``key_image.json`` and the generated binary to confirm that the configuration
                 file is in valid JSON format, that the Key Image Header contains all mandatory
                 fields with correct sizes, and that the Key Material Header contains all mandatory
                 fields with correct types.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``key_image.json`` and confirm it is a valid JSON file (parseable without errors).
     2. Verify that the JSON file contains the four mandatory configuration sections:
        ``key_image_header_size``, ``key_image_header``, ``key_material_header_size``, and
        ``key_material_header_element``.
     3. Open ``keyimage.bin`` in a hex editor and locate the Key Image Header at offset 0.
        Verify the following fields at their expected byte offsets:

        - **Magic number** (bytes 0–3): value ``0x51525354``
        - **Key Count** (bytes 4–7): non-zero integer matching the number of keys in ``key_image.json``
        - **KeyMaterialHeaderOffset** (bytes 8–11): a valid byte offset within the binary
        - **KeyMaterialHeaderLen** (bytes 12–15): the correct total length of the Key Material header section
        - **Reserve** (bytes 16–31): 16 bytes, value ``0x00``

     4. Navigate to the Key Material Header section using ``KeyMaterialHeaderOffset`` and verify
        the following fields are present for at least one key entry with their correct sizes:

        - **Key Number** (4 bytes): unique integer per key
        - **Key Version** (4 bytes): integer, default ``0x00``
        - **Key Type** (1 byte): one of the 51 supported ``Hsm_KeyType`` enum values
        - **Curve Type** (1 byte): valid ``Hsm_EccCurveType`` enum value (or ``0x00`` for non-ECC)
        - **KeyBitLen** (2 bytes): bit length matching the key type
        - **KeyElmLen0** (2 bytes): length of RSA_N / ECC_PUB / Symmetric key element
        - **KeyElmLen1** (2 bytes): length of RSA_E / ECC_PRIV element
        - **KeyElmLen2** (2 bytes): length of RSA CRT components (P/Q/DP/DQ/QINV)
        - **KeyUsage** (2 bytes): valid ``Hsm_KeyUsageType`` value
        - **KeyFlags** (2 bytes): valid ``Hsm_KeyFlagType`` bitmask
        - **KeyOwner** (2 bytes): valid ``Hsm_CoreTypeType`` value
        - **Reserve** (8 bytes): value ``0x00``

     5. Confirm that the Key Material Header entry count matches the ``Key Count`` value in the
        Key Image Header.


.. test-case:: Key Image binary generation via build command - Review
   :id: TEST_CASE_KEYIMAGE_REVIEW_05
   :testcase_name: TEST_CASE_KEYIMAGE_REVIEW_05
   :da_status: Approved
   :tags: SYSTEM_SECURITY_KEYIMAGE
   :verifies: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_08
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``key_image.sh`` and the build system entry point.
                  2. Ensure a valid complete ``key_image.json`` (with all mandatory sections) and
                     an intentionally incomplete ``key_image.json`` (with at least one mandatory
                     section missing) are available for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the build script and generation logic to confirm that ``keyimage.bin``
                 is produced only when all mandatory configuration structures are present, and that
                 the ``bdm hbbin`` command is the defined generation entry point.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open the top-level build script and confirm that the Key Image binary generation step
        is invoked via the command ``bdm hbbin``.
     2. Open ``key_image.sh`` and locate the input validation logic executed before binary generation.
     3. Verify that the script checks for the presence of all four mandatory configuration sections:
        ``key_image_header_size``, ``key_image_header``, ``key_material_header_size``, and
        ``key_material_header_element``.
     4. Confirm that if any mandatory section is missing or empty in ``key_image.json``, the
        script exits with a non-zero return code and does not produce ``keyimage.bin``.
     5. Confirm that when a complete and valid ``key_image.json`` is provided, the script
        successfully produces the ``keyimage.bin`` output binary.
     6. Verify that no binary is generated as a side-effect or partial output when the
        validation fails.


.. test-case:: Customer project-specific Bosch Root public key support for Secure Access - Review
   :id: TEST_CASE_KEYIMAGE_REVIEW_06
   :testcase_name: TEST_CASE_KEYIMAGE_REVIEW_06
   :da_status: Approved
   :tags: SYSTEM_SECURITY_KEYIMAGE
   :verifies: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_09
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the ``key_image.json`` configuration file and the Key Image generation source.
                  2. Ensure the customer project-specific Bosch Root public key is available
                     in the customer key directory.
                  3. Ensure DiagnosticService ``0x2762`` (Secure Access) response logs from an
                     integration run are available.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the Key Image configuration and Secure Access response to confirm that
                 the customer project-specific Bosch Root public key is embedded in the Key Image
                 and that a positive ``0x2762`` Secure Access response is obtained using it.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``key_image.json`` and locate the entry corresponding to the Bosch Root public key
        (``KeyUsage = 0xA``: Host Root Certificate Authority).
     2. Verify that the public key entry references the customer project-specific key file from
        the customer key directory (not a shared or default platform key).
     3. Confirm that the key type is ``CA`` (``CERT_EC_P256``) and that ``KeyUsage`` is set to
        ``0xA`` (Host Root Certificate Authority).
     4. Inspect the generated ``keyimage.bin`` and confirm the Bosch Root public key entry is
        present at the expected Key Material Header offset.
     5. Review the integration trace logs and confirm that a ``0x2762`` Secure Access diagnostic
        request returns a positive response when the customer-specific Bosch Root public key is
        provisioned in the Key Image.
     6. Confirm that no shared/platform default key is used in place of the customer-specific
        key for the Secure Access flow.
