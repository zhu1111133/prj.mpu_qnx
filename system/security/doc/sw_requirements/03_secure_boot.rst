.. _03_secure_boot:

03. Secure Boot Build Script Requirements
==========================================

The following chapter describes the software requirements for the Secure Boot build
scripts introduced in **MPCGIV-13248** to support Plant container image generation
with KMS (Key Management Service) interaction.

The feature covers three areas:

* **Key Image Generation** (``key_image.sh``) – builds the binary key image with AES/SM4/RSA/ECC
  keys, optionally deriving encryption keys from KMS instead of local key files.
* **Secure Boot Image Signing** (``sign_secure_boot_images.sh`` + ``create_signed_images.py``) –
  signs bootloader partition images (BL31, OP-TEE, U-Boot, ACFG, vbmeta) via KMS hardware
  smartcard.
* **Partition Configuration Selection** (``partitions_kms_wrapper.py``) – selects the correct
  partition JSON sub-config directory (``sub_config_kms`` vs ``sub_config``) based on the KMS
  build mode.

Reference Documentation
------------------------

* `JIRA: MPCGIV-13248 <https://rb-tracker.bosch.com/tracker/browse/MPCGIV-13248>`_
* `KMS Secure Boot Flow <../../kms/docs/secureboot_doc/KMS_SECURE_BOOT_FLOW.md>`_
* `KMS Image Build Reference Table <../../kms/docs/secureboot_doc/KMS_IMAGE_BUILD_REFERENCE_TABLE.md>`_
* `Key Image Generation Guide <../../keyimage/KMS_KEY_IMAGE_GENERATION_GUIDE_DOCUPEDIA_V2.confluence>`_

.. req-sw:: KMS build mode selection via environment variable.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented via PART_BUILD_WITH_KMS_KEYS env var in key_image.sh and sign_secure_boot_images.sh
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Set PART_BUILD_WITH_KMS_KEYS=y. Run key_image.sh and sign_secure_boot_images.sh.
      Verify KMS mode is active in the build logs.
      Method 2: Set PART_BUILD_WITH_KMS_KEYS=n. Verify local key mode is used and no KMS calls are made.
   :da_cfr_index: Low
   :da_req_category: REQ

   The build scripts shall support KMS and local key modes, controlled by the
   ``PART_BUILD_WITH_KMS_KEYS`` environment variable (``y`` for KMS ON, ``n`` for local keys).

.. req-sw:: Per-customer key configuration selection.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented via -P argument and RB_CUSTOMER_NAME in key_image.sh
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Run key_image.sh -P cpj_nissan. Verify customer/cpj_nissan key directory is selected in logs.
      Method 2: Export RB_CUSTOMER_NAME=cpj_msil without -P flag. Verify fallback to environment variable.
      Method 3: Remove -P and unset RB_CUSTOMER_NAME. Verify the default ppj_fvg4 customer is used.
   :da_cfr_index: Low
   :da_req_category: REQ

   The key image generation script shall resolve the active customer from the ``-P``
   command-line argument, falling back to ``RB_CUSTOMER_NAME`` environment variable,
   ``customer.conf``, or the default ``ppj_fvg4``, and shall select the corresponding
   key directory (``platform/`` or ``customer/<name>/``) accordingly.

   Supported customers: ``ppj_fvg4``, ``cpj_nissan``, ``cpj_msil``, ``cpj_isuzu``,
   ``cpj_byd``, ``cpj_chery``, ``cpj_ghac``, ``cpj_gwm``, ``cpj_jetour``.

.. req-sw:: Derive keystore encryption key from KMS in KMS mode.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented via kms_keyderive_mcu.py / do_key_deriving_kms("keystore_encrypt") in key_image.sh
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Set PART_BUILD_WITH_KMS_KEYS=y and run key_image.sh.
      Verify in the build log that the keystore encryption key is derived via the PBDP service
      using the slot name and context from [keystore_keyinfo] in the customer's kms_key.cfg.
   :da_cfr_index: Low
   :da_req_category: REQ

   The key image generation script shall derive the keystore encryption key by calling
   the KMS PBDP service (``do_key_deriving_kms("keystore_encrypt")``) when
   ``PART_BUILD_WITH_KMS_KEYS=y``, using the slot name and context from
   ``[keystore_keyinfo]`` in the customer's ``kms_key.cfg``.

