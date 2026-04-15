.. _03_secure_boot_testcase:

`System Security - Secure Boot Build Script Test Cases`
=======================================================

This module contains the review test cases pertaining to SW::SYSTEM::SECURITY Secure Boot
build script requirements.

Review

.. test-case:: KMS build mode selection via environment variable - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_01
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_01
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_01
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``key_image.sh`` and ``sign_secure_boot_images.sh`` for the version under review.
                  2. Ensure the relevant build documentation and environment variable definitions are available.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the build scripts to confirm that KMS mode and local key mode are both supported
                 and controlled exclusively by the ``PART_BUILD_WITH_KMS_KEYS`` environment variable.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``key_image.sh`` and ``sign_secure_boot_images.sh`` in the source tree.
     2. Verify that both scripts read the ``PART_BUILD_WITH_KMS_KEYS`` environment variable at startup.
     3. Confirm that when the variable is set to ``y``, the KMS key derivation and signing code paths are activated.
     4. Confirm that when the variable is set to ``n`` or left unset, the local key file code paths are taken
        and no KMS service calls are made.
     5. Verify that no other mechanism (hard-coded flag, config file, etc.) overrides this environment variable
        as the single mode selector.


.. test-case:: Per-customer key configuration selection - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_02
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_02
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_02
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``key_image.sh`` for the version under review.
                  2. Ensure the ``customer.conf`` configuration file and the customer key directory structure
                     (``platform/`` and ``customer/<name>/``) are accessible for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``key_image.sh`` to confirm the customer resolution priority and key directory
                 selection logic for all supported customers.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``key_image.sh`` and locate the customer name resolution logic.
     2. Verify that the ``-P`` command-line argument is checked first as the highest-priority source.
     3. Confirm that if ``-P`` is absent, the ``RB_CUSTOMER_NAME`` environment variable is used as the fallback.
     4. Confirm that if neither ``-P`` nor ``RB_CUSTOMER_NAME`` is set, the script reads ``customer.conf`` as
        the next fallback.
     5. Confirm that if all three are absent, the script defaults to ``ppj_fvg4``.
     6. Verify that the resolved customer name maps to the correct key directory:
        ``platform/`` for ``ppj_fvg4`` and ``customer/<name>/`` for all other customers.
     7. Confirm that all supported customers are handled:
        ``ppj_fvg4``, ``cpj_nissan``, ``cpj_msil``, ``cpj_isuzu``, ``cpj_byd``,
        ``cpj_chery``, ``cpj_ghac``, ``cpj_gwm``, ``cpj_jetour``.


.. test-case:: Keystore encryption key derivation from KMS in KMS mode - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_03
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_03
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_03
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``key_image.sh`` and ``kms_keyderive_mcu.py`` for the version under review.
                  2. Ensure the customer ``kms_key.cfg`` configuration file is available for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``key_image.sh`` to confirm that the keystore encryption key is derived from the
                 KMS PBDP service when KMS mode is active, using the slot name and context
                 from ``[keystore_keyinfo]`` in the customer's ``kms_key.cfg``.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``key_image.sh`` and locate the KMS key derivation call for the keystore encryption key.
     2. Verify that ``do_key_deriving_kms("keystore_encrypt")`` is called when ``PART_BUILD_WITH_KMS_KEYS=y``.
     3. Open ``kms_keyderive_mcu.py`` and confirm the ``keystore_encrypt`` case reads ``kms_service``,
        ``slot_name``, and ``context`` from the ``[keystore_keyinfo]`` section of ``kms_key.cfg``.
     4. Verify that the derived key is passed to the PBDP service for remote key derivation.
     5. Confirm that no local key file is read for the keystore encryption key when KMS mode is active.


.. test-case:: Local key files used when KMS mode is disabled - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_04
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_04
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_04
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``key_image.sh`` for the version under review.
                  2. Ensure the customer key directory structure under ``<customer_base_dir>/keys/``
                     is accessible for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``key_image.sh`` to confirm that all key material is sourced exclusively from
                 local key files when ``PART_BUILD_WITH_KMS_KEYS=n``.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``key_image.sh`` and locate the local key material generation function (``gen_key_material()``).
     2. Verify that when ``PART_BUILD_WITH_KMS_KEYS=n``, the script reads all key material from files
        under ``<customer_base_dir>/keys/``.
     3. Confirm that no KMS PBDP service calls are present in the local key code path.
     4. Verify that the local key file path is correctly constructed for the resolved customer.
     5. Confirm that the resulting key image binary is generated using the locally read key material.


