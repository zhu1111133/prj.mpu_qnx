# Complete Original Design Flow (Before KMS Changes)

## Overview

This document describes the **complete original secure boot image signing flow** before KMS/HSM integration was added. The original design used **local RSA private key files (.pem)** stored in the SDK for signing bootloader images.

---

## Default Build Command (Before KMS)

```bash
./build.sh -P ppj_fvg4
```

**No environment variables needed - everything used local development keys**

---

## Encryption in Original Design

### **How Images Were Encrypted (Before KMS Integration)**

In the original design, encryption keys were **stored as local text files** in the SDK:

```
chipcode/j6b_sdk/device/horizon/j6/secure_keys_files/
├── spl_encrypt_key.txt    ← AES/SM4 encryption key file
├── mcu_encrypt_key.txt    ← MCU encryption key file
└── fpt_encrypt_key.txt    ← FPT CMAC key file
```

**Encryption Process (pack_flash_img.py):**
```python
# Original design - read key from local file
if header_key_file is not None:
    with open(header_key_file, "r") as f:
        self.header_key = f.read()  # Read key from file
```

**Note:** Original design used file-based key storage for development purposes.

---

## Key Management - Original Design

### **Where Keys Were Stored**

In the original design, signing keys were **local PEM files** stored in the SDK:

```
chipcode/j6b_sdk/device/horizon/j6/secure_keys_files/
├── spl_rsa_common_img_priv.pem    ← RSA Private Key (4096-bit)
├── spl_rsa_common_img_pub.pem     ← RSA Public Key
└── other_keys.pem
```

**Key Configuration (image_configs.json):**
```json
{
    "ppj_fvg4": {
        "local_key_file": "../../../../../../chipcode/j6b_sdk/device/horizon/j6/secure_keys_files/spl_rsa_common_img_priv.pem",
        "bl31": [
            "bl31/bl31.bin",          // Input binary
            "bl31/bl31.img.bin",      // Temporary signed
            "0xA0100000",             // Load address
            "1",                      // Rollback version
            "0",                      // Sign type (RSA)
            "0",                      // SPL AV version
            "3",                      // HB Image version
            "BL31",                   // Magic/Type
            "bl31.img"                // Final output
        ]
    }
}
```

### **Key Characteristics**

| Attribute | Value |
|-----------|-------|
| **Key Type** | RSA 4096-bit |
| **Format** | PEM (Privacy Enhanced Mail) |
| **Location** | SDK source tree (version controlled) |
| **Access** | File system read |
| **Security** | Developer keys (NOT production) |
| **Storage** | Plain text file |

---

---

## Complete Image Signing Flow - Original Design

### **Phase 1: Build Bootloader Binaries**

```
chipcode/j6b_sdk/hbbin/build.sh::all()
    │
    ├─► mk_bl31()
    │   └─► Copy: SDK/boot/j6b/release/bl31.bin
    │       → deploy/bl31/bl31.bin (unsigned binary)
    │
    ├─► mk_acore_cfg()
    │   └─► Build DTB: hobot-j6b-bl31.dtb
    │       → deploy/acore_cfg/hobot-j6x-bl31.dtb (unsigned)
    │
    ├─► mk_optee() [via mcubin]
    │   └─► Copy: optee/tee-pager_v2.bin
    │       → deploy/optee/debug/tee-pager_v2.bin (unsigned)
    │
    └─► mk_uboot() [via mcubin]
        └─► Copy: uboot/u-boot.bin
            → deploy/uboot/u-boot.bin (unsigned)
```

**Output:** Unsigned bootloader binaries in `deploy/` folder

---

### **Phase 2: Manual Signing (Original - Not Automated)**

In the **original design**, there was **NO automated signing step** after the build. The signing process was either:

1. **Manual Execution**: Developer would manually run signing scripts
2. **Separate Build Step**: Signing was done in a separate process
3. **Development Mode**: Images used unsigned in development environments

**Manual Signing Command (if done):**
```bash
cd chipcode/j6b_sdk/build_tools/hobot_tools/secure_tools

# Sign BL31
python3 mk_hb_img.py \
    deploy/bl31/bl31.bin \
    deploy/bl31/bl31.img.bin \
    device/horizon/j6/secure_keys_files/spl_rsa_common_img_priv.pem \
    0xA0100000 \
    1 \
    0 \
    3 \
    BL31

# Copy to product folder
cp deploy/bl31/bl31.img.bin product/bl31.img

# Repeat for OPTEE, UBOOT, ACFG...
```

---

### **Phase 3: Image Signing Process (When Executed)**

#### **Tool: mk_hb_img.py (SDK Standard Tool)**