.. req-sw:: Use local key files when KMS mode is disabled.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented in gen_key_material() local key branch in key_image.sh
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Set PART_BUILD_WITH_KMS_KEYS=n and run key_image.sh.
      Verify that all key material is read from local files under <customer_base_dir>/keys/
      and no KMS PBDP service calls are made.
   :da_cfr_index: Low
   :da_req_category: REQ

   The key image generation script shall read all key material from local key files
   under ``<customer_base_dir>/keys/`` when ``PART_BUILD_WITH_KMS_KEYS=n``.

.. req-sw:: Sign bootloader images via KMS when KMS mode is enabled.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_05
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented in sign_secure_boot_images.sh + create_signed_images.py
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Set PART_BUILD_WITH_KMS_KEYS=y and run the full build.
      Verify bl31.img, optee.img, uboot.img, acore_cfg.img, and vbmeta.img are signed using
      RSA-4096 PKCS#1 v1.5 via the KMS hardware smartcard.
      Check the signing summary log for 5 successful operations.
   :da_cfr_index: Low
   :da_req_category: REQ

   The secure boot signing script shall sign BL31, OP-TEE, U-Boot, ACFG, and vbmeta
   images using the KMS hardware smartcard (``create_signed_images.py``) when
   ``PART_BUILD_WITH_KMS_KEYS=y``.

.. req-sw:: Skip KMS signing in local/develop mode.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_06
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented in sign_secure_boot_images.sh early-exit when PART_BUILD_WITH_KMS_KEYS != y
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Run sign_secure_boot_images.sh without setting PART_BUILD_WITH_KMS_KEYS,
      or with PART_BUILD_WITH_KMS_KEYS=n.
      Verify the script exits immediately with code 0 and no signing operations are performed.
   :da_cfr_index: Low
   :da_req_category: REQ

   The secure boot signing script shall exit without signing any image when
   ``PART_BUILD_WITH_KMS_KEYS`` is not set to ``y``.

.. req-sw:: Wait for OP-TEE binary availability before signing.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_07
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented with 300 s polling loop in sign_secure_boot_images.sh
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Delay the OP-TEE build step artificially. Verify the signing script polls
      every 10 seconds for tee-pager_v2.bin in both optee/debug/ and optee/release/ paths.
      Confirm the maximum wait of 300 seconds is enforced before the script proceeds or times out.
   :da_cfr_index: Low
   :da_req_category: REQ

   The secure boot signing script shall poll for the OP-TEE binary
   (``optee/debug/tee-pager_v2.bin`` or ``optee/release/tee-pager_v2.bin``) with a
   10-second interval and a maximum wait of 300 seconds before proceeding with signing.

.. req-sw:: Select KMS partition sub-config in KMS mode.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_08
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented in partitions_kms_wrapper.py setup_partition_config_dir()
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Set PART_BUILD_WITH_KMS_KEYS=y and run the partition build step.
      Verify in the log output that sub_config_kms/ is selected as the partition JSON directory.
      Method 2: Set PART_BUILD_WITH_KMS_KEYS=n. Verify sub_config/ is selected instead.
   :da_cfr_index: Low
   :da_req_category: REQ

   The partition configuration wrapper shall select ``sub_config_kms/`` when
   ``PART_BUILD_WITH_KMS_KEYS=y``, and ``sub_config/`` otherwise.

.. req-sw:: Validate KMS-signed images before flash image assembly.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_09
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented in partitions_kms_wrapper.py validate_kms_signed_images()
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Set PART_BUILD_WITH_KMS_KEYS=y and run the build with all required KMS-signed images
      present in PRODUCT_IMAGE_DIR or its img_packages/ sub-directory.
      Verify partitions.py is invoked successfully.
      Method 2: Remove bl31.img or optee.img. Verify the build fails with a missing image error
      before invoking partitions.py.
   :da_cfr_index: Low
   :da_req_category: REQ

   The partition configuration wrapper shall verify that all required KMS-signed images
   (``bl31.img``, ``optee.img``, ``uboot.img``, ``acore_cfg.img``) exist in
   ``PRODUCT_IMAGE_DIR`` or its ``img_packages/`` sub-directory before invoking
   ``partitions.py`` in KMS mode.

.. req-sw:: Auto-detect customer KMS configuration file from environment.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_10
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented via env_bootstrap.set_kms_config_for_customer() in create_signed_images.py and kms_keyderive_mcu.py
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Export OEM=cpj_msil and run create_signed_images.py.
      Verify kms_key_cpj_msil.cfg is automatically resolved via kms_config_mapping.json without a manual
      KMS_KEY_CFG_PATH export.
      Method 2: Export RB_CUSTOMER_NAME=cpj_isuzu and run kms_keyderive_mcu.py.
      Verify the correct customer cfg is loaded automatically.
   :da_cfr_index: Low
   :da_req_category: REQ

   The KMS signing and key derivation scripts shall automatically resolve the customer's
   ``kms_key.cfg`` path using ``env_bootstrap.set_kms_config_for_customer()`` based on
   the ``RB_CUSTOMER_NAME`` or ``OEM`` environment variable.

