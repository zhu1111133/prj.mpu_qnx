# KMS Signing Debug Flow - Step-by-Step Guide

## Overview

This document provides a detailed, step-by-step debug flow showing exactly how each secure boot image is signed with KMS (Key Management System). Use this for troubleshooting, presentations, or understanding the complete signing process.

---

## 🎯 Build Command Entry Point

```bash
cd /home/<NTID>/MPC4/mpu/prj.mpu_qnx
export PART_BUILD_WITH_KMS_KEYS=y
./build.sh -P ppj_fvg4
```

**Debug Checkpoint 1:** Verify environment variables are set
```bash
echo "KMS Enabled: $PART_BUILD_WITH_KMS_KEYS"
```

---

## 📊 FUNCTION FLOW DIAGRAMS

### **1. Complete Build System Call Hierarchy**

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
│  • Configures TARGET_ARCHITECTURE=aarch64                          │
│  • Exports paths: TARGET_DEPLOY_DIR, PRODUCT_IMAGE_DIR             │
└───────────────────────────────┬─────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────────┐
│                  chipcode/j6b_sdk/build.sh                          │
│  • Redirects to: build_tools/hobot_tools/core/build.sh             │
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
    └───────────────────────┘       └─────────────────────────┘
                │                               │
                ├─► mk_mcubin()                 │
                ├─► mk_fpt()                    │
                ├─► mk_bl31()    ◄──────────────┼─── Reads: bl31.bin
                ├─► mk_acore_cfg() ◄────────────┼─── Reads: *.dtb
                ├─► mk_hsm()                    │
                ├─► mk_keyimage()               │
                ├─► mk_ddr()                    │
                ├─► mk_misc()                   │
                ├─► mk_scp()                    │
                ├─► mk_r52stl()                 │
                ├─► mk_static_indicator...()    │
                └─► mk_qnxdtb()                 │
                                                │
                                                ▼
                        ┌───────────────────────────────────────┐
                        │  sign_secure_boot_images()            │
                        └───────────────┬───────────────────────┘
                                        │
                                        ▼
                        ┌───────────────────────────────────────┐
                        │  sign_secure_boot_images.sh           │
                        │  (Bash orchestrator)                  │
                        └───────────────┬───────────────────────┘
                                        │
                        ┌───────────────┴───────────────┐
                        │  Loop: 10 images              │
                        │  • bl31, bl31_r               │
                        │  • optee, optee_r             │
                        │  • uboot, uboot_r             │
                        │  • acfg, acfg_r               │
                        │  • vbmeta, vbmeta_r           │
                        └───────────────┬───────────────┘
                                        │
                        ┌───────────────┴───────────────────────┐
                        │ Per Image: create_signed_images.py    │
                        └───────────────┬───────────────────────┘
                                        │
                        ┌───────────────┴───────────────────────┐
                        │ Tool Selection (based on env var)     │
                        └───┬───────────────────────────────┬───┘
                            │                               │
                            ▼                               ▼
            ┌───────────────────────────┐   ┌───────────────────────────┐
            │  mk_hb_img_bosch_adapted  │   │  mk_hb_img.py             │
            │  (KMS/HSM Mode)           │   │  (Local Dev Mode)         │
            │  PART_BUILD_WITH_KMS_KEYS=y│  │  PART_BUILD_WITH_KMS_KEYS=n│
            └───────────────────────────┘   └───────────────────────────┘
                            │                               │
                            ▼                               ▼
            ┌───────────────────────────┐   ┌───────────────────────────┐
            │ • Connect to smartcard    │   │ • Read local .pem key     │
            │ • Authenticate with PIN   │   │ • Sign with OpenSSL       │
            │ • Request signature       │   │ • Build image locally     │
            │ • Build signed image      │   │                           │
            └───────────────────────────┘   └───────────────────────────┘
                            │                               │
                            └───────────────┬───────────────┘
                                            │
                                            ▼
                            ┌───────────────────────────────────┐
                            │  Output: product/<image>.img      │
                            │  • bl31.img, optee.img, etc.      │
                            └───────────────────────────────────┘
```

---

### **2. Signing Orchestrator Flow (sign_secure_boot_images.sh)**

```
┌────────────────────────────────────────────────────────────────────────┐
│                 sign_secure_boot_images.sh                             │
│                        (Entry Point)                                   │
└────────────────────────────┬───────────────────────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  STEP 1: KMS Mode Guard (hbbin/build.sh)       │
        │  ────────────────────────────────────────────  │
        │  if [ "${PART_BUILD_WITH_KMS_KEYS}" != "y" ]  │
        │      return 0  # Skip ALL signing (KMS OFF)    │
        │  fi                                             │
        │  # sign_secure_boot_images.sh = KMS-only       │
        │  # No SIGNING_MODE=Local path exists           │
        │  # PIN/KEY_ID: auto-read from kms_key.cfg      │
        └────────────────────┬───────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  STEP 2: Initialize Paths                      │
        │  ────────────────────────────────────────────  │
        │  DEPLOY_PATH="${TARGET_DEPLOY_DIR}"            │
        │  IMAGE_PATH="${PRODUCT_IMAGE_DIR}"             │
        │  OEM="${RB_CUSTOMER_NAME:-ppj_fvg4}"           │
        │  PYTHON_SCRIPT="create_signed_images.py"       │
        └────────────────────┬───────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  STEP 3: Define Image Array                    │
        │  ────────────────────────────────────────────  │
        │  IMAGES=(                                       │
        │    "bl31"    "bl31_r"                          │
        │    "optee"   "optee_r"                         │
        │    "uboot"   "uboot_r"                         │
        │    "acfg"    "acfg_r"                          │
        │    "vbmeta"  "vbmeta_r"                        │
        │  )                                              │
        └────────────────────┬───────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  STEP 4: Loop Through Images                   │
        │  ────────────────────────────────────────────  │
        │  for IMAGE_NAME in "${IMAGES[@]}"; do          │
        └────────────────────┬───────────────────────────┘
                             │
            ┌────────────────┴────────────────┐
            │  Per Image Iteration (10x)      │
            └────────────────┬────────────────┘
                             ▼
        ┌────────────────────────────────────────────────────────┐
        │  STEP 4.1: Build Python Command (KMS-only)             │
        │  ────────────────────────────────────────────────────  │
        │  # No --pincode: Python reads PIN from kms_key.cfg      │
        │  CMD="python3 create_signed_images.py \              │
        │       --deploy_path ${DEPLOY_PATH} \                   │
        │       --oem         ${OEM} \                           │
        │       --image_name  ${IMAGE_NAME} \                    │
        │       # (no --pincode arg)                              │
        │  # ⚠ Python has internal image_list of 5 images        │
        │  CMD="python3 create_signed_images.py \              │
        │       --deploy_path ${DEPLOY_PATH} \                   │
        │       --oem         ${OEM} \                           │
        └────────────────────┬───────────────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  STEP 4.2: Execute Python Script               │
        │  ────────────────────────────────────────────  │
        │  if eval ${CMD}; then                          │
        │    SUCCESSFUL=$((SUCCESSFUL + 1))              │
        │  else                                           │
        │    FAILED=$((FAILED + 1))                      │
        │  fi                                             │
        └────────────────────┬───────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  Return to Loop (next image)                   │
        └────────────────────┬───────────────────────────┘
                             │
        ┌────────────────────┴────────────────┐
        │  After all 10 images processed      │
        └────────────────┬────────────────────┘
                         │
                         ▼
        ┌────────────────────────────────────────────────┐
        │  STEP 5: Summary Report                        │
        │  ────────────────────────────────────────────  │
        │  echo "Successful: ${SUCCESSFUL}"              │
        │  echo "Failed: ${FAILED}"                      │
        │  echo "Total: ${TOTAL}"                        │
        │                                                 │
        │  if [ ${FAILED} -eq 0 ]; then                  │
        │    exit 0  # Success                           │
        │  else                                           │
        │    exit 1  # Failure                           │
        │  fi                                             │
        └────────────────────────────────────────────────┘
```

---

### **3. Python Signing Script Flow (create_signed_images.py)**

```
┌────────────────────────────────────────────────────────────────────────┐
│         create_signed_images.py --image_name bl31 --pincode XXX        │
│                        (Python Entry Point)                            │
└────────────────────────────┬───────────────────────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  main()                                         │
        │  ────────────────────────────────────────────  │
        │  1. Parse arguments (argparse)                 │
        │  2. Detect KMS mode from env var               │
        │  3. Load image_configs.json                    │
        └────────────────────┬───────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────────────────┐
        │  Load Configuration                                         │
        │  ────────────────────────────────────────────────────────  │
        │  configs = json.load("image_configs.json")                 │
        │  oem_config = configs["ppj_fvg4"]  # from --oem arg       │
        │  # PIN + KEY_ID auto-read from kms_key.cfg:               │
        │  pin_code = get_smartcard_pw(kms_key_cfg)                 │
        │  key_id   = get_sec_boot_sign(kms_key_cfg)               │
        │  img_cfg = oem_config.get("bl31")  # per-image params     │
        └────────────────────┬───────────────────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  Image Type Detection                          │
        │  ────────────────────────────────────────────  │
        │  if image_name in ["vbmeta", "vbmeta_r"]:     │
        │    sign_vbmeta_image()  ──────┐               │
        │  else:                         │               │
        │    sign_bootloader_image() ────┼───┐          │
        └────────────────────────────────┘   │          │
                                             │          │
                ┌────────────────────────────┘          │
                │                                        │
                ▼                                        ▼
