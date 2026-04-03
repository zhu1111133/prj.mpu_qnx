#!/usr/bin/env python3
import os
import sys
import argparse
import hashlib
import zlib
import struct
from datetime import datetime

from cryptography.hazmat.primitives.asymmetric import rsa, padding, ec
from cryptography.hazmat.primitives import serialization, hashes
from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes
from cryptography.hazmat.backends import default_backend
from cryptography.exceptions import InvalidSignature


#Default global variables for KMS wrapper - will be updated during runtime init via -w/--wrapper-dir
WRAPPER_DIR = os.path.abspath(os.path.join(os.path.dirname(__file__), '../../../../system/security/kms/script'))
KMS_AVAILABLE = False
encrypt_update_zip = None
get_ota_signing = None
SigKey_use_case_id = None

# Local key mode global variables
USE_LOCAL_KEYS = False
LOCAL_AES_KEY = None
LOCAL_ECDSA_PRIVATE_KEY = None
LOCAL_USER_CERT = None  # User certificate (CVC format) bytes
#End of global variables

# Update WRAPPER_DIR value during runtime init via -w/--wrapper-dir
def init_kms_modules(wrapper_dir):
    global WRAPPER_DIR, KMS_AVAILABLE, encrypt_update_zip, get_ota_signing, SigKey_use_case_id

    WRAPPER_DIR = os.path.abspath(wrapper_dir)
    if WRAPPER_DIR not in sys.path:
        sys.path.insert(0, WRAPPER_DIR)
    
    try:
        from wrapper.encrypt_update_zip import encrypt_update_zip
        from wrapper.kms_ota_wrapper import get_ota_signing
        from kms_sign_mcu import SigKey_use_case_id
        KMS_AVAILABLE = True
    except ImportError as e:
        print(f"[WARNING] KMS modules not available: {e}")
        print(f"[DEBUG] sys.path: {sys.path}")
        print(f"[DEBUG] WRAPPER_DIR: {WRAPPER_DIR}")
        print("[INFO] Falling back to local key signing")
        KMS_AVAILABLE = False
        encrypt_update_zip = None
        get_ota_signing = None


def init_local_keys(aes_key_path, ecdsa_key_path, cert_path=None):
    """Initialize local keys for encryption and signing
    
    Args:
        aes_key_path: Path to AES-256 key file (32 bytes raw or 64 hex chars)
        ecdsa_key_path: Path to ECDSA SECP256R1 private key file (PEM or DER)
        cert_path: Optional path to user certificate file (CVC format, binary or hex)
    """
    global USE_LOCAL_KEYS, LOCAL_AES_KEY, LOCAL_ECDSA_PRIVATE_KEY, LOCAL_USER_CERT
    
    try:
        # Load AES key (expecting raw 32-byte key or hex-encoded key)
        with open(aes_key_path, 'rb') as f:
            aes_key_data = f.read().strip()
        
        # If key is hex-encoded (64 characters for 256-bit key), decode it
        if len(aes_key_data) == 64:
            try:
                LOCAL_AES_KEY = bytes.fromhex(aes_key_data.decode('utf-8'))
            except (ValueError, UnicodeDecodeError):
                LOCAL_AES_KEY = aes_key_data
        elif len(aes_key_data) == 32:
            LOCAL_AES_KEY = aes_key_data
        else:
            raise ValueError(f"AES key must be 32 bytes (raw) or 64 hex characters, got {len(aes_key_data)} bytes")
        
        print(f"[INFO] Loaded AES-256 key from: {aes_key_path}")
        
        # Load ECDSA private key (PEM or DER format)
        with open(ecdsa_key_path, 'rb') as f:
            ecdsa_key_data = f.read()
        
        # Try PEM format first, then DER
        try:
            LOCAL_ECDSA_PRIVATE_KEY = serialization.load_pem_private_key(
                ecdsa_key_data, password=None, backend=default_backend()
            )
        except Exception:
            try:
                LOCAL_ECDSA_PRIVATE_KEY = serialization.load_der_private_key(
                    ecdsa_key_data, password=None, backend=default_backend()
                )
            except Exception as e:
                raise ValueError(f"Failed to load ECDSA private key: {e}")
        
        # Verify it's an ECDSA SECP256R1 key
        if not isinstance(LOCAL_ECDSA_PRIVATE_KEY, ec.EllipticCurvePrivateKey):
            raise ValueError("Private key is not an ECDSA key")
        
        curve_name = LOCAL_ECDSA_PRIVATE_KEY.curve.name
        if curve_name not in ('secp256r1', 'prime256v1'):
            print(f"[WARNING] ECDSA key curve is {curve_name}, expected secp256r1/prime256v1")
        
        print(f"[INFO] Loaded ECDSA private key from: {ecdsa_key_path} (curve: {curve_name})")
        
        # Load user certificate if provided
        if cert_path and os.path.exists(cert_path):
            with open(cert_path, 'rb') as f:
                cert_data = f.read()
            
            # Check if it's hex-encoded
            try:
                # Try to decode as hex string
                cert_text = cert_data.decode('utf-8').strip()
                LOCAL_USER_CERT = bytes.fromhex(cert_text)
                print(f"[INFO] Loaded user certificate from: {cert_path} (hex format, {len(LOCAL_USER_CERT)} bytes)")
            except (ValueError, UnicodeDecodeError):
                # Treat as binary
                LOCAL_USER_CERT = cert_data
                print(f"[INFO] Loaded user certificate from: {cert_path} (binary format, {len(LOCAL_USER_CERT)} bytes)")
        else:
            # Generate a self-signed certificate placeholder if no cert provided
            LOCAL_USER_CERT = generate_self_signed_cvc_cert(LOCAL_ECDSA_PRIVATE_KEY)
            print(f"[INFO] Generated self-signed CVC certificate ({len(LOCAL_USER_CERT)} bytes)")
        
        USE_LOCAL_KEYS = True
        return True
        
    except Exception as e:
        print(f"[ERROR] Failed to initialize local keys: {e}")
        import traceback
        traceback.print_exc()
        USE_LOCAL_KEYS = False
        return False


