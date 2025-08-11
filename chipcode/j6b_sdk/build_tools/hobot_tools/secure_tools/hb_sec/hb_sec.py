#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import sys
import os
import subprocess
import hashlib
import logging
from cryptography.hazmat.primitives import hashes, serialization
from fastecdsa import curve, ecdsa, keys
from cryptography.hazmat.backends import default_backend
from cryptography.hazmat.primitives.serialization import load_pem_private_key
from cryptography.hazmat.primitives.asymmetric import ec, utils, padding
from cryptography.hazmat.primitives.ciphers.aead import AESGCM


def run_shell(cmdline):
    logging.info(' '.join(cmdline))
    done_proc = subprocess.run(
        cmdline, shell=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if done_proc.returncode != 0:
        logging.error(f"{' '.join(cmdline)} run failed")
        logging.info("\n" + done_proc.stdout.decode('utf-8'))
        raise ValueError(
            f"\"{' '.join(cmdline)}\" run failed, returncode \
                {done_proc.returncode}".replace('\t', '    ')
            .replace('  ', ''))
    logging.info("\n" + done_proc.stdout.decode('utf-8'))
    return done_proc


class ota_pkg_sec(object):
    def __init__(self, key_path):
        # need change for remote secure
        with open(key_path, 'rb') as f:
            self.pkey = load_pem_private_key(f.read(),
                                             password=None,
                                             backend=default_backend())

    def sign(self, data_hash):
        # ota package sign api
        # need change for remote secure
        return self.pkey.sign(data_hash,
                              padding.PKCS1v15(),
                              utils.Prehashed(hashes.SHA256()))


class nor_img_sec(object):
    def encrypt(self, input_file, file_len, algorithm, key,
                iv=None, cmac_file=None) -> bytes:
        # nor img encrypt api
        # no need to change for remote sign,
        # because this code will mov to remote server
        if str.lower(algorithm) == "sm4-gcm":
            try:
                enc_file = input_file + "_enc"
                cmd = [
                    f"hbcrypto {algorithm} enc {input_file} {file_len} \
                    {enc_file} {key} {iv} {cmac_file}"]
                run_shell(cmd)
                with open(enc_file, "rb") as f:
                    enc_date = f.read()
            finally:
                logging.info("encrypt img exit")
                if os.path.exists(enc_file):
                    os.remove(enc_file)
        elif str.lower(algorithm) == "aes256" or \
                str.lower(algorithm) == "aes128":
            try:
                with open(input_file, "rb") as f:
                    data = f.read()
                aesgcm = AESGCM(bytes.fromhex(key))
                enc_date_and_tag = aesgcm.encrypt(bytes.fromhex(iv),
                                                  data, None)
                with open(cmac_file, "wb") as f:
                    f.write(enc_date_and_tag[-16:])
                enc_date = enc_date_and_tag[:-16]
            finally:
                logging.info("encrypt img exit")
        else:
            logging.error("Unsupported algorithm:{}".format(algorithm))
            sys.exit(-1)
        return enc_date

    def decrypt(self, input_file, file_len, algorithm,
                key, iv=None, cmac_file=None) -> bytes:
        # nor img decrypt api
        # no need to change for remote sign,
        # because this code will mov to remote server
        if str.lower(algorithm) == "sm4-gcm":
            try:
                dec_file = input_file + "_dec"
                cmd = [
                    f"hbcrypto {algorithm} dec {input_file} {file_len} \
                    {dec_file} {key} {iv} {cmac_file}"]
                run_shell(cmd)
                with open(dec_file, "rb") as f:
                    dec_date = f.read()
            finally:
                if os.path.exists(dec_file):
                    os.remove(dec_file)
        else:
            logging.error("Unsupported algorithm:{}".format(algorithm))
            sys.exit(-1)
        return dec_date

    def sign(self, data, key_file):
        # sign for code and header of nor img
        # no need to change for remote sign,
        # because this code will mov to remote server
        self.private_key, _ = keys.import_key(key_file)

        data_hash = hashlib.sha256(data).digest()
        r, s = ecdsa.sign(data_hash,
                          self.private_key,
                          curve=curve.P256,
                          prehashed=True)
        return r, s

    def sign_ota(self, data_hash, key_file):
        # need change for remote secure
        # nor img ota sign api
        with open(key_file, "rb") as f:
            pkey = load_pem_private_key(f.read(),
                                        password=None,
                                        backend=default_backend())
        sign = pkey.sign(
            data_hash,
            ec.ECDSA(utils.Prehashed(hashes.SHA256()))
        )
        r, s = utils.decode_dss_signature(sign)

        return r, s


class blk_img_sec(object):
    def __init__(self, key_file):
        # need change for remote secure
        # blk img sec init
        with open(key_file, "r") as f:
            self.pkey = load_pem_private_key(f.read().encode('UTF-8'),
                                             password=None,
                                             backend=default_backend())

    def sign(self, data_hash):
        # need change for remote secure
        # blk img sign
        return self.pkey.sign(data_hash,
                              padding.PKCS1v15(),
                              utils.Prehashed(hashes.SHA256()))

    def publickey(self):
        # need change for remote secure
        # get publickkey from private key
        return self.pkey.public_bytes(
                encoding=serialization.Encoding.DER,
                format=serialization.PublicFormat.SubjectPublicKeyInfo)


class avb_sec(object):
    def sign(self, algorithm_name, key_path, data_hash):
        # need change for remote secure
        # avb img sign
        p = subprocess.Popen(
            ['openssl', 'rsautl', '-sign',
             '-inkey', key_path, '-raw'],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE)
        (pout, perr) = p.communicate(data_hash)
        retcode = p.wait()
        if retcode != 0:
            raise ValueError('Error signing: {}'.format(perr))
        return pout

    def __call__(self, algorithm_name, key_path, signing_file):
        with open(signing_file, 'rb') as fd:
            data_hash = fd.read()

        hash_sign = self.sign(algorithm_name, key_path, data_hash)

        with open(signing_file, 'wb') as fd:
            fd.write(hash_sign)


if __name__ == '__main__':
    if sys.argv[1] == 'avb':
        avb = avb_sec()
        avb(*sys.argv[2:])

