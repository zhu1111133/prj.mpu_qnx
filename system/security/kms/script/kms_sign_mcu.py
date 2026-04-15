import sys
import os
import configparser
import logging
import subprocess
import ctypes
import copy
import binascii
from enum import Enum
from utility.progress_spinner import with_spinner, ProgressSpinner
from env_bootstrap import set_kms_config_for_customer
from kms_logging import setup_logging

# Auto-detect customer from environment variables (set by build scripts).
# If KMS_KEY_CFG_PATH is already exported by the caller (e.g. pack_avb_img_kms.sh),
# preserve it and skip auto-detection to avoid overwriting the correct customer config.
if not os.getenv("KMS_KEY_CFG_PATH"):
    oem_name = os.getenv("OEM") or os.getenv("RB_CUSTOMER_NAME") or os.getenv("P") or "ppj_fvg4"
    logging.info("Auto-detecting KMS config for OEM='%s'", oem_name)
    logging.info("Current KMS_KEY_CFG_PATH = %s (unset, will auto-select)", os.getenv('KMS_KEY_CFG_PATH'))
    try:
        set_kms_config_for_customer(oem_name)
        logging.info("After set_kms_config_for_customer: KMS_KEY_CFG_PATH = %s", os.getenv('KMS_KEY_CFG_PATH'))
    except Exception as e:
        logging.warning("Could not auto-set KMS config for '%s': %s", oem_name, e)
        logging.info("KMS_KEY_CFG_PATH not set - signing will rely on environment")
else:
    logging.info("KMS_KEY_CFG_PATH already set: %s (preserving, skipping auto-detect)", os.getenv('KMS_KEY_CFG_PATH'))

setup_logging()

# KMS / ECUPKI specific imports
import kms_lib.kms.signing_proxy as proxy
import kms_lib.logging.logging_util as log
from kms_lib.signers.kms_ecdsa_signer import KmsEcdsaSigner
# from ecupki_proxy import EcupkiProxy
from ecupki_proxy import EcupkiProxy

def print_info(message: str):
    print(f"[INFO] {message}")

#from kms_lib.crypto.hash.sha_hash import ShaHashFactory
#from lib_ecupki_client import EcupkiClient
#from kms_lib.kms.kms_exceptions import escrypt_ecupki_client_getLastErrorMsg

class SigKey_use_case_id(str, Enum):
    """Supported SigKey  Id."""

    PATITION_OTA_SIGN_KEY =  "ota_container_sign"
    SECURE_BOOT_SIGN_KEY = "sec_boot_sign"
    QNX_TRUSTED_DISK_KEY = "qnx_trusted_disk"

def validate_use_case(key_use_case_id: SigKey_use_case_id):
    if not isinstance(key_use_case_id, SigKey_use_case_id):
        logging.error("Invalid key_use_case_id type: %s", type(key_use_case_id))
        raise TypeError("key_use_case_id must be SigKey_use_case_id")

    if key_use_case_id.value not in ("ota_container_sign", "sec_boot_sign", "qnx_trusted_disk"):
        logging.error("Unsupported key use case: %s", key_use_case_id)
        raise ValueError(f"Unsupported key use case: {key_use_case_id}")
	