┌───────────────────────────────┐    ┌────────────────────────────────────┐
│  sign_bootloader_image()      │    │  sign_vbmeta_image()               │
│  (bl31, optee, uboot, acfg)   │    │  (vbmeta only)                     │
└───────────────┬───────────────┘    └───────────────┬────────────────────┘
                │                                     │
                ▼                                     │
┌───────────────────────────────────────────┐        │
│  Tool Selection                            │        │
│  ───────────────────────────────────────  │        │
│  if KMS_ENABLED:                           │        │
│    tool = "mk_hb_img_bosch_adapted.py"    │        │
│  else:                                     │        │
│    tool = "mk_hb_img.py"                  │        │
└───────────────┬───────────────────────────┘        │
                │                                     │
                ▼                                     │
┌───────────────────────────────────────────┐        │
│  Build File Paths                          │        │
│  ───────────────────────────────────────  │        │
│  input  = deploy/bl31/bl31.bin            │        │
│  tmp    = deploy/bl31/bl31.img.bin        │        │
│  output = product/img_packages/bl31.img                │        │
└───────────────┬───────────────────────────┘        │
                │                                     │
                ▼                                     │
┌───────────────────────────────────────────┐        │
│  Build Signing Command                     │        │
│  ───────────────────────────────────────  │        │
│  cmd = [                                   │        │
│    "python3",                              │        │
│    tool,                                   │        │
│    input,                                  │        │
│    tmp,                                    │        │
│    "0xA0100000",  # load_addr             │        │
│    "1",           # rollback              │        │
│    "0",           # sign_type             │        │
│    "0",           # spl_av                │        │
│    "3",           # version               │        │
│    "BL31",        # magic                 │        │
│    pin_code,      # from kms_key.cfg      │        │
│    key_id         # KMS only              │        │
│  ]                                         │        │
└───────────────┬───────────────────────────┘        │
                │                                     │
                ▼                                     │
┌───────────────────────────────────────────┐        │
│  Execute Signing Tool                      │        │
│  ───────────────────────────────────────  │        │
│  result = subprocess.run(cmd)              │        │
│                                             │        │
│  if result.returncode == 0:                │        │
│    copy(tmp, output)                       │        │
│    return 0                                │        │
│  else:                                     │        │
│    return -1                               │        │
└────────────────────────────────────────────┘        │
                                                      │
                                                      ▼
                            ┌─────────────────────────────────────────┐
                            │  VBMeta Special Handling                │
                            │  ─────────────────────────────────────  │
                            │  1. Add hash footer to boot.img         │
                            │     avbtool.py add_hash_footer          │
                            │  2. Generate vbmeta.img                 │
                            │     avbtool.py make_vbmeta_image        │
                            └─────────────────────────────────────────┘
```

---

### **4. KMS Signing Tool Flow (mk_hb_img_bosch_adapted.py)**

```
┌────────────────────────────────────────────────────────────────────────┐
│  mk_hb_img_bosch_adapted.py <input> <output> <params> <PIN> <KEY_ID>  │
│                        (KMS Signing Tool)                              │
└────────────────────────────┬───────────────────────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  PHASE 1: Initialization                       │
        │  ────────────────────────────────────────────  │
        │  1. Parse command line arguments               │
        │  2. Validate input file exists                 │
        │  3. Extract parameters:                        │
        │     • input_bin    = "bl31.bin"                │
        │     • output_img   = "bl31.img.bin"            │
        │     • load_addr    = 0xA0100000                │
        │     • rollback_ver = 1                         │
        │     • sign_type    = 0                         │
        │     • spl_av_ver   = 0                         │
        │     • hbimg_ver    = 3                         │
        │     • magic        = "BL31"                    │
        │     • pin          = from kms_key.cfg          │
        │     • key_id       = from [boot_sign_keyinfo]  │
        └────────────────────┬───────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  PHASE 2: Read Input Binary                    │
        │  ────────────────────────────────────────────  │
        │  with open(input_bin, 'rb') as f:              │
        │      binary_data = f.read()                    │
        │                                                 │
        │  binary_size = len(binary_data)  # ~100KB     │
        └────────────────────┬───────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  PHASE 3: Calculate Hash                       │
        │  ────────────────────────────────────────────  │
        │  import hashlib                                │
        │  sha256 = hashlib.sha256()                     │
        │  sha256.update(binary_data)                    │
        │  hash_digest = sha256.digest()  # 32 bytes    │
        └────────────────────┬───────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────────────┐
        │  PHASE 4: Connect to Smartcard/HSM                     │
        │  ────────────────────────────────────────────────────  │
        │  from smartcard.System import readers                  │
        │  reader_list = readers()                               │
        │                                                         │
        │  if len(reader_list) == 0:                             │
        │      ERROR: "No smartcard reader detected"             │
        │      exit(1)                                            │
        │                                                         │
        │  connection = reader_list[0].createConnection()        │
        │  connection.connect()                                  │
        │  print(f"Connected to: {reader_list[0]}")              │
        └────────────────────┬───────────────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  PHASE 5: Authenticate with PIN                │
        │  ────────────────────────────────────────────  │
        │  # Send VERIFY PIN command (APDU)              │
        │  apdu_verify_pin = [                           │
        │      0x00, 0x20, 0x00, 0x00, # VERIFY CMD      │
        │      len(pin), *pin_bytes                      │
        │  ]                                              │
        │                                                 │
        │  response, sw1, sw2 = connection.transmit(apdu)│
        │                                                 │
        │  if sw1 != 0x90 or sw2 != 0x00:                │
        │      ERROR: "PIN verification failed"          │
        │      exit(1)                                    │
        │                                                 │
        │  print("Authentication successful")            │
        └────────────────────┬───────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  PHASE 6: Select Key from HSM                  │
        │  ────────────────────────────────────────────  │
        │  # Send SELECT KEY command (APDU)              │
        │  apdu_select_key = [                           │
        │      0x00, 0xA4, 0x00, 0x00,                   │
        │      len(key_id), *key_id_bytes                │
        │  ]                                              │
        │                                                 │
        │  response, sw1, sw2 = connection.transmit(apdu)│
        │                                                 │
        │  if sw1 != 0x90:                               │
        │      ERROR: f"Key {key_id} not found"          │
        │      exit(1)                                    │
        │                                                 │
        │  print(f"Selected key: {key_id}")              │
        └────────────────────┬───────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────────────┐
        │  PHASE 7: Request Signature from HSM                   │
        │  ────────────────────────────────────────────────────  │
        │  # Send SIGN HASH command (APDU)                       │
        │  apdu_sign = [                                         │
        │      0x00, 0x2A, 0x9E, 0x9A,  # COMPUTE SIGNATURE CMD  │
        │      len(hash_digest), *hash_digest                    │
        │  ]                                                      │
        │                                                         │
        │  response, sw1, sw2 = connection.transmit(apdu_sign)   │
        │                                                         │
        │  if sw1 != 0x90:                                       │
        │      ERROR: "Signature generation failed"              │
        │      exit(1)                                            │
        │                                                         │
        │  signature = bytes(response)  # 512 bytes (RSA-4096)   │
        │  print(f"Signature received: {len(signature)} bytes")  │
        │                                                         │
        │  # NOTE: Private key NEVER leaves HSM!                 │
        │  #       Only signature is returned                    │
        └────────────────────┬───────────────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  PHASE 8: Build HB Image Header                │
        │  ────────────────────────────────────────────  │
        │  header = struct.pack(                         │
        │      "<IIIIII16s",                             │
        │      load_addr,        # 0xA0100000            │
        │      binary_size,      # Actual payload size   │
        │      rollback_ver,     # 1                     │
        │      sign_type,        # 0                     │
        │      spl_av_ver,       # 0                     │
        │      hbimg_ver,        # 3                     │
        │      magic.encode()    # "BL31\x00\x00..."     │
        │  )                                              │
        │  # header_size = 64 bytes                      │
        └────────────────────┬───────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────────────┐
        │  PHASE 9: Assemble Signed Image                        │
        │  ────────────────────────────────────────────────────  │
        │  signed_image = signature + header + binary_data       │
        │                                                         │
        │  Structure:                                             │
        │  ┌──────────────────────────────────────────┐          │
        │  │ Offset 0x0000: Signature (512 bytes)     │          │
        │  │                RSA-4096 from HSM          │          │
        │  ├──────────────────────────────────────────┤          │
        │  │ Offset 0x0200: Header (64 bytes)         │          │
        │  │                Load addr, size, magic     │          │
        │  ├──────────────────────────────────────────┤          │
        │  │ Offset 0x0240: Binary Payload            │          │
        │  │                Original bl31.bin data     │          │
        │  └──────────────────────────────────────────┘          │
        │                                                         │
        │  total_size = 512 + 64 + binary_size                   │
        └────────────────────┬───────────────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  PHASE 10: Write Output File                   │
        │  ────────────────────────────────────────────  │
        │  with open(output_img, 'wb') as f:             │
        │      f.write(signed_image)                     │
        │                                                 │
        │  print(f"Signed image written: {output_img}")  │
        │  print(f"Size: {len(signed_image)} bytes")     │
        └────────────────────┬───────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  PHASE 11: Cleanup & Return                    │
        │  ────────────────────────────────────────────  │
        │  connection.disconnect()                       │
        │  exit(0)  # Success                            │
        └────────────────────────────────────────────────┘
