`OTA-Security General Overview`
==========================================
The following chapter describes all requirements for OTA security general overview.

General Description
--------------
1. OTA container has plain A-core images and R-core images (HSM, key image, sbl, mcu and spl) encrypted and signed inside it.
2. OTA container is encrypted and signed (certificate + signature) before deployment.
3. The usecase public key is part of the certificate which is signed with the root private key.
4. OTA container is signed with usecase private key.
5. The root public key is securely stored in ECU(RPMB) which is used to verify the certificate of OTA container.
6. The usecase public key is extracted from the verified certificate and used to verify the signature of OTA container.
7. Failure mechanism or retry mechanism in not planned currently for OTA.
8. Only after successful signature verification and decryption of the OTA container,
   the R-core images signature verification shall be done.
9. OTA header format: use case certificate + container signature + Hash of plain container + iv + CRC
   0x00 - 0x11E: Use case certificate
   0x11F - 0x15E: Container signature
   0xE00 - 0xE1F: Hash of plain container
   0xF00 - 0xF0F: IV for encryption/decryption
   0xFFC - 0xFFF: CRC for OTA header integrity check

.. req-sw:: Functionality of OTA - OTA General Security - 1.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_01
	:da_safety_integrity: QM
	:derives: CB_276426, CB_507463
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: Review
	:da_verification_criteria: 1. Confirm that all R-core images (HSM, key image, sbl, mcu and spl) shall be signed and the OTA container shall be encrypted and signed before deployment. 
	                           2. Verify that the implementation adheres to MISRA C/C++ coding rules and is free of static analysis defects (Coverity/QAC).
	:da_cfr_index: Low
	:da_req_category: REQ

	All the R-core images (HSM, key image, sbl, mcu and spl) shall be signed and the OTA container shall be encrypted and signed before deployment.


.. req-sw:: Functionality of OTA - OTA General Security - 2.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_02
	:da_safety_integrity: QM
	:derives: CB_276431, CB_507464
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: Review
	:da_verification_criteria: Confirm that the usecase public key used to verify R-core images signature and root public key used to
							   verify certificate in header of OTA container are different and stored at different places (FPT and RPMB respectively) securely.
	:da_cfr_index: Low
	:da_req_category: REQ

	Usecase public Key used to verify R-core image signature and root public key used to verify certificate in header of OTA container are different and stored
	at different places (FPT and RPMB respectively) securely.

.. req-sw:: Functionality of OTA - OTA General Security - 3.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_03
	:da_safety_integrity: QM
	:derives: CB_276426
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: Review
	:da_verification_criteria: Confirm that the OTA header is created with 4kb size, which includes use case certificate, container signature, hash of plain container, iv and CRC for OTA header integrity check.
	:da_cfr_index: Low
	:da_req_category: REQ

	OTA header is created with 4kb size, which includes use case certificate, container signature, hash of plain container, iv and CRC for OTA header integrity check.


OTA Container Signing and verification
--------------


.. req-sw:: Functionality of OTA - OTA Container Signing (Certificate and Signature Generation).
	:id: REQ_SW_SYSTEM_SECURITY_OTA_04
	:da_safety_integrity: QM
	:derives: CB_276426
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: BSW_HoL
	:da_verification_criteria: Confirm that the OTA container is signed using ECDSA SECP256 algorithm and that the certificate and signature are generated prior to deployment.
							   1. Transfer the signed OTA container to the target ECU.
							   2. Trigger the OTA update process on the target.
							   3. Observe the OTA security module logs or return codes.
							   4. Confirm that the certificate and signature verification steps pass successfully.
							   5. Confirm that the target proceeds to decryption and image installation without errors.
	:da_cfr_index: Low
	:da_req_category: REQ

	The OTA container shall be signed using ECDSA SECP256 algorithm, certificate and signature shall be generated prior to deployment.



.. req-sw:: Functionality of OTA - OTA Container Certificate and Signature Verification on Target.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_05
	:da_safety_integrity: QM
	:derives: CB_276429, CB_507501
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: Debugger_HoL
	:da_verification_criteria: Confirm that the target system first verifies the OTA container certificate using the root public key stored in RPMB.
	                           Only if the certificate is valid, the signature of the OTA container is verified using the usecase public key extracted from the certificate, before processing the update.
	:da_cfr_index: Low
	:da_req_category: REQ

	The target system shall first verify the OTA container certificate using the root public key stored in RPMB.
	Only if the certificate is valid, the signature of the OTA container shall be verified using the usecase public key extracted from the certificate, before processing the update.

