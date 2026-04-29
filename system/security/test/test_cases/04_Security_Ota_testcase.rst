.. _04_ota_testcase:

`System Security - OTA Security Software Test Cases`
===================================

This module contains the test cases pertaining to SW::SYSTEM::SECURITY OTA requirements.

Review

.. test-case:: R-core image and OTA container signing and encryption - Review
   :id: TEST_CASE_SYSTEM_SECURITY_OTA_General_Signing_Encryption
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_OTA_General_Signing_Encryption
   :da_status: Approved
   :tags: SYSTEM_SECURITY_OTA
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_01
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of the OTA tool and build scripts for the version under review.
                  2. Ensure build logs and output files from an OTA container build are available for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the OTA tool and build scripts to confirm that all R-core images (HSM, key image, sbl, mcu
                 and spl) are individually signed and the OTA container is both encrypted and signed as mandatory
                 pre-deployment steps.
   :owner: GJG2KOR

   **Test Steps**:

     1. Review the OTA tool or signing scripts to confirm that all R-core images (HSM, key image, sbl, mcu and spl) are individually signed before being packaged into the OTA container.
     2. Verify that the OTA container creation process includes both encryption and signing steps applied before deployment.
     3. Confirm in the source code or build scripts that signing of R-core images and signing/encryption of the OTA container are mandatory pre-deployment steps.
     4. Verify the images and container have signatures and encryption applied by checking the output files or build logs for evidence of these operations.
     5. Verify that the implementation has no MISRA C/C++ violations and no static analysis defects reported by Coverity/QAC.


.. test-case:: Usecase and root public key separation and storage locations - Review
   :id: TEST_CASE_SYSTEM_SECURITY_OTA_Key_Separation_Storage
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_OTA_Key_Separation_Storage
   :da_status: Approved
   :tags: SYSTEM_SECURITY_OTA
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_02
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of the SYSTEM::SECURITY OTA module for the version under review.
                  2. Ensure key provisioning documentation and configuration files are available for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review and confirm that the usecase public key and root public key are
                 distinct keys stored at separate secure locations (FPT and RPMB respectively).
   :owner: GJG2KOR

   **Test Steps**:

     1. Review and confirm two distinct public keys are defined: a usecase public key for R-core image signature verification and a root public key for OTA container certificate verification.
     2. Verify in the source code that the root public key is retrieved from RPMB and the usecase public key is retrieved from FPT during the respective verification operations.


.. test-case:: OTA header format and field offsets - Review
   :id: TEST_CASE_SYSTEM_SECURITY_OTA_Header_Format
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_OTA_Header_Format
   :da_status: Approved
   :tags: SYSTEM_SECURITY_OTA
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_03
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of the SYSTEM::SECURITY OTA module for the version under review.
                  2. Ensure the OTA image container with header is available for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the OTA header structure definition to confirm a total size of 4096 bytes (4KB) with all
                 mandatory fields (use case certificate, container signature, hash of plain container, IV, and CRC)
                 present at the correct specified offsets.
   :owner: GJG2KOR

   **Test Steps**:

     1. Review the OTA header structure definition in the source code or OTA tool and confirm the total header size is 4096 bytes (4KB).
     2. Verify the offset and size of each header field:
     use case certificate at 0x00–0x11E,
     container signature at 0x11F–0x15E,
     hash of plain container at 0xE00–0xE1F,
     IV at 0xF00–0xF0F,
     and CRC at 0xFFC–0xFFF.
     3. Confirm that no mandatory field is absent from the header structure and that the defined offsets match the specification.


.. test-case:: Key management for OTA container certificate verification - Review
   :id: TEST_CASE_SYSTEM_SECURITY_OTA_Key_Management_Certificate_Verification
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_OTA_Key_Management_Certificate_Verification
   :da_status: draft
   :tags: SYSTEM_SECURITY_OTA
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_09
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of the SYSTEM::SECURITY OTA module for the version under review.
                  2. Ensure key provisioning documentation and configuration files are available for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the OTA security source code to confirm the root public key for certificate verification
                 is retrieved from RPMB and the signature verification key is extracted from the verified
                 certificate.
   :owner: GJG2KOR

   **Test Steps**:

     1. Review the OTA security source code to confirm the root public key used for OTA container certificate verification is retrieved from RPMB.
     2. Verify that the public key for container signature verification is extracted from the verified certificate.


