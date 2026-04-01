# ORIGINAL IMAGE BUILD REFERENCE TABLE (PRE-KMS)

## Complete Image Processing Overview - Legacy/Local Mode

### ENCRYPTED FIRMWARE IMAGES (deploy/)

| Image | Build Function | Tool/Script | Process | Algorithm | Key Source | Output Path | Key Length | Notes |
|-------|----------------|-------------|---------|-----------|------------|-------------|------------|-------|
| **MCU.img** | `mk_mcubin()` | `pack_flash_img.py` | Encryption | AES-256-GCM | `secure_keys_files/mcu/header_mcu_aes128.key` | `deploy/MCU.img` | 32 bytes | MCU firmware - encrypted with local key file |
| **FPT.img** | `mk_fpt()` | `gen_fpt.py` → `pack_flash_img.py` | Encryption | AES-256 CMAC | `secure_keys_files/hpack/keys/` (HPACK tools) | `deploy/FPT.img` | 32 bytes | Flash Partition Table - encrypted with HPACK keys |
| **HSM_FW/** | `mk_hsm()` | `mk_pkg_input_key.sh` → `sign.py` | Encryption | AES-256-GCM | `secure_keys_files/hsm/` (HSM keys) | `deploy/HSM_FW/` | 32 bytes | HSM firmware packages - encrypted with HSM keys |
| **keyimage.img** | `mk_keyimage()` | `pack_flash_img.py` | Encryption | AES-256-GCM | `secure_keys_files/keyimage/keyimage_aes128.key` | `deploy/keyimage.img` | 32 bytes | Key image - encrypted with local key file |
| **SBL.img** | `mk_misc()` | `pack_flash_img.py` | Encryption | AES-256-GCM | `secure_keys_files/sbl/header_sbl_aes256.key` | `deploy/SBL.img` | 32 bytes | Secondary Boot Loader - encrypted with local key |
| **SPL.img** | `mk_misc()` | `pack_flash_img.py` | Encryption | AES-256-GCM | `secure_keys_files/spl/header_spl_aes128.key` | `deploy/SPL.img` | 32 bytes | System Program Loader - encrypted with local key |
| **IVF.img** | `mk_misc()` | `pack_flash_img.py` | Encryption | AES-256-GCM | `secure_keys_files/ivf/` (IVF keys) | `deploy/IVF.img` | 32 bytes | IVF firmware - encrypted with local key file |

**Key Management**: 
- **Encryption keys stored in local files** (plain text or encrypted files on filesystem)
- Keys read directly by `pack_flash_img.py` from configured key file paths
- No HSM or KMS integration
- Manual key rotation required

**Encryption Structure**: `[encrypted_header | header_iv | CMAC] + [encrypted_code | code_iv | GMAC]`

**Security Concerns**:
- Keys stored on build server filesystem
- No hardware security module protection
- Keys visible to anyone with file access
- Risk of key leakage through backups/logs

---

### SIGNED BOOTLOADER IMAGES (target/product/)

#### Option 1: Pre-Built Signed Images (Common in Original Flow)

| Image | Build Function | Unsigned Binary | Signing Method | Signature | Key Source | Output Path | Notes |
|-------|----------------|-----------------|----------------|-----------|------------|-------------|-------|
| **bl31.img** | `mk_bl31()` | `deploy/bl31/bl31.bin` | OpenSSL + `mk_hb_img.py` | RSA-PSS (256/384/512 bytes) | `secure_keys_files/keyimage/rsa/RSA_*_priv_*.pem` | `out/debug-qnx-64/target/product/bl31.img` | Signed with local RSA private key |
| **bl31_r.img** | `mk_bl31()` | `deploy/bl31/bl31.bin` | OpenSSL + `mk_hb_img.py` | RSA-PSS (256/384/512 bytes) | `secure_keys_files/keyimage/rsa/RSA_*_priv_*.pem` | `out/debug-qnx-64/target/product/bl31_r.img` | Recovery - same key as bl31 |
| **optee.img** | `mk_optee()` | `deploy/optee/tee-pager_v2.bin` | OpenSSL + `mk_hb_img.py` | RSA-PSS (256/384/512 bytes) | `secure_keys_files/optee/default_ta.pem` | `out/debug-qnx-64/target/product/optee.img` | Signed with OP-TEE TA key |
| **optee_r.img** | `mk_optee()` | `deploy/optee/tee-pager_v2.bin` | OpenSSL + `mk_hb_img.py` | RSA-PSS (256/384/512 bytes) | `secure_keys_files/optee/default_ta.pem` | `out/debug-qnx-64/target/product/optee_r.img` | Recovery - same key as optee |
| **uboot.img** | `mk_uboot()` | `deploy/uboot/u-boot.bin` | OpenSSL + `mk_hb_img.py` | RSA-PSS (256/384/512 bytes) | `secure_keys_files/keyimage/rsa/RSA_*_priv_*.pem` | `out/debug-qnx-64/target/product/uboot.img` | Signed with local RSA private key |
| **uboot_r.img** | `mk_uboot()` | `deploy/uboot/u-boot.bin` | OpenSSL + `mk_hb_img.py` | RSA-PSS (256/384/512 bytes) | `secure_keys_files/keyimage/rsa/RSA_*_priv_*.pem` | `out/debug-qnx-64/target/product/uboot_r.img` | Recovery - same key as uboot |
| **acore_cfg.img** | `mk_acore_cfg()` | `deploy/acore_cfg/*.dtb` | OpenSSL + `mk_hb_img.py` | RSA-PSS (256/384/512 bytes) | `secure_keys_files/keyimage/rsa/RSA_*_priv_*.pem` | `out/debug-qnx-64/target/product/acore_cfg.img` | DTB signed with RSA key |
| **acore_cfg_r.img** | `mk_acore_cfg()` | `deploy/acore_cfg/*.dtb` | OpenSSL + `mk_hb_img.py` | RSA-PSS (256/384/512 bytes) | `secure_keys_files/keyimage/rsa/RSA_*_priv_*.pem` | `out/debug-qnx-64/target/product/acore_cfg_r.img` | Recovery DTB |
| **vbmeta.img** | Generated | N/A | OpenSSL + `mk_hb_img.py` | RSA-PSS (256/384/512 bytes) | `secure_keys_files/keyimage/rsa/RSA_*_priv_*.pem` | `out/debug-qnx-64/target/product/vbmeta.img` | Verification metadata |
| **vbmeta_r.img** | Generated | N/A | OpenSSL + `mk_hb_img.py` | RSA-PSS (256/384/512 bytes) | `secure_keys_files/keyimage/rsa/RSA_*_priv_*.pem` | `out/debug-qnx-64/target/product/vbmeta_r.img` | Recovery metadata |

**Signing Method**:
- Tool: `chipcode/j6b_sdk/build_tools/hobot_tools/secure_tools/mk_hb_img.py`
- Algorithm: SHA-256 + RSA-PSS
- Key: Local .pem file (RSA private key stored on filesystem)
- Called by: `sign_secure_boot_images.sh` → `create_signed_images.py` → `mk_hb_img.py`

**Signature Size**: Based on key type (RSA-2048=256B, RSA-3072=384B, RSA-4096=512B)

**Security Concerns**:
- Private RSA keys stored as .pem files on build server
- No HSM protection for signing operations
- Keys accessible to build system users
- Manual key management and rotation

#### Option 2: Lazy Signing via pre_cmd (Alternative Original Flow)

In some configurations, signing happens during partition build via `pre_cmd`:

**Configuration**: `sub_config/*.json` contains `pre_cmd` entries

**Example pre_cmd**:
```json
{
  "partition": "bl31_a",
  "pre_cmd": "python3 chipcode/j6b_sdk/build_tools/hobot_tools/secure_tools/mk_hb_img.py --key boot_key.pem --input deploy/bl31/bl31.bin --output target/product/bl31.img"
}
```

**Flow**:
1. `partitions.py` reads partition config
2. Executes `pre_cmd` before building partition
3. Signs image on-the-fly
4. Uses signed image for partition

---

### AVB SIGNED PARTITIONS (target/product/)

| Partition | Build Stage | AVB Tool | Signing Helper | Signature Type | Key Source | Output Path | Notes |
|-----------|-------------|----------|----------------|----------------|------------|-------------|-------|
| **boot_a.img** | GPT creation (`post_cmd`) | SDK `avbtool` | `avb_pack.sh` → `hb_avb.py` | AVB Hash Footer | `secure_keys_files/avb/shared.priv.pem` | `out/debug-qnx-64/target/product/boot_a.img` | OpenSSL rsautl signing |
| **system.img** | GPT creation (`post_cmd`) | SDK `avbtool` | `avb_pack.sh` → `hb_avb.py` | AVB Hash Tree Footer | `secure_keys_files/avb/verity.pk8` | `out/debug-qnx-64/target/product/system.img` | OpenSSL rsautl signing |
| **vbmeta_avb.img** | GPT creation | SDK `avbtool` | `avb_pack.sh` → `hb_avb.py` | AVB Metadata | `secure_keys_files/avb/shared.priv.pem` | `out/debug-qnx-64/target/product/vbmeta_avb.img` | OpenSSL rsautl signing |

**AVB Signing Method**:
- Tool: `chipcode/j6b_sdk/build_tools/hobot_tools/secure_tools/avbtool` (SDK default)
- Signing Helper: `avb_pack.sh` → `hb_avb.py` → OpenSSL rsautl
- Key: Local AVB private key (.pem file)
- Called by: `pack_avb_img.sh` during partition build (`post_cmd`)

**Hash Algorithm**: SHA-256  
**Command**: `openssl rsautl -sign -inkey avb_key.pem -pkcs`

**Security Concerns**:
- AVB private keys stored on filesystem
- No HSM protection
- Keys readable by build users

---

## FINAL FLASH IMAGE

| Image | Components | Build Tool | Output Path | Notes |
|-------|------------|------------|-------------|-------|
| **disk.img** | All encrypted + signed + AVB images | `partitions.py` (GPT creation) | `out/debug-qnx-64/target/product/disk.img` | Complete flashable GPT image |

---

## BUILD SEQUENCE (ORIGINAL FLOW)

### Scenario 1: Pre-Built Signing (Eager Mode)

```
Component Build Phase
├── Encrypted Images → deploy/
│   ├── MCU.img (encrypted with local key file)
│   ├── FPT.img (encrypted with local key file)
│   ├── HSM_FW/ (encrypted with local key file)
│   ├── keyimage.img (encrypted with local key file)
│   ├── SBL.img (encrypted with local key file)
│   ├── SPL.img (encrypted with local key file)
│   └── IVF.img (encrypted with local key file)
│
├── Unsigned Bootloader Binaries → deploy/
│   ├── bl31/bl31.bin
│   ├── optee/tee-pager_v2.bin
│   ├── uboot/u-boot.bin
│   └── acore_cfg/*.dtb
│
Signing Phase (sign_secure_boot_images.sh)
├── Signed Images → target/product/
│   ├── bl31.img (OpenSSL + local .pem)
│   ├── bl31_r.img (OpenSSL + local .pem)
│   ├── optee.img (OpenSSL + local .pem)
│   ├── optee_r.img (OpenSSL + local .pem)
│   ├── uboot.img (OpenSSL + local .pem)
│   ├── uboot_r.img (OpenSSL + local .pem)
│   ├── acore_cfg.img (OpenSSL + local .pem)
│   ├── acore_cfg_r.img (OpenSSL + local .pem)
│   ├── vbmeta.img (OpenSSL + local .pem)
│   └── vbmeta_r.img (OpenSSL + local .pem)
│
GPT Creation Phase (partitions.py)
├── Config: sub_config/*.json (NO pre_cmd - images already signed)
│
├── AVB Signing (post_cmd)
│   ├── boot_a.img (OpenSSL rsautl + local AVB key)
│   ├── system.img (OpenSSL rsautl + local AVB key)
│   └── vbmeta_avb.img (OpenSSL rsautl + local AVB key)
│
└── Final Flash Image
    └── disk.img (all partitions assembled)
```

### Scenario 2: Lazy Signing via pre_cmd (Alternative)

```
Component Build Phase
├── Encrypted Images → deploy/
│   └── (same as above)
│
├── Unsigned Bootloader Binaries → deploy/
│   └── (same as above)
│
GPT Creation Phase (partitions.py)
├── Config: sub_config/*.json (WITH pre_cmd - lazy signing)
│
├── Per-Partition pre_cmd Execution
│   ├── pre_cmd: "sign bl31.bin → bl31.img"
│   ├── pre_cmd: "sign optee.bin → optee.img"
│   ├── pre_cmd: "sign uboot.bin → uboot.img"
│   └── (on-the-fly signing for each partition)
│
├── AVB Signing (post_cmd)
│   └── (same as above)
│
└── Final Flash Image
    └── disk.img
```

---

## KEY MANAGEMENT COMPARISON

### Original Flow Key Storage

| Key Type | Storage Location | Format | Protection | Access Control |
|----------|------------------|--------|------------|----------------|
| **Encryption Keys** | Local filesystem | Plain text hex files or encrypted files | Filesystem permissions only | Anyone with server access |
| **Boot Signing Keys** | Local filesystem | .pem (RSA private key) | Filesystem permissions only | Anyone with server access |
| **AVB Signing Keys** | Local filesystem | .pem (RSA private key) | Filesystem permissions only | Anyone with server access |

**Key Files Typically Located** (relative to SDK root):
- **Encryption keys**: `device/horizon/j6/secure_keys_files/{component}/` where component = mcu, sbl, spl, keyimage, hpack, hsm, ivf
- **Boot signing keys (RSA)**: `device/horizon/j6/secure_keys_files/keyimage/rsa/RSA_*_priv_*.pem`
- **OP-TEE signing keys**: `device/horizon/j6/secure_keys_files/optee/default_ta.pem`
- **AVB signing keys**: `device/horizon/j6/secure_keys_files/avb/` (shared.priv.pem, verity.pk8)
- **ECC keys**: `device/horizon/j6/secure_keys_files/keyimage/ecc/EC_P256_*.pem`
- **SPL signing key**: `device/horizon/j6/secure_keys_files/spl_rsa_common_img_priv.pem`
- **MCU Image Authentication**: `device/horizon/j6/secure_keys_files/ia_p256_private.pem`

### Security Risks (Original Flow)

| Risk | Description | Impact |
|------|-------------|--------|
| **Key Exposure** | Private keys stored in plain text on filesystem | High - keys can be stolen |
| **No Audit Trail** | No logging of key usage | Medium - cannot track who signed what |
| **No Access Control** | Any user with filesystem access can use keys | High - unauthorized signing possible |
| **Key Leakage** | Keys may be copied in backups, logs, repos | High - keys may spread uncontrollably |
| **No Key Rotation** | Manual process, rarely done | Medium - compromised keys stay in use |
| **Build Server Compromise** | If server is hacked, all keys are stolen | Critical - total system compromise |

---

## TOOLS REFERENCE (ORIGINAL FLOW)

### Encryption Tools

| Tool | Purpose | Key Source | Algorithm |
|------|---------|------------|-----------|
| `pack_flash_img.py` | Firmware encryption | Local file (`header_key_file` parameter) | AES-256-GCM |
| `mk_pkg_input_key.sh` → `sign.py` | HSM firmware encryption | Local file | AES-256-GCM |

### Signing Tools

| Tool | Purpose | Key Source | Algorithm |
|------|---------|------------|-----------|
| `mk_hb_img.py` | Bootloader signing | Local .pem file | SHA-256 + RSA-PSS |
| `avbtool` (SDK) | AVB signing | Via signing helper | SHA-256 + RSA |
| `avb_pack.sh` → `hb_avb.py` | AVB signing helper | Local .pem file | OpenSSL rsautl |

### Configuration Files

| File | Purpose | Contains |
|------|---------|----------|
| `sub_config/*.json` | Partition config (lazy signing) | `pre_cmd` with signing commands |
| `sub_config_kms/*.json` | Not used in original flow | N/A |

---

## QUICK REFERENCE

### Image Processing Summary (Original Flow)

| Category | Count | Process | Key Storage | Security Level |
|----------|-------|---------|-------------|----------------|
| Encrypted Firmware | 7 images | AES-256-GCM encryption | Local files | Low (filesystem only) |
| Signed Bootloaders | 10 images | RSA-PSS signing | Local .pem files | Low (filesystem only) |
| AVB Partitions | 3 images | AVB Hash/HashTree | Local .pem files | Low (filesystem only) |
| **Total** | **20 images** | Mixed | All local filesystem | **Low overall security** |

### Encryption Algorithm (Original Flow)

```
ALL encrypted images use AES-256-GCM:
    MCU/FPT/HSM_FW/keyimage/SBL/SPL/IVF → AES-256-GCM (32 bytes)

No SM4-GCM support in original flow
No FIPS mode selection
```

### Development vs Production

| Mode | Typical Usage | Key Management |
|------|---------------|----------------|
| **Development** | Engineer builds | Test keys on build server |
| **Production** | Release builds | Same test keys (PROBLEM!) |

**⚠️ Major Issue**: In original flow, production builds often used same keys as development, stored on shared build servers with no HSM protection.

---

## MIGRATION TO KMS

### Why KMS Was Needed

| Original Problem | KMS Solution |
|------------------|--------------|
| Keys on filesystem | Keys in HSM hardware |
| No audit trail | All operations logged |
| Anyone can sign | Smartcard authentication required |
| Keys in backups | Keys never leave HSM |
| Manual rotation | Centralized key lifecycle management |
| Single algorithm | Multiple algorithms (SM4-GCM for China) |

### Key Differences: Original vs KMS

| Aspect | Original Flow | KMS Flow |
|--------|---------------|----------|
| **Encryption Keys** | Local files (plain text) | HSM-derived via PBDP/ECUPKI |
| **Signing Keys** | Local .pem files | HSM smartcard signing |
| **Algorithms** | AES-256-GCM only | SM4-GCM (default) + AES-256-GCM (fips) |
| **Key Length** | Always 32 bytes | 16 bytes (default) or 32 bytes (fips) |
| **Authentication** | None (filesystem access) | Smartcard PIN required |
| **Audit** | None | All operations logged in HSM |
| **Tools** | `mk_hb_img.py`, OpenSSL | `mk_hb_img_bosch_adapted.py`, ESCRYPT client |
| **Config** | `sub_config/*.json` | `sub_config_kms/*.json` (no pre_cmd) |
| **Mode Switch** | N/A | `PART_BUILD_WITH_KMS_KEYS=y/n` |

