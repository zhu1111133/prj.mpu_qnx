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
    SBL_R_HEADER_ENCRYPT_KEY = "sbl_r_encrypt"
    SPL_HEADER_ENCRYPT_KEY = "spl_encrypt"
    MCU_HEADER_ENCRYPT_KEY = "mcu_encrypt"
    FPT_ENCRYPT_KEY = "fpt_encrypt"
    HSM_FW_ENCRYPT_KEY = "hsm_fw_encrypt"
    IVF_ENCRYPT_KEY = "ivf_encrypt"
    KEYSTORE_ENCRYPT_KEY = "keystore_encrypt"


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
            keyimgencrypt_keyinfo = get_key_values("keyimgencrypt_keyinfo")

            keyimgencrypt_kms_service = keyimgencrypt_keyinfo["kms_service"]
            keyimgencrypt_slot_name = keyimgencrypt_keyinfo["slot_name"]
            keyimgencrypt_context = keyimgencrypt_keyinfo["context"]
            print("keyimgencrypt_slot_name:", keyimgencrypt_slot_name)

            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
            #print("smc_pin:", smart_card_pin)

        except (KeyError, FileNotFoundError) as e:
            print(e)
            sys.exit("key Cfg file error")

        encoded_slot_name = keyimgencrypt_slot_name.encode()
        encoded_context = keyimgencrypt_context.encode()

        if keyimgencrypt_kms_service == "PBDP":
            kms_pbdp = proxy1.PbdpProxy()
            kms_pbdp.set_pin(smart_card_pin)
            key = kms_pbdp.escrypt_pbdp_client_getPassword(slot_name=encoded_slot_name, context=encoded_context, password_len=32)
            key_hex = key.hex()
        else:
            print(f"Unsupported kms_service '{keyimgencrypt_kms_service}' for keyimg_encrypt. Only PBDP is supported.")
            sys.exit("kms service not supported for encryption")

    elif key_use_case_id == "sbl_encrypt":
        try:
            sblencry_keyinfo = get_key_values("sblencrypt_keyinfo")

            sblencry_kms_service = sblencry_keyinfo["kms_service"]
            sblencry_slot_name = sblencry_keyinfo["slot_name"]
            sblencry_context = sblencry_keyinfo["context"]
            print("sblencry_slot_name:", sblencry_slot_name)

            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
            #print("smc_pin:", smart_card_pin)
        except (KeyError, FileNotFoundError) as e:
            print(e)
            sys.exit("key Cfg file error")
        sbl_encrypt_type=os.getenv('PART_MISC_ENC_MODE')
        if sbl_encrypt_type == "fips":
            derivedkey_len=32 # FIPS mode uses AES-256, which has a 32-byte key length
        else:
            derivedkey_len=16 #sm4 key length is 16bytes

        encoded_slot_name = sblencry_slot_name.encode()
        encoded_context = sblencry_context.encode()
        if sblencry_kms_service == "PBDP":
            kms_pbdp = proxy1.PbdpProxy()
            kms_pbdp.set_pin(smart_card_pin)
            key = kms_pbdp.escrypt_pbdp_client_getPassword(slot_name=encoded_slot_name, context=encoded_context, password_len=derivedkey_len)
            key_hex = key.hex()
        else:
            print(f"Unsupported kms_service '{sblencry_kms_service}' for sbl_encrypt. Only PBDP is supported.")
            sys.exit("kms service not supported for encryption")
    
    elif key_use_case_id == "spl_encrypt":
        try:
            splencry_keyinfo = get_key_values("splencrypt_keyinfo")

            splencry_kms_service = splencry_keyinfo["kms_service"]
            splencry_slot_name = splencry_keyinfo["slot_name"]
            splencry_context = splencry_keyinfo["context"]
            print("splencry_slot_name:", splencry_slot_name)

            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
        except (KeyError, FileNotFoundError) as e:
            print(e)
            sys.exit("key Cfg file error")
        
        spl_encrypt_type = os.getenv('PART_MISC_ENC_MODE')
        if spl_encrypt_type == "fips":
            derivedkey_len = 32 # FIPS mode uses AES-256, which has a 32-byte key length
        else:
            derivedkey_len = 16  # sm4 key length is 16bytes

        encoded_slot_name = splencry_slot_name.encode()
        encoded_context = splencry_context.encode()
        
        if splencry_kms_service == "PBDP":
            kms_pbdp = proxy1.PbdpProxy()
            kms_pbdp.set_pin(smart_card_pin)
            key = kms_pbdp.escrypt_pbdp_client_getPassword(
                slot_name=encoded_slot_name, 
                context=encoded_context, 
                password_len=derivedkey_len
            )
            key_hex = key.hex()
        else:
            print(f"Unsupported kms_service '{splencry_kms_service}' for spl_encrypt. Only PBDP is supported.")
            sys.exit("kms service not supported for encryption")
    
    elif key_use_case_id == "mcu_encrypt":
        try:
            mcuencry_keyinfo = get_key_values("mcuencrypt_keyinfo")

            mcuencry_kms_service = mcuencry_keyinfo["kms_service"]
            mcuencry_slot_name = mcuencry_keyinfo["slot_name"]
            mcuencry_context = mcuencry_keyinfo["context"]
            print("mcuencry_slot_name:", mcuencry_slot_name)

            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
        except (KeyError, FileNotFoundError) as e:
            print(e)
            sys.exit("key Cfg file error")
        
        # MCU uses SM4-GCM (16 bytes) or AES-256 (32 bytes)
        mcu_encrypt_type = os.getenv('PART_MISC_ENC_MODE')
        if mcu_encrypt_type == "fips":
            derivedkey_len = 32 # FIPS mode uses AES-256, which has a 32-byte key length
        else:
            derivedkey_len = 16  # SM4-GCM default

        encoded_slot_name = mcuencry_slot_name.encode()
        encoded_context = mcuencry_context.encode()
        
        if mcuencry_kms_service == "PBDP":
            kms_pbdp = proxy1.PbdpProxy()
            kms_pbdp.set_pin(smart_card_pin)
            key = kms_pbdp.escrypt_pbdp_client_getPassword(
                slot_name=encoded_slot_name, 
                context=encoded_context, 
                password_len=derivedkey_len
            )
            key_hex = key.hex()
        else:
            print(f"Unsupported kms_service '{mcuencry_kms_service}' for mcu_encrypt. Only PBDP is supported.")
            sys.exit("kms service not supported for encryption")
    
    elif key_use_case_id == "fpt_encrypt":
        try:
            fptencry_keyinfo = get_key_values("fptencrypt_keyinfo")

            fptencry_kms_service = fptencry_keyinfo["kms_service"]
            fptencry_slot_name = fptencry_keyinfo["slot_name"]
            fptencry_context = fptencry_keyinfo["context"]
            print("fptencry_slot_name:", fptencry_slot_name)

            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
        except (KeyError, FileNotFoundError) as e:
            print(e)
            sys.exit("key Cfg file error")
        
        # FPT uses AES-256 for CMAC
        derivedkey_len = 32

        encoded_slot_name = fptencry_slot_name.encode()
        encoded_context = fptencry_context.encode()
        
        if fptencry_kms_service == "PBDP":
            kms_pbdp = proxy1.PbdpProxy()
            kms_pbdp.set_pin(smart_card_pin)
            key = kms_pbdp.escrypt_pbdp_client_getPassword(
                slot_name=encoded_slot_name, 
                context=encoded_context, 
                password_len=derivedkey_len
            )
            key_hex = key.hex()
        else:
            print(f"Unsupported kms_service '{fptencry_kms_service}' for fpt_encrypt. Only PBDP is supported.")
            sys.exit("kms service not supported for encryption")
    
    elif key_use_case_id == "hsm_fw_encrypt":
        try:
            hsmfwencry_keyinfo = get_key_values("hsmfwencrypt_keyinfo")

            hsmfwencry_kms_service = hsmfwencry_keyinfo["kms_service"]
            hsmfwencry_slot_name = hsmfwencry_keyinfo["slot_name"]
            hsmfwencry_context = hsmfwencry_keyinfo["context"]
            print("hsmfwencry_slot_name:", hsmfwencry_slot_name)

            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
        except (KeyError, FileNotFoundError) as e:
            print(e)
            sys.exit("key Cfg file error")
        
        # HSM_FW uses AES-256-GCM
        derivedkey_len = 32

        encoded_slot_name = hsmfwencry_slot_name.encode()
        encoded_context = hsmfwencry_context.encode()
        
        if hsmfwencry_kms_service == "PBDP":
            kms_pbdp = proxy1.PbdpProxy()
            kms_pbdp.set_pin(smart_card_pin)
            key = kms_pbdp.escrypt_pbdp_client_getPassword(
                slot_name=encoded_slot_name, 
                context=encoded_context, 
                password_len=derivedkey_len
            )
            key_hex = key.hex()
        else:
            print(f"Unsupported kms_service '{hsmfwencry_kms_service}' for hsm_fw_encrypt. Only PBDP is supported.")
            sys.exit("kms service not supported for encryption")
    
    elif key_use_case_id == "ivf_encrypt":
        try:
            ivfencry_keyinfo = get_key_values("ivfencrypt_keyinfo")

            ivfencry_kms_service = ivfencry_keyinfo["kms_service"]
            ivfencry_slot_name = ivfencry_keyinfo["slot_name"]
            ivfencry_context = ivfencry_keyinfo["context"]
            print("ivfencry_slot_name:", ivfencry_slot_name)

            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
        except (KeyError, FileNotFoundError) as e:
            print(e)
            sys.exit("key Cfg file error")
        
        # IVF uses AES-256-GCM
        derivedkey_len = 32

        encoded_slot_name = ivfencry_slot_name.encode()
        encoded_context = ivfencry_context.encode()
        
        if ivfencry_kms_service == "PBDP":
            kms_pbdp = proxy1.PbdpProxy()
            kms_pbdp.set_pin(smart_card_pin)
            key = kms_pbdp.escrypt_pbdp_client_getPassword(
                slot_name=encoded_slot_name, 
                context=encoded_context, 
                password_len=derivedkey_len
            )
            key_hex = key.hex()
        else:
            print(f"Unsupported kms_service '{ivfencry_kms_service}' for ivf_encrypt. Only PBDP is supported.")
            sys.exit("kms service not supported for encryption")
    
    elif key_use_case_id == "sbl_r_encrypt":
        try:
            sblencry_keyinfo = get_key_values("sbl_r_encrypt_keyinfo")

            sblencry_kms_service = sblencry_keyinfo["kms_service"]
            sblencry_slot_name = sblencry_keyinfo.get("slot_name", sblencry_keyinfo.get("label", ""))
            sblencry_context = sblencry_keyinfo["context"]
            print("sbl_r_encry_slot_name:", sblencry_slot_name)

            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
            #print("smc_pin:", smart_card_pin)
        except (KeyError, FileNotFoundError) as e:
            print(e)
            sys.exit("key Cfg file error")
        sbl_encrypt_type=os.getenv('PART_MISC_ENC_MODE')
        if sbl_encrypt_type == "fips":
            derivedkey_len=32 # FIPS mode uses AES-256, which has a 32-byte key length
        else:
            derivedkey_len=16 #sm4 key length is 16bytes

        encoded_slot_name = sblencry_slot_name.encode()
        encoded_context = sblencry_context.encode()
        if sblencry_kms_service == "PBDP":
            kms_pbdp = proxy1.PbdpProxy()
            kms_pbdp.set_pin(smart_card_pin)
            key = kms_pbdp.escrypt_pbdp_client_getPassword(slot_name=encoded_slot_name, context=encoded_context, password_len=derivedkey_len)
            key_hex = key.hex()
        else:
            print(f"Unsupported kms_service '{sblencry_kms_service}' for sbl_r_encrypt. Only PBDP is supported.")
            sys.exit("kms service not supported for encryption")

    elif key_use_case_id == "keystore_encrypt":
        try:
            keystore_keyinfo = get_key_values("keystore_keyinfo")
            keystore_kms_service = keystore_keyinfo["kms_service"]
            keystore_slot_name = keystore_keyinfo.get("slot_name", keystore_keyinfo.get("label", ""))
            keystore_context = keystore_keyinfo["context"]
            print("keystore_slot_name:", keystore_slot_name)

            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
        except (KeyError, FileNotFoundError) as e:
            print(e)
            sys.exit("key Cfg file error")

        # Keystore uses AES-256
        derivedkey_len = 32

        encoded_slot_name = keystore_slot_name.encode()
        encoded_context = keystore_context.encode()
        
        if keystore_kms_service == "PBDP":
            kms_pbdp = proxy1.PbdpProxy()
            kms_pbdp.set_pin(smart_card_pin)
            key = kms_pbdp.escrypt_pbdp_client_getPassword(
                slot_name=encoded_slot_name, 
                context=encoded_context, 
                password_len=derivedkey_len
            )
            key_hex = key.hex()
        else:
            print(f"Unsupported kms_service '{keystore_kms_service}' for keystore_encrypt. Only PBDP is supported.")
            sys.exit("kms service not supported for encryption")
    else:
        print("key driving use case id out of range")
        sys.exit("key driving use case id out of range")

    return key_hex