.. test-case:: Key management for OTA container decryption - Review
   :id: TEST_CASE_SYSTEM_SECURITY_OTA_Key_Management_Decryption
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_OTA_Key_Management_Decryption
   :da_status: draft
   :tags: SYSTEM_SECURITY_OTA
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_13
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of the SYSTEM::SECURITY OTA module for the version under review.
                  2. Ensure key provisioning documentation and configuration files are available for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the OTA security source code to confirm the AES-CTR-256 decryption key is retrieved
                 exclusively from RPMB.
   :owner: GJG2KOR

   **Test Steps**:

     1. Review the OTA security source code to confirm the AES-CTR-256 decryption key is retrieved from RPMB before decryption is performed.
     2. Verify that key provisioning documentation or configuration confirms the decryption key is stored in RPMB.


.. test-case:: R-core image selection based on lifecycle and OHP state - Review
   :id: TEST_CASE_SYSTEM_SECURITY_OTA_Image_Selection_OHP_Lifecycle
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_OTA_Image_Selection_OHP_Lifecycle
   :da_status: draft
   :tags: SYSTEM_SECURITY_OTA
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_16
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of the SYSTEM::SECURITY OTA module for the version under review.
                  2. Ensure lifecycle state and OHP documentation is available for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the OTA update process source code to confirm the lifecycle state is evaluated before image
                 selection and the *_ohp image variant is used when lifecycle >= OHP for all R-core images, otherwise, the image without OHP suffix is selected.
   :owner: GJG2KOR

   **Test Steps**:

     1. Review the OTA update process source code to confirm that the current lifecycle state is read and evaluated before image selection.
     2. Verify the conditional logic: if lifecycle >= OHP, the *_ohp image variant is selected; otherwise, the image without OHP suffix is selected.
     3. Confirm the image selection logic is applied consistently for all R-core images (HSM, key image, sbl, mcu and spl).


.. test-case:: R-core image ECDSA SECP256 signing by OTA tool prior to deployment - Review
   :id: TEST_CASE_SYSTEM_SECURITY_OTA_RCore_Image_Signing_Algorithm
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_OTA_RCore_Image_Signing_Algorithm
   :da_status: draft
   :tags: SYSTEM_SECURITY_OTA
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_17
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of the OTA signing tool or scripts for the version under review.
                  2. Ensure signing algorithm documentation is available for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the OTA signing tool source code to confirm all R-core images (HSM, key image, sbl, mcu
                 and spl) are signed using ECDSA SECP256 with a single cryptographic key prior to deployment.
   :owner: GJG2KOR

   **Test Steps**:

     1. Review the OTA signing tool source code or scripts to confirm all R-core images (HSM, key image, sbl, mcu and spl) are signed using the ECDSA SECP256 algorithm.
     2. Verify that a single cryptographic key is used to sign all five R-core images.
     3. Confirm the signing step is performed by the OTA tool prior to deployment and not on the target ECU.


.. test-case:: Key management for R-core image signature verification - Review
   :id: TEST_CASE_SYSTEM_SECURITY_OTA_Key_Management_RCore_Verification
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_OTA_Key_Management_RCore_Verification
   :da_status: Approved
   :tags: SYSTEM_SECURITY_OTA
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_21
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of the SYSTEM::SECURITY OTA module for the version under review.
                  2. Ensure key provisioning documentation and configuration files are available for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the OTA security source code to confirm the usecase public key for R-core image signature
                 verification is retrieved exclusively from FPT.
   :owner: GJG2KOR

   **Test Steps**:

     1. Review the OTA security source code to confirm the usecase public key for R-core image signature verification is retrieved from FPT.
     2. Verify that key provisioning documentation or configuration confirms the usecase public key is stored in FPT.


Debugger_HoL