.. req-sw:: Functionality of OTA - Handling of Invalid OTA Container certificate.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_06
	:da_safety_integrity: QM
	:derives: CB_276429
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: BSW_HoL
	:da_verification_criteria: Attempt to process an OTA container with an invalid or tampered certificate in the header and confirm that the target system rejects the update.
							   1. Prepare a valid OTA container (correctly signed and encrypted).
							   2. Using a hex editor, corrupt one or more bytes within the certificate field (offset 0x05–0x11E) of the OTA header.
							   3. Transfer the tampered OTA container to the target ECU.
							   4. Trigger the OTA update process on the target.
							   5. Observe the OTA security module logs or return codes.
							   6. Confirm that certificate verification fails and an error is reported.
							   7. Confirm that the target does NOT proceed to signature verification, decryption, or image installation.
							   8. Verify the target remains in its previous valid state and continues to operate with the pre-OTA software.
	:da_cfr_index: Low
	:da_req_category: REQ

	If the OTA container certificate is invalid or has been tampered with, the target system shall reject the update and not process the container.

.. req-sw:: Functionality of OTA - Handling of Invalid OTA Container Signature.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_07
	:da_safety_integrity: QM
	:derives: CB_276429
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: BSW_HoL
	:da_verification_criteria: Attempt to process an OTA container with an invalid or tampered signature in the header and confirm that the target system rejects the update.
							   1. Prepare a valid OTA container (correctly signed and encrypted).
							   2. Using a hex editor, corrupt one or more bytes within the signature field (offset 0x11F–0x15E) of the OTA header.
							   3. Transfer the tampered OTA container to the target ECU.
							   4. Trigger the OTA update process on the target.
							   5. Observe the OTA security module logs or return codes.
							   6. Confirm that signature verification fails and an error is reported.
							   7. Confirm that the target does NOT proceed to decryption or image installation.
							   8. Verify the target remains in its previous valid state and continues to operate with the pre-OTA software.
	:da_cfr_index: Low
	:da_req_category: REQ

	If the OTA container signature is invalid or has been tampered with, the target system shall reject the update and not process the container.


.. req-sw:: Functionality of OTA - Handling of Invalid or corrupted DATA.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_08
	:da_safety_integrity: QM
	:derives: CB_276429
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: BSW_HoL
	:da_verification_criteria: Attempt to process an OTA container with an invalid or corrupted data and confirm that the target system rejects the update.
							   1. Prepare a valid OTA container (correctly signed and encrypted).
							   2. Using a hex editor, corrupt one or more bytes within the plain container data section of the OTA payload.
							   3. Transfer the tampered OTA container to the target ECU.
							   4. Trigger the OTA update process on the target.
							   5. Observe the OTA security module logs or return codes.
							   6. Confirm that integrity check fails (e.g., hash mismatch) and an error is reported.
							   7. Confirm that the target does NOT proceed to image installation.
							   8. Verify the target remains in its previous valid state and continues to operate with the pre-OTA software.
	:da_cfr_index: Low
	:da_req_category: REQ

	If the OTA container has invalid or corrupted data, the target system shall reject the update and not process the container.



.. req-sw:: Functionality of OTA - Key Management for Certificate Verification
	:id: REQ_SW_SYSTEM_SECURITY_OTA_09
	:da_safety_integrity: QM
	:derives: CB_276429
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: Review
	:da_verification_criteria: Confirm that the public key used to verify the OTA container certificate is securely stored in the RPMB (Replay Protected Memory Block).
	:da_cfr_index: Low
	:da_req_category: REQ

	The public key used to verify the OTA container certificate shall be securely stored in the RPMB (Replay Protected Memory Block).
	The public key for signature verification shall be extracted from the verified certificate.


.. req-sw:: Functionality of OTA - Handling of Invalid Public Key.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_10
	:da_safety_integrity: QM
	:derives: CB_276429
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: BSW_HoL
	:da_verification_criteria: Inject an invalid public key used for certificate verification and confirm that the target system rejects the OTA update during signature verification.
							   1. Provision a deliberately invalid root public key into the RPMB of a test ECU.
							   2. Prepare a valid OTA container (correctly signed and encrypted).
							   3. Transfer the valid OTA container to the test ECU.
							   4. Trigger the OTA update process on the target.
							   5. Observe the OTA security module logs or return codes.
							   6. Confirm that certificate verification fails and an error is reported.
							   7. Confirm that the target does NOT proceed to signature verification, decryption, or image installation.
							   8. Verify the target remains in its previous valid state and continues to operate with the pre-OTA software.
	:da_cfr_index: Low
	:da_req_category: REQ

	If the public key used for OTA container certificate verification is invalid, the target system shall reject the update during signature verification.



OTA Container Encryption and decryption
--------------