def generate_self_signed_cvc_cert(private_key):
    """Generate a self-signed CVC (Card Verifiable Certificate) structure
    
    CVC Certificate Structure:
    ┌─────────────────────────────────────────────────────────────┐
    │ 0x7F21 - Certificate (outer wrapper)                        │
    │   ├── 0x7F4E - Certificate Body                             │
    │   │     ├── 0x5F29 - Certificate Profile Identifier         │
    │   │     ├── 0x42   - CA Reference                           │
    │   │     ├── 0x7F49 - Public Key                             │
    │   │     │     ├── OID (algorithm identifier)                │
    │   │     │     └── 0x86 - Public Point (uncompressed)        │
    │   │     ├── 0x5F20 - Certificate Holder Reference           │
    │   │     ├── 0x7F4C - Certificate Holder Auth Template       │
    │   │     ├── 0x5F25 - Effective Date                         │
    │   │     └── 0x5F24 - Expiration Date                        │
    │   └── 0x5F37 - Signature (ECDSA signature of 0x7F4E body)   │
    └─────────────────────────────────────────────────────────────┘
    
    The signature (0x5F37) is created by signing the Certificate Body (0x7F4E)
    with the same private key whose public key is embedded in the certificate.
    This makes it a self-signed certificate.
    """
    print("[INFO] Generating self-signed CVC certificate...")
    
    # Get public key bytes
    public_key = private_key.public_key()
    public_numbers = public_key.public_numbers()
    
    # Extract X and Y coordinates (each 32 bytes for P-256)
    x_bytes = public_numbers.x.to_bytes(32, byteorder='big')
    y_bytes = public_numbers.y.to_bytes(32, byteorder='big')
    
    # Certificate Holder Reference
    holder_ref = b"LOCAL_OTA_SIGN_KEY"
    
    # CA Reference (for self-signed, same as holder)
    ca_ref = b"LOCAL_CA_REF"
    
    # ==================== Build Certificate Body (0x7F4E content) ====================
    cert_body = bytearray()
    
    # Tag 0x5F29 - Certificate Profile Identifier
    cert_body.extend(b'\x5f\x29\x01\x00')
    
    # Tag 0x42 - Certification Authority Reference
    cert_body.extend(b'\x42')
    cert_body.append(len(ca_ref))
    cert_body.extend(ca_ref)
    
    # Tag 0x7F49 - Public Key
    # OID for ECDSA with SHA256 on secp256r1
    oid = b'\x06\x0d\x2b\x06\x01\x04\x01\xa9\x46\x93\x48\x15\x01\x09\x02'
    
    # Tag 0x86 - Public Point (uncompressed format: 04 || X || Y)
    public_point = b'\x04' + x_bytes + y_bytes  # 65 bytes
    
    pubkey_content = bytearray()
    pubkey_content.extend(oid)
    pubkey_content.extend(b'\x86\x41')  # Tag 0x86, length 65
    pubkey_content.extend(public_point)
    
    cert_body.extend(b'\x7f\x49')
    if len(pubkey_content) > 127:
        cert_body.extend(b'\x81')
        cert_body.append(len(pubkey_content))
    else:
        cert_body.append(len(pubkey_content))
    cert_body.extend(pubkey_content)
    
    # Tag 0x5F20 - Certificate Holder Reference
    cert_body.extend(b'\x5f\x20')
    cert_body.append(len(holder_ref))
    cert_body.extend(holder_ref)
    
    # Tag 0x7F4C - Certificate Holder Authorization Template
    chat = b'\x06\x10\x2b\x06\x01\x04\x01\xa9\x46\x93\x48\x15\x02\x01\x33\x87\x67\x01\x53'
    cert_body.extend(b'\x7f\x4c')
    cert_body.append(len(chat))
    cert_body.extend(chat)
    
    # Tag 0x5F25 - Certificate Effective Date (YYMMDD format)
    cert_body.extend(b'\x5f\x25\x06\x02\x05\x00\x09\x00\x09')
    
    # Tag 0x5F24 - Certificate Expiration Date (YYMMDD format)
    cert_body.extend(b'\x5f\x24\x06\x02\x08\x00\x09\x00\x08')
    
    # ==================== Wrap in 0x7F4E tag ====================
    body_7f4e = bytearray()
    body_7f4e.extend(b'\x7f\x4e')
    if len(cert_body) > 127:
        body_7f4e.extend(b'\x81')
        body_7f4e.append(len(cert_body))
    else:
        body_7f4e.append(len(cert_body))
    body_7f4e.extend(cert_body)
    
    print(f"[INFO] Certificate body (0x7F4E) size: {len(body_7f4e)} bytes")
    
    # ==================== Sign the Certificate Body ====================
    # This signature makes it a self-signed certificate
    # The private key signs its own certificate body
    cert_signature = private_key.sign(bytes(body_7f4e), ec.ECDSA(hashes.SHA256()))
    print(f"[INFO] Certificate self-signature size: {len(cert_signature)} bytes")
    
    # Tag 0x5F37 - Signature (DER encoded ECDSA signature)
    sig_tag = bytearray()
    sig_tag.extend(b'\x5f\x37')
    if len(cert_signature) > 127:
        sig_tag.extend(b'\x81')
        sig_tag.append(len(cert_signature))
    else:
        sig_tag.append(len(cert_signature))
    sig_tag.extend(cert_signature)
    
    # ==================== Wrap everything in 0x7F21 tag ====================
    full_content = body_7f4e + sig_tag
    cert = bytearray()
    cert.extend(b'\x7f\x21')
    if len(full_content) > 255:
        cert.extend(b'\x82')
        cert.extend(len(full_content).to_bytes(2, byteorder='big'))
    elif len(full_content) > 127:
        cert.extend(b'\x81')
        cert.append(len(full_content))
    else:
        cert.append(len(full_content))
    cert.extend(full_content)
    
    print(f"[INFO] Total CVC certificate size: {len(cert)} bytes")
    print(f"[INFO] Certificate structure: 0x7F21 [ 0x7F4E(body) + 0x5F37(self-signature) ]")
    
    return bytes(cert)


def local_aes_ctr_encrypt(input_file_path, output_file_path):
    """Encrypt file using AES-CTR-256 with local key"""
    global LOCAL_AES_KEY
    
    if LOCAL_AES_KEY is None:
        raise RuntimeError("Local AES key not initialized")
    
    # Generate random 16-byte IV/nonce for CTR mode
    iv = os.urandom(16)
    
    # Create AES-CTR cipher
    cipher = Cipher(
        algorithms.AES(LOCAL_AES_KEY),
        modes.CTR(iv),
        backend=default_backend()
    )
    encryptor = cipher.encryptor()
    
    # Read input file and encrypt
    with open(input_file_path, 'rb') as f_in:
        plaintext = f_in.read()
    
    encrypted_data = encryptor.update(plaintext) + encryptor.finalize()
    
    # Write encrypted data to output file
    with open(output_file_path, 'wb') as f_out:
        f_out.write(encrypted_data)
    
    print(f"[INFO] Local AES-CTR-256 encryption completed")
    print(f"[INFO] IV: {iv.hex()}")
    
    return encrypted_data, iv


def local_ecdsa_sign(data, prehashed=False):
    """Sign data using ECDSA SECP256 with local key
    
    Args:
        data: Data to sign (raw data or pre-computed hash)
        prehashed: If True, data is already a SHA256 hash (32 bytes), skip internal hashing
    """
    global LOCAL_ECDSA_PRIVATE_KEY
    from cryptography.hazmat.primitives.asymmetric.utils import Prehashed
    
    if LOCAL_ECDSA_PRIVATE_KEY is None:
        raise RuntimeError("Local ECDSA private key not initialized")
    
    if prehashed:
        # Data is already a hash, use Prehashed to skip internal hashing
        if len(data) != 32:
            raise ValueError(f"Prehashed data must be 32 bytes (SHA256), got {len(data)}")
        signature = LOCAL_ECDSA_PRIVATE_KEY.sign(
            data,
            ec.ECDSA(Prehashed(hashes.SHA256()))
        )
        print(f"[INFO] Local ECDSA signature generated (prehashed mode), length: {len(signature)} bytes")
    else:
        # Normal mode: library will compute SHA256 internally
        signature = LOCAL_ECDSA_PRIVATE_KEY.sign(
            data,
            ec.ECDSA(hashes.SHA256())
        )
        print(f"[INFO] Local ECDSA signature generated, length: {len(signature)} bytes")
    
    return signature


