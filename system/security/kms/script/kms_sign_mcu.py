import sys
import os
import kms_lib.kms.signing_proxy as proxy
import kms_lib.logging.logging_util as log
from kms_lib.crypto.hash.sha_hash import ShaHashFactory
from kms_lib.signers.kms_ecdsa_signer \
    import KmsEcdsaSigner
from getpass import getpass
from enum import Enum
import configparser
import logging
import subprocess

current_file_path = os.path.abspath(__file__)
for _ in range(6):
    current_file_path = os.path.dirname(current_file_path)
prj_root_dir=current_file_path
print(f"kms_sign_tool prj_root_dir: {prj_root_dir}")

class SigKey_use_case_id(str, Enum):
    """Supported SigKey  Id."""

    PATITION_IA_SIGN_KEY = "ia_sign"
    PATITION_OTA_SIGN_KEY =  "ota_sign"
def get_key_values(section):
    # RB_CUSTOMER_NAME_L = os.getenv('HR_BASE_BOARD_TYPE')
    # RB_CUSTOMER_NAME = os.getenv('RB_CUSTOMER_NAME')
    # print(f"RB_CUSTOMER_NAME_L: {RB_CUSTOMER_NAME_L}")
    # print(f"RB_CUSTOMER_NAME: {RB_CUSTOMER_NAME}")
    # if RB_CUSTOMER_NAME_L is not None:
    #     if RB_CUSTOMER_NAME_L == 'midtrim':
    #         if RB_CUSTOMER_NAME is not None:
    #             RB_CUSTOMER_NAME_L = RB_CUSTOMER_NAME
    #         else:
    #             RB_CUSTOMER_NAME_L = 'jetour'
    #     print(f"RB_CUSTOMER_NAME: {RB_CUSTOMER_NAME_L}")
    #     if RB_CUSTOMER_NAME_L.endswith('_qnx'):
    #         rb_customer_folder = RB_CUSTOMER_NAME_L[:-4]
    #     else:
    #         rb_customer_folder = RB_CUSTOMER_NAME_L
    # else:
    #     print("No customer specified when copying ser flash pub key")
    #     sys.exit(1)
    file_path = os.path.join(prj_root_dir, "ws", "system", "security", "kms","platform", "kms_dummykey.cfg")
    if not os.path.exists(file_path):
        raise FileNotFoundError(f"The file '{file_path}' does not exist.")
    config = configparser.ConfigParser()

    config.read(file_path)

    if section in config:
        return dict(config[section])
    else:
        raise KeyError(f"Section '{section}' not found in the configuration file.")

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

def do_ecdsa_sign_kms(buf,sha_str, key_use_case_id: SigKey_use_case_id):
    # Create signer instance
    smart_card_pin = ""
    if key_use_case_id in ("ia_sign", "ota_sign"):
        try:
            sig_keyinfo = get_key_values("sign_keyinfo")
            key_id = sig_keyinfo[key_use_case_id]

            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]

            print(f"sign kms_id and usecase: {key_id}, {key_use_case_id}")
            #print("smc_pin:", smart_card_pin)
        except (KeyError, FileNotFoundError) as e:
            print(e)
            sys.exit("sig key in key cfg error")
    else:
        print("key use case id out of range")
        sys.exit("sign key use case out of range")

    # Initilize KMS
    kms = proxy.SigningProxy()
    # Set Smartcard PIN
    kms.set_pin(smart_card_pin)
    signer = KmsEcdsaSigner(key_id=int(key_id), hash_algo=sha_str.upper())
    # Sign digest
    signature_ans1 = signer.sign_data(data=buf)
    logging.info("kms signed:")
    sign_hex=signature_ans1.hex()
    #print("sig raw:", sign_hex)
    signature_ef=parse_ecdsa_signature(signature_ans1)
    #signature_ef_hex=signature_ef.hex()
    #print("sig ef:", signature_ef_hex)
    return signature_ef

def get_pub_key_by_KeyId(key_use_case_id: SigKey_use_case_id, output_file_path: str):
    # Create signer instance
    smart_card_pin = ""
    if key_use_case_id in ("ia_sign", "ota_sign"):
        try:
            sig_keyinfo = get_key_values("sign_keyinfo")
            key_id = sig_keyinfo[key_use_case_id]

            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]

            print(f"Get cert: {key_id}, {key_use_case_id}")
            #print("smc_pin:", smart_card_pin)
            #print dest file path for the use case key
            print(f"kms pubK Dst path: {output_file_path}")
        except (KeyError, FileNotFoundError) as e:
            print(e)
            sys.exit("sig key in key cfg error")
    else:
        print("key use case id out of range")
        sys.exit("sign key use case out of range")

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