.. test-case:: Bootloader images signed via KMS when KMS mode is enabled - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_05
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_05
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_05
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``sign_secure_boot_images.sh`` and ``create_signed_images.py``
                     for the version under review.
                  2. Ensure the KMS signing documentation and key configuration are available for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``sign_secure_boot_images.sh`` and ``create_signed_images.py`` to confirm that
                 BL31, OP-TEE, U-Boot, ACFG, and vbmeta images are signed via KMS hardware smartcard
                 when ``PART_BUILD_WITH_KMS_KEYS=y``.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``sign_secure_boot_images.sh`` and verify it invokes ``create_signed_images.py`` when
        ``PART_BUILD_WITH_KMS_KEYS=y``.
     2. Open ``create_signed_images.py`` and confirm that the internal image list includes
        ``bl31.img``, ``optee.img``, ``uboot.img``, ``acore_cfg.img``, and ``vbmeta.img``.
     3. Verify that each image is signed using the KMS hardware smartcard via the RSA-4096
        PKCS#1 v1.5 signing function referenced in ``[boot_sign_keyinfo]`` of ``kms_key.cfg``.
     4. Confirm that the script reads the ``sec_boot_sign`` key ID and ``smartcard_pw`` from
        the customer ``kms_key.cfg`` automatically.
     5. Verify that the signed output images are placed in the expected ``img_packages/``
        sub-directory of ``PRODUCT_IMAGE_DIR``.


.. test-case:: KMS signing skipped in local/develop mode - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_06
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_06
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_06
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``sign_secure_boot_images.sh`` for the version under review.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``sign_secure_boot_images.sh`` to confirm the early-exit guard that prevents any
                 signing operation when ``PART_BUILD_WITH_KMS_KEYS`` is not set to ``y``.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``sign_secure_boot_images.sh`` and locate the check for ``PART_BUILD_WITH_KMS_KEYS`` at
        the start of the script.
     2. Verify that the script exits without error (return code 0) when the variable is not set to ``y``.
     3. Confirm that no image signing, KMS connection, or smartcard interaction occurs in the early-exit path.
     4. Verify that the exit condition is evaluated before any signing loop or image processing begins.


.. test-case:: OP-TEE binary availability polling before signing - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_07
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_07
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_07
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``sign_secure_boot_images.sh`` for the version under review.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``sign_secure_boot_images.sh`` to confirm the OP-TEE binary polling loop
                 with the correct interval and maximum wait duration.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``sign_secure_boot_images.sh`` and locate the OP-TEE binary polling loop.
     2. Verify that the script polls for the OP-TEE binary at both
        ``optee/debug/tee-pager_v2.bin`` and ``optee/release/tee-pager_v2.bin`` paths.
     3. Confirm that the polling interval between each check is 10 seconds.
     4. Confirm that the maximum total wait time is 300 seconds.
     5. Verify that the signing sequence only proceeds after the OP-TEE binary is detected,
        or that the script exits with an error if the binary is not available within 300 seconds.


.. test-case:: KMS partition sub-config selected in KMS mode - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_08
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_08
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_08
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``partitions_kms_wrapper.py`` for the version under review.
                  2. Ensure both ``sub_config_kms/`` and ``sub_config/`` partition JSON directories
                     are accessible for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``partitions_kms_wrapper.py`` to confirm that the correct partition JSON
                 sub-config directory is selected based on the ``PART_BUILD_WITH_KMS_KEYS`` variable.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``partitions_kms_wrapper.py`` and locate the ``setup_partition_config_dir()`` function.
     2. Verify that the function reads ``PART_BUILD_WITH_KMS_KEYS`` to determine the partition config path.
     3. Confirm that ``sub_config_kms/`` is selected when ``PART_BUILD_WITH_KMS_KEYS=y``.
     4. Confirm that ``sub_config/`` is selected when ``PART_BUILD_WITH_KMS_KEYS`` is set to any
        other value or is unset.
     5. Verify that the selected directory is passed correctly to the downstream ``partitions.py`` invocation.


