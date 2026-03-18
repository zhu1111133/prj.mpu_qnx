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
   :da_test_platform: Review
   :da_general_comment: Implemented via PART_BUILD_WITH_KMS_KEYS env var in key_image.sh and sign_secure_boot_images.sh
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria:
   :da_cfr_index: Low

   The build scripts shall support KMS and local key modes, controlled by the
   ``PART_BUILD_WITH_KMS_KEYS`` environment variable (``y`` for KMS ON, ``n`` for local keys).

.. req-sw:: Per-customer key configuration selection.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_02
   :da_safety_integrity: QM
   :derives:
   :da_test_platform: Review
   :da_general_comment: Implemented via -P argument and RB_CUSTOMER_NAME in key_image.sh
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria:
   :da_cfr_index: Low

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
   :da_test_platform: Review
   :da_general_comment: Implemented via kms_keyderive_mcu.py / do_key_deriving_kms("keystore_encrypt") in key_image.sh
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria:
   :da_cfr_index: Low

   The key image generation script shall derive the keystore encryption key by calling
   the KMS PBDP service (``do_key_deriving_kms("keystore_encrypt")``) when
   ``PART_BUILD_WITH_KMS_KEYS=y``, using the slot name and context from
   ``[keystore_keyinfo]`` in the customer's ``kms_key.cfg``.

.. req-sw:: Use local key files when KMS mode is disabled.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_04
   :da_safety_integrity: QM
   :derives:
   :da_test_platform: Review
   :da_general_comment: Implemented in gen_key_material() local key branch in key_image.sh
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria:
   :da_cfr_index: Low

   The key image generation script shall read all key material from local key files
   under ``<customer_base_dir>/keys/`` when ``PART_BUILD_WITH_KMS_KEYS=n``.

.. req-sw:: Sign bootloader images via KMS when KMS mode is enabled.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_05
   :da_safety_integrity: QM
   :derives:
   :da_test_platform: Review
   :da_general_comment: Implemented in sign_secure_boot_images.sh + create_signed_images.py
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria:
   :da_cfr_index: Low

   The secure boot signing script shall sign BL31, OP-TEE, U-Boot, ACFG, and vbmeta
   images using the KMS hardware smartcard (``create_signed_images.py``) when
   ``PART_BUILD_WITH_KMS_KEYS=y``.

.. req-sw:: Skip KMS signing in local/develop mode.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_06
   :da_safety_integrity: QM
   :derives:
   :da_test_platform: Review
   :da_general_comment: Implemented in sign_secure_boot_images.sh early-exit when PART_BUILD_WITH_KMS_KEYS != y
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria:
   :da_cfr_index: Low

   The secure boot signing script shall exit without signing any image when
   ``PART_BUILD_WITH_KMS_KEYS`` is not set to ``y``.

.. req-sw:: Wait for OP-TEE binary availability before signing.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_07
   :da_safety_integrity: QM
   :derives:
   :da_test_platform: Review
   :da_general_comment: Implemented with 300 s polling loop in sign_secure_boot_images.sh
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria:
   :da_cfr_index: Low

   The secure boot signing script shall poll for the OP-TEE binary
   (``optee/debug/tee-pager_v2.bin`` or ``optee/release/tee-pager_v2.bin``) with a
   10-second interval and a maximum wait of 300 seconds before proceeding with signing.

.. req-sw:: Select KMS partition sub-config in KMS mode.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_08
   :da_safety_integrity: QM
   :derives:
   :da_test_platform: Review
   :da_general_comment: Implemented in partitions_kms_wrapper.py setup_partition_config_dir()
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria:
   :da_cfr_index: Low

   The partition configuration wrapper shall select ``sub_config_kms/`` when
   ``PART_BUILD_WITH_KMS_KEYS=y``, and ``sub_config/`` otherwise.

.. req-sw:: Validate KMS-signed images before flash image assembly.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_09
   :da_safety_integrity: QM
   :derives:
   :da_test_platform: Review
   :da_general_comment: Implemented in partitions_kms_wrapper.py validate_kms_signed_images()
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria:
   :da_cfr_index: Low

   The partition configuration wrapper shall verify that all required KMS-signed images
   (``bl31.img``, ``optee.img``, ``uboot.img``, ``acore_cfg.img``) exist in
   ``PRODUCT_IMAGE_DIR`` or its ``img_packages/`` sub-directory before invoking
   ``partitions.py`` in KMS mode.

.. req-sw:: Auto-detect customer KMS configuration file from environment.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_10
   :da_safety_integrity: QM
   :derives:
   :da_test_platform: Review
   :da_general_comment: Implemented via env_bootstrap.set_kms_config_for_customer() in create_signed_images.py and kms_keyderive_mcu.py
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria:
   :da_cfr_index: Low

   The KMS signing and key derivation scripts shall automatically resolve the customer's
   ``kms_key.cfg`` path using ``env_bootstrap.set_kms_config_for_customer()`` based on
   the ``RB_CUSTOMER_NAME`` or ``OEM`` environment variable.

.. req-sw:: Fail the build when KMS signing errors occur.
   :id: REQ_SW_SYSTEM_SECURITY_BOOT_11
   :da_safety_integrity: QM
   :derives:
   :da_test_platform: Review
   :da_general_comment: Implemented in the signing summary section of sign_secure_boot_images.sh
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria:
   :da_cfr_index: Low

   The secure boot signing script shall exit with a non-zero return code and print a
   signing summary (total, successful, failed) when any image signing operation fails
   in KMS mode.