**Location:** `chipcode/j6b_sdk/build_tools/hobot_tools/secure_tools/mk_hb_img.py`

**Command Line Syntax:**
```python
python3 mk_hb_img.py <input_bin> <output_img> <key_file> \
                     <load_addr> <rollback_ver> <sign_type> \
                     <spl_av_ver> <hb_img_ver> <magic>
```

**Parameters Explained:**
- `input_bin`: Unsigned binary (e.g., `bl31.bin`)
- `output_img`: Signed output (e.g., `bl31.img.bin`)
- `key_file`: RSA private key PEM file path
- `load_addr`: Memory load address (e.g., `0xA0100000`)
- `rollback_ver`: Anti-rollback version number
- `sign_type`: 0 = RSA signature
- `spl_av_ver`: SPL anti-virus version
- `hb_img_ver`: Hobot image format version (3 or 4)
- `magic`: Image type identifier (`BL31`, `BL32`, `BL33`, `ACFG`)

---

### **Phase 4: How mk_hb_img.py Signs Images**

#### **Step-by-Step Signing Process:**

```python
# STEP 1: Read Input Binary
with open("bl31.bin", "rb") as f:
    raw_binary_data = f.read()
    binary_size = len(raw_binary_data)

# STEP 2: Read RSA Private Key from PEM File
from hb_sec import blk_img_sec
key_file = "spl_rsa_common_img_priv.pem"
image_signer = blk_img_sec(key_file)  # Load RSA private key

# STEP 3: Calculate SHA-256 Hash of Binary
import hashlib
sha256_hash = hashlib.sha256(raw_binary_data).digest()  # 32 bytes

# STEP 4: Sign Hash with RSA Private Key
rsa_signature = image_signer.sign(sha256_hash)  # 512 bytes (RSA-4096)

# STEP 5: Build Hobot Image Header
hb_header = {
    'magic': 0x544f4248,           # "HBOT" magic number
    'image_load_addr': 0xA0100000, # Where to load in memory
    'image_len': binary_size,      # Size of binary
    'antirollback_version': 1,     # Rollback protection
    'reserved': zeros(3584)        # Reserved space
}

# STEP 6: Assemble Final Signed Image
signed_image = (
    rsa_signature          # 512 bytes
    + pack_header(hb_header)  # 3584 bytes (total header = 4096 bytes)
    + raw_binary_data      # Original binary
)

# STEP 7: Write Signed Image
with open("bl31.img.bin", "wb") as f:
    f.write(signed_image)
```

#### **Signed Image Structure:**

```
+----------------------------+ 0x0000
|    RSA Signature (512B)    | ← SHA-256 hash signed with RSA-4096 private key
+----------------------------+ 0x0200 (512)
|    Image Header (64B)      | ← Magic, load address, size, version
+----------------------------+ 0x0240 (576)
|    Reserved (3520B)        | ← Padding to 4096 bytes
+----------------------------+ 0x1000 (4096)
|                            |
|   Original Binary Data     | ← bl31.bin content
|   (BL31/OPTEE/UBOOT...)    |
|                            |
+----------------------------+ EOF
```

---

### **Phase 5: Images Signed in Original Design**

#### **List of Secure Boot Images:**

| Image | Input Binary | Output Signed | Load Address | Type |
|-------|--------------|---------------|--------------|------|
| **BL31** | `bl31/bl31.bin` | `bl31.img` | 0xA0100000 | BL31 |
| **BL31_R** | `bl31/bl31.bin` | `bl31_r.img` | 0xA0100000 | BL31 |
| **OPTEE** | `optee/tee-pager_v2.bin` | `optee.img` | 0xA2000000 | BL32 |
| **OPTEE_R** | `optee/tee-pager_v2.bin` | `optee_r.img` | 0xA2000000 | BL32 |
| **UBOOT** | `uboot/u-boot.bin` | `uboot.img` | 0xAB200000 | BL33 |
| **UBOOT_R** | `uboot/u-boot.bin` | `uboot_r.img` | 0xAB200000 | BL33 |
| **ACFG** | `acore_cfg/*.dtb` | `acore_cfg.img` | 0xAB000000 | ACFG |
| **ACFG_R** | `acore_cfg/*.dtb` | `acore_cfg_r.img` | 0xAB000000 | ACFG |

**Note:** `_R` suffix = Recovery partition variant (same binary, different output name)

---

### **Phase 6: Key Fetching Process (Original)**

#### **How Keys Were Accessed:**