def create_local_ota_header(output_header_path, update_zip_hash, encrypt_update_zip_hash, iv, package_signature):
    """Create OTA header file with local signing results
    
    Header structure (matches KMS format from hex dump):
    ┌──────────────────────────────────────────────────────────────────────┐
    │ Offset 0x000 - 0x004 (0-4):     7F21 82 01 1A (cert tag + len 282)   │
    │ Offset 0x005 - 0x0DC (5-220):   Certificate Body (0x7F4E wrapped)    │
    │ Offset 0x0DD - 0x0DE (221-222): 5F37 40 (signature tag + len 64)     │
    │ Offset 0x0DF - 0x11E (223-286): Certificate Signature (64 bytes)     │
    │                                 (签名1: 用私钥对证书体的签名, r||s)   │
    │ Offset 0x11F (287) onwards:     Package Signature                    │
    │                                 (签名2: 用私钥对 encrypted zip hash) │
    │ Offset 0xE00 (3584):            update.zip SHA256 hash (32 bytes)    │
    │ Offset 0xF00 (3840):            AES-CTR IV (16 bytes)                │
    │ Offset 0xFFC (4092):            CRC32 of bytes 0-4091 (4 bytes)      │
    └──────────────────────────────────────────────────────────────────────┘
    Total: 4096 bytes
    
    Complete CVC Certificate structure (0x00-0x11E = 287 bytes):
    7F21 82 01 1A           - Certificate wrapper (length 0x11A = 282)
      └── 7F4E ...          - Certificate Body (gets signed)
      └── 5F37 40 ...       - Signature tag + 64 bytes signature
    """
    global LOCAL_USER_CERT, LOCAL_ECDSA_PRIVATE_KEY
    
    print("[INFO] Creating OTA header (KMS-compatible format)")
    
    # Header layout constants based on hex dump analysis:
    # From hex: 7F4E 81 D3 = tag + length 211 bytes
    # 0x05-0x08: 7F4E 81 D3 (4 bytes)
    # 0x09-0xDB: content (211 bytes, 0x09+211-1=0xDB)
    # 0xDC-0xDE: 5F37 40 (signature tag, 3 bytes)
    # 0xDF-0x11E: signature data (64 bytes)
    
    CERT_TAG_START = 0x000         # 0: certificate outer tag start
    CERT_TAG_END = 0x004           # 4: certificate outer tag end (5 bytes: 7F21 82 01 1A)
    CERT_BODY_START = 0x005        # 5: cert body start (7F4E...)
    CERT_BODY_END = 0x0DB          # 219: cert body end (7F4E wrapped, 215 bytes)
    SIG_TAG_START = 0x0DC          # 220: signature tag start (5F)
    SIG_TAG_END = 0x0DE            # 222: signature tag end (40)
    CERT_SIG_START = 0x0DF         # 223: cert signature data start
    CERT_SIG_END = 0x11E           # 286: cert signature data end
    PKG_SIG_START = 0x11F          # 287: package signature start
    HASH_OFFSET = 0xE00            # 3584: update.zip hash
    IV_OFFSET = 0xF00              # 3840: IV
    HEADER_SIZE = 4092
    
    CERT_BODY_LEN = CERT_BODY_END - CERT_BODY_START + 1   # 215 bytes (0x05-0xDB)
    CERT_SIG_LEN = CERT_SIG_END - CERT_SIG_START + 1      # 64 bytes (0xDF-0x11E)
    
    print(f"[INFO] Certificate outer tag: 0x{CERT_TAG_START:03X} - 0x{CERT_TAG_END:03X} (5 bytes: 7F21 82 01 1A)")
    print(f"[INFO] Certificate body (7F4E): 0x{CERT_BODY_START:03X} - 0x{CERT_BODY_END:03X} ({CERT_BODY_LEN} bytes)")
    print(f"[INFO] Signature tag: 0x{SIG_TAG_START:03X} - 0x{SIG_TAG_END:03X} (3 bytes: 5F 37 40)")
    print(f"[INFO] Certificate signature: 0x{CERT_SIG_START:03X} - 0x{CERT_SIG_END:03X} ({CERT_SIG_LEN} bytes)")
    
    # Prepare the 4092-byte header
    header = bytearray(HEADER_SIZE)
    
    # ==================== Write certificate outer tag (0x00 - 0x04) ====================
    # 7F21 82 01 1A = Certificate tag with length 0x011A (282 bytes follows)
    header[0:5] = b'\x7f\x21\x82\x01\x1a'
    print(f"[INFO] Certificate outer tag written: 7F21 82 01 1A")
    
    # ==================== Generate/Write Certificate Body (0x05 - 0xDB) ====================
    cert_body = generate_cert_body_only(LOCAL_ECDSA_PRIVATE_KEY)
    
    print(f"[INFO] Generated certificate body: {len(cert_body)} bytes")
    
    if len(cert_body) > CERT_BODY_LEN:
        print(f"[WARNING] Certificate body ({len(cert_body)} bytes) exceeds max ({CERT_BODY_LEN} bytes), truncating")
        cert_body = cert_body[:CERT_BODY_LEN]
    elif len(cert_body) < CERT_BODY_LEN:
        # Pad with zeros if needed
        padding_len = CERT_BODY_LEN - len(cert_body)
        cert_body = cert_body + bytes(padding_len)
        print(f"[INFO] Certificate body padded with {padding_len} zero bytes")
    
    header[CERT_BODY_START:CERT_BODY_END + 1] = cert_body
    print(f"[INFO] Certificate body written at 0x{CERT_BODY_START:03X} - 0x{CERT_BODY_END:03X} ({len(cert_body)} bytes)")
    
    # Print first and last few bytes for debugging
    print(f"[DEBUG] Cert body first 8 bytes: {cert_body[:8].hex()}")
    print(f"[DEBUG] Cert body last 8 bytes: {cert_body[-8:].hex()}")
    
    # ==================== Write Signature Tag (0xDC - 0xDE) ====================
    # From hex dump: 0xDC=5f, 0xDD=37, 0xDE=40, 0xDF=c6 (first sig byte)
    # Signature tag 5F 37 40 is at 0xDC, 0xDD, 0xDE (3 bytes)
    header[SIG_TAG_START:SIG_TAG_END + 1] = b'\x5f\x37\x40'
    print(f"[INFO] Signature tag written at 0x{SIG_TAG_START:03X} - 0x{SIG_TAG_END:03X}: 5F 37 40")
    
    # ==================== Generate/Write Certificate Signature (0xDF - 0x11E) ====================
    # Sign the certificate body with private key (raw r||s format, 64 bytes)
    print("[INFO] === Signing Certificate Body ===")
    # Save verification files to the same directory as the header
    verify_output_dir = os.path.join(os.path.dirname(output_header_path), "signature_verify")
    cert_signature_raw = sign_data_raw(LOCAL_ECDSA_PRIVATE_KEY, cert_body, "Certificate Body", verify_output_dir)
    
    if len(cert_signature_raw) != CERT_SIG_LEN:
        raise ValueError(f"Certificate signature must be {CERT_SIG_LEN} bytes, got {len(cert_signature_raw)}")
    
    header[CERT_SIG_START:CERT_SIG_END + 1] = cert_signature_raw
    print(f"[INFO] Certificate signature (self-sign) written at 0x{CERT_SIG_START:03X} - 0x{CERT_SIG_END:03X}")
    
    # ==================== Write Package Signature (0x11F onwards) ====================
    print("[INFO] === Package Signature ===")
    
    # Save package signature verification files
    save_package_signature_files(
        LOCAL_ECDSA_PRIVATE_KEY,
        encrypt_update_zip_hash,
        package_signature,
        verify_output_dir
    )
    
    # Convert DER signature to raw r||s format if needed
    if len(package_signature) > 64:
        # It's DER encoded, convert to raw
        pkg_sig_raw = der_signature_to_raw(package_signature)
        print(f"[INFO] Package signature converted from DER ({len(package_signature)} bytes) to raw (64 bytes)")
    else:
        pkg_sig_raw = package_signature
    
    print(f"[INFO] Package signature (r||s, {len(pkg_sig_raw)} bytes):")
    print(f"       r: {pkg_sig_raw[:32].hex()}")
    print(f"       s: {pkg_sig_raw[32:64].hex()}")
    
    sig_max_len = HASH_OFFSET - PKG_SIG_START
    if len(pkg_sig_raw) > sig_max_len:
        raise ValueError(f"Package signature too large: {len(pkg_sig_raw)} bytes (max: {sig_max_len})")
    
    header[PKG_SIG_START:PKG_SIG_START + len(pkg_sig_raw)] = pkg_sig_raw
    print(f"[INFO] Package signature written at 0x{PKG_SIG_START:03X} - 0x{PKG_SIG_START + len(pkg_sig_raw) - 1:03X} ({len(pkg_sig_raw)} bytes)")
    
    # ==================== Write update.zip hash at 0xE00 ====================
    if update_zip_hash is None or len(update_zip_hash) != 32:
        raise ValueError("update_zip_hash (32 bytes) must be provided for update.header")
    header[HASH_OFFSET:HASH_OFFSET + 32] = update_zip_hash
    print(f"[INFO] update.zip hash written at 0x{HASH_OFFSET:03X}")
    print(f"[INFO] ========== Hash & IV Values ==========")
    print(f"[INFO] update.zip (unencrypted) SHA256 hash (stored in header at 0xE00):")
    print(f"       {update_zip_hash.hex()}")
    print(f"[INFO] update_encrypted.zip SHA256 hash (used for package signature):")
    print(f"       {encrypt_update_zip_hash.hex()}")
    print(f"[INFO] AES-CTR IV (stored in header at 0xF00):")
    print(f"       {iv.hex()}")
    
    # ==================== Write IV at 0xF00 ====================
    if iv is None or len(iv) != 16:
        raise ValueError("IV (16 bytes) must be provided for update.header")
    header[IV_OFFSET:IV_OFFSET + 16] = iv
    print(f"[INFO] IV written at 0x{IV_OFFSET:03X}")
    
    # ==================== Calculate and append CRC32 ====================
    crc = zlib.crc32(bytes(header)) & 0xFFFFFFFF
    crc_bytes = crc.to_bytes(4, byteorder="big")
    
    # Final output: 4092 bytes header + 4 bytes CRC = 4096 bytes
    output_data = bytes(header) + crc_bytes
    
    # Write header file
    with open(output_header_path, 'wb') as f:
        f.write(output_data)
    
    print(f"[INFO] Local OTA header created at: {output_header_path}")
    print(f"[INFO] Header size: {len(output_data)} bytes")
    print(f"[INFO] Header CRC32: {crc:08X}")
    
    return True