.. test-case:: KMS-signed images validated before flash image assembly - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_09
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_09
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_09
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``partitions_kms_wrapper.py`` for the version under review.
                  2. Ensure the ``PRODUCT_IMAGE_DIR`` and ``img_packages/`` directory structures are
                     accessible for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``partitions_kms_wrapper.py`` to confirm that the ``validate_kms_signed_images()``
                 function checks for all required KMS-signed images before invoking ``partitions.py``.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``partitions_kms_wrapper.py`` and locate the ``validate_kms_signed_images()`` function.
     2. Verify that the function checks for the existence of ``bl31.img``, ``optee.img``,
        ``uboot.img``, and ``acore_cfg.img``.
     3. Confirm that the check looks in both ``PRODUCT_IMAGE_DIR`` and its ``img_packages/``
        sub-directory.
     4. Verify that if any required image is missing, the script exits with an error before
        ``partitions.py`` is invoked.
     5. Confirm that this validation is only performed when ``PART_BUILD_WITH_KMS_KEYS=y``.


.. test-case:: Customer KMS configuration file auto-detection from environment - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_10
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_10
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_10
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``env_bootstrap.py``, ``create_signed_images.py``,
                     and ``kms_keyderive_mcu.py`` for the version under review.
                  2. Ensure the ``kms_config_mapping.json`` file is accessible for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``env_bootstrap.py`` and the calling scripts to confirm that the customer
                 KMS configuration file path is automatically resolved from the ``RB_CUSTOMER_NAME``
                 or ``OEM`` environment variable without requiring a manual export.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``env_bootstrap.py`` and locate the ``set_kms_config_for_customer()`` function.
     2. Verify that the function reads ``RB_CUSTOMER_NAME`` or ``OEM`` to identify the customer.
     3. Confirm that the resolved customer name is used to look up the correct ``kms_key.cfg``
        path from ``kms_config_mapping.json``.
     4. Open ``create_signed_images.py`` and confirm it calls ``set_kms_config_for_customer()``
        at startup to set ``KMS_KEY_CFG_PATH`` automatically.
     5. Open ``kms_keyderive_mcu.py`` and confirm the same auto-detection is applied.
     6. Verify that no manual export of ``KMS_KEY_CFG_PATH`` is required when either
        ``RB_CUSTOMER_NAME`` or ``OEM`` is set.


.. test-case:: Build failure on KMS signing errors - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_11
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_11
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_11
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``sign_secure_boot_images.sh`` for the version under review.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``sign_secure_boot_images.sh`` to confirm that signing failures cause a
                 non-zero exit code and that a signing summary is printed to the console.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``sign_secure_boot_images.sh`` and locate the signing summary section at the end of the script.
     2. Verify that the script tracks the count of total signing operations, successful signings,
        and failed signings across all images.
     3. Confirm that if any single image signing fails, the script exits with a non-zero return code.
     4. Verify that the final summary output includes the total number of images, the number of
        successful signings, and the number of failures.
     5. Confirm that this error reporting applies only when ``PART_BUILD_WITH_KMS_KEYS=y``.


.. test-case:: FIPS encryption mode selection for firmware images - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_12
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_12
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_12
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``kms_keyderive_mcu.py`` and ``pack_flash_img.py``
                     for the version under review.
                  2. Ensure the encryption algorithm documentation is available.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``kms_keyderive_mcu.py`` and ``pack_flash_img.py`` to confirm that the
                 ``PART_MISC_ENC_MODE`` variable correctly selects AES-256-GCM or SM4-GCM for
                 SBL, SPL, and MCU images, and that HSM_FW, keyimage, and IVF always use AES-256-GCM.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``kms_keyderive_mcu.py`` and locate the key length resolution logic for
        SBL (``sbl_encrypt``), SPL (``spl_encrypt``), and MCU (``mcu_encrypt``) key use cases.
     2. Verify that when ``PART_MISC_ENC_MODE=fips``, a 32-byte key is derived (AES-256-GCM).
     3. Verify that when ``PART_MISC_ENC_MODE`` is unset or set to any other value, a 16-byte
        key is derived (SM4-GCM).
     4. Confirm that the HSM_FW (``hsm_fw_encrypt``), keyimage (``keyimg_encrypt``), and
        IVF (``ivf_encrypt``) key use cases always derive a 32-byte key, regardless of
        ``PART_MISC_ENC_MODE``.
     5. Open ``pack_flash_img.py`` and verify the algorithm selection matches the derived key length.