.. test-case:: OTA container certificate and signature verification sequence on target - Debugger_HoL
   :id: TEST_CASE_SYSTEM_SECURITY_OTA_Certificate_Signature_Verification_Target
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_OTA_Certificate_Signature_Verification_Target
   :da_status: Approved
   :tags: SYSTEM_SECURITY_OTA
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_05
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
   :test_level: Software qualification test level
   :test_category: Debugger_HoL
   :da_test_platform: Debugger_HoL
   :test_env: Debugger_HoL
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Flash the ECU with the software under test.
                  2. Prepare a valid OTA container (correctly signed and encrypted) and transfer it to the target ECU.
                  3. Ensure the keys are correctly injected to RPMB.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Verify that the target first verifies the OTA container certificate using
                 the root public key from RPMB, then verifies the container signature using the usecase public key
                 extracted from the verified certificate, in the correct sequential order.
   :owner: GJG2KOR

   **Test Steps**:

     1. Trigger the OTA update process on the target.
     2. Confirm that the certificate verification function reads the root public key from RPMB and uses it to verify the OTA container certificate from the header (offset 0x00–0x11E).
     3. Observe the return status of the certificate verification and confirm it succeeds for the valid container.
     4. Verify that after successful certificate verification, the usecase public key is extracted from the verified certificate.
     5. Set a breakpoint at the container signature verification function and confirm it is called only after certificate verification has completed successfully.
     6. Confirm the container signature verification uses the usecase public key extracted in step 4 and the signature from the header (offset 0x11F–0x15E).
     7. Verify the full sequence (certificate verification → public key extraction → signature verification) is observed in the correct order before the update proceeds.


.. test-case:: OTA container hash comparison after decryption on target - Debugger_HoL
   :id: TEST_CASE_SYSTEM_SECURITY_OTA_Hash_Comparison_After_Decryption
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_OTA_Hash_Comparison_After_Decryption
   :da_status: Approved
   :tags: SYSTEM_SECURITY_OTA
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_12
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
   :test_level: Software qualification test level
   :test_category: Debugger_HoL
   :da_test_platform: Debugger_Hol
   :test_env: Debugger_HoL
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Flash the ECU with the software under test.
                  2. Prepare a valid OTA container (correctly signed and encrypted) and transfer it to the target ECU.
                  3. Ensure certificate, signature, and decryption key are correctly provisioned so that the update process reaches the post-decryption stage.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Verify that after successful decryption the target computes the hash of
                 the plain container and compares it against the hash value in the OTA header before proceeding
                 to any R-core image installation.
   :owner: GJG2KOR

   **Test Steps**:

     1. Trigger the OTA update process on the target and allow certificate verification, signature verification, and decryption to complete successfully.
     2. Observe the hash computation of the decrypted plain container.
     3. Confirm that the computed hash is compared against the hash value stored in the OTA header at offset 0xE00–0xE1F.
     4. Verify that the hash comparison passes for the valid OTA container and the update is allowed to proceed.
     5. Confirm that the hash comparison step is executed before any R-core image installation begins.


.. test-case:: R-core image signature verification rejection with invalid usecase public key - Debugger_HoL
   :id: TEST_CASE_SYSTEM_SECURITY_OTA_Invalid_Key_RCore_Signature_Verification
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_OTA_Invalid_Key_RCore_Signature_Verification
   :da_status: draft
   :tags: SYSTEM_SECURITY_OTA
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_22
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
   :test_level: Software qualification test level
   :test_category: Debugger_HoL
   :da_test_platform: Debugger_HoL
   :test_env: Debugger_HoL
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Flash the ECU with the software under test.
                  2. Prepare a valid OTA container (correctly signed and encrypted) with correctly signed R-core images.
                  3. Provision a deliberately invalid usecase public key into the FPT of the test ECU.
                  4. Ensure certificate and signature verifications for the OTA container are expected to pass (OTA header is untouched and container keys are valid).
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Verify that when an invalid usecase public key is provisioned in the FPT, the target system
                 rejects the OTA update during R-core image signature verification and does not proceed to
                 image installation.
   :owner: GJG2KOR

   **Test Steps**:

     1. Trigger the OTA update process on the target.
     2. Allow OTA container certificate verification and container signature verification to complete successfully (OTA header is valid).
     3. Allow decryption and hash comparison to complete successfully.
     4. Observe the return status of the signature verification using the invalid usecase public key provisioned in the FPT.
     5. Confirm that signature verification fails and an error is reported for the R-core image under test.
     6. Confirm that the target does NOT proceed to image installation after the verification failure.
     7. Verify the target remains in its previous valid state and continues to operate with the pre-OTA software.