def init_smartcard_and_kmskeys(key_use_case_id: SigKey_use_case_id):
    """
    Resolve KMS key ID and smartcard PIN from config
    """
    print("\n" + "="*80)
    print("[DEBUG:kms_sign_mcu.py] init_smartcard_and_kmskeys() called")
    print("="*80)
    print(f"[DEBUG:kms_sign_mcu.py] key_use_case_id = {key_use_case_id}")
    print(f"[DEBUG:kms_sign_mcu.py] key_use_case_id.value = {key_use_case_id.value}")
    print(f"[DEBUG:kms_sign_mcu.py] KMS_KEY_CFG_PATH = {os.getenv('KMS_KEY_CFG_PATH')}")
    print(f"[DEBUG:kms_sign_mcu.py] OEM = {os.getenv('OEM')}")
    
    validate_use_case(key_use_case_id)

    try:
        # Determine config section based on use case
        if key_use_case_id == SigKey_use_case_id.SECURE_BOOT_SIGN_KEY:
            print(f"[DEBUG:kms_sign_mcu.py] Using SECURE_BOOT_SIGN_KEY - reading 'boot_sign_keyinfo' section")
            sig_keyinfo = get_key_values("boot_sign_keyinfo")
        elif key_use_case_id == SigKey_use_case_id.PATITION_OTA_SIGN_KEY:
            print(f"[DEBUG:kms_sign_mcu.py] Using OTA_SIGN_KEY - reading 'ota_sign_keyinfo' section")
            sig_keyinfo = get_key_values("ota_sign_keyinfo")
        elif key_use_case_id == SigKey_use_case_id.QNX_TRUSTED_DISK_KEY:
            print(f"[DEBUG:kms_sign_mcu.py] Using QNX_TRUSTED_DISK_KEY - reading 'qnx_trusted_disk_keyinfo' section")
            sig_keyinfo = get_key_values("qnx_trusted_disk_keyinfo")
        else:
            raise ValueError(f"Unsupported key use case: {key_use_case_id}")
        
        print(f"[DEBUG:kms_sign_mcu.py] sig_keyinfo dict contents: {sig_keyinfo}")
        print(f"[DEBUG:kms_sign_mcu.py] Looking for key: '{key_use_case_id.value}' in sig_keyinfo")
        
        if key_use_case_id.value not in sig_keyinfo:
            print(f"[ERROR:kms_sign_mcu.py] Key '{key_use_case_id.value}' NOT FOUND in sig_keyinfo!")
            print(f"[ERROR:kms_sign_mcu.py] Available keys: {list(sig_keyinfo.keys())}")
            raise KeyError(f"Key '{key_use_case_id.value}' not found in config section")
        
        key_id = int(sig_keyinfo[key_use_case_id.value])
        print(f"[DEBUG:kms_sign_mcu.py] Successfully parsed key_id = {key_id}")

        smcard_cfg = get_key_values("smartcard_info")
        print(f"[DEBUG:kms_sign_mcu.py] smartcard_info dict contents: {smcard_cfg}")
        smart_card_pin = smcard_cfg["smartcard_pw"]
        print(f"[DEBUG:kms_sign_mcu.py] smart_card_pin = {'*' * len(smart_card_pin)} (length: {len(smart_card_pin)})")

        logging.info("Resolved KMS key_id=%s use_case=%s",key_id,key_use_case_id,)
        print("[DEBUG:kms_sign_mcu.py] init_smartcard_and_kmskeys() completed successfully")
        print("="*80 + "\n")

        return key_id, smart_card_pin

    except (KeyError, FileNotFoundError) as e:
        logging.error("Failed to resolve KMS key or PIN", exc_info=True)
        raise RuntimeError("KMS key/PIN configuration error") from e

def init_ecupki_client(smart_card_pin: str):
    """
    Initialize ECUPKI proxy, set PIN, return kms_api handle
    """
    proxy = EcupkiProxy()
    proxy.set_pin(smart_card_pin)
    return proxy._kms_api

def get_key_values(section):
    logging.debug("get_key_values() called for section: '%s'", section)
    
    file_path = os.getenv("KMS_KEY_CFG_PATH")
    logging.debug("KMS_KEY_CFG_PATH env var = %s", file_path)
    if not file_path:
        logging.error("KMS_KEY_CFG_PATH environment variable is NOT SET!")
        raise EnvironmentError("KMS_KEY_CFG_PATH not set")
    logging.debug("Checking if file exists: %s", file_path)
    if not os.path.exists(file_path):
        logging.error("Config file does NOT exist at: %s", file_path)
        raise FileNotFoundError(f"KMS key config not found: {file_path}")
    logging.debug("Config file found, reading...")
    config = configparser.ConfigParser()
    config.read(file_path)
    print_info(f"Using KMS key config : {os.getenv('KMS_KEY_CFG_PATH')}")
    logging.debug("Available sections in config file: %s", config.sections())
    if section not in config:
        logging.error("Section '%s' NOT FOUND in config file!", section)
        logging.error("Available sections: %s", config.sections())
        raise KeyError(f"Section '{section}' not found in {file_path}")
    section_dict = dict(config[section])
    logging.debug("Section '%s' contents: %s", section, section_dict)
    return section_dict

