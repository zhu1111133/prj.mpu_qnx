# KMS-Specific Partition Configuration Files

This directory contains partition configuration JSON files adapted for KMS (Key Management System) secure boot flow.

## Key Differences from Original (`sub_config/`)

### Original Design (`sub_config/`)
- Contains `pre_cmd` field that executes `mk_hb_img.py` during partitions.py
- Signing happens DURING partition assembly (reactive)
- Components path: `${TARGET_DEPLOY_DIR}/.../*.img.bin`
- Only supports local .pem key signing

### KMS-Adapted Design (`sub_config_kms/`)
- **NO `pre_cmd` field** - signing already completed before partitions.py
- Signing happens BEFORE partition assembly (proactive)
- Components path: `${PRODUCT_IMAGE_DIR}/*.img`
- Supports HSM/KMS OR local .pem key signing

## Usage

The build system automatically selects the correct configuration directory based on `PART_BUILD_WITH_KMS_KEYS` environment variable:

```bash
# KMS Mode (uses sub_config_kms/)
export PART_BUILD_WITH_KMS_KEYS=y
export SMARTCARD_PINCODE=XXXXXX
./build.sh -P ppj_fvg4

# Local Mode (uses original sub_config/)
export PART_BUILD_WITH_KMS_KEYS=n
./build.sh -P ppj_fvg4
```

## Files Modified

### ARM TF / OP-TEE / U-Boot (eMMC — pre-signing via KMS)
These have `pre_cmd` removed; signing is done before `partitions.py` runs.

- `bl31.json` - ARM Trusted Firmware BL31
- `bl31_r.json` - BL31 recovery partition
- `optee.json` - OP-TEE Trusted OS (BL32)
- `optee_r.json` - OP-TEE recovery partition
- `uboot.json` - U-Boot Bootloader (BL33)
- `uboot_r.json` - U-Boot recovery partition
- `acore_cfg.json` - Device Tree + Hash Table
- `acore_cfg_r.json` - acore_cfg recovery partition
- `vbmeta.json` - Verified Boot Metadata
- `vbmeta_r.json` - vbmeta recovery partition
- `boot.json` - Boot partition (AVB signed)
- `boot_r.json` - Boot recovery partition

### NOR Flash Encrypted Partitions (KMS AES-GCM encryption via pack_flash_img.py)
These are identical to `sub_config/` — KMS encryption is triggered automatically by
`pack_flash_img.py` when `PART_BUILD_WITH_KMS_KEYS=y`, via the `partition_to_kms_key` dict.

- `sbl.json` - Secondary Boot Loader → KMS key: `sbl_encrypt` (AES-256-GCM)
- `spl.json` - Secondary Program Loader → KMS key: `spl_encrypt` (AES-256-GCM)
- `mcu.json` - MCU firmware → KMS key: `mcu_encrypt` (SM4-GCM)
- `keyimage.json` - Key Image → KMS key: `keyimg_encrypt` (AES-128/256-GCM)
- `ivf.json` - IVF package → KMS key: `ivf_encrypt` (AES-256-GCM)
- `fpt.json` - Flash Partition Table → KMS key: `fpt_encrypt` (AES + CMAC)
- `HSM_FW.json` - HSM Firmware → KMS key: `hsm_fw_encrypt` (AES-256-GCM)
- `keystorage.json` - Key Storage (no_img — encryption skipped, no image to encrypt)

## Implementation Details

### Changes Applied:
1. **Removed `pre_cmd` fields** - No mk_hb_img.py execution during partitions.py
2. **Updated component paths** - Changed from `${TARGET_DEPLOY_DIR}` to `${PRODUCT_IMAGE_DIR}`
3. **Image naming** - Uses `.img` extension (not `.img.bin`) to match KMS signing output

### Build Flow:
```
build.sh → hbbin/build.sh
    ↓
all() → builds unsigned binaries to deploy/
    ↓
sign_secure_boot_images() → signs all images to product/ ✓
    ↓
partitions.py (uses sub_config_kms/) → assembles pre-signed images ✓
```

## Dependencies

This configuration requires:
- `system/security/kms/script/sign_secure_boot_images.sh`
- `system/security/kms/script/create_signed_images.py`
- `system/security/kms/script/mk_hb_img_bosch_adapted.py` (KMS mode)
- `build_tools/hobot_tools/secure_tools/mk_hb_img.py` (Local mode)

## Validation

The build system validates that all required signed images exist in `${PRODUCT_IMAGE_DIR}` before partitions.py executes:

```python
required_images = ['bl31.img', 'bl31_r.img', 'optee.img', 'optee_r.img', 
                   'uboot.img', 'uboot_r.img', 'acore_cfg.img', 'acore_cfg_r.img',
                   'vbmeta.img', 'vbmeta_r.img']

for img in required_images:
    if not os.path.exists(f"{PRODUCT_IMAGE_DIR}/{img}"):
        raise FileNotFoundError(f"Missing signed image: {img}")
```

## Author

KMS Adaptation for ppj_fvg4 Project
Date: January 2026