```python
# In create_signed_images.py (if it existed) or manual script

import os

# 1. Read configuration
config_file = "kms_sign/configs/image_configs.json"
with open(config_file, 'r') as f:
    configs = json.load(f)

# 2. Get key file path for customer
oem = "ppj_fvg4"
key_file_relative = configs[oem]["local_key_file"]
# Returns: "../../../../../../chipcode/j6b_sdk/device/horizon/j6/secure_keys_files/spl_rsa_common_img_priv.pem"

# 3. Resolve absolute path
script_dir = os.path.dirname(os.path.abspath(__file__))
key_file_path = os.path.join(script_dir, key_file_relative)
key_file_path = os.path.abspath(key_file_path)
# Results in: /path/to/chipcode/j6b_sdk/device/horizon/j6/secure_keys_files/spl_rsa_common_img_priv.pem

# 4. Verify key file exists
if not os.path.exists(key_file_path):
    raise Exception(f"Key file not found: {key_file_path}")

# 5. Read RSA private key from PEM file
with open(key_file_path, 'r') as f:
    pem_content = f.read()
    # PEM file contains:
    # -----BEGIN RSA PRIVATE KEY-----
    # MIIJKAIBAAKCAgEA...
    # -----END RSA PRIVATE KEY-----

# 6. Pass to signing tool
subprocess.run([
    "python3", "mk_hb_img.py",
    input_bin, output_img, key_file_path,  # ← Key passed as file path
    load_addr, rollback_ver, sign_type, ...
])
```

#### **Key Security Model:**

```
Developer Workstation
    │
    ├─► Git Clone SDK
    │   └─► Keys included in source tree
    │
    ├─► File System Access
    │   └─► Read: spl_rsa_common_img_priv.pem
    │
    ├─► Python Script
    │   └─► Load key into memory
    │
    └─► Sign Image
        └─► Generate RSA signature
```

**Security Issues:**
- ⚠️ Private keys stored in source code repository
- ⚠️ Keys accessible to all developers
- ⚠️ No hardware security module protection
- ⚠️ Keys can be copied/extracted
- ⚠️ Suitable for development only, NOT production

---

## Complete Detailed Flow: Binary → Signed Image

### **End-to-End Process (Original Design)**