.. req-sw:: Fail the build when KMS signing errors occur.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_11
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented in the signing summary section of sign_secure_boot_images.sh
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Simulate a signing failure for one image in KMS mode.
      Verify the build exits with a non-zero return code.
      Verify the signing summary output lists the total number of images, the number of successful
      signings, and the number of failures.
   :da_cfr_index: Low
   :da_req_category: REQ

   The secure boot signing script shall exit with a non-zero return code and print a
   signing summary (total, successful, failed) when any image signing operation fails
   in KMS mode.

.. req-sw:: FIPS encryption mode selection for firmware images.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_12
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented via PART_MISC_ENC_MODE env var in kms_keyderive_mcu.py and pack_flash_img.py
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Set PART_MISC_ENC_MODE=fips and run the build.
      Verify SBL, SPL, and MCU firmware images are encrypted with AES-256-GCM (32-byte key).
      Method 2: Set PART_MISC_ENC_MODE=default or leave unset.
      Verify SBL, SPL, and MCU firmware images are encrypted with SM4-GCM (16-byte key).
      Note: HSM_FW, keyimage, and IVF always use AES-256-GCM regardless of PART_MISC_ENC_MODE.
   :da_cfr_index: Low
   :da_req_category: REQ

   The build system shall select the encryption algorithm and key length for SBL, SPL, and MCU
   firmware images based on the ``PART_MISC_ENC_MODE`` environment variable:
   ``fips`` selects AES-256-GCM (32-byte key); any other value or unset selects SM4-GCM (16-byte key).
   HSM_FW, keyimage, and IVF shall always use AES-256-GCM with a 32-byte key.

.. req-sw:: KMS-based encryption key derivation for NOR-Flash firmware images.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_13
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented via kms_keyderive_mcu.py do_key_deriving_kms() in pack_flash_img.py
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Set PART_BUILD_WITH_KMS_KEYS=y and run a full build.
      Verify in the build log that encryption keys are derived via the PBDP service for
      MCU (mcuencrypt_keyinfo), SBL (sblencrypt_keyinfo), SBL_r (sbl_r_encrypt_keyinfo),
      SPL (splencrypt_keyinfo), FPT (fptencrypt_keyinfo), HSM_FW (hsmfwencrypt_keyinfo),
      keyimage (keyimgencrypt_keyinfo), and IVF (ivfencrypt_keyinfo).
      Method 2: Inspect the generated deploy/ images using a hex editor and confirm the
      encrypted header structure: [encrypted_header | header_iv | CMAC] + [encrypted_code | code_iv | GMAC].
   :da_cfr_index: Low
   :da_req_category: REQ

   When ``PART_BUILD_WITH_KMS_KEYS=y``, the build system shall derive distinct encryption keys
   for MCU, SBL, SBL_r, SPL, FPT, HSM_FW, keyimage, and IVF images from the KMS PBDP service
   using the slot name and context configured in the respective sections of the customer's
   ``kms_key.cfg``.