def generate_cert_body_only(private_key, ca_ref=None, holder_ref=None):
    """Generate certificate body content matching KMS format
    
    FIXED LENGTH: 215 bytes total (7F4E 81 D3 + 211 bytes content)
    
    Structure (from real header hex dump):
    0x7F4E 81 D3 - Certificate Body tag + length (211 = 0xD3)
      ├── 0x5F29 01 00 - Profile Identifier (4 bytes)
      ├── 0x42 20 [32 bytes] - CA Reference (34 bytes total)
      ├── 0x7F49 52 [...] - Public Key (85 bytes total)
      │     ├── OID (15 bytes)
      │     └── 0x86 41 04 [X] [Y] - Public Point (68 bytes)
      ├── 0x5F20 1C [28 bytes] - Holder Reference (31 bytes total)
      ├── 0x7F4C 24 [...] - Auth Template (38 bytes total)
      ├── 0x5F25 06 [...] - Effective Date (9 bytes)
      └── 0x5F24 06 [...] - Expiration Date (9 bytes)
    
    Total content: 4 + 34 + 85 + 31 + 38 + 9 + 9 = 210 bytes (need 211)
    
    Returns the 0x7F4E wrapped body (this is what gets signed)
    """
    # Fixed constants from hex dump
    CERT_BODY_CONTENT_LEN = 211  # 0xD3 - the length in 7F4E 81 D3
    CERT_BODY_TOTAL_LEN = 215    # 7F4E (2) + 81 D3 (2) + content (211)
    
    public_key = private_key.public_key()
    public_numbers = public_key.public_numbers()
    
    # Extract X and Y coordinates (each 32 bytes for P-256)
    x_bytes = public_numbers.x.to_bytes(32, byteorder='big')
    y_bytes = public_numbers.y.to_bytes(32, byteorder='big')
    
    # Fixed length references from hex dump
    if ca_ref is None:
        ca_ref = b"RBA2FVG4_1/COMMON1:CN:DUMMY00001"  # 32 bytes (0x20)
    if holder_ref is None:
        holder_ref = b"RBA47FE387D97C88EF19:PN00001"  # 28 bytes (0x1C)
    
    # Ensure fixed lengths
    ca_ref = ca_ref[:32].ljust(32, b'\x00')  # Pad or truncate to 32 bytes
    holder_ref = holder_ref[:28].ljust(28, b'\x00')  # Pad or truncate to 28 bytes
    
    # Build certificate body content (inside 0x7F4E)
    body_content = bytearray()
    
    # Tag 0x5F29 - Certificate Profile Identifier (4 bytes)
    body_content.extend(b'\x5f\x29\x01\x00')
    
    # Tag 0x42 - CA Reference (2 + 32 = 34 bytes)
    body_content.extend(b'\x42\x20')  # Tag + length 32
    body_content.extend(ca_ref)
    
    # Tag 0x7F49 - Public Key
    # OID: 06 0d 2b 06 01 04 01 a9 46 93 48 15 01 09 02 (15 bytes)
    # 86 41 04 [X 32] [Y 32] (68 bytes)
    # Total inside 7F49: 15 + 68 = 83 bytes, but hex shows 0x52 = 82
    # Let's match exactly: 7F49 52 = tag + length 82
    oid = b'\x06\x0d\x2b\x06\x01\x04\x01\xa9\x46\x93\x48\x15\x01\x09\x02'  # 15 bytes
    body_content.extend(b'\x7f\x49\x52')  # Tag + length 82 (0x52)
    body_content.extend(oid)  # 15 bytes
    body_content.extend(b'\x86\x41')  # Public point tag + length 65
    body_content.extend(b'\x04')  # Uncompressed indicator
    body_content.extend(x_bytes)  # 32 bytes
    body_content.extend(y_bytes)  # 32 bytes
    # 7F49 content: 15 + 2 + 1 + 32 + 32 = 82 bytes ✓
    
    # Tag 0x5F20 - Certificate Holder Reference (3 + 28 = 31 bytes)
    body_content.extend(b'\x5f\x20\x1c')  # Tag + length 28
    body_content.extend(holder_ref)
    
    # Tag 0x7F4C - Certificate Holder Authorization Template
    # From hex: 7F4C 24 [36 bytes content] = 38 bytes total
    chat_content = bytes.fromhex('06102b060104a946934815020133876701531024000000000000000107ffff000000')
    if len(chat_content) != 36:
        # Pad or truncate to 36 bytes
        chat_content = chat_content[:36].ljust(36, b'\x00')
    body_content.extend(b'\x7f\x4c\x24')  # Tag + length 36
    body_content.extend(chat_content)
    
    # Tag 0x5F25 - Certificate Effective Date (9 bytes)
    body_content.extend(b'\x5f\x25\x06\x02\x05\x00\x09\x00\x09')
    
    # Tag 0x5F24 - Certificate Expiration Date (9 bytes)
    body_content.extend(b'\x5f\x24\x06\x02\x08\x00\x09\x00\x08')
    
    print(f"[DEBUG] Body content length before padding: {len(body_content)} bytes (expected: {CERT_BODY_CONTENT_LEN})")
    
    # Pad or truncate content to exactly 211 bytes
    if len(body_content) < CERT_BODY_CONTENT_LEN:
        padding = CERT_BODY_CONTENT_LEN - len(body_content)
        body_content.extend(bytes(padding))
        print(f"[INFO] Added {padding} bytes padding to certificate body content")
    elif len(body_content) > CERT_BODY_CONTENT_LEN:
        print(f"[WARNING] Certificate body content too long ({len(body_content)} > {CERT_BODY_CONTENT_LEN}), truncating")
        body_content = body_content[:CERT_BODY_CONTENT_LEN]
    
    # Wrap in 0x7F4E tag with fixed length 0xD3 (211)
    cert_body = bytearray()
    cert_body.extend(b'\x7f\x4e\x81\xd3')  # 7F4E 81 D3 (4 bytes)
    cert_body.extend(body_content)  # 211 bytes
    
    # Verify total length
    if len(cert_body) != CERT_BODY_TOTAL_LEN:
        raise ValueError(f"Certificate body length mismatch: {len(cert_body)} != {CERT_BODY_TOTAL_LEN}")
    
    print(f"[INFO] Certificate body (0x7F4E) generated: {len(cert_body)} bytes (fixed)")
    print(f"[INFO] CA Reference: {ca_ref.decode('utf-8', errors='replace').rstrip(chr(0))}")
    print(f"[INFO] Holder Reference: {holder_ref.decode('utf-8', errors='replace').rstrip(chr(0))}")
    
    return bytes(cert_body)


def sign_data_raw(private_key, data, data_name="data", output_dir=None):
    """Sign data and return raw r||s signature (64 bytes for P-256)
    
    Args:
        private_key: ECDSA private key
        data: Data to sign
        data_name: Name of data for logging
        output_dir: Directory to save files for verification (optional)
    """
    from cryptography.hazmat.primitives.asymmetric.utils import decode_dss_signature
    
    # Calculate SHA256 hash of data
    data_hash = hashlib.sha256(data).digest()
    print(f"[INFO] {data_name} size: {len(data)} bytes")
    print(f"[INFO] {data_name} SHA256 hash: {data_hash.hex()}")
    
    # Sign with ECDSA SHA256 (returns DER format)
    der_signature = private_key.sign(data, ec.ECDSA(hashes.SHA256()))
    
    # Decode DER to get r and s integers
    r, s = decode_dss_signature(der_signature)
    
    # Convert to raw format: r (32 bytes) || s (32 bytes)
    r_bytes = r.to_bytes(32, byteorder='big')
    s_bytes = s.to_bytes(32, byteorder='big')
    
    raw_signature = r_bytes + s_bytes
    
    print(f"[INFO] {data_name} signature (r||s, 64 bytes):")
    print(f"       r: {r_bytes.hex()}")
    print(f"       s: {s_bytes.hex()}")
    
    # Save files for openssl verification if output_dir is provided
    if output_dir:
        save_verification_files(private_key, data, data_hash, der_signature, raw_signature, data_name, output_dir)
    
    return raw_signature


