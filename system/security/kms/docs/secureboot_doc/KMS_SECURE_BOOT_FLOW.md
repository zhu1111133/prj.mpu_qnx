═══════════════════════════════════════════════════════════════════
KMS SECURE BOOT SIGNING FLOW
═══════════════════════════════════════════════════════════════════

USAGE:
  export PART_BUILD_WITH_KMS_KEYS=y
  ./build.sh -P ppj_fvg4

AUTO-CONFIGURATION:
  Smartcard authentication and KMS config are AUTO-DETECTED based on -P parameter:
    -P ppj_fvg4    → system/security/kms/keys/platform/kms_key.cfg
    -P cpj_nissan  → system/security/kms/keys/customer/kms_key_cpj_nissan.cfg
    -P cpj_msil    → system/security/kms/keys/customer/kms_key_cpj_msil.cfg
    -P cpj_isuzu   → system/security/kms/keys/customer/kms_key_cpj_isuzu.cfg

  No manual exports needed! (Authentication and KMS_KEY_CFG_PATH are set automatically)

═══════════════════════════════════════════════════════════════════
KEY INTEGRATION POINTS & CHANGES:

1. **Bootloader Signing** (chipcode/j6b_sdk/hbbin/build.sh)
   → Calls: chipcode/j6b_sdk/build_tools/hobot_tools/partition_tools/sign_secure_boot_images.sh
   → Python: system/security/kms/script/create_signed_images.py
   → Signer: system/security/kms/script/mk_hb_img_bosch_adapted.py
   → KMS API: system/security/kms/script/kms_sign/__init__.py::do_rsa_pss_hsm()
   → Output: chipcode/j6b_sdk/out/debug-qnx-64/target/product/*.img

2. **Image Encryption** (chipcode/j6b_sdk/build_tools/hobot_tools/secure_tools/pack_flash_img.py)
   → Encryption tool: system/security/kms/script/kms_keyderive_mcu.py::do_key_deriving_kms()
   → Supported images:
      Mode selection for algo will be based on PART_MISC_ENC_MODE env variable (fips mode: AES-256-GCM, !fips: SM4-GCM)
      • SBL (sbl_encrypt, sbl_r_encrypt) - Default: SM4-GCM (16 bytes) or AES-256-GCM (32 bytes, fips mode)
      • SPL (spl_encrypt) - Default: SM4-GCM (16 bytes) or AES-256-GCM (32 bytes, fips mode)  
      • MCU (mcu_encrypt) - Default: SM4-GCM (16 bytes) or AES-256-GCM (32 bytes, fips mode)
      • FPT (fpt_encrypt) - AES-256 CMAC (always 32 bytes)
      • HSM_FW (hsm_fw_encrypt) - AES-256-GCM (always 32 bytes)
      • Keyimage (keyimg_encrypt) - AES-256-GCM (always 32 bytes)
      • IVF (ivf_encrypt) - AES-256-GCM (always 32 bytes)
   → Key derivation: PBDP or ECUPKI from KMS HSM
   → Fallback: Local key files if KMS unavailable
   → Algorithm selection: Controlled by key_type parameter (SM4-GCM default, AES256 for some images)

3. **HSM Firmware Encryption** (chipcode/j6b_sdk/hbbin/hsm/mk_pkg.sh)
  → **mk_pkg.sh and hb_pack.py are NOT responsible for KMS key derivation or encryption logic.**
  → KMS Mode: All key derivation and encryption is handled BEFORE calling mk_pkg.sh, typically in pack_flash_img.py and kms_keyderive_mcu.py.
  → mk_pkg.sh simply calls hb_pack.py, which packages the firmware using keys that have already been derived (from KMS or local files).
  → Encryption: Uses hsmfwencrypt_keyinfo key from kms_key.cfg (already derived if KMS is enabled)
  → Algorithm: AES-256-GCM (always 32 bytes)
  → **Reference:** See KMS_INTEGRATION_CLARIFICATION.md and README_KMS_INTEGRATION.md for architectural details and rationale.
  → **Note:** hb_pack.py is unchanged for both KMS and local modes; it always consumes pre-derived keys.
    - For KMS ON (PART_BUILD_WITH_KMS_KEYS=y): Keys are derived from KMS config files (e.g., kms_key.cfg, kms_key_<customer>.cfg).
    - For KMS OFF (PART_BUILD_WITH_KMS_KEYS=n): Keys are local (e.g., testkey, efusekey) and NOT from KMS config files; the flow matches the develop branch.

4. **Partition Creation** (build/core/build.sh::build_img())
   → Wrapper: chipcode/j6b_sdk/build_tools/hobot_tools/partition_tools/partitions_kms_wrapper.py
   → Selects config based on PART_BUILD_WITH_KMS_KEYS:
      • KMS ON:  sub_config_kms/*.json (no pre_cmd - images already signed/encrypted)
      • KMS OFF: sub_config/*.json (with pre_cmd - signs/encrypts during partition build)
   → Always delegates to: chipcode/j6b_sdk/build_tools/hobot_tools/partition_tools/partitions.py

5. **AVB Signing** (boot/system partitions)
   → Script: chipcode/j6b_sdk/build_tools/hobot_tools/core/pack_avb_img.sh
   → KMS Mode: system/security/kms/script/avbtool.py (custom KMS integration)
   → Local Mode: chipcode/j6b_sdk/build_tools/hobot_tools/secure_tools/avbtool (SDK default)
   → Functions: pack_avb_boot(), pack_avb_fs(), pack_avb_system(), pack_avb_vbmeta()
   → pack_avb_vbmeta(): checks if vbmeta.img already exists (from KMS pre-sign)
     • If yes → skips rebuild (KMS pre-sign already created it in img_packages/)
     • If no  → builds from vbmeta_boot.img using avbtool (local mode fallback)

═══════════════════════════════════════════════════════════════════
KEY CONFIGURATION:

• Configuration files located at:
  - Platform: system/security/kms/keys/platform/kms_key.cfg
  - Customer-specific: system/security/kms/keys/customer/kms_key_<customer>.cfg

• Config sections for SIGNING:
  [boot_sign_keyinfo]  → RSA key for bootloader signing (bl31, optee, uboot, acfg, vbmeta)
    - sec_boot_sign    → Key ID for smartcard-based RSA signing
  [smartcard_info]     → Smartcard authentication
    - smartcard_pw     → Smartcard PIN (auto-read by create_signed_images.py)
  [ota_sign_keyinfo]   → ECDSA key for OTA container signing (OTA flow only)
  [ota_container_sign] → OTA container key ID

• Config sections for ENCRYPTION (NEW):
  [sblencrypt_keyinfo]     → SBL header encryption key (SM4-GCM default, 16/32 bytes)
  [sbl_r_encrypt_keyinfo]  → Recovery SBL encryption key (SM4-GCM default, 16/32 bytes)
  [splencrypt_keyinfo]     → SPL encryption key (SM4-GCM default, 16/32 bytes)
  [mcuencrypt_keyinfo]     → MCU firmware encryption key (SM4-GCM default, 16/32 bytes)
  [fptencrypt_keyinfo]     → FPT CMAC encryption key (AES-256, always 32 bytes)
  [hsmfwencrypt_keyinfo]   → HSM firmware encryption key (AES-256-GCM, always 32 bytes)
  [keyimgencrypt_keyinfo]  → Key image encryption key (AES-256-GCM, always 32 bytes)
  [ivfencrypt_keyinfo]     → IVF firmware encryption key (AES-256-GCM, always 32 bytes)

• Each encryption section contains:
  - kms_service: PBDP or ECUPKI
  - label: Key derivation label
  - context: Key derivation context

• System automatically detects key algorithm (RSA-2048/3072/4096 or ECDSA) from HSM
• Encryption algorithm and key length:
  - SM4-GCM: Default for SBL/SPL/MCU (Chinese cryptographic standard)
    * PART_MISC_ENC_MODE=default → 16 bytes (SM4-128)
    * PART_MISC_ENC_MODE=fips → 32 bytes (AES-256-GCM instead)
  - AES-256-GCM: Always 32 bytes for HSM_FW, keyimage, IVF
  - AES-256 CMAC: Always 32 bytes for FPT

═══════════════════════════════════════════════════════════════════



┌─────────────────────────────────────────────────────────────────────┐
│                    ./build.sh -P ppj_fvg4                           │
│                 (mpu/prj.mpu_qnx/build.sh)                          │
└───────────────────────────────┬─────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────────┐
│                    build/core/main_build.sh                         │
│  • Sets environment variables                                       │
│  • Configures TARGET_ARCHITECTURE=aarch64                           │
│  • Exports paths: TARGET_DEPLOY_DIR, PRODUCT_IMAGE_DIR              │
└───────────────────────────────┬─────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────────┐
│                  chipcode/j6b_sdk/build.sh                          │
│  • Redirects to: build_tools/hobot_tools/core/build.sh              │
│  • Sources SDK utilities                                            │
└───────────────────────────────┬─────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────────┐
│               chipcode/j6b_sdk/hbbin/build.sh                       │
│                        MAIN ENTRY: all()                            │
└───────────────────────────────┬─────────────────────────────────────┘
                                │
                ┌───────────────┴───────────────┐
                │                               │
                ▼                               ▼
    ┌───────────────────────┐       ┌─────────────────────────┐
    │  Component Build      │       │  Signing Orchestration  │
    │  (Sequential)         │       │  (After Build)          │
    │  + Encryption         │       │                         │
    └───────────────────────┘       └─────────────────────────┘
                │                               │
                ├─► mk_mcubin()                 │
                │   └─► pack_flash_img.py       │
                │       (MCU encryption)        │
                │                               │
                ├─► mk_fpt()                    │
                │   └─► gen_fpt.py              │
                │       └─► pack_flash_img.py   │
                │           (FPT encryption)    │
                │                               │
                ├─► mk_bl31()    ◄──────────────┼─── Reads: bl31.bin
                │   └─► Output: deploy/bl31/    │
                │       bl31.bin (unsigned)     │
                │       → Will be signed later  │
                │                               │
                ├─► mk_acore_cfg() ◄────────────┼─── Reads: *.dtb
                │   └─► Output: deploy/         │
                │       acore_cfg/*.dtb         │
                │       (unsigned)              │
                │       → Will be signed later  │
                │                               │
                ├─► mk_optee()                  │
                │   └─► Output: deploy/optee/   │
                │       tee-pager_v2.bin        │
                │       (unsigned)              │
                │       → Will be signed later  │
                │                               │
                ├─► mk_uboot()                  │
                │   └─► Output: deploy/uboot/   │
                │       u-boot.bin (unsigned)   │
                │       → Will be signed later  │
                │                               │
                ├─► mk_hsm()                    │
                │   └─► mk_pkg_input_key.sh     │
                │       (HSM_FW encryption)     │
                │                               │
                ├─► mk_keyimage()               │
                │   └─► pack_flash_img.py       │
                │       (keyimage encryption)   │
                │                               │
                ├─► mk_ddr()                    │
                ├─► mk_misc()                   │
                │   └─► Contains SBL/SPL        │
                │       └─► pack_flash_img.py   │
                │           (SBL/SPL encrypt)   │
                │                               │
                ├─► mk_scp()                    │
                ├─► mk_r52stl()                 │
                ├─► mk_static_indicator...()    │
                └─► mk_qnxdtb()                 │
                                                │
                                                │
        ┌───────────────────────────────────────┘
        │  Encryption Flow Details (per encrypted image)
        └───────────────────────────────────────┐
                                                │
                                                ▼
                        ┌───────────────────────────────────────────────┐
                        │  pack_flash_img.py::IMAGE_HEADER.__init__()   │
                        │  (chipcode/j6b_sdk/build_tools/hobot_tools/   │
                        │   secure_tools/pack_flash_img.py)             │
                        └───────────────┬───────────────────────────────┘
                                        │
                        ┌───────────────┴───────────────┐
                        │ Check PART_BUILD_WITH_KMS_KEYS│
                        └───┬───────────────────────┬───┘
                            │                       │
                            ▼                       ▼
            ┌───────────────────────────┐   ┌─────────────────────────┐
            │  KMS Encryption Mode      │   │  Local Encryption Mode  │
            │  PART_BUILD...=y          │   │  PART_BUILD...=n        │
            └───────────────┬───────────┘   └─────────┬───────────────┘
                            │                         │
                            ▼                         ▼
            ┌───────────────────────────┐   ┌─────────────────────────┐
            │ Partition → KMS Key Map:  │   │ Read local key file:    │
            │ • sbl → sbl_encrypt       │   │ with open(key_file):    │
            │ • sbl_r → sbl_r_encrypt   │   │   self.header_key =     │
            │ • spl → spl_encrypt       │   │       f.read()          │
            │ • mcu → mcu_encrypt       │   │                         │
            │ • mcuos → mcu_encrypt     │   │ Returns: encryption key │
            │ • keyimage→keyimg_encrypt │   │ (hex string from file)  │
            └───────────────┬───────────┘   │                         │
                            │               │ ⚠️ Local Mode DOES NOT  │
                            ▼               │    call KMS functions!  │
            ┌───────────────────────────────────────────┐            │
            │  do_key_deriving_kms(key_use_case_id)     │            │
            │  (system/security/kms/script/             │            │
            │   kms_keyderive_mcu.py)                   │            │
            │                                           │            │
            │  ⚠️ ONLY for KMS Mode (PART_BUILD...=y)   │            │
            └───────────────┬───────────────────────────┘            │
                            │                                        │
                            ▼                                        │
            ┌───────────────────────────────────────────┐            │
            │  1. Read kms_key.cfg section:             │            │
            │     [<partition>encrypt_keyinfo]           │            │
            │     • kms_service (PBDP/ECUPKI)           │            │
            │     • label (e.g., "spl_encrypt")         │            │
            │     • context (e.g., "horizon_spl")       │            │
            │                                           │            │
            │  2. Check PART_MISC_ENC_MODE:             │            │
            │     • fips → 32 bytes (AES-256-GCM)       │            │
            │     • default → 16 bytes (SM4-GCM)        │            │
            │     Note: SBL/SPL/MCU use SM4 by default  │            │
            │           FPT/HSM_FW/keyimage/IVF always  │            │
            │           use AES-256 (32 bytes)          │            │
            │                                           │            │
            │  3. Derive key from KMS HSM:              │            │
            │     • Connect to smartcard                │            │
            │     • PBDP/ECUPKI protocol                │            │
            │     • Return derived key (hex string)     │            │
            │     self.header_key = key_hex             │            │
            └───────────────┬───────────────────────────┘            │
                            │                                        │
                            └───────────┬────────────────────────────┘
                                        │
                                        │ Both modes now have self.header_key
                                        │ (from KMS HSM or local file)
                                        │
                                        ▼
                        ┌───────────────────────────────────────────┐
                        │  IMAGE_HEADER.to_img() - Encryption       │
                        │  (Both KMS and Local modes use same flow) │
                        └───────────────┬───────────────────────────┘
                                        │
                                        ▼
                        ┌───────────────────────────────────────────┐
                        │  1. Generate random code encryption key   │
                        │     code_key = random(16/32 bytes)        │
                        │     code_iv = random(12 bytes)            │
                        │                                           │
                        │  2. Encrypt image code/data:              │
                        │     encrypted_code = encrypt_img(         │
                        │       algorithm: AES/SM4-GCM,             │
                        │       key: code_key,                      │
                        │       iv: code_iv)                        │
                        │                                           │
                        │  3. Encrypt code_key with header_key:     │
                        │     (header_key from KMS or local file)   │
                        │     Generate header_iv = random(12 bytes) │
                        │     encrypted_header = encrypt_img(       │
                        │       header,                             │
                        │       key: self.header_key,  ← KMS/Local │
                        │       iv: header_iv)                      │
                        │                                           │
                        │  4. Build final image structure:          │
                        │     [encrypted_header | header_iv | CMAC] │
                        │     [encrypted_code | code_iv | GMAC]     │
                        └───────────────┬───────────────────────────┘
                                        │
                                        ▼
                        ┌───────────────────────────────────────────┐
                        │  Encryption Output (per image):           │
                        │                                           │
                        │  • MCU.img (encrypted firmware)           │
                        │  • FPT.img (encrypted with CMAC)          │
                        │  • HSM_FW packages (encrypted)            │
                        │  • keyimage.img (encrypted)               │
                        │  • SBL.img, SPL.img (encrypted)           │
                        │  • IVF.img (encrypted)                    │
                        │                                           │
                        │  All stored in: deploy/ directory         │
                        │                                           │
                        │  ⚠️ These encrypted images are DIFFERENT  │
                        │     from bootloader images (bl31, optee)  │
                        │     and do NOT go through signing flow    │
                        └───────────────┬───────────────────────────┘
                                        │
                                        │ These encrypted images
                                        │ feed into PATH 1 below ─────────────┐
                                        │                                     │
                                        │                                     │

    ┌───────────────────────────────────────────────────────────────┐
    │  Meanwhile: Unsigned bootloader binaries also built in        │
    │  Component Build Phase (parallel with encryption):            │
    │  • mk_bl31() → deploy/bl31/bl31.bin (unsigned)                │
    │  • mk_optee() → deploy/optee/tee-pager_v2.bin (unsigned)      │
    │  • mk_uboot() → deploy/uboot/u-boot.bin (unsigned)            │
    │  • mk_acore_cfg() → deploy/acore_cfg/*.dtb (unsigned)         │
    └───────────────────────────────────────────────────────────────┘
                                ▼
                        ┌───────────────────────────────────────┐
                        │  sign_secure_boot_images()            │
                        │  (chipcode/j6b_sdk/hbbin/build.sh)    │
                        │                                       │
                        │  ✅ ONLY called when KMS=y:           │
                        │  if [ "${PART_BUILD_WITH_KMS_KEYS}"  │
                        │       != "y" ]; then return 0; fi     │
                        │                                       │
                        │  Signs: BL31, OPTEE, UBOOT, ACFG,    │
                        │         VBMETA (via KMS smartcard)    │
                        │                                       │
                        │  Does NOT sign encrypted firmware:    │
                        │  MCU, FPT, HSM_FW, keyimage, SBL, SPL │
                        └───────────────┬───────────────────────┘
                                        │
                                        ▼
                        ┌───────────────────────────────────────────────────────────┐
                        │  sign_secure_boot_images.sh                               │
                        │  (chipcode/j6b_sdk/build_tools/hobot_tools/              │
                        │   partition_tools/sign_secure_boot_images.sh)             │
                        │  • Bash orchestrator: always KMS mode (hardcoded)         │
                        │  • Checks kms_lib available (Docker build required)       │
                        │  • PIN auto-read from kms_key.cfg (no manual export)      │
                        │  • OEM from ${RB_CUSTOMER_NAME:-ppj_fvg4}                 │
                        └───────────────┬───────────────────────────────────────────┘
                                        │
                        ┌───────────────┴──────────────────────────┐
                        │  Shell loops through 10 image names:     │
                        │  • bl31, bl31_r, optee, optee_r           │
                        │  • uboot, uboot_r, acfg, acfg_r          │
                        │  • vbmeta, vbmeta_r                       │
                        │                                           │
                        │  Each iteration calls:                    │
                        │  python3 create_signed_images.py          │
                        │    --deploy_path <deploy>                 │
                        │    --image_path <product>                 │
                        │    --oem ppj_fvg4                         │
                        │    --image_name <image>  (ignored by py!) │
                        │                                           │
                        │  ⚠️ IMPORTANT BEHAVIOR:                  │
                        │  create_signed_images.py has its OWN     │
                        │  internal image_list and IGNORES the      │
                        │  --image_name arg:                        │
                        │  image_list = ["bl31","optee","uboot",  │
                        │               "acfg","vbmeta"]           │
                        │  → _r variants receive img_cfg=None      │
                        │    → Gracefully skipped (return 0)       │
                        └───────────────┬──────────────────────────┘
                                        │
                        ┌───────────────┴───────────────────────┐
                        │ create_signed_images.py               │
                        │ (system/security/kms/script/          │
                        │  create_signed_images.py)             │
                        │ • Exits code 1 if KMS_ENABLED=False   │
                        │ • Auto-reads PIN from kms_key.cfg     │
                        │   [smartcard_info] → smartcard_pw     │
                        │ • Auto-reads KEY_ID from kms_key.cfg  │
                        │   [boot_sign_keyinfo] → sec_boot_sign │
                        │ • Uses env_bootstrap.py for config    │
                        └───────────────┬───────────────────────┘
                                        │
                        ┌───────────────┴───────────────────────────────────────────┐
                        │ Tool Selection (based on PART_BUILD_WITH_KMS_KEYS)        │
                        └───┬───────────────────────────────────────────────────┬───┘
                            │                                                   │
                            ▼                                                   ▼
            ┌───────────────────────────────────────┐   ┌─────────────────────────────────────┐
            │  mk_hb_img_bosch_adapted.py           │   │  mk_hb_img.py                       │
            │  (KMS/HSM Mode)                       │   │  (Local Dev Mode)                   │
            │  system/security/kms/script/          │   │  chipcode/j6b_sdk/build_tools/      │
            │  mk_hb_img_bosch_adapted.py           │   │  hobot_tools/secure_tools/          │
            │                                       │   │  mk_hb_img.py                       │
            │  PART_BUILD_WITH_KMS_KEYS=y           │   │  PART_BUILD_WITH_KMS_KEYS=n         │
            └───────────────────────────────────────┘   └─────────────────────────────────────┘
                            │                                                   │
                            ▼                                                   ▼
            ┌───────────────────────────────────────┐   ┌─────────────────────────────────────┐
            │ • Calls: do_rsa_pss_hsm()             │   │ • Read local .pem key               │
            │   (kms_sign/__init__.py)              │   │ • Sign with OpenSSL                 │
            │ • Connect to smartcard via HSM        │   │ • Build image locally               │
            │ • Authenticate with configured PIN    │   │                                     │
            │ • SHA-256 hash + RSA-PSS sign         │   │                                     │
            │ • Returns 256/384/512-byte signature  │   │                                     │
            │   (auto-detects RSA-2048/3072/4096)   │   │                                     │
            └───────────────────────────────────────┘   └─────────────────────────────────────┘
                            │                               │
                            └───────────────┬───────────────┘
                                            │
                                            ▼
                            ┌───────────────────────────────────────────┐
                            │  Intermediate Output:                     │
                            │  Secure Boot Images (KMS pre-signed)      │
                            │  chipcode/j6b_sdk/out/debug-qnx-64/       │
                            │  target/product/img_packages/             │
                            │  • bl31.img    (512B RSA sig, BL31)       │
                            │  • optee.img   (512B RSA sig, BL32)       │
                            │  • uboot.img   (512B RSA sig, BL33)       │
                            │  • acore_cfg.img (ext header + hashes)    │
                            │  • vbmeta.img  (AVB meta, SHA256_RSA4096) │
                            │                                           │
                            │  ⚠️ Note: _r variants NOT separately      │
                            │  created - gracefully skipped (None       │
                            │  config → return 0) by Python script      │
                            └───────────────┬───────────────────────────┘
                                            │
                                            │ These signed images
                                            │ feed into PATH 2 below ─────────────┐
                                            │                                     │
                    ┌───────────────────────┴────────────────────────────┐       │
                    │  Continue to Image Packaging (GPT Creation)        │       │
                    └───────────────────────┬────────────────────────────┘       │
                                            │                                    │
                                            ▼
                    ┌──────────────────────────────────────────────────────┐
                    │  build/core/build.sh::build_img() calls:            │
                    │  chipcode/j6b_sdk/build_tools/hobot_tools/          │
                    │  partition_tools/partitions_kms_wrapper.py          │
                    └───────────────────────┬──────────────────────────────┘
                                            │
                    ┌───────────────────────┴──────────────────────────────┐
                    │  KMS Wrapper Logic                                   │
                    │  • Check PART_BUILD_WITH_KMS_KEYS env variable       │
                    │  • Select config directory:                          │
                    │    - sub_config_kms/ (if KMS=y, no pre_cmd)          │
                    │    - sub_config/ (if KMS=n, with pre_cmd)            │
                    │  • Validate signed images exist (if KMS=y)           │
                    └───────────────────────┬──────────────────────────────┘
                                            │
                                            ▼
                    ┌──────────────────────────────────────────────────────┐
                    │  Wrapper calls: partitions.py (original tool)        │
                    │  chipcode/j6b_sdk/build_tools/hobot_tools/           │
                    │  partition_tools/partitions.py                       │
                    └───────────────────────┬──────────────────────────────┘
                                            │
                    ┌───────────────────────┴──────────────────────────────┐
                    │  partitions.py reads partition config JSON:          │
                    │  • sub_config_kms/*.json (KMS mode - NO pre_cmd)     │
                    │  • sub_config/*.json (Local mode - WITH pre_cmd)     │
                    └───────────────────────┬──────────────────────────────┘
                                            │
                                            ▼
                    ┌─────────────────────────────────────────────────┐
                    │  boot_a Partition Build (partitions.py)         │
                    │  • Execute post_cmd:                            │
                    │    chipcode/j6b_sdk/build_tools/hobot_tools/    │
                    │    partition_tools/pack_avb_img.sh boot boot    │
                    └───────────────────────┬─────────────────────────┘
                                            │
                                            ▼
                    ┌─────────────────────────────────────────────────┐
                    │  pack_avb_img.sh                                │
                    │  (AVB Signing for boot/system partitions)       │
                    │  chipcode/j6b_sdk/build_tools/hobot_tools/      │
                    │  partition_tools/pack_avb_img.sh                │
                    └───────────────────────┬─────────────────────────┘
                                            │
                    ┌───────────────────────┴─────────────────────────┐
                    │  Check PART_BUILD_WITH_KMS_KEYS                 │
                    └───┬───────────────────────────────────────┬─────┘
                        │                                       │
                        ▼                                       ▼
        ┌───────────────────────────────┐   ┌─────────────────────────────────┐
        │  KMS Mode (PART_BUILD...=y)   │   │  Local Mode (PART_BUILD...=n)   │
        └───────────────┬───────────────┘   └─────────────┬───────────────────┘
                        │                                   │
                        ▼                                   ▼
        ┌───────────────────────────────┐   ┌─────────────────────────────────┐
        │ AVBTOOL_CMD=                  │   │ AVBTOOL_CMD=                    │
        │  python3                      │   │  python3                        │
        │  system/security/kms/script/  │   │  chipcode/j6b_sdk/build_tools/  │
        │  avbtool.py                   │   │  hobot_tools/secure_tools/      │
        │                               │   │  avbtool                        │
        │ KMS_SIGNING_PARAMS=           │   │                                 │
        │  --pincode ${SMARTCARD_PIN}   │   │ KMS_SIGNING_PARAMS=             │
        │  --key_id ${KMS_KEY_ID}       │   │  --signing_helper_with_files    │
        │                               │   │  avb_pack.sh                    │
        └───────────────┬───────────────┘   └─────────────┬───────────────────┘
                        │                                   │
                        ▼                                   ▼
        ┌───────────────────────────────┐   ┌─────────────────────────────────┐
        │ KMS avbtool.py                │   │ SDK avbtool                     │
        │ system/security/kms/script/   │   │ chipcode/j6b_sdk/build_tools/   │
        │ avbtool.py                    │   │ hobot_tools/secure_tools/       │
        │ • add_hash_footer             │   │ avbtool                         │
        │ • add_hashtree_footer         │   │ • add_hash_footer               │
        │ • make_vbmeta_image           │   │ • add_hashtree_footer           │
        │                               │   │ • make_vbmeta_image             │
        └───────────────┬───────────────┘   └─────────────┬───────────────────┘
                        │                                   │
                        ▼                                   ▼
        ┌───────────────────────────────┐   ┌─────────────────────────────────┐
        │ RSAPublicKey.sign()           │   │ Calls signing_helper:           │
        │ (in KMS avbtool.py)           │   │ avb_pack.sh → hb_avb.py         │
        └───────────────┬───────────────┘   └─────────────┬───────────────────┘
                        │                                   │
                        ▼                                   ▼
        ┌───────────────────────────────┐   ┌─────────────────────────────────┐
        │ sign_with_kms()               │   │ openssl rsautl -sign            │
        │ (kms_sign/__init__.py)        │   │ (uses local AVB key)            │
        └───────────────┬───────────────┘   └─────────────────────────────────┘
                        │
                        ▼
        ┌───────────────────────────────┐
        │ get_signature_by_             │
        │ swsigningclient()             │
        │ (kms_sign_mcu.py)             │
        │ • Reads [boot_sign_keyinfo]   │
        │   from config file            │
        │ • Hash algo: SHA2_256         │
        │ • Padding: PKCS_V1_5          │
        └───────────────┬───────────────┘
                        │
                        ▼
        ┌───────────────────────────────┐
        │ ESCRYPT SW Signing Client     │
        │ Library                       │
        │ • init_swsigning_client()     │
        │ • setTokenPasswd()            │
        │ • signHashBinary()            │
        │   - hash_algo: SHA2_256       │
        │   - padding: PKCS_V1_5        │
        │ • Smartcard/HSM signing       │
        └───────────────┬───────────────┘
                        │
                        └───────────────────────────────────┐
                                                            │
                                                            ▼
                            ┌───────────────────────────────────────────────────────┐
                            │  Final Output: All Build Artifacts                    │
                            └───────────────────────────────────────────────────────┘
                                                                                    │
                            ┌───────────────────────────────────────────────────────┤
                            │  PATH 1: chipcode/j6b_sdk/deploy/                     │◄─┘
                            │  (Encrypted Firmware Images)                          │
                            │                                                       │
                            │  • MCU.img (encrypted MCU firmware)                   │
                            │  • FPT.img (encrypted Flash Partition Table)          │
                            │  • HSM_FW/ (encrypted HSM firmware packages)          │
                            │  • keyimage.img (encrypted key image)                 │
                            │  • SBL.img, SPL.img (encrypted bootloaders)           │
                            │  • IVF.img (encrypted IVF firmware)                   │
                            │                                                       │
                            │  Note: These are encrypted but NOT signed             │
                            │        Encryption key: From KMS HSM or local file     │
                            │  ⬆ FROM: Encryption Output (component build phase)    │
                            └───────────────────────────────────────────────────────┘

                            ┌───────────────────────────────────────────────────────┐
                            │  PATH 2: chipcode/j6b_sdk/out/debug-qnx-64/           │◄─┘
                            │          target/product/img_packages/                 │
                            │  (Signed Bootloader Images - KMS Pre-sign Output)     │
                            │                                                       │
                            │  KMS Mode (PART_BUILD_WITH_KMS_KEYS=y):               │
                            │  • bl31.img       (512B RSA sig + header + bl31.bin)  │
                            │  • optee.img      (512B RSA sig + tee-pager_v2.bin)   │
                            │  • uboot.img      (512B RSA sig + u-boot.bin)         │
                            │  • acore_cfg.img  (512B sig + ext 3584B hdr + dtb)    │
                            │  • vbmeta.img     (SHA256_RSA4096 AVB metadata)        │
                            │                                                       │
                            │  Local Mode (PART_BUILD_WITH_KMS_KEYS=n):             │
                            │  • Signed during partition build via pre_cmd           │
                            │  • Output to target/product/ directly                 │
                            │                                                       │
                            │  Note: These are signed but NOT encrypted             │
                            │        KMS: key from [boot_sign_keyinfo]→sec_boot_sign│
                            │        Local: from secure_keys_files/*.pem             │
                            │  ⬆ FROM: Intermediate Output (signing phase)          │
                            └───────────────────────────────────────────────────────┘

                            ┌───────────────────────────────────────────────────────┐
                            │  PATH 3: chipcode/j6b_sdk/out/debug-qnx-64/           │
                            │          target/product/                              │
                            │  (AVB Signed Partitions - created during GPT build)   │
                            │                                                       │
                            │  • boot_a.img (boot partition with AVB hash footer)   │
                            │  • system.img (system partition with AVB footer)      │
                            │  • vbmeta_avb.img (AVB verification metadata)         │
                            │                                                       │
                            │  Note: AVB signing applied during partition creation  │
                            │        Uses boot_sign_keyinfo from KMS config         │
                            └───────────────────────────────────────────────────────┘

                            ┌───────────────────────────────────────────────────────┐
                            │  ⚠️ KEY DISTINCTION:                                  │
                            │                                                       │
                            │  ENCRYPTED (deploy/):                                 │
                            │  • Firmware images: MCU, FPT, HSM_FW, keyimage, etc.  │
                            │  • Uses encryption keys (sbl_encrypt, mcu_encrypt)    │
                            │  • NOT signed                                         │
                            │                                                       │
                            │  SIGNED (target/product/):                            │
                            │  • Bootloader images: BL31, OPTEE, UBOOT, ACFG        │
                            │  • Uses signing keys (boot_sign_keyinfo)              │
                            │  • NOT encrypted                                      │
                            │                                                       │
                            │  Both paths use KMS when PART_BUILD_WITH_KMS_KEYS=y   │
                            └───────┬───────────────────────────────────┬───────────┘
                                    │                                   │
                                    │  PATH 1 (Encrypted)               │  PATH 2 (Signed)
                                    │  deploy/                          │  target/product/
                                    │                                   │
                                    └──────────────┬────────────────────┘
                                                   │
                                                   │ Both paths feed into
                                                   │ GPT Partition Creation
                                                   │
                                                   ▼
                            ┌───────────────────────────────────────────────────────┐
                            │  partitions.py - GPT Flash Image Creation             │
                            │  (chipcode/j6b_sdk/build_tools/hobot_tools/           │
                            │   partition_tools/partitions.py)                      │
                            │                                                       │
                            │  Combines both encrypted and signed images:           │
                            │  • PATH 1 images → Firmware partitions (MCU, FPT...)  │
                            │  • PATH 2 images → Boot partitions (bl31, optee...)   │
                            │  • Creates GPT partition table                        │
                            │  • Builds final flash layout                          │
                            └───────────────────────┬───────────────────────────────┘
                                                    │
                                                    ▼
                            ┌───────────────────────────────────────────────────────┐
                            │  FINAL OUTPUT:                                        │
                            │  chipcode/j6b_sdk/out/debug-qnx-64/target/product/    │
                            │                                                       │
                            │  Complete Flash Image with GPT:                       │
                            │  • disk.img (full GPT flash image)                    │
                            │    Contains ALL partitions:                           │
                            │    - Encrypted firmware (from PATH 1)                 │
                            │    - Signed bootloaders (from PATH 2)                 │
                            │    - AVB signed partitions (PATH 3)                   │
                            │                                                       │
                            │  Ready for flashing to target device!                 │
                            │                                                       │
                            │  ✓ Encrypted: MCU, FPT, HSM_FW, keyimage, SBL, SPL    │
                            │  ✓ Signed: BL31, OPTEE, UBOOT, ACFG                   │
                            │  ✓ AVB Protected: boot_a, system, vbmeta              │
                            └───────────────────────────────────────────────────────┘
