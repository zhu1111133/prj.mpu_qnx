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
   :da_status: Approved
   :tags: SYSTEM_SECURITY_OTA
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_09, REQ_SW_SYSTEM_SECURITY_OTA_10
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
                 is securely stored in the KeyImage and the usecase public key for container signature
                 verification is extracted exclusively from the verified certificate.
   :owner: GJG2KOR

   **Test Steps**:

     1. Review the OTA security source code to confirm the root public key used for OTA container certificate verification is retrieved from the KeyImage.
     2. Verify that the usecase public key for container signature verification is extracted exclusively from the verified OTA container certificate.


.. test-case:: Key management for OTA container decryption - Review
   :id: TEST_CASE_SYSTEM_SECURITY_OTA_Key_Management_Decryption
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_OTA_Key_Management_Decryption
   :da_status: Approved
   :tags: SYSTEM_SECURITY_OTA
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_14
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


.. test-case:: R-core image ECDSA SECP256 signing by OTA tool prior to deployment - Review
   :id: TEST_CASE_SYSTEM_SECURITY_OTA_RCore_Image_Signing_Algorithm
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_OTA_RCore_Image_Signing_Algorithm
   :da_status: Approved
   :tags: SYSTEM_SECURITY_OTA
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_18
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
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_22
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
   :precondition: 1. Flash the ECU with the software under test (which provisions the root public key in the KeyImage).
                  2. Prepare a valid OTA container (correctly signed and encrypted).
                  3. Ensure the root public key is correctly provisioned in the KeyImage.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Verify that the target first verifies the OTA container certificate using
                 the root public key from the KeyImage, then verifies the container signature using the usecase
                 public key extracted from the verified certificate, in the correct sequential order.
   :owner: GJG2KOR

   **Test Steps**:

     1. Trigger the OTA update process on the target.
     2. Enter RBEOL and perform unlock via CAN diagnostics.
     3. Inject AES key into RPMB using routine F1 EC via CAN diagnostics.
     4. Transfer the signed OTA container to the target ECU.
     5. Trigger the OTA installation via DOIP/ xflash tool.
     6. Observe the return status of the certificate verification and confirm it succeeds for the valid container.
     7. Verify that after successful certificate verification, the usecase public key is extracted from the verified certificate.
     8. Observe the OTA security module logs or return codes in /ota/bsw/log/ and verify the full sequence (certificate verification → public key extraction → signature verification) is executed in the correct order before the update proceeds.


.. test-case:: R-core image signature verification rejection with invalid usecase public key - Debugger_HoL
   :id: TEST_CASE_SYSTEM_SECURITY_OTA_Invalid_Key_RCore_Signature_Verification
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_OTA_Invalid_Key_RCore_Signature_Verification
   :da_status: Approved
   :tags: SYSTEM_SECURITY_OTA
   :verifies: REQ_SW_SYSTEM_SECURITY_OTA_23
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
                  2. Prepare a valid OTA container (correctly signed and encrypted) with correctly signed R-core images but with an invalid public key in the FPT.
                  3. Ensure certificate and signature verifications for the OTA container are expected to pass (OTA header is untouched and container keys are valid).
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Verify that when an invalid usecase public key is provisioned in the FPT, the target system
                 rejects the OTA update during R-core image signature verification and does not proceed to
                 image installation.
   :owner: GJG2KOR

   **Test Steps**:

     1. Trigger the OTA update process on the target.
     2. Enter RBEOL and perform unlock via CAN diagnostics.
     3. Inject AES key into RPMB using routine F1 EC via CAN diagnostics.
     4. Transfer the signed OTA container to the target ECU.
     5. Trigger the OTA installation via DOIP/ xflash tool.
     6. Observe the OTA security module logs or return codes in /ota/bsw/log/
     7. Confirm that the certificate and signature verification steps pass successfully.
     8. Confirm that decryption succeeds and hash comparison of the decrypted container passes.
     9. Observe the return status of the R-core image signature verification using the invalid usecase public key provisioned in the FPT.
     10. Confirm that R-core image signature verification fails and an error is reported.
     11. Confirm that the target does NOT proceed to image installation after the verification failure.
     12. Verify the target remains in its previous valid state and continues to operate with the pre-OTA software.