```

---

### **5. VBMeta Special Flow (avbtool.py)**

```
┌────────────────────────────────────────────────────────────────────────┐
│              create_signed_images.py --image_name vbmeta               │
│                     (Detected as VBMeta type)                          │
└────────────────────────────┬───────────────────────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  sign_vbmeta_image() Function                  │
        │  ────────────────────────────────────────────  │
        │  Special handling for Android Verified Boot   │
        └────────────────────┬───────────────────────────┘
                             │
            ┌────────────────┴────────────────┐
            │   Two-Step Process              │
            └────────────────┬────────────────┘
                             │
        ┌────────────────────┴────────────────────┐
        │                                          │
        ▼                                          ▼
┌───────────────────────┐              ┌───────────────────────┐
│  STEP 1:              │              │  STEP 2:              │
│  Add Hash Footer      │              │  Generate VBMeta      │
└───────┬───────────────┘              └───────┬───────────────┘
        │                                       │
        ▼                                       │
┌──────────────────────────────────────┐       │
│  avbtool.py add_hash_footer          │       │
│  ──────────────────────────────────  │       │
│  Command:                             │       │
│  python3 avbtool.py \                │       │
│    add_hash_footer \                 │       │
│    --partition_name boot \           │       │
│    --image deploy/boot.img \         │       │
│    --partition_size 62914560 \       │       │
│    --algorithm SHA256_RSA4096 \      │       │
│    --key RSA_4096_pub_for_kms.pem \     │       │
│    --pincode ${PIN} \                │ ◄─── KMS mode
│    --key_id  ${KEY_ID}                  │ ◄─── from kms_key.cfg [boot_sign_keyinfo]
└──────────────┬───────────────────────┘       │
               │                                │
               ▼                                │
┌──────────────────────────────────────┐       │
│  Inside avbtool.py:                  │       │
│  ──────────────────────────────────  │       │
│  1. Read boot.img                    │       │
│  2. Calculate SHA256 of boot.img     │       │
│  3. KMS signing (PIN from kms_key.cfg): │       │
│     • Connect to smartcard           │       │
│     • Authenticate with PIN          │       │
│     • Request signature from HSM     │       │
│     • Receive 512-byte signature     │       │
│  4. Build AVB footer with hash       │       │
│  5. Append footer to boot.img        │       │
└──────────────┬───────────────────────┘       │
               │                                │
               ▼                                │
┌──────────────────────────────────────┐       │
│  Modified: deploy/boot.img           │       │
│  ─────────────────────────────────   │       │
│  [Original boot.img data]            │       │
│  [AVB Hash Footer with signature]    │       │
└──────────────┬───────────────────────┘       │
               │                                │
               └────────────────┐               │
                                │               │
                                └───────────────┼──────┐
                                                │      │
                                                ▼      │
                        ┌───────────────────────────────────────┐
                        │  avbtool.py make_vbmeta_image         │
                        │  ───────────────────────────────────  │
                        │  Command:                              │
                        │  python3 avbtool.py \                 │
                        │    make_vbmeta_image \                │
                        │    --output product/img_packages/vbmeta.img \│
                        │    --key RSA_4096_pub_for_kms.pem \   │
                        │    --algorithm SHA256_RSA4096 \       │
                        │    --include_descriptors_from_image \ │
                        │        deploy/boot.img \              │
                        │    --pincode ${PIN} \                 │ ◄─── from kms_key.cfg
                        │    --key_id  ${KEY_ID}                │ ◄─── [boot_sign_keyinfo]
                        └───────────────┬───────────────────────┘
                                        │
                                        ▼
                        ┌───────────────────────────────────────┐
                        │  Inside avbtool.py:                    │
                        │  ───────────────────────────────────  │
                        │  1. Read boot.img AVB footer           │
                        │  2. Extract hash descriptor            │
                        │  3. Build vbmeta header structure:     │
                        │     • Algorithm: SHA256_RSA4096        │
                        │     • Public key blob                  │
                        │     • Descriptors (boot partition)     │
                        │  4. If KMS mode:                       │
                        │     • Connect to smartcard             │
                        │     • Sign vbmeta header with HSM      │
                        │  5. Assemble final vbmeta.img          │
                        └───────────────┬───────────────────────┘
                                        │
                                        ▼
                        ┌───────────────────────────────────────┐
                        │  Output: product/img_packages/vbmeta.img           │
                        │  ───────────────────────────────────  │
                        │  Structure (8192 bytes):               │
                        │  ┌─────────────────────────────────┐  │
                        │  │ AVB Header (256 bytes)          │  │
                        │  ├─────────────────────────────────┤  │
                        │  │ Authentication Block:           │  │
                        │  │  • Hash (32 bytes)              │  │
                        │  │  • Signature (512 bytes, RSA)   │  │
                        │  ├─────────────────────────────────┤  │
                        │  │ Auxiliary Block:                │  │
                        │  │  • Descriptors (boot partition) │  │
                        │  │  • Public key                   │  │
                        │  └─────────────────────────────────┘  │
                        └───────────────────────────────────────┘
```

---

### **6. ACFG Extended Header Flow (Post-Hash Verification)**

```
┌────────────────────────────────────────────────────────────────────────┐
│         create_signed_images.py --image_name acfg --pincode XXX        │
│                    (ACFG has special requirements)                     │
└────────────────────────────┬───────────────────────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  Prerequisite Check                            │
        │  ────────────────────────────────────────────  │
        │  ACFG must be signed AFTER:                    │
        │  • bl31.img      (already signed)              │
        │  • optee.img     (already signed)              │
        │  • uboot.img     (already signed)              │
        │                                                 │
        │  These files must exist in product/ directory  │
        └────────────────────┬───────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  Build Extended Signing Command                │
        │  ────────────────────────────────────────────  │
        │  cmd = [                                       │
        │    "python3",                                  │
        │    "mk_hb_img_bosch_adapted.py",              │
        │    "deploy/acore_cfg/hobot-j6x-bl31.dtb",     │
        │    "deploy/acore_cfg/hobot-j6x-bl31.img.dtb", │
        │    "0xAB000000",  # load_addr                 │
        │    "1",           # rollback                  │
        │    "0",           # sign_type                 │
        │    "0",           # spl_av                    │
        │    "4",           # version (EXTENDED!)       │
        │    "ACFG",        # magic                     │
        │    pin_code,  # from kms_key.cfg              │
        │    key_id,  # from kms_key.cfg                                     │
        │    # EXTRA PARAMETERS FOR POST-HASH:          │
        │    "product/img_packages/bl31.img",                        │
        │    "product/img_packages/optee.img",                       │
        │    "product/img_packages/uboot.img"                        │
        │  ]                                             │
        └────────────────────┬───────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────────────────┐
        │  mk_hb_img_bosch_adapted.py (Extended Processing)          │
        │  ────────────────────────────────────────────────────────  │
        │  1. Read ACFG DTB file                                     │
        │  2. Sign ACFG normally (Phase 1-7 from KMS flow)           │
        │  3. EXTRA: Process additional image arguments              │
        └────────────────────┬───────────────────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────────────────┐
        │  Phase 3-Extended: Calculate Post-Hashes                   │
        │  ────────────────────────────────────────────────────────  │
        │  for img_file in [bl31.img, optee.img, uboot.img]:        │
        │      with open(img_file, 'rb') as f:                       │
        │          img_data = f.read()                               │
        │                                                             │
        │      sha256 = hashlib.sha256()                             │
        │      sha256.update(img_data)                               │
        │      post_hash = sha256.digest()  # 32 bytes per image    │
        │                                                             │
        │      store_hash(post_hash)                                 │
        │                                                             │
        │  Result: 3 x 32-byte hashes (96 bytes total)               │
        └────────────────────┬───────────────────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────────────────┐
        │  Phase 8-Extended: Build Extended Header                   │
        │  ────────────────────────────────────────────────────────  │
        │  extended_header = struct.pack(                            │
        │      "<IIIIII16s96s...",  # Extended format                │
        │      load_addr,            # 0xAB000000                    │
        │      dtb_size,                                              │
        │      rollback_ver,         # 1                             │
        │      sign_type,            # 0                             │
        │      spl_av_ver,           # 0                             │
        │      hbimg_ver,            # 4 (extended!)                 │
        │      magic,                # "ACFG"                        │
        │      post_hashes,          # 96 bytes (bl31+optee+uboot)   │
        │      # ... additional fields to reach 3584 bytes           │
        │  )                                                          │
        │  # extended_header_size = 3584 bytes (vs 64 normal)        │
        └────────────────────┬───────────────────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────────────────┐
        │  Phase 9-Extended: Assemble ACFG Image                     │
        │  ────────────────────────────────────────────────────────  │
        │  acfg_signed = signature + extended_header + dtb_data      │
        │                                                             │
        │  Structure:                                                 │
        │  ┌────────────────────────────────────────────────┐        │
        │  │ Offset 0x0000: Signature (512 bytes)           │        │
        │  │                RSA-4096 from HSM                │        │
        │  ├────────────────────────────────────────────────┤        │
        │  │ Offset 0x0200: Extended Header (3584 bytes)    │        │
        │  │                Contains:                        │        │
        │  │                • Standard fields                │        │
        │  │                • BL31 hash (32 bytes)           │        │
        │  │                • OP-TEE hash (32 bytes)         │        │
        │  │                • U-Boot hash (32 bytes)         │        │
        │  │                • Reserved/padding               │        │
        │  ├────────────────────────────────────────────────┤        │
        │  │ Offset 0x0E00: DTB Payload                     │        │
        │  │                Original device tree blob        │        │
        │  └────────────────────────────────────────────────┘        │
        │                                                             │
        │  total_size = 512 + 3584 + dtb_size                        │
        └────────────────────┬───────────────────────────────────────┘
                             │
                             ▼
        ┌────────────────────────────────────────────────┐
        │  Output: product/img_packages/acore_cfg.img                 │
        │  ────────────────────────────────────────────  │
        │  Bootloader will:                              │
        │  1. Verify ACFG signature                      │
        │  2. Extract embedded hashes from header        │
        │  3. Calculate actual hashes of loaded images   │
        │  4. Compare: embedded vs actual                │
        │  5. Only boot if ALL hashes match              │
        │     → Chain of Trust verified!                 │
        └────────────────────────────────────────────────┘