```
┌──────────────────────────────────────────────────────────────────────┐
│  STEP 1: BUILD PHASE - Generate Unsigned Binaries                   │
└──────────────────────────────────────────────────────────────────────┘

./build.sh -P ppj_fvg4
    │
    └─► chipcode/j6b_sdk/hbbin/build.sh::all()
            │
            ├─► mk_bl31()
            │   ├─ Copy from: SDK/boot/j6b/release/bl31.bin
            │   └─ Output: deploy/bl31/bl31.bin (ELF binary, ~150KB)
            │
            ├─► mk_acore_cfg()
            │   ├─ Compile DTB: bl31-dts/hobot-j6b-bl31.dts
            │   └─ Output: deploy/acore_cfg/hobot-j6x-bl31.dtb (~50KB)
            │
            ├─► mk_optee() [part of mcubin]
            │   └─ Output: deploy/optee/debug/tee-pager_v2.bin (~250KB)
            │
            └─► mk_uboot() [part of mcubin]
                └─ Output: deploy/uboot/u-boot.bin (~800KB)

┌──────────────────────────────────────────────────────────────────────┐
│  STEP 2: SIGNING PHASE - Manual or Scripted (NOT AUTOMATED)         │
└──────────────────────────────────────────────────────────────────────┘

# Developer must manually run signing for each image:

cd chipcode/j6b_sdk/build_tools/hobot_tools/secure_tools

┌───────────────────────────────────────────────────────────────┐
│ Sign BL31 Image                                               │
└───────────────────────────────────────────────────────────────┘

python3 mk_hb_img.py \
    ../../../out/deploy/bl31/bl31.bin \              # Input: unsigned binary
    ../../../out/deploy/bl31/bl31.img.bin \          # Output: signed image
    ../../../device/horizon/j6/secure_keys_files/spl_rsa_common_img_priv.pem \  # KEY FILE
    0xA0100000 \                                     # Load address
    1 \                                              # Rollback version
    0 \                                              # Sign type (RSA)
    3 \                                              # HB image version
    BL31                                             # Magic identifier

    ┌─────────────────────────────────────────────────────────────┐
    │ INSIDE mk_hb_img.py - What Happens:                         │
    └─────────────────────────────────────────────────────────────┘
    
    1. Read Input Binary:
       binary_data = read("bl31.bin")  # ~150KB
    
    2. Load RSA Private Key from PEM File:
       from hb_sec import blk_img_sec
       signer = blk_img_sec("spl_rsa_common_img_priv.pem")
       # Parses PEM file:
       # -----BEGIN RSA PRIVATE KEY-----
       # MIIJKAIBAAKCAgEA... (RSA-4096 modulus, exponent, etc.)
       # -----END RSA PRIVATE KEY-----
    
    3. Calculate SHA-256 Hash:
       import hashlib
       hash_value = hashlib.sha256(binary_data).digest()
       # Output: 32 bytes (256 bits)
       # Example: b'\x3a\x5f\x12\x9e...'
    
    4. Sign Hash with RSA Private Key:
       signature = signer.sign(hash_value)
       # RSA-4096 signature = 512 bytes
       # Uses PKCS#1 v1.5 padding
       # Example: b'\x8c\x4a\x91\x3f...' (512 bytes)
    
    5. Build Image Header:
       header = pack('<IIIIIII', 
           0x544f4248,        # Magic: "HBOT"
           0xA0100000,        # Load address
           len(binary_data),  # Image size
           1,                 # Rollback version
           0, 0, 0            # Reserved
       )
       # Total header with padding: 3584 bytes
    
    6. Assemble Final Signed Image:
       signed_image = signature (512B) + header (3584B) + binary_data
       # Total: 4096 + 150KB = ~154KB
    
    7. Write Signed Image:
       write("bl31.img.bin", signed_image)

cp ../../../out/deploy/bl31/bl31.img.bin ../../../out/product/bl31.img

┌───────────────────────────────────────────────────────────────┐
│ Repeat for All Images                                         │
└───────────────────────────────────────────────────────────────┘

# Sign OPTEE
python3 mk_hb_img.py deploy/optee/tee-pager_v2.bin deploy/optee/tee-pager_v2.img.bin \
    key.pem 0xA2000000 1 0 3 BL32

# Sign UBOOT  
python3 mk_hb_img.py deploy/uboot/u-boot.bin deploy/uboot/u-boot.img.bin \
    key.pem 0xAB200000 1 0 3 BL33

# Sign ACFG (special: includes hashes of BL31/OPTEE/UBOOT)
python3 mk_hb_img.py deploy/acore_cfg/hobot-j6x-bl31.dtb deploy/acore_cfg/acfg.img.bin \
    key.pem 0xAB000000 1 0 4 ACFG \
    product/bl31.img product/optee.img product/uboot.img

┌──────────────────────────────────────────────────────────────────────┐
│  STEP 3: FINAL OUTPUT - Signed Images                               │
└──────────────────────────────────────────────────────────────────────┘

out/product/
├── bl31.img        ← Signed BL31 (ARM Trusted Firmware)
├── bl31_r.img      ← Recovery partition (same binary, different name)
├── optee.img       ← Signed OP-TEE OS
├── optee_r.img     ← Recovery partition
├── uboot.img       ← Signed U-Boot bootloader
├── uboot_r.img     ← Recovery partition
├── acore_cfg.img   ← Signed device tree + hash table
└── acore_cfg_r.img ← Recovery partition
```

---

## Detailed Image Structure (Original Design)

### **Signed Image Anatomy**

```
┌────────────────────────────────────────────────────────────────┐
│ BL31.IMG - Signed Bootloader Image Structure                  │
└────────────────────────────────────────────────────────────────┘

Offset    Size     Content                   Description
─────────────────────────────────────────────────────────────────
0x0000    512B     RSA Signature             SHA-256(header+binary) signed with RSA-4096
                                             ┌──────────────────────────────────────┐
                                             │ Signature Verification:              │
                                             │ 1. Extract public key from eFuse     │
                                             │ 2. Decrypt signature → hash_expected │
                                             │ 3. Calculate SHA-256(image) → hash   │
                                             │ 4. Compare: hash == hash_expected    │
                                             └──────────────────────────────────────┘

0x0200    64B      Image Header              ┌─ Magic: 0x544F4248 ("HBOT")
(512)                                         ├─ Load Address: 0xA0100000
                                              ├─ Image Length: 150KB
                                              ├─ Rollback Version: 1
                                              └─ Reserved: 0x00...

0x0240    3520B    Header Padding            Reserved/zeros to align to 4KB
(576)

0x1000    ~150KB   BL31 Binary               ┌─ ELF executable code
(4096)                                        ├─ ARM Trusted Firmware BL31
                                              ├─ Exception handlers
                                              ├─ Secure monitor calls (SMC)
                                              └─ Platform initialization code

EOF
```

### **Key Generation and Storage (Original)**