def parse_ecdsa_signature(asn1_signature):
    if not isinstance(asn1_signature, bytes):
        raise ValueError("Input must be a bytes object.")

    if asn1_signature[0] != 0x30:
        raise ValueError("Expected SEQUENCE at the start of the signature.")

    seq_length = asn1_signature[1]
    if seq_length & 0x80:
        length_of_length = seq_length & 0x7F
        seq_length = int.from_bytes(asn1_signature[2:2 + length_of_length], byteorder='big')
        start_index = 2 + length_of_length
    else:
        start_index = 2

    r_type = asn1_signature[start_index]
    r_length = asn1_signature[start_index + 1]
    r_value = asn1_signature[start_index + 2:start_index + 2 + r_length]

    s_start_index = start_index + 2 + r_length
    s_type = asn1_signature[s_start_index]
    s_length = asn1_signature[s_start_index + 1]
    s_value = asn1_signature[s_start_index + 2:s_start_index + 2 + s_length]

    r = int.from_bytes(r_value, byteorder='big')
    s = int.from_bytes(s_value, byteorder='big')

    r_bytes = r.to_bytes((r.bit_length() + 7) // 8, byteorder='big')
    s_bytes = s.to_bytes((s.bit_length() + 7) // 8, byteorder='big')

    curve_size = max(len(r_bytes), len(s_bytes))
    if curve_size <= 32:  # ECDSA P-256
        r_bytes = r_bytes.rjust(32, b'\x00')
        s_bytes = s_bytes.rjust(32, b'\x00')
    elif curve_size <= 48:  # ECDSA P-384
        r_bytes = r_bytes.rjust(48, b'\x00')
        s_bytes = s_bytes.rjust(48, b'\x00')
    elif curve_size <= 66:  # ECDSA P-521
        r_bytes = r_bytes.rjust(66, b'\x00')
        s_bytes = s_bytes.rjust(66, b'\x00')

    combined = r_bytes + s_bytes
    return combined

def get_signature_by_ecupkiclient(
    data: bytes,
    key_use_case_id: SigKey_use_case_id,
    mechanism: str = "ECDSA",
) -> bytes:
    key_id, smart_card_pin = init_smartcard_and_kmskeys(key_use_case_id)
    kms_api = init_ecupki_client(smart_card_pin)

    # Output pointers
    signature_ptr = ctypes.POINTER(ctypes.c_uint8)()
    signature_len = ctypes.c_uint64()

    kms_api.escrypt_ecupki_client_generateSignature.restype = ctypes.c_int32
    kms_api.escrypt_ecupki_client_generateSignature.argtypes = [
        ctypes.c_int64,                                # key id
        ctypes.c_char_p,                               # mechanism
        ctypes.POINTER(ctypes.c_uint8),                # data buffer
        ctypes.c_uint64,                               # data length
        ctypes.POINTER(ctypes.POINTER(ctypes.c_uint8)),# signature out
        ctypes.POINTER(ctypes.c_uint64),               # signature length
    ]

    data_buf = (ctypes.c_uint8 * len(data))(*data)
    logging.debug("Calling ECUPKI generateSignature(key_id=%s, data_len=%d)",key_id,len(data),)

    print_info("Signature generation started")
    logging.info("Signature generation started")
    
    with with_spinner(f"Generating signature with key {key_id}"):
        ret = kms_api.escrypt_ecupki_client_generateSignature(
            ctypes.c_int64(int(key_id)),
            ctypes.c_char_p(mechanism.encode()),
            data_buf,
            ctypes.c_uint64(len(data)),
            ctypes.byref(signature_ptr),
            ctypes.byref(signature_len),
        )

    if 0 == ret:
        print_info(f"Signature generated successfully (length={signature_len.value} bytes)")
        logging.info("Signature generated successfully (len=%d bytes, key_id=%s)",signature_len.value,key_id,)
        signaturebyte_array = bytearray(signature_ptr[i] for i in range(signature_len.value))    # Convert the returned buffer to a Python bytearray
        signaturebyte_array_copy = copy.deepcopy(signaturebyte_array)
        #print(binascii.hexlify(signaturebyte_array))                                                # converting bytearray to hex format
    else:
        kms_api.escrypt_ecupki_client_getLastErrorMsg.restype = ctypes.c_char_p
        lasterrormsg_p = kms_api.escrypt_ecupki_client_getLastErrorMsg()
        print_info("[ERROR] signature generation failed:", lasterrormsg_p.decode("utf-8"))
        logging.error("Signature generation failed (key_id=%s): %s",key_id,lasterrormsg_p.decode("utf-8"),)
        raise RuntimeError(lasterrormsg_p.decode())
        sys.exit(1)

    # ---- Copy signature ----
    signature = bytes(signature_ptr[: signature_len.value])

    # ---- Free ECUPKI memory ----
    kms_api.escrypt_ecupki_client_free(signature_ptr)

    return signature


def do_ecdsa_sign_kms(buf: bytes, sha_str: str, key_use_case_id: SigKey_use_case_id,) -> bytes:
    key_id, smart_card_pin = init_smartcard_and_kmskeys(key_use_case_id)

    kms = proxy.SigningProxy()
    kms.set_pin(smart_card_pin)
    signer = KmsEcdsaSigner(key_id=int(key_id), hash_algo=sha_str.upper(),)

    # Sign digest
    signature_asn1 = signer.sign_data(data=buf)
    signature_raw = parse_ecdsa_signature(signature_asn1)

    return signature_raw


def get_pubkey_by_KeyId(key_use_case_id: SigKey_use_case_id, output_file_path: str):
    key_id, smart_card_pin = init_smartcard_and_kmskeys(key_use_case_id)
    
    # Initilize KMS
    kms = proxy.SigningProxy()
    # Set Smartcard PIN
    kms.set_pin(smart_card_pin)
    sha_str="sha256"
    signer = KmsEcdsaSigner(key_id=int(key_id), hash_algo=sha_str.upper())
    # get pem encoded cert
    cert_pem_encoded = signer.get_public_cert()
    logging.info("cert gotten:")
    dest_folder_pub_key = os.path.dirname(output_file_path)
    crt_file_path = os.path.join(dest_folder_pub_key, 'EC_P256_for_host_secureboot_verity_cert_kms.crt')

    # Write the cert to the specified path
    with open(crt_file_path, 'wb') as pem_file:
        pem_file.write(cert_pem_encoded)

    with open(crt_file_path, 'rb') as pem_file:
        content = pem_file.read()
        print(content.decode('utf-8'))

    # Command to extract public key
    command = ["openssl", "x509", "-in", crt_file_path, "-pubkey", "-noout"]

    # Write the output to the specified file path
    with open(output_file_path, "w") as outfile:
        subprocess.run(command, stdout=outfile, check=True)

def get_cvccertificate_by_ecupkiclient(key_use_case_id: SigKey_use_case_id,) -> bytes:
    key_id, smart_card_pin = init_smartcard_and_kmskeys(key_use_case_id)
    kms_api = init_ecupki_client(smart_card_pin)

    class ECUPKI_DER_CERT_T(ctypes.Structure):
        _fields_ = [
            ("ptr", ctypes.POINTER(ctypes.c_uint8)),
            ("size", ctypes.c_size_t),
        ]

    cert = ECUPKI_DER_CERT_T(None, 0)

    kms_api.escrypt_ecupki_client_retrieveCertificate.restype = ctypes.c_int32
    kms_api.escrypt_ecupki_client_retrieveCertificate.argtypes = [
        ctypes.c_int64,
        ctypes.POINTER(ECUPKI_DER_CERT_T),
    ]

    print_info("Certificate retrieval started")
    logging.info("Certificate retrieval started")
    with with_spinner(f"Retrieving certificate for key {key_id}"):
        retrieveCertificateret = kms_api.escrypt_ecupki_client_retrieveCertificate(ctypes.c_int64(key_id),ctypes.byref(cert),)

    if cert.size == 0:
        logging.warning("Certificate retrieved but size is 0 bytes (key_id=%s)", key_id)

    if 0 == retrieveCertificateret  or cert.ptr or cert.size > 0:
        print_info(f"Certificate retrieved successfully (length={cert.size} bytes)")
        logging.info("Certificate retrieved successfully (len=%d bytes, key_id=%s)",cert.size,key_id,)
        cvccert_array = bytearray(cert.ptr[:cert.size])          # converting from custom struct to bytearray
        cvccert_array_copy = copy.deepcopy(cvccert_array)                           # deep copy to another varaible to free the pointer.
        print(binascii.hexlify(cvccert_array_copy))
    else:
        kms_api.escrypt_ecupki_client_getLastErrorMsg.restype = ctypes.c_char_p
        lasterrormsg_p = kms_api.escrypt_ecupki_client_getLastErrorMsg()
        #error_msg = lasterrormsg_p.decode("utf-8")
        print_info("ERROR: Certificate retrieval failed")
        logging.error("Certificate retrieval failed: %s", lasterrormsg_p.decode("utf-8"))
        raise RuntimeError(lasterrormsg_p.decode())
	    #raise RuntimeError("Certificate retrieval failed")
        sys.exit(1)

    print(f"[OUTPUT] Length of certificate received ({cert.size} bytes)")
    # Free Memory Allocated by This Client Library
    kms_api.escrypt_ecupki_client_free(cert.ptr)

    return binascii.hexlify(cvccert_array_copy)


def init_swsigning_client(smart_card_pin: str):
    """
    Initialize ESCRYPT SW Signing Client library, set PIN, return library handle
    
    The library is part of the ESCRYPT Client Library SDK:
    - Library: /usr/lib/client_library_sdk/libsigningclient.so
    - Configuration: tools-bosch-shared/docker/client_library_sdk/signingclient.conf
    - Registered in ldconfig, can be loaded directly by name
    """
    try:
        sw_signing_lib = ctypes.CDLL("libsigningclient.so")
        logging.info("Successfully loaded SW Signing Client library")
    except OSError as ex:
        raise RuntimeError(
            f"Failed to load ESCRYPT SW Signing Client library: {ex}\n"
            "Expected: libsigningclient.so in system library path\n"
            "Location: /usr/lib/client_library_sdk/libsigningclient.so\n"
            "Please ensure Client Library SDK is installed (see ClientLibrarySDK_UserGuide.pdf section 5)"
        )
    
    # Initialize the library
    ret = sw_signing_lib.escrypt_sw_signing_client_init()
    if ret != 0:
        sw_signing_lib.escrypt_sw_signing_client_getLastErrorMsg.restype = ctypes.c_char_p
        error_msg = sw_signing_lib.escrypt_sw_signing_client_getLastErrorMsg()
        raise RuntimeError(f"SW Signing Client init failed: {error_msg.decode()}")
    
    # Set smartcard PIN
    ret = sw_signing_lib.escrypt_sw_signing_client_setTokenPasswd(
        ctypes.c_char_p(smart_card_pin.encode('utf-8'))
    )
    if ret != 0:
        sw_signing_lib.escrypt_sw_signing_client_getLastErrorMsg.restype = ctypes.c_char_p
        error_msg = sw_signing_lib.escrypt_sw_signing_client_getLastErrorMsg()
        raise RuntimeError(f"Failed to set token password: {error_msg.decode()}")
    
    logging.info("SW Signing Client initialized successfully")
    return sw_signing_lib


def get_signature_by_swsigningclient(
    data: bytes,
    key_use_case_id: SigKey_use_case_id,
    hash_algo: str = "SHA2_256",
    padding_algo: str = "PKCS_V1_5"
) -> bytes:
    """
    Sign hash data using ESCRYPT SW Signing Client library.
    
    Args:
        data: Hash data to sign (already hashed, e.g., SHA-256 digest)
        key_use_case_id: Key use case identifier (e.g., SECURE_BOOT_SIGN_KEY)
        hash_algo: Hash algorithm name (e.g., "SHA2_256", "SHA2_512")
                   See SW_SIGNING_HASH_* constants in escrypt_sw_signing_client_def.h
        padding_algo: Padding algorithm ("PKCS_V1_5", "PSS", or "ECDSA")
    
    Returns:
        Signature as bytes
    
    Raises:
        RuntimeError: If signing fails
    """
    # Resolve key ID and PIN from config
    key_id, smart_card_pin = init_smartcard_and_kmskeys(key_use_case_id)

    # Select algorithm for secure boot and OTA use cases
    if key_use_case_id == SigKey_use_case_id.SECURE_BOOT_SIGN_KEY:
        sign_algo = "RSA_4096"
        hash_algo = "SHA2_256"
        padding_algo = "PKCS_V1_5"
    elif key_use_case_id == SigKey_use_case_id.PATITION_OTA_SIGN_KEY:
        sign_algo = "ECDSA"
        hash_algo = "SHA2_256"
        padding_algo = "ECDSA"
    elif key_use_case_id == SigKey_use_case_id.QNX_TRUSTED_DISK_KEY:
        sign_algo = "ECDSA"
        hash_algo = "SHA2_256"
        padding_algo = "ECDSA"
    else:
        # Default to ECDSA for any other use case
        sign_algo = "ECDSA"
        hash_algo = "SHA2_256"
        padding_algo = "ECDSA"

    # Initialize SW Signing Client
    sw_signing_lib = init_swsigning_client(smart_card_pin)

    # Output pointers for signature
    # SDK: uint8_t** signature, size_t* signatureLen
    signature_ptr = ctypes.POINTER(ctypes.c_uint8)()
    signature_len = ctypes.c_size_t()  # SDK uses size_t*, not uint64_t*

    # Set up function signature matching SDK exactly:
    # int32_t escrypt_sw_signing_client_signHashBinary(
    #     const uint8_t* binaryHash, size_t binaryHashLen, int64_t keyId,
    #     const char* paddingScheme, const char* hashAlgorithm,
    #     uint8_t** signature, size_t* signatureLen)
    sw_signing_lib.escrypt_sw_signing_client_signHashBinary.restype = ctypes.c_int32
    sw_signing_lib.escrypt_sw_signing_client_signHashBinary.argtypes = [
        ctypes.POINTER(ctypes.c_uint8),                 # binaryHash       (const uint8_t*)
        ctypes.c_size_t,                                # binaryHashLen    (size_t)
        ctypes.c_int64,                                 # keyId            (int64_t)
        ctypes.c_char_p,                                # paddingScheme    (const char*)
        ctypes.c_char_p,                                # hashAlgorithm    (const char*)
        ctypes.POINTER(ctypes.POINTER(ctypes.c_uint8)), # signature        (uint8_t**)
        ctypes.POINTER(ctypes.c_size_t),                # signatureLen     (size_t*)
    ]

    # Convert data to C buffer
    data_buf = (ctypes.c_uint8 * len(data))(*data)

    # Print selected algorithm for debug
    print_info(f"SW Signing Client: Signing hash with key_id={key_id}, algo={sign_algo}/{hash_algo}/{padding_algo}")
    logging.info(
        "Calling SW Signing Client signHashBinary(key_id=%s, sign_algo=%s, hash_algo=%s, padding=%s, data_len=%d)",
        key_id, sign_algo, hash_algo, padding_algo, len(data)
    )

    # Call signing function matching SDK argument order exactly:
    # (binaryHash, binaryHashLen, keyId, paddingScheme, hashAlgorithm, signature, signatureLen)
    with with_spinner(f"Signing with SW Signing Client (key {key_id})"):
        ret = sw_signing_lib.escrypt_sw_signing_client_signHashBinary(
            data_buf,
            ctypes.c_size_t(len(data)),   # SDK: size_t binaryHashLen
            ctypes.c_int64(key_id),
            ctypes.c_char_p(padding_algo.encode('utf-8')),
            ctypes.c_char_p(hash_algo.encode('utf-8')),
            ctypes.byref(signature_ptr),
            ctypes.byref(signature_len),  # SDK: size_t* signatureLen
        )
    print_info(f"[DEBUG] SW Signing Client signHashBinary returned: {ret}")
    print(f"escrypt_sw_signing_client_signHashBinary() return value: {ret}")
    print_info(f"[DEBUG] signature_ptr: {signature_ptr}")
    print_info(f"[DEBUG] signature_len: {signature_len.value}")
    if ret != 0:
        # Get error message and error code
        sw_signing_lib.escrypt_sw_signing_client_getLastErrorMsg.restype = ctypes.c_char_p
        sw_signing_lib.escrypt_sw_signing_client_getLastErrorCode.restype = ctypes.c_int32
        error_msg = sw_signing_lib.escrypt_sw_signing_client_getLastErrorMsg()
        error_code = sw_signing_lib.escrypt_sw_signing_client_getLastErrorCode()
        print_info(f"[ERROR] SW Signing Client signing failed: {error_msg.decode('utf-8')} (code {error_code})")
        logging.error("SW Signing Client signing failed (key_id=%s): %s (code %d)", key_id, error_msg.decode('utf-8'), error_code)
        # Cleanup
        sw_signing_lib.escrypt_sw_signing_client_cleanup()
        raise RuntimeError(f"Signing failed: {error_msg.decode('utf-8')} (code {error_code})")
    # Success - copy signature data
    print_info(f"Signature generated successfully (length={signature_len.value} bytes)")
    logging.info("Signature generated successfully (len=%d bytes, key_id=%s)", signature_len.value, key_id)

    # Sanity-check: RSA-4096 signature must be exactly 512 bytes.
    # If the library returned a different length the image would be silently corrupted.
    if key_use_case_id == SigKey_use_case_id.SECURE_BOOT_SIGN_KEY:
        expected_sig_len = 512  # RSA-4096 = 4096/8 bytes
        if signature_len.value != expected_sig_len:
            sw_signing_lib.escrypt_sw_signing_client_cleanup()
            raise RuntimeError(
                f"RSA-4096 signature must be exactly {expected_sig_len} bytes, "
                f"but KMS returned {signature_len.value} bytes. "
                "This would silently corrupt the image. Aborting."
            )

    signature = bytes(signature_ptr[:signature_len.value])
    print_info(f"[DEBUG] signature first 16 bytes (hex): {binascii.hexlify(signature[:16])}")
    print_info(f"[DEBUG] signature last  16 bytes (hex): {binascii.hexlify(signature[-16:])}")
    print_info(f"[DEBUG] signature full  (hex): {binascii.hexlify(signature)}")
    # Free memory allocated by SW Signing Client
    # SDK: void escrypt_sw_signing_client_free(void* ptr)
    sw_signing_lib.escrypt_sw_signing_client_free.argtypes = [ctypes.c_void_p]
    sw_signing_lib.escrypt_sw_signing_client_free.restype = None
    sw_signing_lib.escrypt_sw_signing_client_free(ctypes.cast(signature_ptr, ctypes.c_void_p))
    # Cleanup library
    sw_signing_lib.escrypt_sw_signing_client_cleanup()
    return signature