.. test-case:: KMS-based encryption key derivation for NOR-Flash firmware images - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_13
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_13
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_13
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``kms_keyderive_mcu.py`` for the version under review.
                  2. Ensure the customer ``kms_key.cfg`` file is available for inspection.
                  3. Ensure the image encryption structure documentation is available.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``kms_keyderive_mcu.py`` to confirm that distinct KMS PBDP-derived encryption
                 keys are used for each of the eight firmware images, and verify the encrypted image
                 header structure.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``kms_keyderive_mcu.py`` and verify that the following key use case IDs each have a
        dedicated handler: ``mcuencrypt_keyinfo``, ``sblencrypt_keyinfo``, ``sbl_r_encrypt_keyinfo``,
        ``splencrypt_keyinfo``, ``fptencrypt_keyinfo``, ``hsmfwencrypt_keyinfo``,
        ``keyimgencrypt_keyinfo``, and ``ivfencrypt_keyinfo``.
     2. Confirm that each handler reads ``kms_service``, ``slot_name``, and ``context`` from the
        corresponding section of the customer ``kms_key.cfg``.
     3. Verify that each key use case calls the KMS PBDP service independently to derive its key.
     4. Open the image encryption documentation and confirm the encrypted binary structure:
        ``[encrypted_header | header_iv | CMAC] + [encrypted_code | code_iv | GMAC]``.
     5. Confirm that this derivation only occurs when ``PART_BUILD_WITH_KMS_KEYS=y``.


.. test-case:: AVB partition signing via KMS-integrated avbtool - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_14
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_14
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_14
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``avbtool.py`` (KMS-integrated) and ``pack_avb_img.sh``
                     for the version under review.
                  2. Ensure the standard SDK ``avbtool`` is also accessible for comparison.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``avbtool.py`` and ``pack_avb_img.sh`` to confirm that the KMS-integrated
                 avbtool is used for AVB signing in KMS mode, and the standard SDK avbtool is
                 used in local mode.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``pack_avb_img.sh`` and verify that the script checks ``PART_BUILD_WITH_KMS_KEYS``
        to select the signing tool.
     2. Confirm that when ``PART_BUILD_WITH_KMS_KEYS=y``, the KMS-integrated ``avbtool.py``
        is invoked for signing ``boot_a.img``, ``system.img``, and ``vbmeta_avb.img``.
     3. Open ``avbtool.py`` and confirm it calls the KMS SW Signing Client (``kms_sign_mcu.py``)
        for RSA-4096 PKCS#1 v1.5 signing with SHA2-256 hashing.
     4. Verify that when ``PART_BUILD_WITH_KMS_KEYS=n``, the standard SDK avbtool is used
        with local OpenSSL keys instead.
     5. Confirm that the ``[boot_sign_keyinfo]`` section of ``kms_key.cfg`` provides the
        key ID for AVB signing in KMS mode.


.. test-case:: Recovery images excluded from KMS pre-signing - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_15
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_15
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_15
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``create_signed_images.py`` for the version under review.
                  2. Ensure the SDK-local signing tool ``mk_hb_img.py`` is accessible for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``create_signed_images.py`` to confirm that recovery image variants
                 are explicitly excluded from the KMS pre-signing image list and are handled
                 by the SDK-local signing path.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``create_signed_images.py`` and locate the internal image list processed during KMS signing.
     2. Confirm that the following recovery images are absent from the KMS pre-signing list:
        ``bl31_r.img``, ``optee_r.img``, ``uboot_r.img``, ``acore_cfg_r.img``, and ``vbmeta_r.img``.
     3. Verify that the primary images ``bl31.img``, ``optee.img``, ``uboot.img``,
        ``acore_cfg.img``, and ``vbmeta.img`` are present in the KMS signing list.
     4. Open the build flow and confirm that the recovery ``_r`` images are signed by the
        SDK-local tool ``mk_hb_img.py`` instead.
     5. Verify that this separation applies only when ``PART_BUILD_WITH_KMS_KEYS=y``.


