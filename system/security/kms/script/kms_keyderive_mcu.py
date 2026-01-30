import sys
import os
import configparser
import logging
from enum import Enum
from getpass import getpass
from env_bootstrap import set_kms_config_for_customer
from kms_logging import setup_logging

import ecupki_proxy as proxy
import kms_lib.kms.pbdp_proxy as proxy1
import kms_lib.logging.logging_util as log
from kms_lib.kms.kms_exceptions import KmsError, KmsLoginError

# Auto-detect customer from RB_CUSTOMER_NAME environment variable
# This is set by key_image.sh based on customer.conf
customer_name = os.getenv("RB_CUSTOMER_NAME", "ppj_fvg4")
try:
    set_kms_config_for_customer(customer_name)
except Exception as e:
    print(f"[WARNING] Could not auto-set KMS config for '{customer_name}': {e}")
    print(f"[INFO] Falling back to KMS_KEY_CFG_PATH environment variable")

setup_logging()
logger = logging.getLogger(__name__)

current_file_path = os.path.abspath(__file__)
for _ in range(6):
    current_file_path = os.path.dirname(current_file_path)
prj_root_dir=current_file_path
logger.info("kms keyderive prj_root_dir=%s", prj_root_dir)

class Key_use_case_id(str, Enum):
    """Supported Key  Id."""

    KEY_IMAG_HEADER_ENCRYPT_KEY = "keyimg_encrypt"
    SBL_HEADER_ENCRYPT_KEY = "sbl_encrypt"
    KEYSTORE_ENCRYPT_KEY = "keystore_encrypt"
    SBL_R_HEADER_ENCRYPT_KEY = "sbl_r_encrypt"


def get_key_values(section):
    file_path = os.getenv("KMS_KEY_CFG_PATH")
    if not file_path:
        logger.error("KMS_KEY_CFG_PATH not set")
        raise EnvironmentError("KMS_KEY_CFG_PATH environment variable not set")

    logger.debug("Using key config file: %s", file_path)

    if not os.path.exists(file_path):
        logger.error("Key config file not found: %s", file_path)
        raise FileNotFoundError(file_path)

    config = configparser.ConfigParser()
    config.read(file_path)

    if section not in config:
        logger.error("Missing section [%s] in key config", section)
        raise KeyError(section)

    return dict(config[section])

def _resolve_pin() -> str:
    smcard_cfg = get_key_values("smartcard_info")
    return smcard_cfg["smartcard_pw"]

def _derived_key_length_from_env(default_len: int) -> int:
    if os.getenv("PART_MISC_ENC_MODE") == "fips":
        return 32
    return default_len

def do_key_deriving_kms(key_use_case_id:Key_use_case_id) -> str:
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
