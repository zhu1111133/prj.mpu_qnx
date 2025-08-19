import os
import flatbuffers
from cryptography.hazmat.primitives.ciphers.aead import AESGCM

from seccfg_config_schema_generated import (
    Header1,
    Header1T,
    Header2,
    Header2T,
    KeySlotReadOnlyData,
    KeySlotReadOnlyDataT,
    KeySlotReadWriteData,
    KeySlotReadWriteDataT,
)

# use hardcoded header1, must be in sync with the one used by the daemon
h1_key = bytes.fromhex("000102030405060708090a0b0c0d0e0f")
h1_nonce = bytes.fromhex("b652633a1d60228ce57a6670")

ro_dir = "ro"
rw_dir = "rw"
header1_filename = os.path.join(ro_dir, "h1")
header2_filename = os.path.join(ro_dir, "h2")


class KeyStore(object):
    def __init__(self):
        self.header1 = Header1T()
        self.header2 = Header2T()
        self.header2.keyslots = []
        self.keyslots_ro = []  # [KeySlotReadOnlyDataT]
        self.keyslots_rw = []  # [KeySlotReadWriteDataT]

    def encode(self, out_dir: str):
        keystore_dir = os.path.join(out_dir, "keystore")

        os.makedirs(keystore_dir, exist_ok=True)
        os.makedirs(os.path.join(keystore_dir, ro_dir), exist_ok=True)
        os.makedirs(os.path.join(keystore_dir, rw_dir), exist_ok=True)

        for i, ks_id in enumerate(self.header2.keyslots):
            self.__encode_keyslot(keystore_dir, i, ks_id)

        self.__encode_header2(keystore_dir)
        self.__encode_header1(keystore_dir)

    def decode(self, out_dir: str):
        keystore_dir = os.path.join(out_dir, "keystore")

        self.__decode_header1(keystore_dir)
        self.__decode_header2(keystore_dir)

        for ks_id in self.header2.keyslots:
            self.__decode_keyslot(keystore_dir, ks_id)

    def __encode_header1(self, keystore_dir: str):
        fbb = flatbuffers.Builder()

        # serialize flatbuffer
        fbb.Finish(self.header1.Pack(fbb))

        # write it to file
        with open(os.path.join(keystore_dir, header1_filename), "wb") as f:
            f.write(fbb.Output())

    def __decode_header1(self, keystore_dir: str):
        with open(os.path.join(keystore_dir, header1_filename), "rb") as f:
            data = f.read()
            self.header1 = Header1T.InitFromObj(Header1.GetRootAs(data))

    def __encode_header2(self, keystore_dir: str):
        fbb = flatbuffers.Builder()

        # serialize flatbuffer
        fbb.Finish(self.header2.Pack(fbb))

        # encrypt it
        content = self.__encrypt(h1_key, h1_nonce, fbb.Output())

        # write it to file
        with open(os.path.join(keystore_dir, header2_filename), "wb") as f:
            f.write(content)

    def __decode_header2(self, keystore_dir: str):
        with open(os.path.join(keystore_dir, header2_filename), "rb") as f:
            encrypted_data = f.read()
            data = self.__decrypt(h1_key, h1_nonce, encrypted_data)
            self.header2 = Header2T.InitFromObj(Header2.GetRootAs(data))
            # convert [int] to bytes
            self.header2.key.local = bytes(self.header2.key.local)
            self.header2.nonce = bytes(self.header2.nonce)

    def __encode_keyslot(self, keystore_dir: str, i: int, ks_id: str):
        if isinstance(ks_id, bytes):
            ks_id = ks_id.decode()
        self.__encode_ro_keyslot(keystore_dir, self.keyslots_ro[i], ks_id)
        self.__encode_rw_keyslot(keystore_dir, self.keyslots_rw[i], ks_id)

    def __encode_ro_keyslot(
        self, keystore_dir: str, ks: KeySlotReadOnlyDataT, ks_id: str
    ):
        # serialize flatbuffer
        fbb = flatbuffers.Builder()
        fbb.Finish(ks.Pack(fbb))

        # encrypt it
        content = self.__encrypt(
            self.header2.key.local,
            self.header2.nonce,
            fbb.Output(),
        )

        # write it to file
        with open(os.path.join(keystore_dir, ro_dir, ks_id), "wb") as f:
            f.write(content)

    def __encode_rw_keyslot(
        self, keystore_dir: str, ks: KeySlotReadWriteDataT, ks_id: str
    ):
        # serialize flatbuffer
        fbb = flatbuffers.Builder()
        fbb.Finish(ks.Pack(fbb))

        # encrypt it
        content = self.__encrypt(
            self.header2.key.local,
            self.header2.nonce,
            fbb.Output(),
        )

        # write it to file
        with open(os.path.join(keystore_dir, rw_dir, ks_id), "wb") as f:
            f.write(content)

    def __decode_keyslot(self, keystore_dir: str, ks_id: str):
        if isinstance(ks_id, bytes):
            ks_id = ks_id.decode()
        self.__decode_ro_keyslot(keystore_dir, ks_id)
        self.__decode_rw_keyslot(keystore_dir, ks_id)

    def __decode_ro_keyslot(self, keystore_dir: str, ks_id: str):
        with open(os.path.join(keystore_dir, ro_dir, ks_id), "rb") as f:
            encrypted_data = f.read()

            data = self.__decrypt(
                self.header2.key.local,
                self.header2.nonce,
                encrypted_data,
            )

            ks = KeySlotReadOnlyDataT.InitFromObj(KeySlotReadOnlyData.GetRootAs(data))

            self.keyslots_ro.append(ks)

    def __decode_rw_keyslot(self, keystore_dir: str, ks_id: str):
        with open(os.path.join(keystore_dir, rw_dir, ks_id), "rb") as f:
            encrypted_data = f.read()

            data = self.__decrypt(
                self.header2.key.local,
                self.header2.nonce,
                encrypted_data,
            )

            ks = KeySlotReadWriteDataT.InitFromObj(KeySlotReadWriteData.GetRootAs(data))

            self.keyslots_rw.append(ks)

    def __encrypt(self, key: bytes, nonce: bytes, plaintext: bytes) -> bytes:
        c = AESGCM(key)
        return c.encrypt(nonce, plaintext, None)

    def __decrypt(self, key: bytes, nonce: bytes, data: bytes) -> bytes:
        c = AESGCM(key)
        return c.decrypt(nonce, data, None)
