# OTA Package Signing Flow with KMS/ECUPKI

## Overview

This document describes the complete flow for signing Bosch OTA packages using ESCRYPT KMS (Key Management System) with ECUPKI (ECU Public Key Infrastructure) service and smart card authentication.

## Architecture Components

### 1. Build Script Layer
- **mk_bosch_otapkg.py** - Main OTA package builder
  - Creates Bosch OTA package structure (app_1, vehiclepkg, manifest.json)
  - Generates update.zip
  - Triggers signing process via `create_signature_for_dir()`

### 2. KMS Wrapper Layer
- **kms_ota_wrapper.py** - OTA signing wrapper
  - `get_ota_signing()` - Entry point for OTA signing
  - `EcupkiKmsWrapper` - Orchestrates certificate + signature generation
  - Combines certificate and signature into single binary buffer
  - Writes output to `system/security/kms/script/out/update.ecdsa`

### 3. KMS Core Layer
- **kms_sign_mcu.py** - KMS signing implementation
  - `init_smartcard_and_kmskeys()` - Retrieves key ID and smart card PIN from config
  - `init_ecupki_client()` - Initializes ECUPKI proxy with authentication
  - `get_signature_by_ecupkiclient()` - Generates ECDSA signature via HSM
  - `get_cvccertificate_by_ecupkiclient()` - Retrieves CVC certificate from HSM

### 4. ECUPKI Proxy Layer
- **ecupki_proxy.py** - ESCRYPT ECUPKI client wrapper
  - Wraps ESCRYPT ClientLibrary ECUPKI functions
  - Manages smart card authentication via `set_pin()`
  - Provides HSM-based cryptographic operations

### 5. Configuration Layer
- **kms_key.cfg** - KMS configuration file
  - `[smartcard_info]` - Smart card credentials
  - `[ota_container_sign_keyinfo]` - OTA signing key configuration
    - `kms_service = ECUPKI`
    - `key_id = <HSM key identifier>`
    - `label = ota_container_sign`

## Detailed Flow Diagram

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                          OTA SIGNING FLOW                                    │
└─────────────────────────────────────────────────────────────────────────────┘

1. BUILD TRIGGER (mk_bosch_otapkg.py)
   │
   ├─> Check PART_BUILD_WITH_KMS_KEYS environment variable
   │   ├─> If "n" → ERROR: KMS signing required
   │   └─> If "y" → Proceed
   │
   ├─> Verify KMS_AVAILABLE flag
   │   ├─> If False → ERROR: KMS modules not available
   │   └─> If True → Proceed
   │
   ├─> Create update.zip from:
   │   ├─> app_1 (contains all_in_one_signed.zip + signature)
   │   ├─> vehiclepkg (vehicle package manifest)
   │   └─> manifest.json (OTA metadata)
   │
   └─> Call create_signature_for_dir(output_dir)
       │
       └─> Calculate SHA-256 hash of update.zip
           │
           └─────────────────────────────────────────┐
                                                      │
2. KMS WRAPPER INVOCATION (kms_ota_wrapper.py)       │
   │                                                  │
   ├─> get_ota_signing(                             ◄┘
   │       data=hash_val,                             
   │       key_use_case_id=SigKey_use_case_id.OTA_SIGN_KEY,
   │       mechanism="ECDSA"
   │   )
   │
   ├─> Create EcupkiKmsWrapper instance
   │   └─> key_use_case_id = OTA_SIGN_KEY
   │
   └─> Call sign_and_fetch_certificate()
       │
       ├─────────────────────────────────────────────┐
       │                                              │
       └──────────────────────────────────────────┐  │
                                                   │  │