```
┌──────────────────────────────────────────────────────────────────┐
│ How Keys Were Originally Generated                              │
└──────────────────────────────────────────────────────────────────┘

# Generate RSA-4096 key pair (done once by SDK provider)
openssl genrsa -out spl_rsa_common_img_priv.pem 4096

# Extract public key
openssl rsa -in spl_rsa_common_img_priv.pem \
            -pubout \
            -out spl_rsa_common_img_pub.pem

# Store in SDK
chipcode/j6b_sdk/device/horizon/j6/secure_keys_files/
├── spl_rsa_common_img_priv.pem   ← Private key (for signing)
└── spl_rsa_common_img_pub.pem    ← Public key (for verification)

# Public key programmed into hardware eFuse (one-time programmable)
# Boot ROM uses this public key to verify signatures
```

---

## Security Verification Flow (Boot Time)

### **How Device Verifies Signed Images**

```
┌──────────────────────────────────────────────────────────────────┐
│ Secure Boot Verification (Hardware Boot ROM)                    │
└──────────────────────────────────────────────────────────────────┘

Power On / Reset
    │
    ▼
┌─────────────────────────────────────────────────────────────────┐
│ Boot ROM (Read-Only Memory)                                     │
│ • Cannot be modified                                            │
│ • Contains public key hash in eFuse                             │
└─────────────────────────────────────────────────────────────────┘
    │
    ▼
Read bl31.img from Flash
    │
    ├─► Extract Signature (offset 0x0000, 512 bytes)
    ├─► Extract Header (offset 0x0200, 64 bytes)  
    └─► Extract Binary (offset 0x1000, ~150KB)
    │
    ▼
┌─────────────────────────────────────────────────────────────────┐
│ Verify Public Key (from eFuse)                                  │
│ • Read public key from eFuse                                    │
│ • Compare with expected hash                                    │
└─────────────────────────────────────────────────────────────────┘
    │
    ▼
┌─────────────────────────────────────────────────────────────────┐
│ Verify Signature                                                │
│                                                                 │
│ 1. Calculate: hash_actual = SHA256(header + binary)            │
│ 2. Decrypt signature with public key: hash_expected            │
│ 3. Compare: hash_actual == hash_expected                        │
└─────────────────────────────────────────────────────────────────┘
    │
    ├─ MATCH ──────────► Continue Boot (Load BL31 to 0xA0100000)
    │
    └─ MISMATCH ───────► HALT (Security Violation)
                         • Red LED / Debug UART message
                         • Device stops booting
                         • Cannot be bypassed
```

---

## File Paths and Locations (Original Design)

### **Directory Structure**

```
mpu/prj.mpu_qnx/
├── build.sh ─────────────────────────► Entry point
│
├── build/core/main_build.sh ─────────► Environment setup
│
├── chipcode/j6b_sdk/
│   ├── build.sh ─────────────────────► SDK build entry
│   │
│   ├── hbbin/build.sh ───────────────► Binary build (ORIGINAL: no signing)
│   │
│   ├── device/horizon/j6/
│   │   └── secure_keys_files/
│   │       ├── spl_rsa_common_img_priv.pem ← RSA PRIVATE KEY
│   │       └── spl_rsa_common_img_pub.pem  ← RSA PUBLIC KEY
│   │
│   ├── build_tools/hobot_tools/
│   │   └── secure_tools/
│   │       ├── mk_hb_img.py ─────────► SDK signing tool
│   │       ├── avbtool.py ───────────► AVB signing tool
│   │       └── hb_sec/ ──────────────► RSA signing library
│   │
│   └── out/
│       ├── deploy/ ──────────────────► Unsigned binaries
│       │   ├── bl31/bl31.bin
│       │   ├── optee/tee-pager_v2.bin
│       │   ├── uboot/u-boot.bin
│       │   └── acore_cfg/hobot-j6x-bl31.dtb
│       │
│       └── product/ ─────────────────► Signed images (manual copy)
│           ├── bl31.img
│           ├── optee.img
│           ├── uboot.img
│           └── acore_cfg.img
│
└── system/security/kms/ ─────────────► (Did not exist in original)
```

---