def save_verification_files(private_key, data, data_hash, der_signature, raw_signature, data_name, output_dir):
    """Save files needed for openssl verification
    
    Files created:
    - {data_name}_data.bin: Original data that was signed
    - {data_name}_hash.bin: SHA256 hash of data
    - {data_name}_signature.der: DER encoded signature (for openssl)
    - {data_name}_signature.raw: Raw r||s signature (64 bytes)
    - {data_name}_pubkey.pem: Public key in PEM format
    - {data_name}_verify.sh: Shell script to run openssl verification
    """
    import os
    
    os.makedirs(output_dir, exist_ok=True)
    
    # Sanitize data_name for filename
    safe_name = data_name.lower().replace(" ", "_")
    
    # Save original data
    data_file = os.path.join(output_dir, f"{safe_name}_data.bin")
    with open(data_file, 'wb') as f:
        f.write(data)
    print(f"[INFO] Saved data to: {data_file}")
    
    # Save hash
    hash_file = os.path.join(output_dir, f"{safe_name}_hash.bin")
    with open(hash_file, 'wb') as f:
        f.write(data_hash)
    print(f"[INFO] Saved hash to: {hash_file}")
    
    # Save DER signature
    der_sig_file = os.path.join(output_dir, f"{safe_name}_signature.der")
    with open(der_sig_file, 'wb') as f:
        f.write(der_signature)
    print(f"[INFO] Saved DER signature to: {der_sig_file}")
    
    # Save raw signature
    raw_sig_file = os.path.join(output_dir, f"{safe_name}_signature.raw")
    with open(raw_sig_file, 'wb') as f:
        f.write(raw_signature)
    print(f"[INFO] Saved raw signature to: {raw_sig_file}")
    
    # Save public key in PEM format
    public_key = private_key.public_key()
    pubkey_pem = public_key.public_bytes(
        encoding=serialization.Encoding.PEM,
        format=serialization.PublicFormat.SubjectPublicKeyInfo
    )
    pubkey_file = os.path.join(output_dir, f"{safe_name}_pubkey.pem")
    with open(pubkey_file, 'wb') as f:
        f.write(pubkey_pem)
    print(f"[INFO] Saved public key to: {pubkey_file}")
    
    # Create verification script
    verify_script = os.path.join(output_dir, f"{safe_name}_verify.sh")
    script_content = f'''#!/bin/bash
# OpenSSL verification script for {data_name}
# Generated automatically

echo "=== Verifying {data_name} Signature ==="

# Method 1: Verify using original data (openssl will hash it internally)
echo ""
echo "Method 1: Verify with original data (openssl dgst -verify)"
openssl dgst -sha256 -verify {safe_name}_pubkey.pem -signature {safe_name}_signature.der {safe_name}_data.bin
if [ $? -eq 0 ]; then
    echo "✓ Verification PASSED"
else
    echo "✗ Verification FAILED"
fi

# Method 2: Verify using pre-computed hash (raw signature verification)
echo ""
echo "Method 2: Verify with pre-computed hash (openssl pkeyutl)"
openssl pkeyutl -verify -pubin -inkey {safe_name}_pubkey.pem -sigfile {safe_name}_signature.der -in {safe_name}_hash.bin -pkeyopt digest:sha256
if [ $? -eq 0 ]; then
    echo "✓ Verification PASSED"
else
    echo "✗ Verification FAILED"
fi

echo ""
echo "=== File Information ==="
echo "Data file: {safe_name}_data.bin ($(wc -c < {safe_name}_data.bin) bytes)"
echo "Hash file: {safe_name}_hash.bin ($(wc -c < {safe_name}_hash.bin) bytes)"
echo "DER signature: {safe_name}_signature.der ($(wc -c < {safe_name}_signature.der) bytes)"
echo "Raw signature: {safe_name}_signature.raw ($(wc -c < {safe_name}_signature.raw) bytes)"
echo ""
echo "Hash value: $(xxd -p {safe_name}_hash.bin | tr -d '\\n')"
'''
    with open(verify_script, 'w') as f:
        f.write(script_content)
    os.chmod(verify_script, 0o755)
    print(f"[INFO] Saved verification script to: {verify_script}")
    print(f"[INFO] Run 'cd {output_dir} && ./{safe_name}_verify.sh' to verify with openssl")


def der_signature_to_raw(der_signature):
    """Convert DER encoded ECDSA signature to raw r||s format (64 bytes)"""
    from cryptography.hazmat.primitives.asymmetric.utils import decode_dss_signature
    
    r, s = decode_dss_signature(der_signature)
    r_bytes = r.to_bytes(32, byteorder='big')
    s_bytes = s.to_bytes(32, byteorder='big')
    
    return r_bytes + s_bytes


def save_package_signature_files(private_key, encrypt_zip_hash, der_signature, output_dir, encrypt_zip_path=None):
    """Save package signature verification files
    
    The package signature directly signs the SHA256 hash of update_encrypted.zip
    using Prehashed mode (no double hashing).
    
    For verification: use `openssl pkeyutl -verify ... -rawin -digest sha256`
    """
    import os
    from cryptography.hazmat.primitives.asymmetric.utils import decode_dss_signature
    
    os.makedirs(output_dir, exist_ok=True)
    
    safe_name = "package"
    
    # Save the hash that was signed (directly, using Prehashed mode)
    hash_file = os.path.join(output_dir, f"{safe_name}_hash.bin")
    with open(hash_file, 'wb') as f:
        f.write(encrypt_zip_hash)
    print(f"[INFO] Saved encrypted zip hash to: {hash_file}")
    print(f"[INFO] Encrypted zip SHA256 hash (directly signed): {encrypt_zip_hash.hex()}")
    
    # Save DER signature
    der_sig_file = os.path.join(output_dir, f"{safe_name}_signature.der")
    with open(der_sig_file, 'wb') as f:
        f.write(der_signature)
    print(f"[INFO] Saved package DER signature to: {der_sig_file}")
    
    # Save raw signature
    r, s = decode_dss_signature(der_signature)
    r_bytes = r.to_bytes(32, byteorder='big')
    s_bytes = s.to_bytes(32, byteorder='big')
    raw_signature = r_bytes + s_bytes
    
    raw_sig_file = os.path.join(output_dir, f"{safe_name}_signature.raw")
    with open(raw_sig_file, 'wb') as f:
        f.write(raw_signature)
    print(f"[INFO] Saved package raw signature to: {raw_sig_file}")
    
    # Save public key in PEM format (same key as cert)
    public_key = private_key.public_key()
    pubkey_pem = public_key.public_bytes(
        encoding=serialization.Encoding.PEM,
        format=serialization.PublicFormat.SubjectPublicKeyInfo
    )
    pubkey_file = os.path.join(output_dir, f"{safe_name}_pubkey.pem")
    with open(pubkey_file, 'wb') as f:
        f.write(pubkey_pem)
    print(f"[INFO] Saved public key to: {pubkey_file}")
    
    # Create verification script for package signature
    verify_script = os.path.join(output_dir, f"{safe_name}_verify.sh")
    script_content = f'''#!/bin/bash
# OpenSSL verification script for Package Signature
# Generated automatically
#
# Note: The signature was created using Prehashed mode:
#   1. Computing SHA256 hash of update_encrypted.zip (32 bytes)
#   2. Signing the hash directly (no second hash computation)
#
# So the actual signed data is: SHA256(update_encrypted.zip)

echo "=== Verifying Package Signature ==="
echo "The signature directly signs the SHA256 hash of update_encrypted.zip"
echo ""

# Verify prehashed signature using openssl pkeyutl
# -rawin tells openssl the input is raw bytes (not to be hashed)
echo "Verifying prehashed signature..."
openssl pkeyutl -verify -pubin -inkey {safe_name}_pubkey.pem \\
    -sigfile {safe_name}_signature.der \\
    -in {safe_name}_hash.bin \\
    -rawin -digest sha256
if [ $? -eq 0 ]; then
    echo "✓ Package signature verification PASSED"
else
    echo "✗ Package signature verification FAILED"
    echo ""
    echo "If verification fails, try alternative method:"
    echo "openssl dgst -sha256 -verify {safe_name}_pubkey.pem -signature {safe_name}_signature.der {safe_name}_hash.bin"
fi

echo ""
echo "=== File Information ==="
echo "Hash file: {safe_name}_hash.bin ($(wc -c < {safe_name}_hash.bin) bytes)"
echo "DER signature: {safe_name}_signature.der ($(wc -c < {safe_name}_signature.der) bytes)"
echo "Raw signature: {safe_name}_signature.raw ($(wc -c < {safe_name}_signature.raw) bytes)"
echo ""
echo "Encrypted zip hash: $(xxd -p {safe_name}_hash.bin | tr -d '\\n')"
'''
    with open(verify_script, 'w') as f:
        f.write(script_content)
    os.chmod(verify_script, 0o755)
    print(f"[INFO] Saved package verification script to: {verify_script}")