.. req-sw:: Functionality of OTA - Encryption of OTA Container.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_11
	:da_safety_integrity: QM
	:derives: CB_276426
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: BSW_HoL
	:da_verification_criteria: Confirm that the OTA container is encrypted using AES-CTR-256 algorithm prior to deployment.
							   1. Transfer the encrypted OTA container to the target ECU.
							   2. Trigger the OTA update process on the target.
							   3. Observe the OTA security module logs or return codes.
							   4. Confirm that certificate and signature verifications pass successfully.
							   5. Confirm that decryption succeeds and the subsequent hash comparison of the decrypted container matches the hash in the OTA header.
							   6. Confirm that the target proceeds to image installation without errors.
	:da_cfr_index: Low
	:da_req_category: REQ

	The OTA container shall be encrypted using an AESCTR-256 algorithm prior to deployment.


.. req-sw:: Functionality of OTA - Decryption on Target.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_12
	:da_safety_integrity: QM
	:derives: CB_276430
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: BSW_HoL
	:da_verification_criteria: Confirm that the target system decrypts the OTA container using the correct key and algorithm before processing the update.
							   1. Transfer the encrypted OTA container to the target ECU.
							   2. Trigger the OTA update process on the target.
							   3. Observe the OTA security module logs or return codes.
							   4. Confirm that certificate and signature verifications pass successfully.
							   5. Confirm that decryption succeeds and the subsequent hash comparison of the decrypted container matches the hash in the OTA header.
							   6. Confirm that the target proceeds to image installation without errors.
	:da_cfr_index: Low
	:da_req_category: REQ

	The target system shall decrypt the OTA container using the correct key and algorithm before processing the update.

.. req-sw:: Functionality of OTA - Hash comparison after decryption.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_13
	:da_safety_integrity: QM
	:derives: CB_276430
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: Debugger_Hol
	:da_verification_criteria: Confirm that the target system compares the hash of the decrypted plain container with the hash value in the OTA header to ensure integrity of the data after decryption.
	:da_cfr_index: Low
	:da_req_category: REQ

	After decryption of the OTA container, the target system shall compare the hash of the decrypted plain container with the hash value in the OTA header to ensure integrity of the data.


.. req-sw:: Functionality of OTA - Key Management for Decryption
	:id: REQ_SW_SYSTEM_SECURITY_OTA_14
	:da_safety_integrity: QM
	:derives: CB_276430
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: Review
	:da_verification_criteria: Confirm that the decryption key is securely stored in the RPMB, which is needed for decryption.
	:da_cfr_index: Low
	:da_req_category: REQ

	The decryption key used for OTA container decryption shall be securely stored in the RPMB (Replay protected memory block).


.. req-sw:: Functionality of OTA - Handling of Invalid Decryption Key.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_15
	:da_safety_integrity: QM
	:derives: CB_276430
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: BSW_HoL
	:da_verification_criteria: Inject invalid decryption key used for decryption and confirm that the target system rejects the OTA update during decryption.
							   1. Provision a deliberately invalid AES-CTR-256 decryption key into the RPMB of a test ECU.
							   2. Prepare a valid OTA container (correctly signed and encrypted).
							   3. Transfer the valid OTA container to the test ECU.
							   4. Trigger the OTA update process on the target.
							   5. Allow certificate and signature verifications to complete (header is valid).
							   6. Observe the OTA security module logs or return codes after the decryption step.
							   7. Confirm that decryption with the wrong key produces incorrect plaintext and the subsequent hash comparison fails.
							   8. Confirm that an error is reported and the update is rejected without any image installation.
							   9. Verify the target remains in its previous valid state and continues to operate with the pre-OTA software.
	:da_cfr_index: Low
	:da_req_category: REQ

	If the decryption key used for OTA container decryption is invalid, the target system shall reject the update during decryption.

.. req-sw:: Functionality of OTA - Handling of Invalid IV.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_16
	:da_safety_integrity: QM
	:derives: CB_276430
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: BSW_HoL
	:da_verification_criteria: Attempt to process an OTA container with an invalid or tampered IV in the header and confirm that the target system rejects the update.
							   1. Prepare a valid OTA container (correctly signed and encrypted).
							   2. Using a hex editor, corrupt one or more bytes within the IV field (offset 0xF00–0xF0F) of the OTA header.
							   3. Transfer the tampered OTA container to the target ECU.
							   4. Trigger the OTA update process on the target.
							   5. Allow certificate and signature verifications to complete (those header fields are untouched).
							   6. Observe the OTA security module logs or return codes after the decryption step.
							   7. Confirm that decryption with the wrong IV produces incorrect plaintext and the subsequent hash comparison fails.
							   8. Confirm that an error is reported and the update is rejected without any image installation.
							   9. Verify the target remains in its previous valid state and continues to operate with the pre-OTA software.
	:da_cfr_index: Low
	:da_req_category: REQ

	If the IV used for OTA container decryption is invalid, the target system shall reject the update during decryption.