```

---

## � Encryption Flow (NEW)

### **Image Encryption Process**

```
File: chipcode/j6b_sdk/build_tools/hobot_tools/secure_tools/pack_flash_img.py
Class: IMAGE_HEADER.__init__()
```

**Actions:**
```python
# Check if KMS mode enabled
is_kms_enabled = os.getenv("PART_BUILD_WITH_KMS_KEYS", "n")

if is_kms_enabled == "y" and KMS_AVAILABLE:
    # KMS mode - derive encryption key from HSM
    partition_to_kms_key = {
        "sbl": "sbl_encrypt",
        "sbl_r": "sbl_r_encrypt",
        "spl": "spl_encrypt",
        "mcu": "mcu_encrypt",
        "mcuos": "mcu_encrypt",
        "keyimage": "keyimg_encrypt"
    }
    
    kms_key_id = partition_to_kms_key.get(conf["base_name"])
    if kms_key_id:
        # Derive key from KMS
        self.header_key = do_key_deriving_kms(kms_key_id)
else:
    # Local mode - read key from file
    with open(header_key_file, "r") as f:
        self.header_key = f.read()
```

**Debug Checkpoint - Encryption:**
```bash
echo "KMS Encryption: ${PART_BUILD_WITH_KMS_KEYS}"
echo "Encryption Mode: ${PART_MISC_ENC_MODE}"
# fips = 32 bytes (AES-256), default = 16 bytes (AES-128/SM4)
```

### **Key Derivation Flow**

```
File: system/security/kms/script/kms_keyderive_mcu.py
Function: do_key_deriving_kms(key_use_case_id)
```

**Example: SPL Encryption Key Derivation**
```python
elif key_use_case_id == "spl_encrypt":
    # Read config from kms_key.cfg
    splencry_keyinfo = get_key_values("splencrypt_keyinfo")
    kms_service = splencry_keyinfo["kms_service"]  # "PBDP"
    label = splencry_keyinfo["label"]              # "spl_encrypt"
    context = splencry_keyinfo["context"]          # "horizon_spl"
    
    # Determine key length based on encryption mode
    spl_encrypt_type = os.getenv('PART_MISC_ENC_MODE')
    derivedkey_len = 32 if spl_encrypt_type == "fips" else 16
    
    # Connect to KMS and derive key
    if kms_service == "PBDP":
        kms_pbdp = proxy1.PbdpProxy()
        # Authenticate with HSM
        key = kms_pbdp.get_password_from_keyid(
            label=label.encode(),
            context=context.encode(),
            password_len=derivedkey_len
        )
        return key.hex()
```

**Supported Encryption Use Cases:**
- `spl_encrypt` - SPL bootloader encryption (16/32 bytes)
- `mcu_encrypt` - MCU firmware encryption (16/32 bytes)
- `fpt_encrypt` - FPT CMAC encryption (always 32 bytes)
- `hsm_fw_encrypt` - HSM firmware encryption (32 bytes)
- `ivf_encrypt` - IVF firmware encryption (32 bytes)

**Debug Checkpoint - Key Derivation:**
```bash
# Enable debug logging
export KMS_DEBUG=1

# Verify KMS config file
cat system/security/kms/keys/platform/kms_key.cfg | grep -A 5 "\[splencrypt_keyinfo\]"
```

---

## �📊 Complete Execution Flow

### **PHASE 1: Build System Initialization**

#### Step 1.1: Top-Level Build Script
```
File: mpu/prj.mpu_qnx/build.sh
Function: main script execution
```

**Actions:**
1. Parse arguments: `-P ppj_fvg4`
2. Set `CUSTOMER=ppj_fvg4`
3. Run Conan dependency management
4. Call `build/core/main_build.sh`

**Debug Checkpoint 2:**
```bash
echo "Customer: $CUSTOMER"
echo "Build Type: $HR_TARGET_MODE"
```

---

#### Step 1.2: Core Build System
```
File: build/core/main_build.sh
```

**Actions:**
1. Initialize build environment
2. Set `TARGET_ARCHITECTURE=aarch64`
3. Set `BUILD_TYPE=debug` or `release`
4. Export environment variables
5. Call SDK build: `chipcode/j6b_sdk/build.sh`

**Debug Checkpoint 3:**
```bash
echo "Architecture: $TARGET_ARCHITECTURE"
echo "Deploy Dir: $TARGET_DEPLOY_DIR"
echo "Product Dir: $PRODUCT_IMAGE_DIR"
```

---

#### Step 1.3: SDK Build Entry
```
File: chipcode/j6b_sdk/build.sh
Redirects to: build_tools/hobot_tools/core/build.sh
```

**Actions:**
1. Configure SDK-specific paths
2. Source core utilities
3. Call bootloader build: `chipcode/j6b_sdk/hbbin/build.sh`

---

### **PHASE 2: Bootloader Component Build**

#### Step 2.1: Bootloader Build Script Entry
```
File: chipcode/j6b_sdk/hbbin/build.sh
Function: all()
Lines: 149-163
```

**Actions - Sequential Component Build:**

```bash
function all
{
    mk_mcubin          # Step 2.2
    mk_fpt             # Step 2.3
    mk_bl31            # Step 2.4 ← Creates bl31.bin
    mk_acore_cfg       # Step 2.5 ← Creates acore_cfg DTB
    mk_hsm             # Step 2.6
    mk_keyimage        # Step 2.7
    mk_ddr             # Step 2.8
    mk_misc            # Step 2.9
    mk_scp             # Step 2.10
    mk_r52stl          # Step 2.11
    mk_static_indicator_benchmark  # Step 2.12
    mk_qnxdtb          # Step 2.13
}
```

---

#### Step 2.4: BL31 Build (ARM Trusted Firmware)
```
File: chipcode/j6b_sdk/hbbin/build.sh
Function: mk_bl31()
Lines: 50-57
```

**Actions:**
```bash
if [ "${HR_TARGET_MODE}" = "debug" ]; then
    mkdir -p ${TARGET_DEPLOY_DIR}/bl31/
    cpfiles ${SRC_HBBIN_DIR}/boot/j6b/debug/bl31.bin ${TARGET_DEPLOY_DIR}/bl31/