def save_encryption_verify_files(aes_key, iv, plaintext_path, encrypted_data, output_dir):
    """Save encryption verification files and decryption script
    
    Files created:
    - aes_key.bin: AES-256 key (32 bytes)
    - aes_iv.bin: AES-CTR IV (16 bytes)
    - encrypted_data.bin: Encrypted data (without IV prefix)
    - original_hash.bin: SHA256 hash of original plaintext
    - decrypt_verify.sh: Shell script to decrypt and verify
    """
    import os
    import shutil
    
    os.makedirs(output_dir, exist_ok=True)
    
    # Save AES key
    key_file = os.path.join(output_dir, "aes_key.bin")
    with open(key_file, 'wb') as f:
        f.write(aes_key)
    print(f"[INFO] Saved AES key to: {key_file}")
    print(f"[INFO] AES key: {aes_key.hex()}")
    
    # Save IV
    iv_file = os.path.join(output_dir, "aes_iv.bin")
    with open(iv_file, 'wb') as f:
        f.write(iv)
    print(f"[INFO] Saved IV to: {iv_file}")
    print(f"[INFO] IV: {iv.hex()}")
    
    # Save encrypted data
    encrypted_file = os.path.join(output_dir, "encrypted_data.bin")
    with open(encrypted_file, 'wb') as f:
        f.write(encrypted_data)
    print(f"[INFO] Saved encrypted data to: {encrypted_file}")
    print(f"[INFO] Encrypted data size: {len(encrypted_data)} bytes")
    
    # Copy original file for reference
    if plaintext_path and os.path.exists(plaintext_path):
        original_copy = os.path.join(output_dir, "original_update.zip")
        shutil.copy2(plaintext_path, original_copy)
        print(f"[INFO] Copied original file to: {original_copy}")
        
        # Calculate and save original hash
        original_hash = hashlib.sha256(open(plaintext_path, 'rb').read()).digest()
        hash_file = os.path.join(output_dir, "original_hash.bin")
        with open(hash_file, 'wb') as f:
            f.write(original_hash)
        print(f"[INFO] Original file SHA256: {original_hash.hex()}")
    
    # Create decryption verification script
    decrypt_script = os.path.join(output_dir, "decrypt_verify.sh")
    script_content = '''#!/bin/bash
# AES-CTR-256 Decryption Verification Script
# Generated automatically
#
# This script decrypts encrypted_data.bin using AES-256-CTR and verifies
# the result matches the original file.
#
# Algorithm: AES-256-CTR
# Key size: 256 bits (32 bytes)
# IV size: 128 bits (16 bytes)

echo "=== AES-CTR-256 Decryption Verification ==="
echo ""

# Convert key and IV to hex for openssl
KEY_HEX=$(xxd -p aes_key.bin | tr -d '\\n')
IV_HEX=$(xxd -p aes_iv.bin | tr -d '\\n')

echo "AES Key (hex): $KEY_HEX"
echo "IV (hex): $IV_HEX"
echo ""

# Decrypt using openssl
echo "Decrypting encrypted_data.bin..."
openssl enc -aes-256-ctr -d \\
    -K "$KEY_HEX" \\
    -iv "$IV_HEX" \\
    -in encrypted_data.bin \\
    -out decrypted_output.bin

if [ $? -eq 0 ]; then
    echo "✓ Decryption completed successfully"
else
    echo "✗ Decryption FAILED"
    exit 1
fi

echo ""

# Calculate hash of decrypted file
DECRYPTED_HASH=$(sha256sum decrypted_output.bin | awk '{print $1}')
echo "Decrypted file SHA256: $DECRYPTED_HASH"

# Compare with original if available
if [ -f "original_hash.bin" ]; then
    ORIGINAL_HASH=$(xxd -p original_hash.bin | tr -d '\\n')
    echo "Original file SHA256:  $ORIGINAL_HASH"
    echo ""
    
    if [ "$DECRYPTED_HASH" = "$ORIGINAL_HASH" ]; then
        echo "✓ Hash verification PASSED - Decrypted data matches original!"
    else
        echo "✗ Hash verification FAILED - Decrypted data does NOT match original!"
        exit 1
    fi
fi

# Also compare files directly if original exists
if [ -f "original_update.zip" ]; then
    echo ""
    echo "Comparing files directly..."
    if diff -q decrypted_output.bin original_update.zip > /dev/null 2>&1; then
        echo "✓ File comparison PASSED - Files are identical!"
    else
        echo "✗ File comparison FAILED - Files differ!"
        exit 1
    fi
fi

echo ""
echo "=== File Information ==="
echo "AES Key: aes_key.bin ($(wc -c < aes_key.bin) bytes)"
echo "IV: aes_iv.bin ($(wc -c < aes_iv.bin) bytes)"
echo "Encrypted: encrypted_data.bin ($(wc -c < encrypted_data.bin) bytes)"
echo "Decrypted: decrypted_output.bin ($(wc -c < decrypted_output.bin) bytes)"
if [ -f "original_update.zip" ]; then
    echo "Original: original_update.zip ($(wc -c < original_update.zip) bytes)"
fi
'''
    with open(decrypt_script, 'w') as f:
        f.write(script_content)
    os.chmod(decrypt_script, 0o755)
    print(f"[INFO] Saved decryption verification script to: {decrypt_script}")


# update_enc_signed.zip structure:
# |--update.header (4096 bytes, with CRC32 of first 4092 bytes patched in last 4 bytes)
# |--update_encrypted.zip (AES-CTR encrypted update.zip, encrypted with KMS key, must be exactly the same as the file used for signature generation)


def calculate_sha256(file_path):
    sha256_hash = hashlib.sha256()
    with open(file_path, "rb") as f:
        for byte_block in iter(lambda: f.read(4096), b""):
            sha256_hash.update(byte_block)
    return sha256_hash.hexdigest()

def create_encryption_for_dir(output_dir):
    """Encrypt update.zip in output_dir using AES-CTR and write update_encrypted.zip"""
    update_zip = os.path.join(output_dir, "update.zip")
    update_encrypted_zip = get_update_encrypted_zip_path(output_dir)
    
    # Try local key encryption first if enabled
    if USE_LOCAL_KEYS and LOCAL_AES_KEY is not None:
        try:
            print(f"[INFO] Using local AES key for encryption")
            encrypted_data, iv = local_aes_ctr_encrypt(update_zip, update_encrypted_zip)
            print(f"[INFO] Encrypted OTA zip written to: {update_encrypted_zip}")
            
            # Save encryption verification files
            encrypt_verify_dir = os.path.join(output_dir, "encrypt_verify")
            save_encryption_verify_files(LOCAL_AES_KEY, iv, update_zip, encrypted_data, encrypt_verify_dir)
            
            def cached_encrypt_func(_ed=encrypted_data, _iv=iv):
                return (_ed, _iv)
            return cached_encrypt_func
        except Exception as e:
            print(f"[ERROR] Local AES-CTR encryption failed: {e}")
            import traceback
            traceback.print_exc()
    
    # Fall back to KMS encryption
    if KMS_AVAILABLE and encrypt_update_zip is not None:
        try:
            print(f"[INFO] Using KMS for encryption")
            # Run encryption ONCE and cache result.
            # AES-CTR uses a random IV each call, so re-calling would produce a different
            # ciphertext/file, causing a hash mismatch between signing and verification.
            encrypted_data, iv = encrypt_update_zip(update_zip, update_encrypted_zip)
            print(f"[INFO] Encrypted OTA zip written to: {update_encrypted_zip}")
            # Return cached lambda - same (encrypted_data, iv) every call, no re-encryption
            def cached_encrypt_func(_ed=encrypted_data, _iv=iv):
                return (_ed, _iv)
            return cached_encrypt_func
        except Exception as e:
            print(f"[ERROR] KMS AES-CTR encryption failed: {e}")
            import traceback
            traceback.print_exc()
            # Fallback to dummy function
    
    # Fallback: return dummy function that raises clear error
    def dummy_encrypt_update_zip_func(*args, **kwargs):
        raise RuntimeError("Neither local keys nor KMS encryption is available.")
    return dummy_encrypt_update_zip_func


