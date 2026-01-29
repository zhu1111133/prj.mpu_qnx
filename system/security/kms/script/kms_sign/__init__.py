"""KMS signing module for AVB (Android Verified Boot).

This module provides the sign_with_kms() function that integrates with
the ESCRYPT SW Signing Client for RSA signing of AVB hashes.
"""

import sys
import os

# Add parent directory to path to import kms modules
script_dir = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, script_dir)

from kms_sign_mcu import (
    get_signature_by_swsigningclient,
    get_key_values,
    print_info,
    SigKey_use_case_id
)


def sign_with_kms(data_to_sign, pincode, key_id):
    """Sign data using KMS SW Signing Client.
    
    This function is called by avbtool.py when signing AVB images with KMS.
    It uses the ESCRYPT SW Signing Client library for RSA signing.
    
    Args:
        data_to_sign: The padded data (hash + padding) to sign as bytes
                      For AVB, this is the PKCS#1 v1.5 padded hash
        pincode: Smartcard PIN code as string
        key_id: KMS key ID as string or int
        
    Returns:
        RSA signature as bytes
        
    Raises:
        RuntimeError: If KMS signing fails
    """
    print(f"[INFO] KMS AVB signing: data_len={len(data_to_sign)}, key_id={key_id}", file=sys.stderr)
    
    try:
        # Convert key_id to int if it's a string
        if isinstance(key_id, str):
            key_id = int(key_id)
        
        # Determine hash algorithm and padding from data length
        # AVB uses SHA-256 or SHA-512 with PKCS#1 v1.5 padding
        if len(data_to_sign) == 256:  # RSA-2048 signature size
            hash_algo = "SHA2_256"
            padding_algo = "PKCS_V1_5"
        elif len(data_to_sign) == 512:  # RSA-4096 signature size
            hash_algo = "SHA2_256"
            padding_algo = "PKCS_V1_5"
        else:
            # Default to SHA-256 with PKCS#1 v1.5
            hash_algo = "SHA2_256"
            padding_algo = "PKCS_V1_5"
        
        print(f"[INFO] Using SW Signing Client: hash={hash_algo}, padding={padding_algo}", file=sys.stderr)
        
        # Sign using SW Signing Client library
        # For AVB/vbmeta signing, use secure boot key use case
        signature = get_signature_by_swsigningclient(
            data=data_to_sign,
            key_use_case_id=SigKey_use_case_id.SECURE_BOOT_SIGN_KEY,
            hash_algo=hash_algo,
            padding_algo=padding_algo
        )
        
        print(f"[INFO] KMS signature received (sig_len={len(signature)})", file=sys.stderr)
        
        return signature
        
    except Exception as e:
        print(f"[ERROR] KMS signing failed: {e}", file=sys.stderr)
        import traceback
        traceback.print_exc(file=sys.stderr)
        raise RuntimeError(f"KMS signing failed: {e}")