.. test-case:: Customer KMS configuration resolution from JSON mapping file - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_16
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_16
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_16
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``env_bootstrap.py`` for the version under review.
                  2. Ensure ``kms_config_mapping.json`` located under ``system/security/kms/configs/``
                     is accessible for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``env_bootstrap.py`` to confirm that all customer KMS configuration paths
                 are resolved exclusively from ``kms_config_mapping.json`` without requiring
                 source code modifications to add a new customer.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``env_bootstrap.py`` and locate the ``load_customer_config()`` function.
     2. Verify that all customer-to-config-path mappings are read from ``kms_config_mapping.json``
        located under ``system/security/kms/configs/``.
     3. Confirm that no customer name or path is hard-coded directly in ``env_bootstrap.py``.
     4. Review ``kms_config_mapping.json`` and confirm it contains entries for all supported customers.
     5. Verify that ``env_bootstrap.py`` raises a descriptive ``FileNotFoundError`` if
        ``kms_config_mapping.json`` is not found.
     6. Confirm that adding a new customer requires only a new entry in ``kms_config_mapping.json``
        with no source code changes.


.. test-case:: Recovery key image generation support - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_17
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_17
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_17
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``key_image.sh`` for the version under review.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``key_image.sh`` to confirm that the ``recovery`` command-line argument
                 correctly appends the ``_r`` suffix to the output binary filename and all
                 related internal parameters.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``key_image.sh`` and locate the argument parsing section for the ``recovery`` argument.
     2. Verify that when the ``recovery`` argument is provided, the internal suffix variable is set to ``_r``.
     3. Confirm that the output binary filename becomes ``keyimage_r.bin`` when the ``recovery``
        argument is present.
     4. Confirm that the output binary filename is ``keyimage.bin`` when the ``recovery`` argument
        is absent.
     5. Verify that all internal parameters dependent on the suffix (such as key material filenames,
        intermediate output paths) also reflect the ``_r`` suffix when recovery mode is active.


.. test-case:: Per-component encryption key isolation in KMS mode - Review
   :id: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_18
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_BOOT_REVIEW_18
   :da_status: Approved
   :tags: SYSTEM_SECURITY_BOOT
   :verifies: REQ_SW_SYSTEM_SECURITY_BOOT_18
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of ``kms_keyderive_mcu.py`` for the version under review.
                  2. Ensure the customer ``kms_key.cfg`` configuration file is available for inspection.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review ``kms_keyderive_mcu.py`` and the customer ``kms_key.cfg`` to confirm that
                 each firmware component uses a dedicated, uniquely-named KMS key section ensuring
                 cryptographic isolation between components.
   :owner: TFA2KOR

   **Test Steps**:

     1. Open ``kms_keyderive_mcu.py`` and confirm that each of the following components has its
        own dedicated key use case handler with a unique ``kms_key.cfg`` section reference:
        MCU (``mcuencrypt_keyinfo``), SBL (``sblencrypt_keyinfo``), SBL_r (``sbl_r_encrypt_keyinfo``),
        SPL (``splencrypt_keyinfo``), FPT (``fptencrypt_keyinfo``), HSM_FW (``hsmfwencrypt_keyinfo``),
        keyimage (``keyimgencrypt_keyinfo``), and IVF (``ivfencrypt_keyinfo``).
     2. Open the customer ``kms_key.cfg`` and verify that each of the eight sections listed above
        is present and contains a distinct ``slot_name`` value.
     3. Confirm that no two components share the same ``slot_name`` within ``kms_key.cfg``.
     4. Verify that the ``context`` field in each section is also component-specific.
     5. Confirm that the same per-component key isolation principle is reflected in the local
        key file paths defined in ``secure_env.json`` for the non-KMS mode.
