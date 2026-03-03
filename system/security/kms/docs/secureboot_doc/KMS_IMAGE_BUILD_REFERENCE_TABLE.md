# KMS IMAGE BUILD REFERENCE TABLE

## Complete Image Processing Overview

### ENCRYPTED FIRMWARE IMAGES (PATH 1: deploy/)

| Image | Build Function | Tool/Script | Process | Algorithm | KMS Key Config (KMS ON) | Local Key Path (KMS OFF) | Output Path | Key Length | Notes |
|-------|----------------|-------------|---------|-----------|-------------------------|--------------------------|-------------|------------|-------|
| **MCU.img** | `mk_mcubin()` | `pack_flash_img.py` | Encryption | SM4-GCM (default)<br>AES-256-GCM (fips) | `[mcuencrypt_keyinfo]`<br>Service: PBDP<br>Key Type: KTK<br>Slot: `AES_FVG4_XX_ProjectIdentifier_KTK_V01`<br>Context: `KEYIMAGE_TRANSFER_KEY` | `${PART_CRYPT_KEY_PATH}/mcu/header_mcu_aes128.key` | `deploy/MCU.img` | 16 bytes (default)<br>32 bytes (fips) | MCU firmware |
| **FPT.img** | `mk_fpt()` | `gen_fpt.py` → `pack_flash_img.py` | Encryption | AES-256 CMAC | `[fptencrypt_keyinfo]`<br>Service: PBDP<br>Key Type: HCK<br>Slot: `AES_FVG4_XX_ProjectIdentifier_HCK_V01`<br>Context: `HSM_GEN_ENCRYPTION_KEY` | `${PART_CRYPT_KEY_PATH}/fpt/header_fpt_aes128.key` | `deploy/FPT.img` | 32 bytes (always) | Flash Partition Table |
| **HSM_FW/** | `mk_hsm()` | `mk_pkg_input_key.sh` | Encryption | AES-256-GCM | `[hsmfwencrypt_keyinfo]`<br>Service: PBDP<br>Key Type: HCK<br>Slot: `AES_FVG4_XX_ProjectIdentifier_HCK_V01`<br>Context: `HSM_GEN_ENCRYPTION_KEY` | `${PART_CRYPT_KEY_PATH}/hsm/header_hsm_aes128.key` | `deploy/HSM_FW/` | 32 bytes (always) | HSM firmware packages |
| **keyimage.img** | `mk_keyimage()` | `pack_flash_img.py` | Encryption | AES-256-GCM | `[keyimgencrypt_keyinfo]`<br>Service: PBDP<br>Key Type: KTK<br>Slot: `AES_FVG4_XX_ProjectIdentifier_KTK_V01`<br>Context: `KEYIMAGE_TRANSFER_KEY` | `${PART_CRYPT_KEY_PATH}/keyimage/header_keyimage_aes128.key` | `deploy/keyimage.img` | 32 bytes (always) | Key image |
| **SBL.img** | `mk_misc()` | `pack_flash_img.py` | Encryption | SM4-GCM (default)<br>AES-256-GCM (fips) | `[sblencrypt_keyinfo]`<br>Service: PBDP<br>Key Type: KTK<br>Slot: `AES_FVG4_XX_ProjectIdentifier_KTK_V01`<br>Context: `KEYIMAGE_TRANSFER_KEY` | `${PART_CRYPT_KEY_PATH}/keyimage/header_keyimage_aes128.key` | `deploy/SBL.img` | 16 bytes (default)<br>32 bytes (fips) | Secondary Boot Loader (shares key with keyimage) |
| **SPL.img** | `mk_misc()` | `pack_flash_img.py` | Encryption | SM4-GCM (default)<br>AES-256-GCM (fips) | `[splencrypt_keyinfo]`<br>Service: PBDP<br>Key Type: KTK<br>Slot: `AES_FVG4_XX_ProjectIdentifier_KTK_V01`<br>Context: `KEYIMAGE_TRANSFER_KEY` | `${PART_CRYPT_KEY_PATH}/spl/header_spl_aes128.key` | `deploy/SPL.img` | 16 bytes (default)<br>32 bytes (fips) | System Program Loader |
| **IVF.img** | `mk_misc()` | `pack_flash_img.py` | Encryption | AES-256-GCM | `[ivfencrypt_keyinfo]`<br>Service: PBDP<br>Key Type: HCK<br>Slot: `AES_FVG4_XX_ProjectIdentifier_HCK_V01`<br>Context: `HSM_GEN_ENCRYPTION_KEY` | `${PART_CRYPT_KEY_PATH}/ivf/header_ivf_aes128.key` | `deploy/IVF.img` | 32 bytes (always) | IVF firmware |

**Key Derivation Method**: 
- **KMS Mode** (`PART_BUILD_WITH_KMS_KEYS=y`): `kms_keyderive_mcu.py::do_key_deriving_kms()` - PBDP/ECUPKI protocol
- **Local Mode** (`PART_BUILD_WITH_KMS_KEYS=n`): Read from local key files in `${PART_CRYPT_KEY_PATH}`

**Key Uniqueness **: 
- **Local Mode (KMS OFF)**: Uses **DIFFERENT key files per component** (security best practice)
  - SBL: `${PART_CRYPT_KEY_PATH}/keyimage/header_keyimage_aes128.key` (shares with keyimage)
  - SPL: `${PART_CRYPT_KEY_PATH}/spl/header_spl_aes128.key`
  - MCU: `${PART_CRYPT_KEY_PATH}/mcu/header_mcu_aes128.key`
  - keyimage: `${PART_CRYPT_KEY_PATH}/keyimage/header_keyimage_aes128.key`
  - Each component has its own key file path defined in `secure_env.json`

- **KMS Mode (KMS ON)**: **Configurable** - currently uses different keys per component
  - **Current Config**: Each component configured with **different `key_id`** in `kms_key.cfg` for security isolation
  - **Alternative Config**: Can use **same `key_id`** if simplified key management is needed
  - **Security Trade-off**: Different keys per component provides better security isolation

**Key Architecture**: Both KMS and Local modes support per-component key isolation. Local mode uses filesystem paths (`secure_env.json`), while KMS mode uses key IDs (`kms_key.cfg`). Current production configuration uses **different encryption keys per component** in both modes for enhanced security.

**Encryption Structure**: `[encrypted_header | header_iv | CMAC] + [encrypted_code | code_iv | GMAC]`

---

### SIGNED BOOTLOADER IMAGES (PATH 2: target/product/)

| Image | Build Function | Unsigned Binary | Signing Tool (KMS) | Signing Tool (Local) | Signature | Key Config | Output Path | Notes |
|-------|----------------|-----------------|-------------------|---------------------|-----------|------------|-------------|-------|
| **bl31.img** | `mk_bl31()` | `deploy/bl31/bl31.bin` | `mk_hb_img_bosch_adapted.py` | `mk_hb_img.py` | RSA-4096 PKCS#1 v1.5 (512 bytes) | `[boot_sign_keyinfo]` | `out/debug-qnx-64/target/product/img_packages/bl31.img` | ARM Trusted Firmware BL31 |
| **bl31_r.img** | `mk_bl31()` | `deploy/bl31/bl31.bin` | `mk_hb_img_bosch_adapted.py` | `mk_hb_img.py` | RSA-4096 PKCS#1 v1.5 (512 bytes) | `[boot_sign_keyinfo]` | `out/debug-qnx-64/target/product/bl31_r.img` | Recovery BL31; **KMS: SKIPPED** (not in create_signed_images.py internal list) |
| **optee.img** | `mk_optee()` | `deploy/optee/debug/tee-pager_v2.bin` | `mk_hb_img_bosch_adapted.py` | `mk_hb_img.py` | RSA-4096 PKCS#1 v1.5 (512 bytes) | `[boot_sign_keyinfo]` | `out/debug-qnx-64/target/product/img_packages/optee.img` | OP-TEE OS |
| **optee_r.img** | `mk_optee()` | `deploy/optee/debug/tee-pager_v2.bin` | `mk_hb_img_bosch_adapted.py` | `mk_hb_img.py` | RSA-4096 PKCS#1 v1.5 (512 bytes) | `[boot_sign_keyinfo]` | `out/debug-qnx-64/target/product/optee_r.img` | Recovery OP-TEE; **KMS: SKIPPED** (not in create_signed_images.py internal list) |
| **uboot.img** | `mk_uboot()` | `deploy/uboot/u-boot.bin` | `mk_hb_img_bosch_adapted.py` | `mk_hb_img.py` | RSA-4096 PKCS#1 v1.5 (512 bytes) | `[boot_sign_keyinfo]` | `out/debug-qnx-64/target/product/img_packages/uboot.img` | U-Boot bootloader |
| **uboot_r.img** | `mk_uboot()` | `deploy/uboot/u-boot.bin` | `mk_hb_img_bosch_adapted.py` | `mk_hb_img.py` | RSA-4096 PKCS#1 v1.5 (512 bytes) | `[boot_sign_keyinfo]` | `out/debug-qnx-64/target/product/uboot_r.img` | Recovery U-Boot; **KMS: SKIPPED** (not in create_signed_images.py internal list) |
| **acore_cfg.img** | `mk_acore_cfg()` | `deploy/acore_cfg/hobot-j6x-bl31.dtb` | `mk_hb_img_bosch_adapted.py` | `mk_hb_img.py` | RSA-4096 PKCS#1 v1.5 (512 bytes) | `[boot_sign_keyinfo]` | `out/debug-qnx-64/target/product/img_packages/acore_cfg.img` | Device Tree Blob |
| **acore_cfg_r.img** | `mk_acore_cfg()` | `deploy/acore_cfg/hobot-j6x-bl31.dtb` | `mk_hb_img_bosch_adapted.py` | `mk_hb_img.py` | RSA-4096 PKCS#1 v1.5 (512 bytes) | `[boot_sign_keyinfo]` | `out/debug-qnx-64/target/product/acore_cfg_r.img` | Recovery DTB; **KMS: SKIPPED** (not in create_signed_images.py internal list) |
| **vbmeta.img** | Generated | N/A | `mk_hb_img_bosch_adapted.py` | `mk_hb_img.py` | RSA-4096 PKCS#1 v1.5 (512 bytes) | `[boot_sign_keyinfo]` | `out/debug-qnx-64/target/product/img_packages/vbmeta.img` | Verification metadata |
| **vbmeta_r.img** | Generated | N/A | `mk_hb_img_bosch_adapted.py` | `mk_hb_img.py` | RSA-4096 PKCS#1 v1.5 (512 bytes) | `[boot_sign_keyinfo]` | `out/debug-qnx-64/target/product/vbmeta_r.img` | Recovery metadata; **KMS: SKIPPED** (not in create_signed_images.py internal list) |

**Signing Method**:
- **KMS Mode** (`PART_BUILD_WITH_KMS_KEYS=y`): `kms_sign_mcu.py::get_signature_by_swsigningclient()` - SHA2-256 + RSA-4096 PKCS#1 v1.5 via ESCRYPT SW Signing Client
- **Local Mode** (`PART_BUILD_WITH_KMS_KEYS=n`): OpenSSL with local .pem key

**Signature Size**: RSA-4096 generates 512-byte signatures (KMS default)

---

### AVB SIGNED PARTITIONS (PATH 3: target/product/)

| Partition | Build Stage | AVB Tool (KMS) | AVB Tool (Local) | Signature Type | Key Config | Output Path | Notes |
|-----------|-------------|----------------|------------------|----------------|------------|-------------|-------|
| **boot_a.img** | GPT creation | `system/security/kms/script/avbtool.py` | `chipcode/j6b_sdk/build_tools/hobot_tools/secure_tools/avbtool` | AVB Hash Footer | `[boot_sign_keyinfo]` | `out/debug-qnx-64/target/product/boot_a.img` | Boot partition with AVB |
| **system.img** | GPT creation | `system/security/kms/script/avbtool.py` | `chipcode/j6b_sdk/build_tools/hobot_tools/secure_tools/avbtool` | AVB Hash Tree Footer | `[boot_sign_keyinfo]` | `out/debug-qnx-64/target/product/system.img` | System partition with AVB |
| **vbmeta_avb.img** | GPT creation | `system/security/kms/script/avbtool.py` | `chipcode/j6b_sdk/build_tools/hobot_tools/secure_tools/avbtool` | AVB Metadata | `[boot_sign_keyinfo]` | `out/debug-qnx-64/target/product/vbmeta_avb.img` | AVB verification metadata |

**AVB Signing Method**:
- **KMS Mode**: `kms_sign_mcu.py::get_signature_by_swsigningclient()` - ESCRYPT SW Signing Client
- **Local Mode**: `avb_pack.sh` → `hb_avb.py` → OpenSSL rsautl

**Hash Algorithm**: SHA2-256  
**Padding**: PKCS_V1_5

---

## FINAL FLASH IMAGE

| Image | Components | Build Tool | Output Path | Notes |
|-------|------------|------------|-------------|-------|
| **disk.img** | All PATH 1 + PATH 2 + PATH 3 images | `partitions.py` (GPT creation) | `out/debug-qnx-64/target/product/disk.img` | Complete flashable GPT image with all partitions |

---

## KEY ENVIRONMENT VARIABLES

| Variable | Values | Effect |
|----------|--------|--------|
| `PART_BUILD_WITH_KMS_KEYS` | `y` / `n` | Enable/disable KMS mode for all signing and encryption operations |
| `PART_MISC_ENC_MODE` | `fips` / `default` | Controls encryption algorithm:<br>• `fips`: AES-256-GCM (32 bytes) for SBL/SPL/MCU<br>• `default`: SM4-GCM (16 bytes) for SBL/SPL/MCU |
| `KMS_KEY_CFG_PATH` | Path to config | Auto-set based on `-P` parameter (ppj_fvg4, cpj_nissan, etc.) |
| `OEM` | Customer ID | Customer identifier (ppj_fvg4, cpj_nissan, cpj_msil, cpj_isuzu) |

---

## BUILD SEQUENCE

```
Component Build Phase (Sequential)
├── Encrypted Images → deploy/
│   ├── MCU.img
│   ├── FPT.img
│   ├── HSM_FW/
│   ├── keyimage.img
│   ├── SBL.img
│   ├── SPL.img
│   └── IVF.img
│
├── Unsigned Bootloader Binaries → deploy/
│   ├── bl31/bl31.bin
│   ├── optee/debug/tee-pager_v2.bin
│   ├── uboot/u-boot.bin
│   └── acore_cfg/hobot-j6x-bl31.dtb
│
Signing Phase (After Component Build)
├── Signed Bootloader Images (KMS → target/product/img_packages/; Local → target/product/)
│   ├── KMS (img_packages/): bl31.img, optee.img, uboot.img, acore_cfg.img, vbmeta.img
│   └── Local (product/):    bl31.img, bl31_r.img, optee.img, optee_r.img, uboot.img,
│                        uboot_r.img, acore_cfg.img, acore_cfg_r.img, vbmeta.img, vbmeta_r.img
│
GPT Creation Phase
├── AVB Signed Partitions → target/product/
│   ├── boot_a.img
│   ├── system.img
│   └── vbmeta_avb.img
│
└── Final Flash Image → target/product/
    └── disk.img (complete GPT with all partitions)
```

---

## QUICK REFERENCE

### Image Processing Summary

| Category | Count | Process | Output Location | Key Type |
|----------|-------|---------|-----------------|----------|
| Encrypted Firmware | 7 images | Encryption (SM4-GCM/AES-256-GCM) | `deploy/` | Encryption keys |
| Signed Bootloaders | 5 (KMS) / 10 (Local) | RSA-4096 PKCS#1 v1.5 | KMS: `target/product/img_packages/`; Local: `target/product/` | RSA signing keys |
| AVB Partitions | 3 images | AVB Hash/HashTree | `target/product/` | AVB signing keys |
| **Total** | **20 images** | Mixed | Multiple paths | Multiple key types |

### Algorithm Selection Logic

```
IF PART_MISC_ENC_MODE == "fips":
    SBL/SPL/MCU → AES-256-GCM (32 bytes)
ELSE:
    SBL/SPL/MCU → SM4-GCM (16 bytes)

ALWAYS:
    FPT → AES-256 CMAC (32 bytes)
    HSM_FW/keyimage/IVF → AES-256-GCM (32 bytes)
```

### KMS vs Local Mode

| Mode | Encryption Keys | Signing Keys | Tool |
|------|-----------------|--------------|------|
| **KMS** | Derived from HSM via PBDP/ECUPKI | Signed via smartcard/HSM | ESCRYPT SW Signing Client |
| **Local** | Read from local files | OpenSSL with .pem files | OpenSSL |

