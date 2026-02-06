# Quick Reference: Original vs New Design

## Original Design (Before KMS)

### Build Command
```bash
./build.sh -P ppj_fvg4
```

### Key Management
- **Key Storage**: Local PEM files in SDK source tree
- **Key Path**: `chipcode/j6b_sdk/device/horizon/j6/secure_keys_files/spl_rsa_common_img_priv.pem`
- **Key Type**: RSA-4096 private key
- **Security**: Development keys only (NOT production-ready)

### Signing Process
- **Tool**: `mk_hb_img.py` (SDK standard tool)
- **When**: Manual execution AFTER build
- **How**: Read PEM file → Sign with OpenSSL → Generate image

### Flow Summary
1. Build binaries → `deploy/` folder (unsigned)
2. **Manually** run `mk_hb_img.py` for each image
3. Copy signed images to `product/` folder

### Limitations
- ❌ No automated signing
- ❌ Private keys in source control
- ❌ No hardware security module
- ❌ Manual process, error-prone
- ❌ Not suitable for production

---

## New Design (With KMS)

### Build Command
```bash
export PART_BUILD_WITH_KMS_KEYS=y
export SMARTCARD_PINCODE=<your_pin>
./build.sh -P ppj_fvg4
```

### Key Management
- **Key Storage**: Hardware Security Module (HSM) / Smartcard
- **Access Method**: KMS (Key Management Service) via ESCRYPT Client
- **Authentication**: Smartcard PIN required
- **Security**: Production-grade, hardware-protected keys

### Signing Process
- **Tool**: `mk_hb_img_bosch_adapted.py` (KMS mode) or `mk_hb_img.py` (local mode)
- **When**: **Automatically** after build completes
- **How**: Authenticate smartcard → Request signature from HSM → Generate image

### Flow Summary
1. Build binaries → `deploy/` folder (unsigned)
2. **Automatically** sign all images (10 images)
   - `sign_secure_boot_images.sh` orchestrator
   - `create_signed_images.py` dispatcher
   - `mk_hb_img_bosch_adapted.py` signer
3. Output signed images to `product/` folder

### Advantages
- ✅ Fully automated signing
- ✅ Keys secured in HSM
- ✅ Dual mode: KMS or local
- ✅ Production-ready
- ✅ Smartcard authentication

---

## Key Differences at a Glance

| Aspect | **Original** | **New (KMS)** |
|--------|--------------|---------------|
| **Automation** | Manual | Automated |
| **Key Storage** | PEM files | HSM/Smartcard |
| **Security** | Low (dev keys) | High (HSM) |
| **Process** | Build → Manual Sign | Build → Auto Sign |
| **Files Modified** | 0 (no orchestration) | 7+ (full integration) |
| **Environment Vars** | None | `PART_BUILD_WITH_KMS_KEYS`, `SMARTCARD_PINCODE` |
| **Production Ready** | No | Yes |

---

## Migration Guide

### To Use Original Behavior (Local Keys)
```bash
export PART_BUILD_WITH_KMS_KEYS=n  # or don't set it
./build.sh -P ppj_fvg4
```

### To Use New KMS Behavior
```bash
export PART_BUILD_WITH_KMS_KEYS=y
export SMARTCARD_PINCODE=<your_pin>
./build.sh -P ppj_fvg4
```

### Test Smartcard Connection
```bash
cd ~/MPC4/mpu/prj.mpu_qnx/system/security/kms/script
python3 test_smartcard_kms.py
```

---

## Files Changed/Added

### New Files (KMS Integration)
- `system/security/kms/script/mk_hb_img_bosch_adapted.py`
- `system/security/kms/script/create_signed_images.py`
- `system/security/kms/script/lib_ecupki_client.py`
- `system/security/kms/script/ecupki_proxy.py`
- `chipcode/j6b_sdk/build_tools/hobot_tools/partition_tools/sign_secure_boot_images.sh`
- `system/security/kms/script/kms_sign/configs/image_configs.json`

### Modified Files
- `chipcode/j6b_sdk/hbbin/build.sh` (added `sign_secure_boot_images()` function)
- `chipcode/j6b_sdk/build_tools/hobot_tools/partition_tools/partitions.py`
- `system/security/kms/script/avbtool.py` (KMS support)

---

## Image Signing Details

### Images Signed
1. **bl31.img** - ARM Trusted Firmware BL31
2. **bl31_r.img** - Recovery partition
3. **optee.img** - OP-TEE Trusted OS
4. **optee_r.img** - Recovery partition
5. **uboot.img** - U-Boot bootloader
6. **uboot_r.img** - Recovery partition
7. **acore_cfg.img** - A-Core configuration DTB
8. **acore_cfg_r.img** - Recovery partition
9. **vbmeta.img** - AVB verified boot metadata
10. **vbmeta_r.img** - Recovery partition

### Signature Format
- **Algorithm**: RSA-4096 with SHA-256
- **Signature Size**: 512 bytes
- **Header Size**: 4096 bytes (includes signature)
- **Image Structure**: [Signature 512B][Header 3584B][Binary Data]

---

## For More Details

- **Complete Original Flow**: See [ORIGINAL_DESIGN_FLOW.md](ORIGINAL_DESIGN_FLOW.md)
- **New KMS Flow**: See [KMS_SECURE_BOOT_SIGN FLOW.md](KMS_SECURE_BOOT_SIGN%20FLOW.md)
- **Smartcard Test**: Run `test_smartcard_kms.py` in kms/script folder