OTA R-core Image Signing
--------------


.. req-sw:: Functionality of OTA - Image Selection Based on Lifecycle and OHP.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_17
	:da_safety_integrity: QM
	:derives: CB_276431, CB_507493, CB_507491, CB_276459
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: Review
	:da_verification_criteria: Confirm that if the lifecycle is greater than or equal to OHP, the *_ohp image is used; otherwise, the image without OHP is used.
	:da_cfr_index: Low
	:da_req_category: REQ

	The OTA update process shall check the current lifecycle. If the lifecycle is greater than or equal to OHP, the OTA update shall use the *_ohp image.
	Otherwise, the image without OHP shall be used.

.. req-sw:: Functionality of OTA - R Core Image Signing.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_18
	:da_safety_integrity: QM
	:derives: CB_276426
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: Review
	:da_verification_criteria: Confirm all R core images (HSM, key image, sbl, mcu and spl) are signed by the OTA tool using a single key before deployment.
	:da_cfr_index: Low
	:da_req_category: REQ

	All R core images (HSM, key image, sbl, mcu and spl) shall be signed using ECDSA SECP256 algorithm by the OTA tool using a single cryptographic key prior to deployment.


.. req-sw:: Functionality of OTA - R core Image Signature Verification on Target.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_19
	:da_safety_integrity: QM
	:derives: CB_276431
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: BSW_HoL
	:da_verification_criteria: Confirm that the target system verifies the signature of the R core images (HSM, key image, sbl, mcu and spl) using the public key before accepting and installing the update.
							   1. Prepare a valid OTA container with correctly signed R core images.
							   2. Transfer the OTA container to the target ECU.
							   3. Trigger the OTA update process on the target.
							   4. Confirm that the signature verification for each R core image passes successfully and the update is accepted for installation.
							   5. Confirm that the target proceeds to install the R core images without errors.
	:da_cfr_index: Low
	:da_req_category: REQ

	The target system shall verify the signature of each R core images (HSM, key image, sbl, mcu and spl) using the public key before accepting and installing the update.


.. req-sw:: Functionality of OTA - Handling of Invalid Signature on R core Images
	:id: REQ_SW_SYSTEM_SECURITY_OTA_20
	:da_safety_integrity: QM
	:derives: CB_276431
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: BSW_HoL
	:da_verification_criteria: Attempt to install an R core image with an invalid or tampered signature and confirm that the target system rejects the update.
							   Signature of R-core images (HSM, key image, sbl, mcu and spl) to be individually corrupted and tested.
	:da_cfr_index: Low
	:da_req_category: REQ

	Any R core image (HSM, key image, sbl, mcu and spl) with an invalid or tampered signature shall be rejected by the target system and not installed.


.. req-sw:: Functionality of OTA - Handling of Invalid Data on R core Images
	:id: REQ_SW_SYSTEM_SECURITY_OTA_21
	:da_safety_integrity: QM
	:derives: CB_276431
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: BSW_HoL
	:da_verification_criteria: Attempt to install an R core image with an invalid or tampered data and confirm that the target system rejects the update.
							   Data of R-core images (HSM, key image, sbl, mcu and spl) to be individually corrupted and tested.
	:da_cfr_index: Low
	:da_req_category: REQ

	Any R core image (HSM, key image, sbl, mcu and spl) with an invalid or tampered data shall be rejected by the target system and not installed.


.. req-sw:: Functionality of OTA - Key Management.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_22
	:da_safety_integrity: QM
	:derives: CB_276431
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: Review
	:da_verification_criteria: Confirm that the public key is securely stored in the FPT, which is needed for signature verification of R-core images.
	:da_cfr_index: Low
	:da_req_category: REQ

	Usecase public key used for signature verification of R-core images (HSM, key image, sbl, mcu and spl) shall be securely stored in the FPT.


.. req-sw:: Functionality of OTA - Handling of Invalid Key.
	:id: REQ_SW_SYSTEM_SECURITY_OTA_23
	:da_safety_integrity: QM
	:derives: CB_276431
	:da_general_comment: Reviewed with DBE6KOR and KDD6KOR
	:da_safety_relevance: NO
	:da_security_relevance: Yes
	:da_status: Submitted
	:da_feature_name: OTA_MPC4_OverTheAirUpdateTarget_FNID_1076
	:da_test_platform: BSW_HoL
	:da_verification_criteria: Attempt to verify a R core image with an invalid usecase public key and confirm that the target system rejects the update during signature verification.
	:da_cfr_index: Low
	:da_req_category: REQ

	If a R core image (HSM, key image, sbl, mcu and spl) is verified with an invalid key, the target system shall reject the update during signature verification.