.. req-sw:: AVB partition signing via KMS-integrated avbtool.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_14
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented in system/security/kms/script/avbtool.py and pack_avb_img.sh
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Set PART_BUILD_WITH_KMS_KEYS=y and run the build.
      Verify that boot_a.img, system.img, and vbmeta_avb.img are signed using the KMS-integrated
      avbtool.py (SHA2-256 + RSA-4096 PKCS#1 v1.5 via ESCRYPT SW Signing Client).
      Method 2: Set PART_BUILD_WITH_KMS_KEYS=n. Verify the standard SDK avbtool is used
      with local OpenSSL keys for AVB signing.
   :da_cfr_index: Low
   :da_req_category: REQ

   When ``PART_BUILD_WITH_KMS_KEYS=y``, the boot, system, and vbmeta_avb partitions shall be
   signed using the KMS-integrated ``avbtool.py`` with SHA2-256 hashing and RSA-4096 PKCS#1 v1.5
   signatures via the KMS SW Signing Client. When KMS mode is disabled, the standard SDK avbtool
   with local OpenSSL keys shall be used.

.. req-sw:: Recovery images excluded from KMS pre-signing.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_15
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented by omitting _r images from create_signed_images.py internal image list
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Run a KMS build. Inspect the signing log produced by create_signed_images.py.
      Verify that bl31_r.img, optee_r.img, uboot_r.img, acore_cfg_r.img, and vbmeta_r.img
      are not included in the KMS pre-signing step.
      Verify these recovery images are produced by the SDK-local signing path instead.
   :da_cfr_index: Low
   :da_req_category: REQ

   Recovery bootloader images (``bl31_r``, ``optee_r``, ``uboot_r``, ``acore_cfg_r``, ``vbmeta_r``)
   shall be excluded from the KMS pre-signing step in ``create_signed_images.py`` and shall
   be signed by the SDK-local tool (``mk_hb_img.py``) instead.

.. req-sw:: Customer KMS configuration resolution from JSON mapping file.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_16
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented in env_bootstrap.py load_customer_config() via kms_config_mapping.json
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Add a new customer entry to kms_config_mapping.json.
      Run env_bootstrap.set_kms_config_for_customer() with the new customer name.
      Verify the correct kms_key.cfg path is resolved without any source code modification.
      Method 2: Remove kms_config_mapping.json and verify the build fails with a descriptive
      FileNotFoundError.
   :da_cfr_index: Low
   :da_req_category: REQ

   The ``env_bootstrap.py`` module shall resolve all customer KMS configuration file paths
   (``kms_key.cfg``) exclusively from the ``kms_config_mapping.json`` file located under
   ``system/security/kms/configs/``, enabling new customer onboarding without source code changes.

.. req-sw:: Recovery key image generation support.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_17
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented via 'recovery' CLI argument and rec_suffix in key_image.sh
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Run key_image.sh with the 'recovery' argument and PART_BUILD_WITH_KMS_KEYS=y.
      Verify the output file is named keyimage_r.bin and the key image content reflects
      the recovery slot configuration.
      Method 2: Run key_image.sh without the 'recovery' argument.
      Verify the output file is named keyimage.bin.
   :da_cfr_index: Low
   :da_req_category: REQ

   The key image generation script shall support a ``recovery`` command-line argument that
   appends the suffix ``_r`` to the output binary filename (``keyimage_r.bin``) and to
   all related internal parameters, enabling generation of a dedicated recovery slot key image.

.. req-sw:: Per-component encryption key isolation in KMS mode.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_18
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented via distinct kms_key.cfg sections per component in kms_keyderive_mcu.py
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Inspect the customer kms_key.cfg. Verify that each firmware component
      (MCU, SBL, SBL_r, SPL, FPT, HSM_FW, keyimage, IVF) has a dedicated configuration section
      with a unique KMS slot name.
      Method 2: Run a KMS build and compare derived keys for two different components.
      Verify the keys are distinct (no two components share the same derived key material).
   :da_cfr_index: Low
   :da_req_category: REQ

   Each firmware component (MCU, SBL, SBL_r, SPL, FPT, HSM_FW, keyimage, IVF) shall use a
   dedicated encryption key derived from its own named section in ``kms_key.cfg``
   (e.g. ``[mcuencrypt_keyinfo]``, ``[sblencrypt_keyinfo]``), ensuring cryptographic isolation
   between firmware components in both KMS and local key modes.

.. req-sw:: OTA container signing and header generation via ECUPKI.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_19
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Implemented in kms_ota_wrapper.py EcupkiKmsWrapper.sign_and_fetch_certificate()
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_feature_name: FEATURE_SYSTEM_SECURITY_BOOT
   :da_test_platform: Review
   :da_verification_criteria: Method 1: Run an OTA container build with KMS mode enabled.
      Verify that the generated update.header is exactly 4096 bytes.
      Verify the header contains: CVC certificate + ECDSA signature (bytes 0x000–0x15E),
      update.zip SHA2-256 hash at offset 0xE00, the AES encryption IV at offset 0xF00,
      and a CRC32 checksum in the final 4 bytes.
      Method 2: Provide a corrupted ECUPKI certificate. Verify the OTA signing step fails
      with a descriptive error and no output file is written.
   :da_cfr_index: Low
   :da_req_category: REQ

   The OTA signing module shall use ECUPKI to fetch the CVC certificate and ECDSA signature
   for the OTA container. The resulting ``update.header`` shall be 4096 bytes, structured as:
   certificate and signature at offset 0x000, update.zip SHA2-256 hash at offset 0xE00,
   AES encryption IV at offset 0xF00, and a CRC32 checksum appended as the final 4 bytes.