elif [ "${HR_TARGET_MODE}" = "release" ]; then
    mkdir -p ${TARGET_DEPLOY_DIR}/bl31/
    cpfiles ${SRC_HBBIN_DIR}/boot/j6b/release/bl31.bin ${TARGET_DEPLOY_DIR}/bl31/
fi
```

**Output:**
- **Unsigned Binary:** `deploy/bl31/bl31.bin` (no signature, ~100KB)

**Debug Checkpoint 4:**
```bash
ls -lh ${TARGET_DEPLOY_DIR}/bl31/bl31.bin
file ${TARGET_DEPLOY_DIR}/bl31/bl31.bin
# Should show: data (binary executable)
```

---

#### Step 2.5: ACORE Config Build (Device Tree Blob)
```
File: chipcode/j6b_sdk/hbbin/build.sh
Function: mk_acore_cfg()
Lines: 68-73
```

**Actions:**
```bash
${SRC_HBBIN_DIR}/boot/${HR_TARGET_PROJECT}/bl31-dts/build.sh all

mkdir -p ${TARGET_DEPLOY_DIR}/acore_cfg/
cp ${OUTPUT_BUILD_DIR}/${HB_PKG_HBBIN_PATH}/boot/${HR_TARGET_PROJECT}/bl31-dts/hobot-${HR_TARGET_PROJECT}-bl31.dtb \
   ${TARGET_DEPLOY_DIR}/acore_cfg/hobot-j6x-bl31.dtb
```

**Output:**
- **Unsigned DTB:** `deploy/acore_cfg/hobot-j6x-bl31.dtb` (Device Tree Blob, ~20KB)

**Debug Checkpoint 5:**
```bash
ls -lh ${TARGET_DEPLOY_DIR}/acore_cfg/hobot-j6x-bl31.dtb
file ${TARGET_DEPLOY_DIR}/acore_cfg/hobot-j6x-bl31.dtb
# Should show: Device Tree Blob
```

---

### **PHASE 3: KMS Signing Trigger**

#### Step 3.1: Signing Function Call
```
File: chipcode/j6b_sdk/hbbin/build.sh
Function: sign_secure_boot_images()
Lines: 209-229
Called after: all() function completes
```

**Code Execution:**
```bash
function sign_secure_boot_images
{
    echo "=== Starting Secure Boot Image Signing ==="
    
    PARTITION_TOOLS_DIR="${SRC_HBBIN_DIR}/../build_tools/hobot_tools/partition_tools"
    SIGNING_SCRIPT="${PARTITION_TOOLS_DIR}/sign_secure_boot_images.sh"
    
    if [ ! -f "${SIGNING_SCRIPT}" ]; then
        echo "WARNING: Signing script not found: ${SIGNING_SCRIPT}"
        return 0
    fi
    
    if bash "${SIGNING_SCRIPT}"; then
        echo "=== Secure Boot Image Signing Completed Successfully ==="
        return 0
    else
        echo "ERROR: Secure Boot Image Signing Failed"
        return 1
    fi
}
```

**Debug Checkpoint 6:**
```bash
echo "Signing script: ${SIGNING_SCRIPT}"
test -f "${SIGNING_SCRIPT}" && echo "Script exists" || echo "Script missing"
```

---

#### Step 3.2: Bash Orchestrator Script
```
File: build_tools/hobot_tools/partition_tools/sign_secure_boot_images.sh
Lines: 1-100 (complete script)
```

**Environment Detection:**
```bash
#!/bin/bash

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
DEPLOY_PATH="${TARGET_DEPLOY_DIR}"
IMAGE_PATH="${PRODUCT_IMAGE_DIR}"
OEM="${RB_CUSTOMER_NAME:-ppj_fvg4}"

# Detect KMS mode
if [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ]; then
# sign_secure_boot_images.sh is KMS-only (no SIGNING_MODE env var)
# hbbin/build.sh guard (skip all if KMS not enabled):
if [ "${PART_BUILD_WITH_KMS_KEYS}" != "y" ]; then
    echo "[INFO] KMS signing skipped (PART_BUILD_WITH_KMS_KEYS != y)"
    return 0
fi
# PIN and KEY_ID are read internally by create_signed_images.py
# from kms_key.cfg - NOT passed as --pincode from shell
echo "KMS Mode: ENABLED"
```

**Debug Checkpoint 7:**
```bash
echo "=== Environment Check ==="
echo "Signing Mode: KMS (always - KMS OFF handled by hbbin/build.sh guard)"
echo "Deploy Path: ${DEPLOY_PATH}"
echo "Image Path: ${IMAGE_PATH}"
echo "OEM: ${OEM}  # ppj_fvg4 from RB_CUSTOMER_NAME"
echo "PIN: read from kms_key.cfg by Python (not passed from shell)"
```

---

#### Step 3.3: Image Signing Loop
```
File: sign_secure_boot_images.sh
Lines: 40-80
```

**Loop Through All Images:**
```bash
IMAGES=(
    "bl31"      "bl31_r"
    "optee"     "optee_r"
    "uboot"     "uboot_r"
    "acfg"      "acfg_r"
    "vbmeta"    "vbmeta_r"
)

SUCCESSFUL=0
FAILED=0
TOTAL=0

for IMAGE_NAME in "${IMAGES[@]}"; do
    TOTAL=$((TOTAL + 1))
    
    echo "----------------------------------------"
    echo "Signing image: ${IMAGE_NAME}"
    echo "----------------------------------------"
    
    # Build command
    # No --pincode arg: Python reads PIN from kms_key.cfg internally
    CMD="python3 ${SCRIPT_DIR}/../../system/security/kms/script/create_signed_images.py \
        --deploy_path ${DEPLOY_PATH} \
        --image_path  ${IMAGE_PATH} \
        --oem         ${OEM} \
        --image_name  ${IMAGE_NAME}"
    
    # Execute signing
    if eval ${CMD}; then
        echo "[SUCCESS] Signed ${IMAGE_NAME}"
        SUCCESSFUL=$((SUCCESSFUL + 1))
    else
        echo "[FAILED] Failed to sign ${IMAGE_NAME}"
        FAILED=$((FAILED + 1))
    fi
done
```

**Debug Checkpoint 8:** (at loop start)
```bash
echo "Total images to sign: ${#IMAGES[@]}"
echo "Current image: ${IMAGE_NAME}"
echo "Command: ${CMD}"
```

---

### **PHASE 4: Individual Image Signing (Python Script)**

Now let's trace **one complete signing cycle** for **BL31** image:

---

## 🔍 DETAILED FLOW: BL31 Image Signing with KMS

### **Step 4.1: Python Script Entry**
```
File: system/security/kms/script/create_signed_images.py
Function: main execution
Line: 14 (KMS detection)
```

**Environment Check:**
```python
#!/usr/bin/env python3
import os
import subprocess
import json
from pathlib import Path

# Global KMS detection
KMS_ENABLED = os.getenv('PART_BUILD_WITH_KMS_KEYS', 'n') == 'y'

print_info(f"[INFO] === Image Signing Tool ===")
print_info(f"[INFO] OEM: {args.oem}")
print_info(f"[INFO] Image: {args.image_name}")
print_info(f"[INFO] KMS Mode: {'ENABLED' if KMS_ENABLED else 'DISABLED'}")
```

**Debug Checkpoint 9:**
```python
print(f"Arguments received:")
print(f"  --deploy_path: {args.deploy_path}")
print(f"  --image_path: {args.image_path}")
print(f"  --oem: {args.oem}")
print(f"  --image_name: {args.image_name}")
```

---

### **Step 4.2: Load Configuration**
```
File: create_signed_images.py
Function: main()
Lines: 30-40
```

**Load image_configs.json:**
```python
current_script_dir = Path(__file__).resolve().parent
image_configs_path = os.path.join(current_script_dir, "../kms_sign/configs/image_configs.json")

with open(image_configs_path, 'r') as f:
    configs = json.load(f)

# Get OEM-specific config
oem_config = configs[args.oem]  # args.oem = "ppj_fvg4"

# PIN and KEY_ID are NOT in image_configs.json - read from kms_key.cfg:
pin_code = get_smartcard_pw(kms_key_cfg)    # [smartcard_info] -> smartcard_pw
key_id   = get_sec_boot_sign(kms_key_cfg)   # [boot_sign_keyinfo] -> sec_boot_sign