3. CERTIFICATE RETRIEVAL                          │  │
   │                                               │  │
   ├─> get_cvccertificate_by_ecupkiclient(        ◄┘  │
   │       key_use_case_id=OTA_SIGN_KEY               │
   │   )                                              │
   │   │                                              │
   │   ├─> init_smartcard_and_kmskeys()              │
   │   │   │                                          │
   │   │   ├─> Detect customer: OEM env var          │
   │   │   │   └─> Auto-set KMS_KEY_CFG_PATH         │
   │   │   │                                          │
   │   │   ├─> Load kms_key.cfg                      │
   │   │   │   └─> Section: [ota_container_sign_keyinfo]
   │   │   │       ├─> kms_service = ECUPKI          │
   │   │   │       ├─> key_id = <key_identifier>     │
   │   │   │       └─> label = ota_container_sign    │
   │   │   │                                          │
   │   │   ├─> Load smart card PIN                   │
   │   │   │   └─> Section: [smartcard_info]         │
   │   │   │       └─> smartcard_pw = <PIN>          │
   │   │   │                                          │
   │   │   └─> Return (key_id, smart_card_pin)       │
   │   │                                              │
   │   ├─> init_ecupki_client(smart_card_pin)        │
   │   │   │                                          │
   │   │   ├─> Create EcupkiProxy instance           │
   │   │   │   └─> Loads ESCRYPT ClientLibrary       │
   │   │   │                                          │
   │   │   └─> proxy.set_pin(smart_card_pin)         │
   │   │       └─> Authenticate to HSM/Smart Card    │
   │   │                                              │
   │   ├─> Call ECUPKI API:                          │
   │   │   escrypt_ecupki_client_getCVCCertificate(  │
   │   │       key_id,                                │
   │   │       certificate_ptr,                       │
   │   │       certificate_len                        │
   │   │   )                                          │
   │   │   └─> HSM returns CVC certificate           │
   │   │                                              │
   │   └─> Return certificate_bytes (hex format)     │
   │                                                  │
   └─> Convert cert_hex to cert_bytes                │
                                                      │
4. SIGNATURE GENERATION                             │
   │                                                  │
   ├─> get_signature_by_ecupkiclient(               ◄┘
   │       data=hash_val,
   │       key_use_case_id=OTA_SIGN_KEY,
   │       mechanism="ECDSA"
   │   )
   │   │
   │   ├─> init_smartcard_and_kmskeys()
   │   │   └─> (Same as above - retrieve key_id + PIN)
   │   │
   │   ├─> init_ecupki_client(smart_card_pin)
   │   │   └─> (Same as above - authenticate)
   │   │
   │   ├─> Call ECUPKI API:
   │   │   escrypt_ecupki_client_generateSignature(
   │   │       key_id,
   │   │       mechanism="ECDSA",
   │   │       data=hash_val,
   │   │       signature_ptr,
   │   │       signature_len
   │   │   )
   │   │   └─> HSM generates ECDSA signature with private key
   │   │
   │   └─> Return signature_bytes
   │
   └─> Combine: binary_buffer = cert_bytes + signature_bytes

5. OUTPUT GENERATION (kms_ota_wrapper.py)
   │
   ├─> Create output directory:
   │   system/security/kms/script/out/
   │
   ├─> Format binary_buffer as hex string:
   │   "0xNN, 0xNN, 0xNN, ..."
   │
   ├─> Write to file: update.ecdsa
   │   └─> Contains: Certificate + Signature (hex format)
   │
   └─> Log: "OTA signing completed successfully"

6. SIGNATURE COPY (mk_bosch_otapkg.py)
   │
   ├─> Copy update.ecdsa to OTA output directory
   │
   └─> Final OTA package structure:
       ├─> update.zip (OTA package)
       └─> update.ecdsa (Signature + Certificate)
```

## Configuration Requirements

### 1. Environment Variables

```bash
# Enable KMS signing (MANDATORY)
export PART_BUILD_WITH_KMS_KEYS=y

# Customer/OEM identifier (auto-detects config)
export OEM=ppj_fvg4  # or cpj_nissan, cpj_msil, etc.

# Optional: Manual config path override
export KMS_KEY_CFG_PATH=/path/to/kms_key.cfg
```

### 2. KMS Configuration File (kms_key.cfg)

```ini
[ota_container_sign_keyinfo]
kms_service = 
key_id = 
label = 

[smartcard_info]
smartcard_pw = <SMART_CARD_PIN>
```

## Security Flow

### Authentication Chain

```
User → Smart Card PIN → ECUPKI Proxy → HSM Authentication
                                    ↓
                         Private Key (in HSM - never exposed)
                                    ↓
                         ECDSA Signature Generation
```

### Key Security Properties

1. **Private Key Protection**
   - Private keys remain in HSM (Hardware Security Module)
   - Never exported or exposed to software
   - Smart card PIN required for each operation

2. **Certificate Chain**
   - CVC (Card Verifiable Certificate) from HSM
   - Certificate included in OTA signature file
   - Enables signature verification on target ECU

3. **Signature Algorithm**
   - ECDSA with SHA-256
   - Elliptic Curve: P-256 (secp256r1)
   - Industry-standard for automotive OTA

## Use Case Mapping

### SigKey_use_case_id Enumeration

```python
class SigKey_use_case_id(str, Enum):
    PATITION_OTA_SIGN_KEY = "ota_container_sign"  # OTA Container Signing (DEPRECATED)
    SECURE_BOOT_SIGN_KEY = "sec_boot_sign"        # Secure Boot Signing
    OTA_SIGN_KEY = "ota_container_sign"           # OTA Package Signing (ACTIVE)
