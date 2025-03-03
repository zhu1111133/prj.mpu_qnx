import kms_lib.kms.signing_proxy as proxy
import kms_lib.logging.logging_util as log
from kms_lib.crypto.hash.sha_hash import ShaHashFactory
from kms_lib.signers.kms_signer \
    import KmsSigner
from kms_tooling_suite.crypto.signature.KMSRsaSignatureProvider import (
    KMSRsaSignatureProvider,
)
from getpass import getpass

def _write_signature_to_file(sig, filepath):
    '''
    Writes the signature to file.
    '''
    # Write signature to file
    with open(filepath, "wb") as file:
        file.write(sig)

def do_rsa_pss_hsm(buf,sha_str):
# Initilize KMS
    kms = proxy.SigningProxy()
    # Set Smartcard PIN
    kms.set_pin(getpass(prompt='Enter your ESCRYPT smartcard PIN: '))
    # Create signer instance
    signer = KmsSigner(3928511, hash_algo=sha_str.upper(), padding="PKCS_V1_5")
    # Sign digest
    signature = signer.sign_data(data=buf)
    _write_signature_to_file(signature, "tmp_kms.sig")
    return signature