```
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
                                ▼
                    ┌───────────────────────────────────────┐
                    │  PHASE 1: Component Build             │
                    │  (Build unsigned binaries)            │
                    └───────────────────────────────────────┘
                                │
                                ├─► mk_mcubin()
                                │   └─► Output: deploy/mcubin/*.bin
                                │
                                ├─► mk_fpt()
                                │   └─► Output: deploy/fpt/*.pkg
                                │
                                ├─► mk_bl31()
                                │   └─► Output: deploy/bl31/bl31.bin (unsigned)
                                │
                                ├─► mk_acore_cfg()
                                │   └─► Output: deploy/acore_cfg/hobot-j6x-bl31.dtb (unsigned)
                                │
                                ├─► mk_hsm()
                                │   └─► Output: deploy/hsm/*.pkg
                                │
                                ├─► mk_keyimage()
                                ├─► mk_ddr()
                                ├─► mk_misc()
                                ├─► mk_scp()
                                ├─► mk_r52stl()
                                ├─► mk_static_indicator_benchmark()
                                └─► mk_qnxdtb()
                                        │
                                        ▼
                            ┌──────────────────────────────────────┐
                            │  Output: deploy/ (unsigned binaries) │
                            │  • bl31/bl31.bin                     │
                            │  • optee/tee-pager_v2.bin            │
                            │  • uboot/u-boot.bin                  │
                            │  • acore_cfg/hobot-j6x-bl31.dtb      │
                            └──────────────────────────────────────┘
                                        │
                                        │ NO AUTOMATED SIGNING
                                        │ (Original design stops here)
                                        │
                                        ▼
                    ┌───────────────────────────────────────────────┐
                    │  PHASE 2: Manual Image Signing (if done)     │
                    │  Developer must manually execute:             │
                    └───────────────────────────────────────────────┘
                                        │
                    ┌───────────────────┴───────────────────┐
                    │                                       │
                    ▼                                       ▼
        ┌──────────────────────────┐        ┌──────────────────────────┐
        │ Manual mk_hb_img.py      │        │ partitions.py            │
        │ (Sign each image)        │        │ (Create partition table) │
        └──────────────────────────┘        └──────────────────────────┘
                    │                                       │
                    │ For each bootloader:                  │
                    │ • BL31                                │
                    │ • OPTEE                               │
                    │ • UBOOT                               │
                    │ • ACFG                                │
                    │                                       │
                    ▼                                       │
    ┌─────────────────────────────────────────┐            │
    │ mk_hb_img.py execution (PER IMAGE):     │            │
    │                                         │            │
    │ python3 mk_hb_img.py \                  │            │
    │   deploy/bl31/bl31.bin \                │◄───────────┘
    │   deploy/bl31/bl31.img.bin \            │
    │   secure_keys_files/spl_*.pem \         │
    │   0xA0100000 1 0 3 BL31                 │
    │                                         │
    │ Process:                                │
    │ 1. Read binary: bl31.bin                │
    │ 2. Read PEM key from filesystem         │
    │ 3. Calculate SHA-256 hash               │
    │ 4. Sign hash with RSA-4096              │
    │ 5. Build header (4KB)                   │
    │ 6. Assemble: [sig][header][binary]      │
    │ 7. Write: bl31.img.bin                  │
    └─────────────────────────────────────────┘
                    │
                    ▼
    ┌─────────────────────────────────────────┐
    │ Output: deploy/ (signed images)         │
    │ • bl31/bl31.img.bin                     │
    │ • optee/tee-pager_v2.img.bin            │
    │ • uboot/u-boot.img.bin                  │
    │ • acore_cfg/hobot-j6x-bl31.img.dtb      │
    └─────────────────────────────────────────┘
                    │
                    ▼
    ┌─────────────────────────────────────────┐
    │ PHASE 3: Manual Copy to Product         │
    │                                         │
    │ cp deploy/bl31/bl31.img.bin \           │
    │    product/bl31.img                     │
    │                                         │
    │ cp deploy/optee/*.img.bin \             │
    │    product/optee.img                    │
    │                                         │
    │ (Repeat for all images...)              │
    └─────────────────────────────────────────┘
                    │
                    ▼
    ┌─────────────────────────────────────────┐
    │ Final Output: product/ (.img files)     │
    │ • bl31.img        (signed, ready)       │
    │ • bl31_r.img      (recovery variant)    │
    │ • optee.img       (signed, ready)       │
    │ • optee_r.img     (recovery variant)    │
    │ • uboot.img       (signed, ready)       │
    │ • uboot_r.img     (recovery variant)    │
    │ • acore_cfg.img   (signed, ready)       │
    │ • acore_cfg_r.img (recovery variant)    │
    └─────────────────────────────────────────┘
                    │
                    ▼
    ┌─────────────────────────────────────────┐
    │ PHASE 4: partitions.py Integration      │
    │ (Partition table generation)            │
    │                                         │
    │ python3 partitions.py \                 │
    │   --image-path product/ \               │
    │   --output flash.img                    │
    │                                         │
    │ Process:                                │
    │ • Read all .img files from product/     │
    │ • Create partition table                │
    │ • Assemble final flash image            │
    │ • Include boot, recovery partitions     │
    └─────────────────────────────────────────┘
                    │
                    ▼
    ┌─────────────────────────────────────────┐
    │ Final Flash Image: flash.img            │
    │                                         │
    │ [MBR/GPT]                               │
    │ [Partition 1: BL31]                     │
    │ [Partition 2: BL31_R (recovery)]        │
    │ [Partition 3: OPTEE]                    │
    │ [Partition 4: OPTEE_R]                  │
    │ [Partition 5: UBOOT]                    │
    │ [Partition 6: UBOOT_R]                  │
    │ [Partition 7: ACFG]                     │
    │ [Partition 8: ACFG_R]                   │
    │ ...                                     │
    └─────────────────────────────────────────┘
```

