import kms_lib.kms.signing_proxy as proxy
import kms_lib.logging.logging_util as log
from kms_lib.crypto.hash.sha_hash import ShaHashFactory
from kms_lib.signers.kms_signer import KmsSigner


def do_rsa_pss_hsm(buf, sha_str, pincode, key_id):
    # Initilize KMS
    kms = proxy.SigningProxy()
    # Set Smartcard PIN
    kms.set_pin(pincode)
    # Create signer instance
    signer = KmsSigner(int(key_id), hash_algo=sha_str.upper(), padding="PKCS_V1_5")
    # Sign digest
    signature = signer.sign_data(data=buf)
    return signature


def sign_with_kms(data_to_sign, pincode, key_id):
    return do_rsa_pss_hsm(data_to_sign, "SHA256", pincode, key_id)
