"""PBDP client access class.

This class loads and provides access to the PBDP client in ESCRYPT's ClientLibrary SDK.
Provides password derivation using slot name and context.
"""
import ctypes
import os
from ctypes.util import find_library
import logging

class PbdpClient:
    LIB_NAME = "pbdpclient"
    STATUS_OK = 0

    def __init__(self):
        self._logger = logging.getLogger(__name__)
        self._logger.info(f"Loading {self.LIB_NAME} library")
        lib_path = find_library(self.LIB_NAME)
        if lib_path is None:
            raise RuntimeError(f"Could not find {self.LIB_NAME} library")
        self._client_lib = ctypes.CDLL(lib_path)
        # Init client
        if hasattr(self._client_lib, "escrypt_pbdp_client_init"):
            ret = self._client_lib.escrypt_pbdp_client_init()
            if ret != self.STATUS_OK:
                raise RuntimeError("PBDP client init failed")

    def set_token_password(self, pin: str):
        set_token = getattr(self._client_lib, "escrypt_pbdp_client_setTokenPasswd", None)
        if set_token is None:
            raise RuntimeError("escrypt_pbdp_client_setTokenPasswd not found in library")
        set_token.restype = ctypes.c_int32
        set_token.argtypes = [ctypes.c_char_p]
        ret = set_token(pin.encode())
        if ret != self.STATUS_OK:
            raise RuntimeError("PBDP setTokenPasswd failed")

    def get_password(self, slot_name: bytes, context: bytes, password_len: int = 32) -> bytes:
        get_password = getattr(self._client_lib, "escrypt_pbdp_client_getPassword", None)
        if get_password is None:
            raise RuntimeError("escrypt_pbdp_client_getPassword not found in library")
        get_password.restype = ctypes.c_int32
        get_password.argtypes = [
            ctypes.c_char_p, # slotName
            ctypes.c_void_p, # context
            ctypes.c_size_t, # contextLen
            ctypes.POINTER(ctypes.POINTER(ctypes.c_uint8)), # passwd
            ctypes.POINTER(ctypes.c_size_t) # passwdLen
        ]
        passwd_ptr = ctypes.POINTER(ctypes.c_uint8)()
        passwd_len = ctypes.c_size_t()
        ret = get_password(
            slot_name,
            ctypes.cast(context, ctypes.c_void_p),
            len(context),
            ctypes.byref(passwd_ptr),
            ctypes.byref(passwd_len)
        )
        if ret != self.STATUS_OK or not passwd_ptr or passwd_len.value == 0:
            raise RuntimeError("PBDP getPassword failed")
        key = bytes(passwd_ptr[:passwd_len.value])
        # Free memory
        free_func = getattr(self._client_lib, "escrypt_pbdp_client_free", None)
        if free_func:
            free_func(passwd_ptr)
        return key

    def cleanup(self):
        cleanup_func = getattr(self._client_lib, "escrypt_pbdp_client_cleanup", None)
        if cleanup_func:
            cleanup_func()
