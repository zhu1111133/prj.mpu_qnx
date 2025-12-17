import sys
import os
import ecupki_proxy as proxy
import kms_lib.kms.pbdp_proxy as proxy1
import kms_lib.logging.logging_util as log
from kms_lib.kms.kms_exceptions import KmsError, KmsLoginError
from enum import Enum
from getpass import getpass
import configparser

current_file_path = os.path.abspath(__file__)
for _ in range(6):
    current_file_path = os.path.dirname(current_file_path)
prj_root_dir=current_file_path
print(f"kms_sign_tool1 prj_root_dir: {prj_root_dir}")

class Key_use_case_id(str, Enum):
    """Supported Key  Id."""

    KEY_IMAG_HEADER_ENCRYPT_KEY = "keyimg_encrypt"
    SBL_HEADER_ENCRYPT_KEY = "sbl_encrypt"
    KEYSTORE_ENCRYPT_KEY = "keystore_encrypt"
    SBL_R_HEADER_ENCRYPT_KEY = "sbl_r_encrypt"


def get_key_values(section):
    # # RB_CUSTOMER_NAME_L = os.getenv('HR_BASE_BOARD_TYPE')
    # # RB_CUSTOMER_NAME = os.getenv('RB_CUSTOMER_NAME')
    # RB_CUSTOMER_NAME = 'entrytrim'
    # RB_CUSTOMER_NAME_L = 'platform_qnx'
    # if RB_CUSTOMER_NAME_L is not None:
    #     if RB_CUSTOMER_NAME_L == 'entrytrim':
    #         if RB_CUSTOMER_NAME is not None:
    #             RB_CUSTOMER_NAME_L = RB_CUSTOMER_NAME
    #         else:
    #             RB_CUSTOMER_NAME_L = 'Nissan'
    #     print(f"RB_CUSTOMER_NAME: {RB_CUSTOMER_NAME_L}")
    #     if RB_CUSTOMER_NAME_L.endswith('_qnx'):
    #         rb_customer_folder = RB_CUSTOMER_NAME_L[:-4]
    #     else:
    #         rb_customer_folder = RB_CUSTOMER_NAME_L
    # else:
    #     print("No customer specified when copying ser flash pub key")
    #     sys.exit(1)
    
    file_path = os.path.join(prj_root_dir, "ws", "system", "security", "kms", "platform", "kms_dummykey.cfg")
    print(f"key cfg file is: {file_path}")
    if not os.path.exists(file_path):
        raise FileNotFoundError(f"The file '{file_path}' does not exist.")
    config = configparser.ConfigParser()

    config.read(file_path)

    if section in config:
        return dict(config[section])
    else:
        raise KeyError(f"Section '{section}' not found in the configuration file.")