def create_signature_for_dir(output_dir):
    # Check if either local keys or KMS is available
    local_keys_ready = USE_LOCAL_KEYS and LOCAL_AES_KEY is not None and LOCAL_ECDSA_PRIVATE_KEY is not None
    kms_ready = KMS_AVAILABLE and encrypt_update_zip is not None and get_ota_signing is not None
    
    if not local_keys_ready and not kms_ready:
        print("[ERROR] Neither local keys nor KMS modules are available. Encryption and signing cannot proceed.")
        print("[INFO] Skipping OTA container signing and encryption. No update_encrypted.zip will be created.")
        return
    
    update_encrypted_zip = get_update_encrypted_zip_path(output_dir)
    # Calculate hash of update.zip (not update_encrypted.zip!)
    update_zip = os.path.join(output_dir, "update.zip")
    update_zip_hash_hex = calculate_sha256(update_zip)
    update_zip_hash = bytes.fromhex(update_zip_hash_hex)
    print(f"SHA256 hash of update.zip: {update_zip_hash_hex}")
    if len(update_zip_hash) != 32:
        raise ValueError("SHA256 hash of update.zip must be 32 bytes")
    
    # Prepare encryption callback for IV and encrypted data
    # Encrypt the update.zip
    encryption_status = False
    signing_status = False
    encrypt_update_zip_func = None
    
    try:
        # Encryption runs exactly once inside create_encryption_for_dir.
        # The returned function is cached - calling it again returns the same
        # (encrypted_data, iv) without re-encrypting (no new random IV).
        encrypt_update_zip_func = create_encryption_for_dir(output_dir)
        encryption_status = True
        print(f"[INFO] Encryption succeeded for update.zip")
    except Exception as e:
        print(f"[ERROR] Encryption setup failed: {e}")
        encryption_status = False

    if not encryption_status:
        print("[INFO] Skipping signing due to encryption failure.")
        signing_status = False
        print(f"[STATUS] Encryption: {'Success' if encryption_status else 'Failed'}, Signing: {'Success' if signing_status else 'Skipped'}")
        return

    # Calculate the hash of encrypted update.zip
    update_encrypted_zip = get_update_encrypted_zip_path(output_dir)
    encrypt_update_zip_hash_hex = calculate_sha256(update_encrypted_zip)
    encrypt_update_zip_hash = bytes.fromhex(encrypt_update_zip_hash_hex)
    print(f"SHA256 hash of update_encrypted.zip: {encrypt_update_zip_hash_hex}")
    output_header_path = os.path.join(output_dir, "update.header")
    
    # Use local key signing if available and enabled
    if local_keys_ready:
        try:
            print("[INFO] Using local ECDSA key for signing")
            # Get IV from the cached encryption function
            _, iv = encrypt_update_zip_func()
            
            # Sign the hash of encrypted update.zip
            # Use prehashed=True since encrypt_update_zip_hash is already SHA256
            signature = local_ecdsa_sign(encrypt_update_zip_hash, prehashed=True)
            
            # Create OTA header with local signing
            create_local_ota_header(
                output_header_path,
                update_zip_hash,
                encrypt_update_zip_hash,
                iv,
                signature
            )
            signing_status = True
            print(f"[INFO] update.header generated at {output_header_path}")
        except Exception as e:
            print(f"[ERROR] Local signing failed: {e}")
            import traceback
            traceback.print_exc()
            signing_status = False
    else:
        # Fall back to KMS signing
        print("[INFO] Using KMS for signing")
        OTA_SIGN_KEY_STR = "ota_container_sign"
        if not KMS_AVAILABLE:
            key_use_case_id = OTA_SIGN_KEY_STR
        else:
            # Always pass Enum to KMS logic
            try:
                key_use_case_id = SigKey_use_case_id.OTA_SIGN_KEY
            except AttributeError:
                key_use_case_id = SigKey_use_case_id(OTA_SIGN_KEY_STR)

        try:
            get_ota_signing(
                data=encrypt_update_zip_hash,
                key_use_case_id=key_use_case_id,
                mechanism="ECDSA",
                output_path=output_header_path,
                update_zip_hash=update_zip_hash,
                encrypt_update_zip_func=encrypt_update_zip_func
            )
            signing_status = True
            print(f"[INFO] update.header generated at {output_header_path}")
        except Exception as e:
            print(f"[ERROR] KMS signing failed: {e}")
            signing_status = False

    print(f"[STATUS] Encryption: {'Success' if encryption_status else 'Failed'}, Signing: {'Success' if signing_status else 'Failed'}")
def get_update_encrypted_zip_path(output_dir):
    return os.path.join(output_dir, "update_encrypted.zip")


    # # Check if KMS signing is enabled via environment variable
    # use_kms = os.getenv("PART_BUILD_WITH_KMS_KEYS", "n").lower() in ["y", "yes", "1", "true"]
    
    # # KMS signing is mandatory when PART_BUILD_WITH_KMS_KEYS is enabled
    # if use_kms:
    #     if not KMS_AVAILABLE:
    #         raise RuntimeError(
    #             "[ERROR] KMS signing is enabled (PART_BUILD_WITH_KMS_KEYS=y) but KMS modules are not available.\n"
    #             "Please ensure KMS dependencies are installed and accessible."
    #         )
        
    #     print("[INFO] Using KMS for OTA container signing")
    #     try:
    #         # Calculate SHA256 hash of update_encrypted.zip
    #         hash_val = calculate_sha256(update_encrypted_zip)
            
    #         # Use KMS OTA signing - directly write to output directory
    #         output_signature_path = os.path.join(output_dir, "update.ecdsa")
    #         get_ota_signing(
    #             data=hash_val,
    #             key_use_case_id=SigKey_use_case_id.OTA_SIGN_KEY,
    #             mechanism="ECDSA",
    #             output_path=output_signature_path
    #         )
    #         print(f"[INFO] KMS signature generated at {output_signature_path}")
    #     except Exception as e:
    #         print(f"[ERROR] KMS signing failed: {e}")
    #         raise
    # else:
    #     # When KMS is disabled, signing is not allowed
    #     raise RuntimeError(
    #         "[ERROR] OTA container signing requires KMS (PART_BUILD_WITH_KMS_KEYS=y).\n"
    #         "Please enable KMS by setting PART_BUILD_WITH_KMS_KEYS=y environment variable."
    #     )