```

**Note**: `OTA_SIGN_KEY` uses the same config section as `PATITION_OTA_SIGN_KEY` (ota_container_sign_keyinfo).

## Error Handling

### Build-Time Errors

| Error Condition | Error Message | Resolution |
|----------------|---------------|------------|
| KMS disabled | `KMS signing required (PART_BUILD_WITH_KMS_KEYS=y)` | Set environment variable |
| KMS unavailable | `KMS modules not available` | Install kms_lib dependencies |
| Config missing | `kms_key.cfg not found` | Set KMS_KEY_CFG_PATH or OEM variable |
| Invalid PIN | `Smart card authentication failed` | Verify smartcard_pw in config |
| HSM unreachable | `ECUPKI client connection failed` | Check HSM connectivity |
| Invalid key_id | `Key not found in HSM` | Verify key_id in config |

### Runtime Validation

1. **Environment Check**
   ```python
   use_kms = os.getenv("PART_BUILD_WITH_KMS_KEYS", "n").lower() in ["y", "yes", "1", "true"]
   if use_kms and not KMS_AVAILABLE:
       raise RuntimeError("KMS requested but not available")
   ```

2. **Config Validation**
   ```python
   validate_use_case(key_use_case_id)  # Check enum validity
   get_key_values("ota_container_sign_keyinfo")  # Verify config section
   ```

## Output Files

### Generated Files

1. **update.ecdsa** (Primary Output)
   - Location: `system/security/kms/script/out/update.ecdsa`
   - Format: Hex string with comma separators
   - Content: `[CVC Certificate][ECDSA Signature]`
   - Example: `0x30, 0x82, 0x01, 0x2A, ...`

2. **update.zip** (OTA Package)
   - Location: OTA build output directory
   - Content: Complete Bosch OTA package
   - Structure:
     ```
     update.zip/
     ├── app_1
     ├── vehiclepkg
     └── manifest.json
     ```

3. **Copied to OTA Directory**
   - `<output_dir>/update.ecdsa` (copy of signature file)

## Integration Points

### 1. Build Script Integration

```python
# In mk_bosch_otapkg.py
from kms_ota_wrapper import get_ota_signing
from kms_sign_mcu import SigKey_use_case_id

# Calculate hash
hash_val = calculate_sha256(update_zip)

# Generate signature
get_ota_signing(
    data=hash_val,
    key_use_case_id=SigKey_use_case_id.OTA_SIGN_KEY,
    mechanism="ECDSA"
)
```

### 2. Customer Config Auto-Detection

```python
# In kms_sign_mcu.py
oem_name = os.getenv("OEM", "ppj_fvg4")
set_kms_config_for_customer(oem_name)

# Maps OEM to config path:
# ppj_fvg4 → system/security/kms/keys/platform/kms_key.cfg
# cpj_nissan → system/security/kms/keys/customer/cpj_nissan/kms_key.cfg
```

## Sequence Diagram

```
┌─────────┐     ┌──────────┐     ┌─────────────┐     ┌────────┐     ┌─────┐
│ Builder │     │  Wrapper │     │  KMS Core   │     │  ECUPKI│     │ HSM │
└────┬────┘     └────┬─────┘     └──────┬──────┘     └───┬────┘     └──┬──┘
     │               │                   │                │             │
     │ create_signature_for_dir()        │                │             │
     ├──────────────>│                   │                │             │
     │               │                   │                │             │
     │               │ get_ota_signing() │                │             │
     │               ├──────────────────>│                │             │
     │               │                   │                │             │
     │               │                   │ init_smartcard_and_kmskeys() │
     │               │                   ├────────┐       │             │
     │               │                   │        │       │             │
     │               │                   │<───────┘       │             │
     │               │                   │ (key_id, PIN)  │             │
     │               │                   │                │             │
     │               │                   │ get_cvccertificate()         │
     │               │                   ├───────────────>│             │
     │               │                   │                │             │
     │               │                   │                │ set_pin()   │
     │               │                   │                ├────────────>│
     │               │                   │                │<────────────┤
     │               │                   │                │  (auth OK)  │
     │               │                   │                │             │
     │               │                   │                │ getCVCCert()│
     │               │                   │                ├────────────>│
     │               │                   │                │<────────────┤
     │               │                   │<───────────────┤  (cert)     │
     │               │                   │   cert_bytes   │             │
     │               │                   │                │             │
     │               │                   │ get_signature()│             │
     │               │                   ├───────────────>│             │
     │               │                   │                │ generateSig()
     │               │                   │                ├────────────>│
     │               │                   │                │<────────────┤
     │               │                   │<───────────────┤  (sig)      │
     │               │                   │   sig_bytes    │             │
     │               │                   │                │             │
     │               │<──────────────────┤                │             │
     │               │  (cert + sig)     │                │             │
     │               │                   │                │             │
     │               │ write update.ecdsa│                │             │
     │               ├────────┐          │                │             │
     │               │        │          │                │             │
     │               │<───────┘          │                │             │
     │               │                   │                │             │
     │<──────────────┤                   │                │             │
     │  (complete)   │                   │                │             │
     │               │                   │                │             │
