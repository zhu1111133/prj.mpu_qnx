kms tool on mcu side
~~~~~~~~~~~~~~~~~~~~
key cfg interface
^^^^^^^^^^^^^^^^^
::

    [smartcard_info]
    smartcard_pw = xxxxxx

    [sign_keyinfo]
    ia_sign = xxxxxx
    ota_sign = xxxxxx

    [sblencypt_keyinfo]
    kms_service = PBDP
    key_id = xxxxxx
    label = sbl_header_encrypt
    context = SBL_SEC_BOOT_KEY

    [sbl_r_encypt_keyinfo]
    kms_service = PBDP
    key_id = xxxxxx
    label = sbl_r_header_encrypt
    context = SBL_r_SEC_BOOT_KEY

    [keyimgencypt_keyinfo]
    kms_service = PBDP
    key_id = xxxxxx
    label = key_imag_header_encrypt
    context = KEYIMAGE_TRANSFER_KEY

    [keystore_keyinfo]
    kms_service = PBDP
    key_id = xxxxxx
    label = keystore_encrypt
    context = KEYSTORE_ENCRYPT_KEY

key derive interface
^^^^^^^^^^^^^^^^^^^^
def do_key_deriving_kms(key_use_case_id:Key_use_case_id) -> str

input param:

::

    class Key_use_case_id(str, Enum):
        """Supported Key  Id."""
        KEY_IMAG_HEADER_ENCRYPT_KEY = "keyimg_encrypt"
        SBL_HEADER_ENCRYPT_KEY = "sbl_encrypt"
        KEYSTORE_ENCRYPT_KEY = "keystore_encrypt"
        SBL_R_HEADER_ENCRYPT_KEY = "sbl_r_encrypt"

signing interface
^^^^^^^^^^^^^^^^^

def do_ecdsa_sign_kms(buf,sha_str, key_use_case_id: SigKey_use_case_id) -> bytes

input param:

::

    class SigKey_use_case_id(str, Enum):
        """Supported SigKey  Id."""
        PATITION_IA_SIGN_KEY = "ia_sign"
        PATITION_OTA_SIGN_KEY =  "ota_sign"