def do_key_deriving_kms(key_use_case_id:Key_use_case_id):
    key_hex = None
    smart_card_pin = ""
    #print("start key driving")

    if key_use_case_id == "keyimg_encrypt":
        try:
            keyimgencypt_keyinfo = get_key_values("keyimgencypt_keyinfo")

            keyimgencypt_kms_service = keyimgencypt_keyinfo["kms_service"]
            keyimgencypt_key_id = keyimgencypt_keyinfo["key_id"]
            keyimgencypt_label = keyimgencypt_keyinfo["label"]
            keyimgencypt_context = keyimgencypt_keyinfo["context"]
            print("keyimgencypt_key_id:", keyimgencypt_key_id)

            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
            #print("smc_pin:", smart_card_pin)

        except (KeyError, FileNotFoundError) as e:
            print(e)
            sys.exit("key Cfg file error")

        encoded_label=keyimgencypt_label.encode()
        encoded_context=keyimgencypt_context.encode()

        if keyimgencypt_kms_service == "PBDP":
            kms_pbdp = proxy1.PbdpProxy()
            #if not kms_pbdp.is_pin_set():
            kms_pbdp.set_pin(smart_card_pin)
            key = kms_pbdp.get_password_from_keyid(key_id=int(keyimgencypt_key_id), label=encoded_label, context=encoded_context, password_len=16)
            key_hex = key.hex()
            #print("keyimg encrpt key:",key_hex)
        elif keyimgencypt_kms_service == "ECUPKI":
            kms_ecupki = proxy.EcupkiProxy()
            #if not kms_ecupki.is_pin_set():
            kms_ecupki.set_pin(smart_card_pin)
            key = kms_ecupki.derive_key_from_keyid(key_id=int(keyimgencypt_key_id), label=encoded_label, context=encoded_context, derivedkey_len=16)
            key_hex = key.hex()
            #print("keyimg encrpt key:",key_hex)
        else:
            print("kms service out of range")
            sys.exit("kms service out of range")

    elif key_use_case_id == "sbl_encrypt":
        try:
            sblencry_keyinfo = get_key_values("sblencypt_keyinfo")

            sblencry_kms_service = sblencry_keyinfo["kms_service"]
            sblencry_key_id = sblencry_keyinfo["key_id"]
            sblencry_label = sblencry_keyinfo["label"]
            sblencry_context = sblencry_keyinfo["context"]
            print("sblencry_key_id:", sblencry_key_id)

            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
            #print("smc_pin:", smart_card_pin)
        except (KeyError, FileNotFoundError) as e:
            print(e)
            sys.exit("key Cfg file error")
        sbl_encrypt_type=os.getenv('PART_MISC_ENC_MODE')
        if sbl_encrypt_type == "fips":
            derivedkey_len=32
        else:
            derivedkey_len=16 #sm4 key length is 16bytes

        encoded_label=sblencry_label.encode()
        encoded_context=sblencry_context.encode()
        if sblencry_kms_service == "PBDP":
            kms_pbdp = proxy1.PbdpProxy()
            #if not kms_pbdp.is_pin_set():
            kms_pbdp.set_pin(smart_card_pin)
            key = kms_pbdp.get_password_from_keyid(key_id=int(sblencry_key_id), label=encoded_label, context=encoded_context, password_len=derivedkey_len)
            key_hex = key.hex()
            #print("sbl encrpt key:",key_hex)
        elif sblencry_kms_service == "ECUPKI":
            kms_ecupki = proxy.EcupkiProxy()
            #if not kms_ecupki.is_pin_set():
            kms_ecupki.set_pin(smart_card_pin)
            key = kms_ecupki.derive_key_from_keyid(key_id=int(sblencry_key_id), label=encoded_label, context=encoded_context, derivedkey_len=derivedkey_len)
            key_hex = key.hex()
            #print("sbl encrpt key:",key_hex)
        else:
            print("kms service out of range")
            sys.exit("kms service out of range")
    elif key_use_case_id == "sbl_r_encrypt":
        try:
            sblencry_keyinfo = get_key_values("sbl_r_encypt_keyinfo")

            sblencry_kms_service = sblencry_keyinfo["kms_service"]
            sblencry_key_id = sblencry_keyinfo["key_id"]
            sblencry_label = sblencry_keyinfo["label"]
            sblencry_context = sblencry_keyinfo["context"]
            print("sbl_r_encry_key_id:", sblencry_key_id)

            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
            #print("smc_pin:", smart_card_pin)
        except (KeyError, FileNotFoundError) as e:
            print(e)
            sys.exit("key Cfg file error")
        sbl_encrypt_type=os.getenv('PART_MISC_ENC_MODE')
        if sbl_encrypt_type == "fips":
            derivedkey_len=32
        else:
            derivedkey_len=16 #sm4 key length is 16bytes

        encoded_label=sblencry_label.encode()
        encoded_context=sblencry_context.encode()
        if sblencry_kms_service == "PBDP":
            kms_pbdp = proxy1.PbdpProxy()
            #if not kms_pbdp.is_pin_set():
            kms_pbdp.set_pin(smart_card_pin)
            key = kms_pbdp.get_password_from_keyid(key_id=int(sblencry_key_id), label=encoded_label, context=encoded_context, password_len=derivedkey_len)
            key_hex = key.hex()
            #print("sbl_r encrpt key:",key_hex)
        elif sblencry_kms_service == "ECUPKI":
            kms_ecupki = proxy.EcupkiProxy()
            #if not kms_ecupki.is_pin_set():
            kms_ecupki.set_pin(smart_card_pin)
            key = kms_ecupki.derive_key_from_keyid(key_id=int(sblencry_key_id), label=encoded_label, context=encoded_context, derivedkey_len=derivedkey_len)
            key_hex = key.hex()
            #print("sbl_r encrpt key:",key_hex)
        else:
            print("kms service out of range")
            sys.exit("kms service out of range")

    elif key_use_case_id == "keystore_encrypt":
        try:
            keystore_keyinfo = get_key_values("keystore_keyinfo")
            keystore_kms_service = keystore_keyinfo["kms_service"]
            keystore_key_id = keystore_keyinfo["key_id"]
            keystore_label = keystore_keyinfo["label"]
            keystore_context = keystore_keyinfo["context"]
            print("keystore_key_id:", keystore_key_id)

            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
            #print("smc_pin:", smart_card_pin)
        except (KeyError, FileNotFoundError) as e:
            print(e)
            sys.exit("key Cfg file error")

        encoded_label=keystore_label.encode()
        encoded_context=keystore_context.encode()
        if keystore_kms_service == "PBDP":
            kms_pbdp = proxy1.PbdpProxy()
            #if not kms_pbdp.is_pin_set():
            kms_pbdp.set_pin(smart_card_pin)
            key = kms_pbdp.get_password_from_keyid(key_id=int(keystore_key_id), label=encoded_label, context=encoded_context, password_len=32)
            key_hex = key.hex()
            #print("keystore encrypt key:",key_hex)
        elif keystore_kms_service == "ECUPKI":
            kms_ecupki = proxy.EcupkiProxy()
            #if not kms_ecupki.is_pin_set():
            kms_ecupki.set_pin(smart_card_pin)
            key = kms_ecupki.derive_key_from_keyid(key_id=int(keystore_key_id), label=encoded_label, context=encoded_context, derivedkey_len=32)
            key_hex = key.hex()
            #print("keystroe encrypt key:",key_hex)
        else:
            print("kms service out of range")
            sys.exit("kms service out of range")
    else:
        print("key driving use case id out of range")
        sys.exit("key driving use case id out of range")

    return key_hex