# Get image-specific config
img_cfg = oem_config.get(args.image_name)  # configs["ppj_fvg4"]["bl31"]
```

**BL31 Configuration from JSON:**
```json
"bl31": [
    "bl31/bl31.bin",           // [0] Input binary
    "bl31/bl31.img.bin",       // [1] Temp signed output
    "0xA0100000",              // [2] Load address
    "1",                       // [3] Rollback version
    "0",                       // [4] Sign type
    "0",                       // [5] SPL AV version
    "3",                       // [6] HB Image version
    "BL31",                    // [7] Image type/magic
    "bl31.img"                 // [8] Final output name
]
```

**Debug Checkpoint 10:**
```python
print(f"[DEBUG] Configuration loaded:")
print(f"  Key ID (from kms_key.cfg): {key_id}")
print(f"  Image config: {img_cfg}")
```

---

### **Step 4.3: Tool Selection (KMS vs Local)**
```
File: create_signed_images.py
Function: sign_bootloader_image()
Lines: 43-62
```

**KMS-Only Mode (create_signed_images.py exits if KMS disabled):**
```python
# create_signed_images.py - top-level guard
KMS_ENABLED = os.getenv("PART_BUILD_WITH_KMS_KEYS", "n") == "y"
if not KMS_ENABLED:
    print("[ERROR] PART_BUILD_WITH_KMS_KEYS is not set to y. Exiting.")
    sys.exit(1)  # Script exits immediately if KMS disabled

def sign_bootloader_image(args, img_cfg, pin_code, key_id):
    # Only runs if KMS_ENABLED=True
    sign_script = os.path.join(current_script_dir, "mk_hb_img_bosch_adapted.py")
    if not os.path.exists(sign_script):
        print(f"[ERROR] KMS signing script not found: {sign_script}")
        return -1
```

**For BL31 with KMS:**
- **Tool Selected:** `mk_hb_img_bosch_adapted.py` (KMS signing tool)
- **Location:** `system/security/kms/script/mk_hb_img_bosch_adapted.py`

**Debug Checkpoint 11:**
```python
print(f"[DEBUG] KMS mode enabled: {KMS_ENABLED}")
print(f"[DEBUG] Signing tool: {sign_script}")
```

---

### **Step 4.4: Build File Paths**
```
File: create_signed_images.py
Lines: 70-90
```

**Path Construction:**
```python
# Extract config values from image_configs.json["ppj_fvg4"]["bl31"]
# ["bl31/bl31.bin", "bl31/bl31.img.bin", "0xA0100000", "1", "0", "0", "3", "BL31", "bl31.img"]

input_img = os.path.join(args.deploy_path, img_cfg[0])
# Result: /path/to/deploy/bl31/bl31.bin

tmp_img = os.path.join(args.deploy_path, img_cfg[1])
# Result: /path/to/deploy/bl31/bl31.img.bin

# Output goes to img_packages/ subdirectory
output_dir_base = os.path.join(args.image_path, 'img_packages')
output_img = os.path.join(output_dir_base, img_cfg[-1])
# Result: /path/to/product/img_packages/bl31.img

# Validate input exists
if not os.path.exists(input_img):
    print(f"[ERROR] Input image not found: {input_img}")
    return -1
```

**Debug Checkpoint 12:**
```python
print(f"[DEBUG] File paths:")
print(f"  Input:  {input_img}")
print(f"  Temp:   {tmp_img}")
print(f"  Output: {output_img}")
print(f"  Input exists: {os.path.exists(input_img)}")
print(f"  Input size: {os.path.getsize(input_img)} bytes")
```

---

### **Step 4.5: Build Signing Command (KMS)**
```
File: create_signed_images.py
Lines: 95-108
```

**KMS Signing Command Construction:**
```python
# For BL31 with KMS
# PIN and KEY_ID are AUTO-READ from kms_key.cfg (not passed as --pincode arg)
# Script calls: get_smartcard_pw(kms_cfg) and get_sec_boot_sign(kms_cfg)
pin_code = get_smartcard_pw(kms_key_cfg_path)     # from [smartcard_info] -> smartcard_pw
key_id   = get_sec_boot_sign(kms_key_cfg_path)    # from [boot_sign_keyinfo] -> sec_boot_sign

# Build signing command for mk_hb_img_bosch_adapted.py
# Parameters from image_configs.json["ppj_fvg4"]["bl31"]:
sign_cmd = [
    "python3", 
    sign_script,               # mk_hb_img_bosch_adapted.py
    input_img,                 # deploy/bl31/bl31.bin
    tmp_img,                   # deploy/bl31/bl31.img.bin
    "0xA0100000",             # load_addr (img_cfg[2])
    "1",                       # rollback_ver (img_cfg[3])
    "0",                       # sign_type (img_cfg[4])
    "0",                       # spl_av_ver (img_cfg[5])
    "3",                       # hbimg_ver (img_cfg[6])
    "BL31",                   # magic (img_cfg[7])
    key_id,                   # sec_boot_sign from kms_key.cfg
    pin_code                  # smartcard_pw from kms_key.cfg
]
```

**Debug Checkpoint 13:**
```python
print(f"[DEBUG] Signing command:")
print(f"  Tool: {sign_script}")
print(f"  Input: {input_img}")
print(f"  Output: {tmp_img}")
print(f"  Load Addr: 0xA0100000")
print(f"  Magic: BL31")
print(f"  PIN: {'***' if pin_code else 'None'}  # from kms_key.cfg")
print(f"  Key ID: {key_id}")
print(f"\nFull command: {' '.join(sign_cmd)}")
```

---

### **Step 4.6: Execute KMS Signing Tool**
```
File: create_signed_images.py
Function: run_script()
Lines: 33-42 + 145-150
```

**Execution:**
```python
print_info(f"Signing BL31 image...")
print(f"Command: {' '.join(sign_cmd)}")

result = subprocess.run(sign_cmd, capture_output=True, text=True)

if result.returncode == 0:
    print_info(f"Command succeeded")
    if result.stdout:
        print(result.stdout)
else:
    print(f"[ERROR] Command failed:\n{result.stderr}")
    return -1
```

**What Happens Inside mk_hb_img_bosch_adapted.py:**

```
┌─────────────────────────────────────────────────────────────┐
│  Step 6a: Read Input Binary                                 │
│  ─────────────────────────────────────────────────────────   │
│  • Read bl31.bin (unsigned, ~100KB)                         │
│  • Calculate SHA256 hash of binary                          │
└─────────────────────────────────────────────────────────────┘
                         ↓
┌─────────────────────────────────────────────────────────────┐
│  Step 6b: Connect to Smartcard/HSM                          │
│  ─────────────────────────────────────────────────────────   │
│  • Initialize smartcard reader                              │
│  • Authenticate with PIN (from kms_key.cfg)                   │
│  • Select key ID (from [boot_sign_keyinfo]) from HSM         │
└─────────────────────────────────────────────────────────────┘
                         ↓
┌─────────────────────────────────────────────────────────────┐
│  Step 6c: Request Signature from HSM                        │
│  ─────────────────────────────────────────────────────────   │
│  • Send SHA256 hash to HSM                                  │
│  • HSM signs hash with private key (RSA-4096)              │
│  • Receive 512-byte signature from HSM                      │
│  • Private key NEVER leaves HSM!                            │
└─────────────────────────────────────────────────────────────┘
                         ↓
┌─────────────────────────────────────────────────────────────┐
│  Step 6d: Build HB Image Header                             │
│  ─────────────────────────────────────────────────────────   │
│  • Create 64-byte header:                                    │
│    - Load address: 0xA0100000                               │
│    - Rollback version: 1                                     │
│    - Image size: 100KB                                       │
│    - Magic: "BL31"                                          │
│    - Flags: sign_type=0, spl_av=0, version=3                │
└─────────────────────────────────────────────────────────────┘
                         ↓
┌─────────────────────────────────────────────────────────────┐
│  Step 6e: Assemble Signed Image                             │
│  ─────────────────────────────────────────────────────────   │
│  Structure of bl31.img.bin:                                  │
│  ┌──────────────────────────────────┐                        │
│  │ [0x0000-0x01FF] 512B Signature   │ ← From HSM            │
│  │ [0x0200-0x023F] 64B Header       │ ← Built locally       │
│  │ [0x0240-0x????] Binary Payload   │ ← Original bl31.bin   │
│  └──────────────────────────────────┘                        │
│  Total size: 576 bytes + original size                       │
└─────────────────────────────────────────────────────────────┘
                         ↓
┌─────────────────────────────────────────────────────────────┐
│  Step 6f: Write Signed Image                                │
│  ─────────────────────────────────────────────────────────   │
│  • Write to: deploy/bl31/bl31.img.bin                       │
│  • Verify file size: original + 576 bytes                    │
└─────────────────────────────────────────────────────────────┘
```

**Debug Checkpoint 14:** (KMS tool output)
```
[INFO] Connecting to smartcard...
[INFO] Smartcard connected: [Serial Number]
[INFO] Authenticating with PIN...
[INFO] Authentication successful
[INFO] Selecting key ID (from [boot_sign_keyinfo] config)...
[INFO] Key selected
[INFO] Computing hash of input image...
[INFO] Hash: 3a5b7c... (SHA256)
[INFO] Requesting signature from HSM...
[INFO] Signature received: 512 bytes
[INFO] Building HB Image header...
[INFO] Assembling signed image...
[INFO] Signed image written: bl31.img.bin (100576 bytes)
```

---

### **Step 4.7: Copy to Product Directory**
```
File: create_signed_images.py
Lines: 150-155
```

**Final Copy:**
```python
if run_script(sign_cmd) == 0:
    print_info(f"Successfully signed image: BL31")
    
    # Copy to final location
    os.makedirs(os.path.dirname(output_img), exist_ok=True)
    shutil.copy(tmp_img, output_img)
    
    print_info(f"Copied signed image to: {output_img}")
    return 0