---

## Key Differences: BEFORE vs AFTER

### **BEFORE (Original Design)**

#### 1. **Build Script Structure**
```bash
# chipcode/j6b_sdk/hbbin/build.sh (ORIGINAL)

function all
{
    mk_mcubin
    mk_fpt
    mk_bl31
    mk_acore_cfg
    mk_hsm
    mk_keyimage
    mk_ddr
    mk_misc
    mk_scp
    mk_r52stl
    mk_static_indicator_benchmark
    mk_qnxdtb
    
    # NO SIGNING STEP HERE
}

# Main execution
if [ "$cmd" = "clean" ]; then
    echo "start to clean"
    clean
else
    echo "start to make hbbin:"
    all
    # BUILD ENDS HERE - NO SIGNING
fi
```

#### 2. **No Signing Orchestration**
- ❌ No `sign_secure_boot_images()` function
- ❌ No `sign_secure_boot_images.sh` script
- ❌ No separation between build and signing phases
- ❌ Images produced were unsigned binaries

#### 3. **No KMS/HSM Support**
- ❌ No smartcard integration
- ❌ No `PART_BUILD_WITH_KMS_KEYS` environment variable
- ❌ No `SMARTCARD_PINCODE` handling
- ❌ No `mk_hb_img_bosch_adapted.py` (KMS signing tool)

#### 4. **No Image Signing Scripts**
The following files **DID NOT EXIST**:
- ❌ `sign_secure_boot_images.sh`
- ❌ `create_signed_images.py`
- ❌ `mk_hb_img_bosch_adapted.py`
- ❌ `kms_sign/configs/image_configs.json`

#### 5. **Output Location**
```
chipcode/j6b_sdk/out/debug-qnx-64/target/
├── deploy/          ← Raw binaries (unsigned)
│   ├── bl31/bl31.bin
│   ├── acore_cfg/*.dtb
│   └── ...
└── product/         ← EMPTY (no signed images)
```

#### 6. **Partitions.py (Direct Execution)**
- Called directly from build.sh: `partitions.py -m "${@:1}"`
- Used hardcoded partition config directory: `sub_config/`
- JSON files had `pre_cmd` field that triggered signing during GPT creation
- No wrapper, no dynamic config selection

---

### **AFTER (New Design with KMS)**

#### 1. **Build Script Structure**
```bash
# chipcode/j6b_sdk/hbbin/build.sh (NEW)

function all
{
    mk_mcubin
    mk_fpt
    mk_bl31
    mk_acore_cfg
    mk_hsm
    mk_keyimage
    mk_ddr
    mk_misc
    mk_scp
    mk_r52stl
    mk_static_indicator_benchmark
    mk_qnxdtb
    
    # NO SIGNING HERE - MOVED TO SEPARATE STEP
}

function sign_secure_boot_images    # ← NEW FUNCTION
{
    # Orchestrates signing after build
    # Calls sign_secure_boot_images.sh
}

# Main execution
if [ "$cmd" = "clean" ]; then
    echo "start to clean"
    clean
else
    echo "start to make hbbin:"
    all
    
    # NEW: Sign images after build
    sign_secure_boot_images || { 
        echo "ERROR: Failed to sign images"
        exit 1
    }
fi
```

#### 2. **Signing Orchestration Added**
- ✅ New `sign_secure_boot_images()` function in `build.sh`
- ✅ New `sign_secure_boot_images.sh` orchestrator script
- ✅ Clear separation: **Build Phase** → **Signing Phase**
- ✅ Loops through 10 images (bl31, optee, uboot, acfg, vbmeta + recovery variants)

#### 3. **KMS/HSM Support**
- ✅ Smartcard/HSM integration via `lib_ecupki_client.py`
- ✅ `PART_BUILD_WITH_KMS_KEYS=y` enables KMS mode
- ✅ `SMARTCARD_PINCODE` for authentication
- ✅ `mk_hb_img_bosch_adapted.py` for KMS signing

#### 4. **Dual Signing Modes**
```bash
# In sign_secure_boot_images.sh (called BEFORE partitions.py)
if [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ]; then
    # KMS Mode: Use smartcard + HSM
    mk_hb_img_bosch_adapted.py
else
    # Local Mode: Use .pem files
    mk_hb_img.py (SDK original)
fi
```