def create_signed_container(out_dir):
    """
    Create a update_enc_signed.zip file based on the input update.header file and update_encrypted.zip file
    The size of the header file must be strictly equal to 4096 bytes
    The output update_enc_signed.zip file is saved by default in the out_dir directory
    """
    update_header_file = os.path.join(out_dir, "update.header")
    update_encrypted_zip_file = os.path.join(out_dir, "update_encrypted.zip")
    update_enc_signed_file = os.path.join(out_dir, "update_enc_signed.zip")
   
    try:
        if not os.path.isfile(update_header_file):
            print(f"Error: header file not exist - {update_header_file}")
            return False
       
        if not os.path.isfile(update_encrypted_zip_file):
            print(f"Error: zip file not exist - {update_encrypted_zip_file}")
            return False
       
        with open(update_header_file, 'rb') as f:
            header_content = f.read()
       
        if len(header_content) != 4096:
            print(f"Error: header file size({len(header_content)}byte) must equal to 4096 bytes")
            return False
       
        with open(update_encrypted_zip_file, 'rb') as f:
            zip_content = f.read()
       
        # Create container file
        with open(update_enc_signed_file, 'wb') as f:
            f.write(header_content)  # Directly write the original header content (4096 bytes)
            f.write(zip_content)    # Write into zip file
 
        os.remove(update_header_file)
        os.remove(update_encrypted_zip_file)
       
        print(f"Successfully created the container file: {update_enc_signed_file}")
       
        return True
       
    except Exception as e:
        print(f"Error when creating container file: {e}")
        return False
 
def create_bosch_signed_ota_container(out_dir):
    
    create_signature_for_dir(out_dir)
    create_signed_container(out_dir)


# =================== MAIN ===================
if __name__ == "__main__":
    try:
        class CustomHelpFormatter(argparse.HelpFormatter):
            def format_help(self):
                help_text = """
========================================================================
                Bosch Secure OTA container Generation Tool - User Guide
========================================================================

Function Description:
    Generate Bosch OTA secure containers. Supports two modes:
    1. KMS Mode: Use KMS to generate signatures and encrypt the container
    2. Local Key Mode: Use local ECDSA private key for signing and local AES key for encryption

Basic grammar:
    KMS Mode:
    python mk_bosch_secure_ota_container.py -d <base directory path> -w <kms wrapper absolute path>
    
    Local Key Mode:
    python mk_bosch_secure_ota_container.py -d <base directory path> -l --aes-key <aes key file> --ecdsa-key <ecdsa private key file>
    
    Note: <base directory path> must include the plaintext OTA package name with update.zip file

Parameters:
    -d, --directory       Base directory path for OTA secure container (required)
    -w, --wrapper_dir     KMS wrapper directory path (required for KMS mode)
    -l, --local-key       Enable local key mode (use local keys instead of KMS)
    --aes-key             Path to AES-256 key file (32 bytes raw or 64 hex chars, required for local key mode)
    --ecdsa-key           Path to ECDSA SECP256R1 private key file (PEM or DER format, required for local key mode)
    --cert                Path to user certificate file (CVC format, optional for local key mode)
    
=========================== Usage Example ================================
Usage Example:
    1. KMS Mode (using KMS for encryption and signing):
       python mk_bosch_secure_ota_container.py -d /home/user/ota_pack_out/signed -w /home/user/ws/system/security/kms/script

    2. Local Key Mode (using local ECDSA and AES keys, auto-generate cert):
       python mk_bosch_secure_ota_container.py -d /home/user/ota_pack_out/signed -l --aes-key /path/to/aes256.key --ecdsa-key /path/to/ecdsa_p256.pem

    3. Local Key Mode with user certificate:
       python mk_bosch_secure_ota_container.py -d /home/user/ota_pack_out/signed -l --aes-key /path/to/aes256.key --ecdsa-key /path/to/ecdsa_p256.pem --cert /path/to/user_cert.bin

    4. Get Help:
       python mk_bosch_secure_ota_container.py -h
       python mk_bosch_secure_ota_container.py --help

========================== Key File Formats ==============================
AES Key File:
    - Raw binary: 32 bytes (256 bits)
    - Hex encoded: 64 hexadecimal characters
    
ECDSA Private Key File:
    - PEM format: -----BEGIN EC PRIVATE KEY----- ... -----END EC PRIVATE KEY-----
    - DER format: Binary ASN.1 encoded
    - Curve: SECP256R1 (P-256, prime256v1)

User Certificate File (optional):
    - Binary CVC certificate format
    - Hex-encoded CVC certificate
    - If not provided, a self-signed CVC certificate will be generated

Generate sample keys (for testing only):
    # Generate ECDSA P-256 private key
    openssl ecparam -name prime256v1 -genkey -noout -out ecdsa_p256.pem
    
    # Generate random AES-256 key (32 bytes)
    openssl rand -out aes256.key 32
    
    # Or generate hex-encoded AES key
    openssl rand -hex 32 > aes256.hex

=============================== Exit code ================================
Exit code:
0- Successful execution
1- Error occurred during execution

==========================================================================
                           End of User Guide
==========================================================================
"""
                return help_text
        
        # Using a custom help formatting tool
        parser = argparse.ArgumentParser(
            description="Script for generate Bosch OTA secure container",
            formatter_class=CustomHelpFormatter,
            add_help=True  # Use the default -h parameter for processing
        )
        
        parser.add_argument(
            '-d', '--directory',
            type=str,
            required=True,
            help='Basic directory path for OTA secure container generation (required)'
        )

        parser.add_argument(
            '-w', '--wrapper_dir',
            type=str,
            required=False,
            default=None,
            help='KMS wrapper directory path, e.g. /home/user/ws/system/security/kms/script (required for KMS mode)'
        )
        
        parser.add_argument(
            '-l', '--local-key',
            action='store_true',
            dest='local_key',
            help='Enable local key mode (use local ECDSA and AES keys instead of KMS)'
        )
        
        parser.add_argument(
            '--aes-key',
            type=str,
            dest='aes_key',
            default=None,
            help='Path to AES-256 key file (32 bytes raw or 64 hex chars, required for local key mode)'
        )
        
        parser.add_argument(
            '--ecdsa-key',
            type=str,
            dest='ecdsa_key',
            default=None,
            help='Path to ECDSA SECP256R1 private key file (PEM or DER format, required for local key mode)'
        )
        
        parser.add_argument(
            '--cert',
            type=str,
            dest='cert',
            default=None,
            help='Path to user certificate file (CVC format, optional for local key mode. If not provided, a self-signed cert will be generated)'
        )
        
        args = parser.parse_args()

        # Validate arguments based on mode
        if args.local_key:
            # Local key mode
            if not args.aes_key or not args.ecdsa_key:
                print("Error: Local key mode (-l/--local-key) requires both --aes-key and --ecdsa-key")
                sys.exit(1)
            
            if not os.path.exists(args.aes_key):
                print(f"Error: AES key file does not exist - {args.aes_key}")
                sys.exit(1)
            
            if not os.path.exists(args.ecdsa_key):
                print(f"Error: ECDSA key file does not exist - {args.ecdsa_key}")
                sys.exit(1)
            
            if args.cert and not os.path.exists(args.cert):
                print(f"Error: Certificate file does not exist - {args.cert}")
                sys.exit(1)
            
            print("[INFO] Local key mode enabled")
            if not init_local_keys(args.aes_key, args.ecdsa_key, args.cert):
                print("[ERROR] Failed to initialize local keys")
                sys.exit(1)
        else:
            # KMS mode
            if not args.wrapper_dir:
                print("Error: KMS mode requires -w/--wrapper_dir parameter")
                print("Use -l/--local-key for local key mode, or provide -w for KMS mode")
                sys.exit(1)
            
            print("[INFO] KMS mode enabled")
            init_kms_modules(args.wrapper_dir)
        
        ota_bosch_plaintext_package = os.path.abspath(args.directory)

        # Check if the ota_bosch_plaintext_package exists
        if not os.path.exists(ota_bosch_plaintext_package):
            print(f"Error: Directory does not exist - {ota_bosch_plaintext_package}")
            print("Please check if the specified directory path is correct")
            sys.exit(1)

        
        print("==============  Start generating Bosch OTA Secured Container ==============")
        create_bosch_signed_ota_container(ota_bosch_plaintext_package)
        print("Done Bosch OTA secure container generation!")

    except SystemExit:
        #Argparse calls SystemExit when displaying help or parsing errors
        #We just need to let it exit normally 
        raise
    except KeyboardInterrupt:
        print("\n\nOperation interrupted by user")
        sys.exit(1)
    except Exception as e:
        print(f"\nError: {e}", file=sys.stderr)
        print("\nPlease check:")
        print("1. Is the specified directory path correct")
        print("2. Does the directory contain the required files")
        print("3. Does the sufficient permissions available to access the directory")
        print("\nGet more help information using python3 mk_bosch_secure_ota_container -h")
        sys.exit(1)