```

**Result:**
- **Source:** `deploy/bl31/bl31.img.bin` (temporary)
- **Destination:** `product/img_packages/bl31.img` (final signed image, in img_packages/)

**Debug Checkpoint 15:**
```python
print(f"[DEBUG] Copy operation:")
print(f"  From: {tmp_img}")
print(f"  To:   {output_img}")
print(f"  Final size: {os.path.getsize(output_img)} bytes")
```

---

### **Step 4.8: Verification**
```bash
# Verify signed image structure
hexdump -C product/img_packages/bl31.img | head -50

# Expected output:
# 00000000  <512 bytes of RSA signature>
# 00000200  <64 bytes of HB header>
# 00000240  <original bl31.bin payload>
```

**Debug Checkpoint 16:**
```bash
# Check signature block (first 512 bytes)
dd if=product/img_packages/bl31.img bs=1 count=512 2>/dev/null | hexdump -C | head -5

# Check header (bytes 512-575)
dd if=product/img_packages/bl31.img bs=1 skip=512 count=64 2>/dev/null | hexdump -C

# Verify size increase
UNSIGNED_SIZE=$(stat -c%s deploy/bl31/bl31.bin)
SIGNED_SIZE=$(stat -c%s product/img_packages/bl31.img)
DIFF=$((SIGNED_SIZE - UNSIGNED_SIZE))
echo "Size difference: $DIFF bytes (should be 576)"
```

---

## 🔄 REPEAT FOR ALL IMAGES

The **same process** repeats for each image with **different parameters**:

### **BL31_R (Recovery)**
```python
# Same as bl31 but:
input_img = "deploy/bl31/bl31.bin"    # Same source binary
output_img = "product/img_packages/bl31_r.img"     # Different output name
```

---

### **OP-TEE Image**
```python
# Config from image_configs.json["ppj_fvg4"]["optee"]:
input_img = "deploy/optee/debug/tee-pager_v2.bin"  # under deploy/optee/debug/
tmp_img = "deploy/optee/debug/tee-pager_v2.img.bin"
output_img = "product/img_packages/optee.img"

# Signing command:
python3 mk_hb_img_bosch_adapted.py \
    optee/debug/tee-pager_v2.bin \
    optee/debug/tee-pager_v2.img.bin \
    0x43400000 \          # ← OP-TEE load address
    1 0 0 3 BL32 \        # ← magic "BL32"
    ${KEY_ID} ${PIN}       # ← from [boot_sign_keyinfo] and [smartcard_info]
```

**Debug Checkpoint 17:**
```bash
echo "Signing OP-TEE..."
ls -lh deploy/optee/debug/tee-pager_v2.bin
```

---

### **U-Boot Image**
```python
# Config from image_configs.json["ppj_fvg4"]["uboot"]:
input_img = "deploy/uboot/u-boot.bin"
tmp_img = "deploy/uboot/u-boot.img.bin"
output_img = "product/img_packages/uboot.img"

# Signing command:
python3 mk_hb_img_bosch_adapted.py \
    uboot/u-boot.bin \
    uboot/u-boot.img.bin \
    0xAB200000 \          # ← U-Boot load address
    1 0 0 3 BL33 \        # ← magic "BL33"
    ${KEY_ID} ${PIN}       # ← from [boot_sign_keyinfo] and [smartcard_info]
```

**Debug Checkpoint 18:**
```bash
echo "Signing U-Boot..."
ls -lh deploy/uboot/u-boot.bin
```

---

### **ACORE_CFG Image (SPECIAL - Post-Hash Verification)**
```python
# Config from image_configs.json["ppj_fvg4"]["acfg"]:
# ["acore_cfg/hobot-j6x-bl31.dtb", "acore_cfg/hobot-j6x-bl31.img.dtb",
#  "0xAB000000", "1", "0", "0", "4", "ACFG",
#  "bl31.img", "optee.img", "uboot.img", "acore_cfg.img"]
input_img = "deploy/acore_cfg/hobot-j6x-bl31.dtb"     # RAW DTB (source)
tmp_img = "deploy/acore_cfg/hobot-j6x-bl31.img.dtb"   # signed intermediate
output_img = "product/img_packages/acore_cfg.img"      # final output

# Post-hash images (must already be signed before acfg):
bl31_img  = "product/img_packages/bl31.img"
optee_img = "product/img_packages/optee.img"
uboot_img = "product/img_packages/uboot.img"

# SPECIAL: Includes post-hash of other images
# Signing command (EXTENDED):
python3 mk_hb_img_bosch_adapted.py \
    acore_cfg/hobot-j6x-bl31.dtb \          # RAW DTB input
    acore_cfg/hobot-j6x-bl31.img.dtb \      # signed output
    0xAB000000 \          # ACFG load address
    1 0 0 4 ACFG \        # Version 4 (extended header with post-hashes)
    ${KEY_ID} ${PIN} \    # from kms_key.cfg
    product/img_packages/bl31.img \    # ← SHA256 computed by tool
    product/img_packages/optee.img \   # ← SHA256 computed by tool
    product/img_packages/uboot.img     # ← SHA256 computed by tool
```

**Special Processing in mk_hb_img_bosch_adapted.py for ACFG:**

```
┌─────────────────────────────────────────────────────────────┐
│  ACFG Extended Header (3584 bytes)                          │
│  ─────────────────────────────────────────────────────────   │
│  1. Sign ACFG DTB normally (512B sig + 64B header)         │
│  2. Calculate SHA256 of bl31.img                            │
│  3. Calculate SHA256 of optee.img                           │
│  4. Calculate SHA256 of uboot.img                           │
│  5. Build extended header containing all hashes             │
│  6. Final structure:                                         │
│     [512B Signature]                                         │
│     [3584B Extended Header with hashes]                     │
│     [DTB Payload]                                            │
└─────────────────────────────────────────────────────────────┘
```

**Debug Checkpoint 19:**
```bash
echo "Signing ACFG with post-hash verification..."
ls -lh product/img_packages/bl31.img product/img_packages/optee.img product/img_packages/uboot.img
# All three must exist before signing ACFG!

# Verify extended header
dd if=product/img_packages/acore_cfg.img bs=1 skip=512 count=3584 2>/dev/null > /tmp/acfg_header.bin
hexdump -C /tmp/acfg_header.bin | grep -A 2 "sha256"
```

---

### **VBMETA Image (Android Verified Boot)**

**Different Tool!** Uses `avbtool.py` instead of `mk_hb_img_bosch_adapted.py`

```
File: create_signed_images.py
Function: sign_vbmeta_image()
```

**Configuration from image_configs.json["ppj_fvg4"]["vbmeta"]:**
```json
"vbmeta": [
    "boot",                                        // [0] partition name
    "boot.img",                                    // [1] boot image filename
    "62914560",                                    // [2] partition size (60MB)
    "SHA256_RSA4096",                              // [3] algorithm
    "vbmeta.img",                                  // [4] output vbmeta name
    "../../keyimage/platform/keys/rsa/RSA_4096_pub_for_kms.pem"  // [5] public key
]
```

**Two-Step Process:**

#### Step 1: Add Hash Footer to boot.img
```python
# Sign with KMS - boot.img is searched in multiple candidate paths
# (args.image_path/boot.img, deploy/boot/boot.img, etc.)
found_boot_img = search_candidates(boot_img_candidates)

sign_cmd = [
    "python3", "avbtool.py",
    "add_hash_footer",
    "--partition_name", "boot",
    "--partition_size", "62914560",
    "--image", found_boot_img,
    "--key", "RSA_4096_pub_for_kms.pem",
    "--algorithm", "SHA256_RSA4096",
    "--kernel_cmdline", "bootverify",
    "--pincode", pin_code,   # ← from [smartcard_info] -> smartcard_pw
    "--key_id",  key_id      # ← from [boot_sign_keyinfo] -> sec_boot_sign
]
```

#### Step 2: Generate vbmeta.img
```python
regenerate_cmd = [
    "python3", "avbtool.py",
    "make_vbmeta_image",
    "--output", "product/img_packages/vbmeta.img",
    "--key",    "RSA_4096_pub_for_kms.pem",
    "--algorithm", "SHA256_RSA4096",
    "--include_descriptors_from_image", found_boot_img,
    "--pincode", pin_code,
    "--key_id",  key_id
]
# Output: product/img_packages/vbmeta.img
```

**pack_avb_vbmeta() in pack_avb_img.sh (called during partition build):**
- Checks if `${PRODUCT_IMAGE_DIR}/vbmeta.img` already exists (from KMS pre-sign)
- If exists: SKIP rebuild (KMS pre-signed vbmeta is used as-is)
- If missing: build from `vbmeta_boot.img` using avbtool (local mode fallback)

**Debug Checkpoint 21:**
```bash
echo "Step 2: Generating vbmeta.img..."
ls -lh product/img_packages/vbmeta.img

