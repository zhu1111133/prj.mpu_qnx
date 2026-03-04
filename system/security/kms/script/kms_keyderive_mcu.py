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
from lib_pbdp_client import PbdpClient

logger = logging.getLogger(__name__)


# Auto-detect customer from RB_CUSTOMER_NAME environment variable
# This is set by key_image.sh based on customer.conf
customer_name = os.getenv("RB_CUSTOMER_NAME", "ppj_fvg4")
try:
    set_kms_config_for_customer(customer_name)
except Exception as e:
    logger.warning("Could not auto-set KMS config for '%s': %s", customer_name, e)
    logger.info("Falling back to KMS_KEY_CFG_PATH environment variable")

# setup_logging() called AFTER set_kms_config_for_customer() so that
# CUSTOMER_NAME and KMS_WORKSPACE_ROOT are already set in the environment
setup_logging()



current_file_path = os.path.abspath(__file__)
for _ in range(5):  # 5 levels up: script->kms->security->system->ws_root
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
    OTA_ENCRYPT_KEY = "ota_container_encrypt"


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

def do_key_deriving_kms(key_use_case_id:Key_use_case_id, key_variant:str=None) -> str:
    # key_variant: the key mode string from part_conf["keys"][0]
    #   "ohp"  -> OHP image -> 16-byte key from KMS
    #   "fips" -> FIPS image -> 32-byte key from KMS
    #   None   -> fall back to PART_MISC_ENC_MODE env var



    def get_pbdp_key(slot_name, context, pin, key_len):
        logger.info("PBDP derive: slot_name=%s, context=%s, key_len=%d", slot_name, context, key_len)
        pbdp = PbdpClient()
        pbdp.set_token_password(pin)
        key = pbdp.get_password(slot_name.encode(), context.encode(), key_len)
        pbdp.cleanup()
        return key.hex()

    key_hex = None
    if key_use_case_id == "ota_container_encrypt":
        try:
            keyinfo = get_key_values("ota_container_encrypt_keyinfo")
            kms_service = keyinfo["kms_service"]
            slot_name = keyinfo["slot_name"]
            context = keyinfo["context"]
            logger.info("ota_container_slot_name: %s", slot_name)
            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
        except (KeyError, FileNotFoundError) as e:
            logger.error("%s", e)
            sys.exit("key Cfg file error")
        derivedkey_len = 32
        if kms_service == "PBDP":
            return get_pbdp_key(slot_name, context, smart_card_pin, derivedkey_len)
        else:
            logger.error("Unsupported kms_service '%s' for ota_container_encrypt. Only PBDP is supported.", kms_service)
            sys.exit("kms service not supported for encryption")

    elif key_use_case_id == "sbl_encrypt":
        try:
            keyinfo = get_key_values("sblencrypt_keyinfo")
            kms_service = keyinfo["kms_service"]
            slot_name = keyinfo["slot_name"]
            context = keyinfo["context"]
            logger.info("sblencry_slot_name: %s", slot_name)
            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
        except (KeyError, FileNotFoundError) as e:
            logger.error("%s", e)
            sys.exit("key Cfg file error")
        sbl_encrypt_type = key_variant if key_variant else os.getenv('PART_MISC_ENC_MODE')
        derivedkey_len = 16 if sbl_encrypt_type == "ohp" else (32 if sbl_encrypt_type == "fips" else 16)
        if kms_service == "PBDP":
            return get_pbdp_key(slot_name, context, smart_card_pin, derivedkey_len)
        else:
            logger.error("Unsupported kms_service '%s' for sbl_encrypt. Only PBDP is supported.", kms_service)
            sys.exit("kms service not supported for encryption")

    elif key_use_case_id == "spl_encrypt":
        try:
            keyinfo = get_key_values("splencrypt_keyinfo")
            kms_service = keyinfo["kms_service"]
            slot_name = keyinfo["slot_name"]
            context = keyinfo["context"]
            logger.info("splencry_slot_name: %s", slot_name)
            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
        except (KeyError, FileNotFoundError) as e:
            logger.error("%s", e)
            sys.exit("key Cfg file error")
        spl_encrypt_type = key_variant if key_variant else os.getenv('PART_MISC_ENC_MODE')
        derivedkey_len = 16 if spl_encrypt_type == "ohp" else (32 if spl_encrypt_type == "fips" else 16)
        if kms_service == "PBDP":
            return get_pbdp_key(slot_name, context, smart_card_pin, derivedkey_len)
        else:
            logger.error("Unsupported kms_service '%s' for spl_encrypt. Only PBDP is supported.", kms_service)
            sys.exit("kms service not supported for encryption")

    elif key_use_case_id == "mcu_encrypt":
        try:
            keyinfo = get_key_values("mcuencrypt_keyinfo")
            kms_service = keyinfo["kms_service"]
            slot_name = keyinfo["slot_name"]
            context = keyinfo["context"]
            logger.info("mcuencry_slot_name: %s", slot_name)
            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
        except (KeyError, FileNotFoundError) as e:
            logger.error("%s", e)
            sys.exit("key Cfg file error")
        mcu_encrypt_type = key_variant if key_variant else os.getenv('PART_MISC_ENC_MODE')
        derivedkey_len = 16 if mcu_encrypt_type == "ohp" else (32 if mcu_encrypt_type == "fips" else 16)
        if kms_service == "PBDP":
            return get_pbdp_key(slot_name, context, smart_card_pin, derivedkey_len)
        else:
            logger.error("Unsupported kms_service '%s' for mcu_encrypt. Only PBDP is supported.", kms_service)
            sys.exit("kms service not supported for encryption")

    elif key_use_case_id == "fpt_encrypt":
        try:
            keyinfo = get_key_values("fptencrypt_keyinfo")
            kms_service = keyinfo["kms_service"]
            slot_name = keyinfo["slot_name"]
            context = keyinfo["context"]
            logger.info("fptencry_slot_name: %s", slot_name)
            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
        except (KeyError, FileNotFoundError) as e:
            logger.error("%s", e)
            sys.exit("key Cfg file error")
        derivedkey_len = 16
        if kms_service == "PBDP":
            return get_pbdp_key(slot_name, context, smart_card_pin, derivedkey_len)
        else:
            logger.error("Unsupported kms_service '%s' for fpt_encrypt. Only PBDP is supported.", kms_service)
            sys.exit("kms service not supported for encryption")

    elif key_use_case_id == "hsm_fw_encrypt":
        try:
            keyinfo = get_key_values("hsmfwencrypt_keyinfo")
            kms_service = keyinfo["kms_service"]
            slot_name = keyinfo["slot_name"]
            context = keyinfo["context"]
            logger.info("hsmfwencry_slot_name: %s", slot_name)
            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
        except (KeyError, FileNotFoundError) as e:
            logger.error("%s", e)
            sys.exit("key Cfg file error")
        derivedkey_len = 16  # HCK slot uses AES-128 (16 bytes), not AES-256
        if kms_service == "PBDP":
            return get_pbdp_key(slot_name, context, smart_card_pin, derivedkey_len)
        else:
            logger.error("Unsupported kms_service '%s' for hsm_fw_encrypt. Only PBDP is supported.", kms_service)
            sys.exit("kms service not supported for encryption")

    elif key_use_case_id == "ivf_encrypt":
        try:
            keyinfo = get_key_values("ivfencrypt_keyinfo")
            kms_service = keyinfo["kms_service"]
            slot_name = keyinfo["slot_name"]
            context = keyinfo["context"]
            logger.info("ivfencry_slot_name: %s", slot_name)
            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
        except (KeyError, FileNotFoundError) as e:
            logger.error("%s", e)
            sys.exit("key Cfg file error")
        derivedkey_len = 16
        if kms_service == "PBDP":
            return get_pbdp_key(slot_name, context, smart_card_pin, derivedkey_len)
        else:
            logger.error("Unsupported kms_service '%s' for ivf_encrypt. Only PBDP is supported.", kms_service)
            sys.exit("kms service not supported for encryption")

    elif key_use_case_id == "keyimg_encrypt":
        try:
            keyinfo = get_key_values("keyimgencrypt_keyinfo")
            kms_service = keyinfo["kms_service"]
            slot_name = keyinfo["slot_name"]
            context = keyinfo["context"]
            logger.info("keyimgencry_slot_name: %s", slot_name)
            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
        except (KeyError, FileNotFoundError) as e:
            logger.error("%s", e)
            sys.exit("key Cfg file error")
        keyimg_encrypt_type = key_variant if key_variant else os.getenv('PART_MISC_ENC_MODE')
        derivedkey_len = 16 if keyimg_encrypt_type == "ohp" else (32 if keyimg_encrypt_type == "fips" else 16)
        if kms_service == "PBDP":
            return get_pbdp_key(slot_name, context, smart_card_pin, derivedkey_len)
        else:
            logger.error("Unsupported kms_service '%s' for keyimg_encrypt. Only PBDP is supported.", kms_service)
            sys.exit("kms service not supported for encryption")

    elif key_use_case_id == "keystore_encrypt":
        try:
            keyinfo = get_key_values("keystore_keyinfo")
            kms_service = keyinfo["kms_service"]
            slot_name = keyinfo.get("slot_name", keyinfo.get("label", ""))
            context = keyinfo["context"]
            logger.info("keystoreencry_slot_name: %s", slot_name)
            smcard_cfg = get_key_values("smartcard_info")
            smart_card_pin = smcard_cfg["smartcard_pw"]
        except (KeyError, FileNotFoundError) as e:
            logger.error("%s", e)
            sys.exit("key Cfg file error")
        derivedkey_len = 16  # keystorage uses AES-128 (16 bytes) from KMS HCK slot
        if kms_service == "PBDP":
            return get_pbdp_key(slot_name, context, smart_card_pin, derivedkey_len)
        else:
            logger.error("Unsupported kms_service '%s' for keystore_encrypt. Only PBDP is supported.", kms_service)
            sys.exit("kms service not supported for encryption")

    else:
        logger.error("Unknown key_use_case_id '%s'. Cannot derive key.", key_use_case_id)
        sys.exit("key derivation use case id out of range")

    # # ...existing code for other key_use_case_id...
    # return key_hex
    # smart_card_pin = ""
    # #print("start key driving")
    # if key_use_case_id == "ota_container_encrypt":
    #     try:
    #         ota_container_keyinfo = get_key_values("ota_container_encrypt_keyinfo")

    #         ota_container_kms_service = ota_container_keyinfo["kms_service"]
    #         ota_container_slot_name = ota_container_keyinfo["slot_name"]
    #         ota_container_context = ota_container_keyinfo["context"]
    #         print("ota_container_slot_name:", ota_container_slot_name)

    #         smcard_cfg = get_key_values("smartcard_info")
    #         smart_card_pin = smcard_cfg["smartcard_pw"]
    #     except (KeyError, FileNotFoundError) as e:
    #         print(e)
    #         sys.exit("key Cfg file error")

    #     # OTA container uses AES-256
    #     derivedkey_len = 32

    #     encoded_slot_name = ota_container_slot_name.encode()
    #     encoded_context = ota_container_context.encode()

    #     if ota_container_kms_service == "PBDP":
    #         # Patch: Directly call the correct PBDP client function for password derivation
    #         # Use ctypes to load libpbdpclient.so and call escrypt_pbdp_client_getPassword
    #         import ctypes
    #         import sys
    #         lib_path = ctypes.util.find_library("pbdpclient")
    #         if not lib_path:
    #             print("[ERROR] Could not find libpbdpclient.so")
    #             sys.exit("libpbdpclient.so not found")
    #         pbdp_lib = ctypes.CDLL(lib_path)

    #         # Define function signature
    #         escrypt_pbdp_client_getPassword = pbdp_lib.escrypt_pbdp_client_getPassword
    #         escrypt_pbdp_client_getPassword.restype = ctypes.c_int32
    #         escrypt_pbdp_client_getPassword.argtypes = [
    #             ctypes.c_char_p, # slotName
    #             ctypes.c_void_p, # context
    #             ctypes.c_size_t, # contextLen
    #             ctypes.POINTER(ctypes.POINTER(ctypes.c_uint8)), # passwd
    #             ctypes.POINTER(ctypes.c_size_t) # passwdLen
    #         ]

    #         # Initialize client library
    #         escrypt_pbdp_client_init = getattr(pbdp_lib, "escrypt_pbdp_client_init", None)
    #         if escrypt_pbdp_client_init:
    #             ret = escrypt_pbdp_client_init()
    #             if ret != 0:
    #                 print("[ERROR] PBDP client init failed")
    #                 sys.exit("PBDP client init failed")

    #         # Set token password
    #         escrypt_pbdp_client_setTokenPasswd = getattr(pbdp_lib, "escrypt_pbdp_client_setTokenPasswd", None)
    #         if escrypt_pbdp_client_setTokenPasswd:
    #             escrypt_pbdp_client_setTokenPasswd.restype = ctypes.c_int32
    #             escrypt_pbdp_client_setTokenPasswd.argtypes = [ctypes.c_char_p]
    #             ret = escrypt_pbdp_client_setTokenPasswd(smart_card_pin.encode())
    #             if ret != 0:
    #                 print("[ERROR] PBDP setTokenPasswd failed")
    #                 sys.exit("PBDP setTokenPasswd failed")

    #         passwd_ptr = ctypes.POINTER(ctypes.c_uint8)()
    #         passwd_len = ctypes.c_size_t()
    #         ret = escrypt_pbdp_client_getPassword(
    #             encoded_slot_name,
    #             ctypes.cast(encoded_context, ctypes.c_void_p),
    #             len(encoded_context),
    #             ctypes.byref(passwd_ptr),
    #             ctypes.byref(passwd_len)
    #                     if ota_container_kms_service == "PBDP":
    #                         # Use the new PbdpClient wrapper for password derivation
    #                         pbdp = PbdpClient()
    #                         pbdp.set_token_password(smart_card_pin)
    #                         key = pbdp.get_password(encoded_slot_name, encoded_context, derivedkey_len)
    #                         pbdp.cleanup()
    #                         key_hex = key.hex()
    #         sys.exit("key Cfg file error")
    #     sbl_encrypt_type=os.getenv('PART_MISC_ENC_MODE')
    #     if sbl_encrypt_type == "fips":
    #         derivedkey_len=32 # FIPS mode uses AES-256, which has a 32-byte key length
    #     else:
    #         derivedkey_len=16 #sm4 key length is 16bytes

    #     encoded_slot_name = sblencry_slot_name.encode()
    #     encoded_context = sblencry_context.encode()
    #     if sblencry_kms_service == "PBDP":
    #         kms_pbdp = proxy1.PbdpProxy()
    #         kms_pbdp.set_pin(smart_card_pin)
    #         key = kms_pbdp.escrypt_pbdp_client_getPassword(slot_name=encoded_slot_name, context=encoded_context, password_len=derivedkey_len)
    #         key_hex = key.hex()
    #     else:
    #         print(f"Unsupported kms_service '{sblencry_kms_service}' for sbl_encrypt. Only PBDP is supported.")
    #         sys.exit("kms service not supported for encryption")
    
    # elif key_use_case_id == "spl_encrypt":
    #     try:
    #         splencry_keyinfo = get_key_values("splencrypt_keyinfo")

    #         splencry_kms_service = splencry_keyinfo["kms_service"]
    #         splencry_slot_name = splencry_keyinfo["slot_name"]
    #         splencry_context = splencry_keyinfo["context"]
    #         print("splencry_slot_name:", splencry_slot_name)

    #         smcard_cfg = get_key_values("smartcard_info")
    #         smart_card_pin = smcard_cfg["smartcard_pw"]
    #     except (KeyError, FileNotFoundError) as e:
    #         print(e)
    #         sys.exit("key Cfg file error")
        
    #     spl_encrypt_type = os.getenv('PART_MISC_ENC_MODE')
    #     if spl_encrypt_type == "fips":
    #         derivedkey_len = 32 # FIPS mode uses AES-256, which has a 32-byte key length
    #     else:
    #         derivedkey_len = 16  # sm4 key length is 16bytes

    #     encoded_slot_name = splencry_slot_name.encode()
    #     encoded_context = splencry_context.encode()
        
    #     if splencry_kms_service == "PBDP":
    #         kms_pbdp = proxy1.PbdpProxy()
    #         kms_pbdp.set_pin(smart_card_pin)
    #         key = kms_pbdp.escrypt_pbdp_client_getPassword(
    #             slot_name=encoded_slot_name, 
    #             context=encoded_context, 
    #             password_len=derivedkey_len
    #         )
    #         key_hex = key.hex()
    #     else:
    #         print(f"Unsupported kms_service '{splencry_kms_service}' for spl_encrypt. Only PBDP is supported.")
    #         sys.exit("kms service not supported for encryption")
    
    # elif key_use_case_id == "mcu_encrypt":
    #     try:
    #         mcuencry_keyinfo = get_key_values("mcuencrypt_keyinfo")

    #         mcuencry_kms_service = mcuencry_keyinfo["kms_service"]
    #         mcuencry_slot_name = mcuencry_keyinfo["slot_name"]
    #         mcuencry_context = mcuencry_keyinfo["context"]
    #         print("mcuencry_slot_name:", mcuencry_slot_name)

    #         smcard_cfg = get_key_values("smartcard_info")
    #         smart_card_pin = smcard_cfg["smartcard_pw"]
    #     except (KeyError, FileNotFoundError) as e:
    #         print(e)
    #         sys.exit("key Cfg file error")
        
    #     # MCU uses SM4-GCM (16 bytes) or AES-256 (32 bytes)
    #     mcu_encrypt_type = os.getenv('PART_MISC_ENC_MODE')
    #     if mcu_encrypt_type == "fips":
    #         derivedkey_len = 32 # FIPS mode uses AES-256, which has a 32-byte key length
    #     else:
    #         derivedkey_len = 16  # SM4-GCM default

    #     encoded_slot_name = mcuencry_slot_name.encode()
    #     encoded_context = mcuencry_context.encode()
        
    #     if mcuencry_kms_service == "PBDP":
    #         kms_pbdp = proxy1.PbdpProxy()
    #         kms_pbdp.set_pin(smart_card_pin)
    #         key = kms_pbdp.escrypt_pbdp_client_getPassword(
    #             slot_name=encoded_slot_name, 
    #             context=encoded_context, 
    #             password_len=derivedkey_len
    #         )
    #         key_hex = key.hex()
    #     else:
    #         print(f"Unsupported kms_service '{mcuencry_kms_service}' for mcu_encrypt. Only PBDP is supported.")
    #         sys.exit("kms service not supported for encryption")
    
    # elif key_use_case_id == "fpt_encrypt":
    #     try:
    #         fptencry_keyinfo = get_key_values("fptencrypt_keyinfo")

    #         fptencry_kms_service = fptencry_keyinfo["kms_service"]
    #         fptencry_slot_name = fptencry_keyinfo["slot_name"]
    #         fptencry_context = fptencry_keyinfo["context"]
    #         print("fptencry_slot_name:", fptencry_slot_name)

    #         smcard_cfg = get_key_values("smartcard_info")
    #         smart_card_pin = smcard_cfg["smartcard_pw"]
    #     except (KeyError, FileNotFoundError) as e:
    #         print(e)
    #         sys.exit("key Cfg file error")
        
    #     # FPT uses AES-256 for CMAC
    #     derivedkey_len = 32

    #     encoded_slot_name = fptencry_slot_name.encode()
    #     encoded_context = fptencry_context.encode()
        
    #     if fptencry_kms_service == "PBDP":
    #         kms_pbdp = proxy1.PbdpProxy()
    #         kms_pbdp.set_pin(smart_card_pin)
    #         key = kms_pbdp.escrypt_pbdp_client_getPassword(
    #             slot_name=encoded_slot_name, 
    #             context=encoded_context, 
    #             password_len=derivedkey_len
    #         )
    #         key_hex = key.hex()
    #     else:
    #         print(f"Unsupported kms_service '{fptencry_kms_service}' for fpt_encrypt. Only PBDP is supported.")
    #         sys.exit("kms service not supported for encryption")
    
    # elif key_use_case_id == "hsm_fw_encrypt":
    #     try:
    #         hsmfwencry_keyinfo = get_key_values("hsmfwencrypt_keyinfo")

    #         hsmfwencry_kms_service = hsmfwencry_keyinfo["kms_service"]
    #         hsmfwencry_slot_name = hsmfwencry_keyinfo["slot_name"]
    #         hsmfwencry_context = hsmfwencry_keyinfo["context"]
    #         print("hsmfwencry_slot_name:", hsmfwencry_slot_name)

    #         smcard_cfg = get_key_values("smartcard_info")
    #         smart_card_pin = smcard_cfg["smartcard_pw"]
    #     except (KeyError, FileNotFoundError) as e:
    #         print(e)
    #         sys.exit("key Cfg file error")
        
    #     # HSM_FW uses AES-256-GCM
    #     derivedkey_len = 32

    #     encoded_slot_name = hsmfwencry_slot_name.encode()
    #     encoded_context = hsmfwencry_context.encode()
        
    #     if hsmfwencry_kms_service == "PBDP":
    #         kms_pbdp = proxy1.PbdpProxy()
    #         kms_pbdp.set_pin(smart_card_pin)
    #         key = kms_pbdp.escrypt_pbdp_client_getPassword(
    #             slot_name=encoded_slot_name, 
    #             context=encoded_context, 
    #             password_len=derivedkey_len
    #         )
    #         key_hex = key.hex()
    #     else:
    #         print(f"Unsupported kms_service '{hsmfwencry_kms_service}' for hsm_fw_encrypt. Only PBDP is supported.")
    #         sys.exit("kms service not supported for encryption")
    
    # elif key_use_case_id == "ivf_encrypt":
    #     try:
    #         ivfencry_keyinfo = get_key_values("ivfencrypt_keyinfo")

    #         ivfencry_kms_service = ivfencry_keyinfo["kms_service"]
    #         ivfencry_slot_name = ivfencry_keyinfo["slot_name"]
    #         ivfencry_context = ivfencry_keyinfo["context"]
    #         print("ivfencry_slot_name:", ivfencry_slot_name)

    #         smcard_cfg = get_key_values("smartcard_info")
    #         smart_card_pin = smcard_cfg["smartcard_pw"]
    #     except (KeyError, FileNotFoundError) as e:
    #         print(e)
    #         sys.exit("key Cfg file error")
        
    #     # IVF uses AES-256-GCM
    #     derivedkey_len = 32

    #     encoded_slot_name = ivfencry_slot_name.encode()
    #     encoded_context = ivfencry_context.encode()
        
    #     if ivfencry_kms_service == "PBDP":
    #         kms_pbdp = proxy1.PbdpProxy()
    #         kms_pbdp.set_pin(smart_card_pin)
    #         key = kms_pbdp.escrypt_pbdp_client_getPassword(
    #             slot_name=encoded_slot_name, 
    #             context=encoded_context, 
    #             password_len=derivedkey_len
    #         )
    #         key_hex = key.hex()
    #     else:
    #         print(f"Unsupported kms_service '{ivfencry_kms_service}' for ivf_encrypt. Only PBDP is supported.")
    #         sys.exit("kms service not supported for encryption")
    
    # elif key_use_case_id == "sbl_r_encrypt":
    #     try:
    #         sblencry_keyinfo = get_key_values("sbl_r_encrypt_keyinfo")

    #         sblencry_kms_service = sblencry_keyinfo["kms_service"]
    #         sblencry_slot_name = sblencry_keyinfo.get("slot_name", sblencry_keyinfo.get("label", ""))
    #         sblencry_context = sblencry_keyinfo["context"]
    #         print("sbl_r_encry_slot_name:", sblencry_slot_name)

    #         smcard_cfg = get_key_values("smartcard_info")
    #         smart_card_pin = smcard_cfg["smartcard_pw"]
    #         #print("smc_pin:", smart_card_pin)
    #     except (KeyError, FileNotFoundError) as e:
    #         print(e)
    #         sys.exit("key Cfg file error")
    #     sbl_encrypt_type=os.getenv('PART_MISC_ENC_MODE')
    #     if sbl_encrypt_type == "fips":
    #         derivedkey_len=32 # FIPS mode uses AES-256, which has a 32-byte key length
    #     else:
    #         derivedkey_len=16 #sm4 key length is 16bytes

    #     encoded_slot_name = sblencry_slot_name.encode()
    #     encoded_context = sblencry_context.encode()
    #     if sblencry_kms_service == "PBDP":
    #         kms_pbdp = proxy1.PbdpProxy()
    #         kms_pbdp.set_pin(smart_card_pin)
    #         key = kms_pbdp.escrypt_pbdp_client_getPassword(slot_name=encoded_slot_name, context=encoded_context, password_len=derivedkey_len)
    #         key_hex = key.hex()
    #     else:
    #         print(f"Unsupported kms_service '{sblencry_kms_service}' for sbl_r_encrypt. Only PBDP is supported.")
    #         sys.exit("kms service not supported for encryption")

    # elif key_use_case_id == "keystore_encrypt":
    #     try:
    #         keystore_keyinfo = get_key_values("keystore_keyinfo")
    #         keystore_kms_service = keystore_keyinfo["kms_service"]
    #         keystore_slot_name = keystore_keyinfo.get("slot_name", keystore_keyinfo.get("label", ""))
    #         keystore_context = keystore_keyinfo["context"]
    #         print("keystore_slot_name:", keystore_slot_name)

    #         smcard_cfg = get_key_values("smartcard_info")
    #         smart_card_pin = smcard_cfg["smartcard_pw"]
    #     except (KeyError, FileNotFoundError) as e:
    #         print(e)
    #         sys.exit("key Cfg file error")

    #     # Keystore uses AES-256
    #     derivedkey_len = 32

    #     encoded_slot_name = keystore_slot_name.encode()
    #     encoded_context = keystore_context.encode()
        
    #     if keystore_kms_service == "PBDP":
    #         kms_pbdp = proxy1.PbdpProxy()
    #         kms_pbdp.set_pin(smart_card_pin)
    #         key = kms_pbdp.escrypt_pbdp_client_getPassword(
    #             slot_name=encoded_slot_name, 
    #             context=encoded_context, 
    #             password_len=derivedkey_len
    #         )
    #         key_hex = key.hex()
    #     else:
    #         print(f"Unsupported kms_service '{keystore_kms_service}' for keystore_encrypt. Only PBDP is supported.")
    #         sys.exit("kms service not supported for encryption")
    # else:
    #     print("key driving use case id out of range")
    #     sys.exit("key driving use case id out of range")

    # return key_hex