```

## Testing and Validation

### Unit Test Scenarios

1. **Configuration Loading**
   ```python
   # Test config file parsing
   key_id, pin = init_smartcard_and_kmskeys(SigKey_use_case_id.OTA_SIGN_KEY)
   assert key_id is not None
   assert len(pin) > 0
   ```

2. **ECUPKI Client Initialization**
   ```python
   # Test smart card authentication
   client = init_ecupki_client(smart_card_pin)
   assert client is not None
   ```

3. **Signature Generation**
   ```python
   # Test end-to-end signing
   test_data = b"test_ota_package_hash"
   signature = get_signature_by_ecupkiclient(
       test_data,
       SigKey_use_case_id.OTA_SIGN_KEY,
       "ECDSA"
   )
   assert len(signature) > 0
   ```

4. **Output File Validation**
   ```python
   # Verify update.ecdsa format
   with open("out/update.ecdsa", "r") as f:
       content = f.read()
   assert content.startswith("0x")
   assert ", 0x" in content
   ```

### Integration Test Scenarios

1. **Full OTA Build with KMS**
   ```bash
   export PART_BUILD_WITH_KMS_KEYS=y
   export OEM=ppj_fvg4
   python mk_bosch_otapkg.py -d /path/to/ota_build
   ```

2. **Verify Signature File**
   ```bash
   # Check output files
   ls -lh ota_bosch_package_signed/update.ecdsa
   ls -lh system/security/kms/script/out/update.ecdsa
   
   # Verify they match
   diff ota_bosch_package_signed/update.ecdsa \
        system/security/kms/script/out/update.ecdsa
   ```

## Troubleshooting Guide

### Common Issues and Solutions

| Issue | Symptoms | Solution |
|-------|----------|----------|
| Missing KMS modules | `ImportError: No module named 'kms_lib'` | Install kms_lib package |
| Wrong config path | `FileNotFoundError: kms_key.cfg` | Set KMS_KEY_CFG_PATH or OEM variable |
| Invalid PIN | `Authentication failed` | Verify smartcard_pw in config |
| HSM timeout | `Connection timeout` | Check HSM network connectivity |
| Wrong key_id | `Key not found` | Verify key_id matches HSM configuration |
| Signature mismatch | `Verification failed` | Re-generate signature, check hash algorithm |

### Debug Mode

Enable detailed logging:

```bash
# In kms_sign_mcu.py
export KMS_DEBUG=1

# Output shows:
# [DEBUG:kms_sign_mcu.py] Auto-detecting KMS config
# [DEBUG:kms_sign_mcu.py] OEM environment variable = 'ppj_fvg4'
# [DEBUG:kms_sign_mcu.py] Current KMS_KEY_CFG_PATH = ...
# [DEBUG:kms_sign_mcu.py] init_smartcard_and_kmskeys() called
# [DEBUG:kms_sign_mcu.py] key_use_case_id = OTA_SIGN_KEY
# [DEBUG:kms_sign_mcu.py] smartcard_info dict contents: {...}
# [DEBUG:kms_sign_mcu.py] smart_card_pin = ***** (length: 4)
```

## References

### Related Documentation
- [KMS_IMAGE_BUILD_REFERENCE_TABLE.md](KMS_IMAGE_BUILD_REFERENCE_TABLE.md) - Image encryption reference
- [KMS_SECURE_BOOT_FLOW.md](KMS_SECURE_BOOT_FLOW.md) - Secure boot signing flow
- [KMS_SIGNING_DEBUG_FLOW.md](KMS_SIGNING_DEBUG_FLOW.md) - Signing debug procedures

### ESCRYPT Documentation
- ESCRYPT ClientLibrary SDK - ECUPKI API Reference
- ESCRYPT ClientLibrary SDK - PBDP API Reference
- ESCRYPT HSM Integration Guide

### Standards
- ISO 15118-2 - PKI for Electric Vehicles
- AUTOSAR Adaptive Platform - Security Guidelines
- UNECE WP.29 - Vehicle Cybersecurity Regulations

---

**Last Updated**: February 11, 2026  
**Document Version**: 1.0  
**Author**: KMS Integration Team