# Verify vbmeta structure
python3 avbtool.py info_image --image product/img_packages/vbmeta.img
```

---

## 📊 SIGNING SUMMARY OUTPUT

After all 10 images are signed:

```
File: sign_secure_boot_images.sh
Lines: 85-98
```

**Summary Report:**
```bash
echo "========================================"
echo "Secure Boot Signing Summary"
echo "========================================"
echo "Mode: KMS (always)"
echo "Successful: ${SUCCESSFUL}"
echo "Failed: ${FAILED}"
echo "Total: ${TOTAL}"
echo "========================================"

if [ ${FAILED} -eq 0 ]; then
    echo "SUCCESS: All secure boot images signed successfully!"
    exit 0
else
    echo "ERROR: ${FAILED} image(s) failed to sign"
    exit 1
fi
```

**Console Output:**
```
========================================
Secure Boot Signing Summary
========================================
Mode: KMS
Successful: 10
Failed: 0
Total: 10
========================================
SUCCESS: All secure boot images signed successfully!
=== Secure Boot Image Signing Completed Successfully ===
```

---

## 🔍 VERIFICATION CHECKLIST

After complete build, verify all signed images:

### **1. Check All Images Exist**
```bash
cd chipcode/j6b_sdk/out/debug-qnx-64/product

ls -lh bl31.img bl31_r.img \
       optee.img optee_r.img \
       uboot.img uboot_r.img \
       acore_cfg.img acore_cfg_r.img \
       vbmeta.img vbmeta_r.img
```

**Expected Output:**
```
-rw-r--r-- 1 user user 100576 Jan 22 10:00 bl31.img
-rw-r--r-- 1 user user 100576 Jan 22 10:00 bl31_r.img
-rw-r--r-- 1 user user 250000 Jan 22 10:01 optee.img
-rw-r--r-- 1 user user 250000 Jan 22 10:01 optee_r.img
-rw-r--r-- 1 user user 550000 Jan 22 10:02 uboot.img
-rw-r--r-- 1 user user 550000 Jan 22 10:02 uboot_r.img
-rw-r--r-- 1 user user  25000 Jan 22 10:03 acore_cfg.img
-rw-r--r-- 1 user user  25000 Jan 22 10:03 acore_cfg_r.img
-rw-r--r-- 1 user user   8192 Jan 22 10:04 vbmeta.img
-rw-r--r-- 1 user user   8192 Jan 22 10:04 vbmeta_r.img
```

---

### **2. Verify Image Structure (BL31 Example)**
```bash
# Check signature block
echo "=== Signature Block (first 512 bytes) ==="
hexdump -C bl31.img | head -32

# Check header
echo "=== HB Image Header (bytes 512-575) ==="
dd if=bl31.img bs=1 skip=512 count=64 2>/dev/null | hexdump -C

# Check payload start
echo "=== Payload (bytes 576+) ==="
dd if=bl31.img bs=1 skip=576 count=64 2>/dev/null | hexdump -C
```

---

### **3. Verify Size Increase**
```bash
#!/bin/bash
echo "=== Size Verification ==="

for img in bl31 optee uboot; do
    UNSIGNED=$(stat -c%s deploy/${img}/*.bin 2>/dev/null | head -1)
    SIGNED=$(stat -c%s product/${img}.img 2>/dev/null)
    DIFF=$((SIGNED - UNSIGNED))
    echo "${img}: unsigned=${UNSIGNED}, signed=${SIGNED}, diff=${DIFF} (expect 576)"
done
```

**Expected Output:**
```
=== Size Verification ===
bl31: unsigned=100000, signed=100576, diff=576 (expect 576) ✓
optee: unsigned=249424, signed=250000, diff=576 (expect 576) ✓
uboot: unsigned=549424, signed=550000, diff=576 (expect 576) ✓
```

---

### **4. Verify ACFG Extended Header**
```bash
echo "=== ACFG Extended Header Check ==="

# Extract header
dd if=product/img_packages/acore_cfg.img bs=1 skip=512 count=3584 of=/tmp/acfg_header.bin 2>/dev/null

echo "Header size: $(stat -c%s /tmp/acfg_header.bin) (expect 3584)"

# Look for hash values in header
echo "Searching for SHA256 hashes in header..."
hexdump -C /tmp/acfg_header.bin | grep -E "([0-9a-f]{2} ){16}" | head -5
```

---

### **5. Verify VBMeta Structure**
```bash
echo "=== VBMeta Verification ==="

python3 system/security/kms/script/avbtool.py info_image \
    --image product/img_packages/vbmeta.img

# Expected output includes:
# Algorithm:                SHA256_RSA4096
# Public key (SHA1):        <hash>
# Descriptors:
#   Hash descriptor:
#     Partition Name:       boot
#     Hash Algorithm:       sha256
#     Hash:                 <hash>
```

---

## 🎯 PRESENTATION SUMMARY

### **High-Level Flow (60 seconds)**
```
1. Developer runs: ./build.sh -P ppj_fvg4
2. Build system compiles bootloader components (unsigned)
3. After compilation, signing integration triggers
4. For each of 10 images:
   - Python script loads configuration
   - Connects to HSM via smartcard
   - HSM signs with private key (never exposed)
   - Assembles signed image (signature + header + payload)
   - Copies to product directory
5. All images ready for flashing
```

---

### **Technical Deep Dive (5 minutes)**

**Three Key Phases:**

1. **Build Phase** (Steps 1-2)
   - Compile unsigned binaries
   - Output to `deploy/` directory
   - Example: `deploy/bl31/bl31.bin` (~100KB, no signature)

2. **Signing Phase** (Steps 3-4)
   - Bash orchestrator loops through 10 images
   - Python script per image:
     - Load config from JSON
     - Select KMS tool
     - Build signing command with PIN + Key ID
     - Execute: `mk_hb_img_bosch_adapted.py`
     - KMS tool connects to HSM
     - HSM signs with private key (RSA-4096)
     - Assemble: [512B sig] + [64B header] + [payload]
   - Output to `product/` directory
   - Example: `product/img_packages/bl31.img` (~100KB + 576B = signed)

3. **Verification Phase**
   - Check all 10 images exist
   - Verify size increase (+576 bytes)
   - Inspect signature block
   - Validate chain of trust (ACFG hashes)

---

### **Key Security Points**

✅ **Private key NEVER leaves HSM** - Only signatures returned
✅ **PIN required** - Prevents unauthorized signing
✅ **Per-image configuration** - Different load addresses, flags
✅ **Chain of trust** - ACFG verifies BL31/OP-TEE/U-Boot hashes
✅ **Dual mode support** - KMS (production) vs Local (development)

---

## 📝 TROUBLESHOOTING GUIDE

### **Problem: "Signing script not found"**
```bash
# Debug:
ls -la chipcode/j6b_sdk/build_tools/hobot_tools/partition_tools/sign_secure_boot_images.sh

# Solution: Verify integration completed
test -f sign_secure_boot_images.sh && echo "OK" || echo "MISSING"
```

---

### **Problem: "Input image not found"**
```bash
# Debug:
ls -lh deploy/bl31/bl31.bin

# Solution: Check if component build succeeded
echo "Deploy path: $TARGET_DEPLOY_DIR"
find deploy/ -name "*.bin" -type f
```

---

### **Problem: "Smartcard not detected"**
```bash
# Debug:
# Check if smartcard reader is connected
lsusb | grep -i smart

# Solution: Ensure smartcard inserted and PIN correct
echo "PIN: (read from kms_key.cfg by Python script)"
```

---

### **Problem: "Signature size wrong"**
```bash
# Debug:
UNSIGNED=$(stat -c%s deploy/bl31/bl31.bin)
SIGNED=$(stat -c%s product/img_packages/bl31.img)
echo "Difference: $((SIGNED - UNSIGNED)) (expect 576)"

# Solution: If difference != 576, signing failed
# Check signing tool output for errors
```

---

## 🎓 CONCLUSION

This debug flow shows the **complete, step-by-step** process of KMS signing for secure boot images. Use this document to:

- **Understand** the exact flow from build command to signed images
- **Debug** issues at any step with checkpoint commands
- **Present** the technical implementation with confidence
- **Verify** successful signing with validation commands

**Total Images Signed:** 10
**Total Time:** ~1-2 minutes (KMS mode)
**Security Level:** Production-grade with HSM key protection

---

**Remember:** The private key **NEVER** leaves the HSM. Only signatures are returned, ensuring maximum security for production deployments.