#### 5. **Partition Wrapper Added**
```bash
# In build_tools/hobot_tools/core/build.sh::build_img()

# OLD (Original):
partitions.py -m "${@:1}"

# NEW (KMS Integration):
partitions_kms_wrapper.py -m "${@:1}"
    ↓
    wrapper checks PART_BUILD_WITH_KMS_KEYS
    wrapper selects sub_config/ or sub_config_kms/
    wrapper validates signed images (if KMS=y)
    ↓
    wrapper calls: partitions.py -m "${@:1}"  ← ALWAYS EXECUTED
```

#### 5. **Output Location**
```
chipcode/j6b_sdk/out/debug-qnx-64/target/
├── deploy/          ← Raw binaries (unsigned)
│   ├── bl31/bl31.bin
│   ├── acore_cfg/*.dtb
│   └── ...
└── product/         ← Signed images (.img)
    ├── bl31.img     ← SIGNED
    ├── optee.img    ← SIGNED
    ├── uboot.img    ← SIGNED
    ├── acfg.img     ← SIGNED
    └── vbmeta.img   ← SIGNED
```

#### 6. **Partitions.py**
- Updated to support both KMS and local signing modes
- Dynamic path resolution based on `PART_BUILD_WITH_KMS_KEYS`
- Handles customer-specific key configurations

---

## Summary Table

| Aspect | **BEFORE (Original)** | **AFTER (New with KMS)** |
|--------|----------------------|--------------------------|
| **Build Command** | `./build.sh -P ppj_fvg4` | `PART_BUILD_WITH_KMS_KEYS=y SMARTCARD_PINCODE=<pin> ./build.sh -P ppj_fvg4` |
| **Signing** | ❌ No signing | ✅ Automated signing (KMS or local) |
| **Smartcard** | ❌ Not supported | ✅ Fully integrated |
| **Build Flow** | All-in-one `all()` function | Build → Sign (two-phase) |
| **Scripts** | 1 main script | 4+ scripts (orchestration) |
| **Output** | Unsigned binaries | Signed `.img` files |
| **Flexibility** | Fixed/hardcoded | Dual-mode (KMS/Local) |
| **Security** | Dev keys only | Production HSM support |

---

## What Changed in Each File

### **1. chipcode/j6b_sdk/hbbin/build.sh**
**BEFORE:**
- `all()` function built everything and ended
- No post-build signing

**AFTER:**
- Added `sign_secure_boot_images()` function
- Calls signing orchestrator after `all()` completes

---

### **2. chipcode/j6b_sdk/build_tools/hobot_tools/partition_tools/sign_secure_boot_images.sh**
**BEFORE:**
- **DID NOT EXIST**

**AFTER:**
- **NEW FILE**: Orchestrates signing of 10 secure boot images
- Checks `PART_BUILD_WITH_KMS_KEYS` to select KMS or local mode
- Loops through images and calls `create_signed_images.py`

---

### **3. system/security/kms/script/create_signed_images.py**
**BEFORE:**
- **DID NOT EXIST** or was very basic

**AFTER:**
- **NEW/ENHANCED**: Main signing dispatcher
- Selects between:
  - `mk_hb_img_bosch_adapted.py` (KMS mode)
  - `mk_hb_img.py` (Local mode)
- Reads configs from `kms_sign/configs/image_configs.json`

---

### **4. system/security/kms/script/mk_hb_img_bosch_adapted.py**
**BEFORE:**
- **DID NOT EXIST**

**AFTER:**
- **NEW FILE**: Bosch-adapted signing tool
- Integrates with ESCRYPT KMS via `lib_ecupki_client.py`
- Authenticates with smartcard PIN
- Requests signatures from HSM

---

### **5. chipcode/j6b_sdk/build_tools/hobot_tools/partition_tools/partitions.py**
**BEFORE:**
- Likely had hardcoded image paths
- Assumed pre-signed or unsigned images

**AFTER:**
- Updated to handle dynamic image paths
- Supports both KMS and local signing output locations
- Customer-specific configurations

---

### **6. system/security/kms/script/avbtool.py**
**BEFORE:**
- Standard Android AVB tool (if it existed)

**AFTER:**
- Enhanced for vbmeta signing with KMS support
- Integrated with smartcard authentication

---

## Migration Path

If you need to revert to the original behavior:

```bash
# Use local development keys (original behavior)
export PART_BUILD_WITH_KMS_KEYS=n
./build.sh -P ppj_fvg4

# Or simply don't set the variable (defaults to 'n')
./build.sh -P ppj_fvg4
```

This will use the local `.pem` key files instead of the smartcard/HSM.
