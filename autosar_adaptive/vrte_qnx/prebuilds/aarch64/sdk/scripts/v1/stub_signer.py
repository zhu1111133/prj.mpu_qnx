#!/usr/bin/python3

## =============================================================================
## Copyright (c) 2024 by ETAS GmbH. All rights reserved.
##
## The reproduction, distribution and utilization of this document as well as
## the communication of its contents to others without explicit authorization
## is prohibited. Offenders will be held liable for the payment of damages.
##
## All rights reserved in the event of the grant of a patent,
## utility model or design.
## =============================================================================

from constants import SignatureType, HashType, HashSize, CertFormat
from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives import serialization
from cryptography.hazmat.primitives.asymmetric import padding
from cryptography.hazmat.primitives.asymmetric.utils import Prehashed
from cryptography.hazmat.primitives.asymmetric.ec import ECDSA
from cryptography.hazmat.backends import default_backend
from cryptography.x509 import load_der_x509_certificate
from cryptography.x509 import load_pem_x509_certificates
from enum import Enum
import shutil
from pathlib import Path
from typing import Callable, Dict
import argparse
import logging
import sign_utils

logger = logging.getLogger(__name__)
stub_signer_dir = Path(__file__).resolve().parent


class StubSigner:

    hashers: Dict[int, hashes.HashAlgorithm] = {
        HashType.SHA256.value: hashes.SHA256()
    }

    private_keys: Dict[int, str] = {
        SignatureType.RSA2048.value: str(stub_signer_dir.joinpath('test_keys/RSA2048/test_private_key_rsa2048.der')),
        SignatureType.SECP256R1.value: str(
            stub_signer_dir.joinpath('test_keys/SECP256R1/test_private_key_secp256r1.der')),
    }

    certificates: Dict[int, str] = {
        SignatureType.RSA2048.value: str(stub_signer_dir.joinpath('test_keys/RSA2048/test_cert_rsa2048.der')),
        SignatureType.SECP256R1.value: str(stub_signer_dir.joinpath('test_keys/SECP256R1/test_cert_secp256r1.der')),
    }

    certificate_chains: Dict[int, str] = {
        SignatureType.RSA2048.value: str(stub_signer_dir.joinpath('test_keys/RSA2048/test_chain_rsa2048.pem')),
        SignatureType.SECP256R1.value: str(stub_signer_dir.joinpath('test_keys/SECP256R1/test_chain_secp256r1.pem')),
    }

    def __init__(self, signature_type: SignatureType, hash_type: HashType, cert_format: CertFormat, cert_path: str = "", priv_key_path: str = ""):
        self.sign_functions: Dict[int, Callable[[bytes], bytes]] = {
            SignatureType.RSA2048.value: self._sign_rsa,
            SignatureType.SECP256R1.value: self._sign_ec,
        }
        self.verify_functions: Dict[int, Callable[[bytes, bytes, bytes, CertFormat], bool]] = {
            SignatureType.RSA2048.value: self._verify_rsa,
            SignatureType.SECP256R1.value: self._verify_ec,
        }
        if hash_type.value not in self.hashers.keys():
            raise RuntimeError("Hash type not supported!")
        if (signature_type.value not in self.private_keys.keys()
                or signature_type.value not in self.certificates.keys()
                or signature_type.value not in self.certificate_chains.keys()
                or signature_type.value not in self.sign_functions.keys()
                or signature_type.value not in self.verify_functions.keys()):
            raise RuntimeError("Signature type not supported!")
        self.hash_type: HashType = hash_type
        self.signature_type: SignatureType = signature_type
        self.private_key: Path = Path(self.private_keys[signature_type.value])
        self.certificate_file: Path = Path(self.certificates[signature_type.value])
        self.certificate_chain_file: Path = Path(self.certificate_chains[signature_type.value])
        self.cert_format: CertFormat = cert_format
        
        if cert_path:
            if Path(cert_path).is_file():
                if cert_format == CertFormat.Der:
                    self.certificate_file = Path(cert_path)
                else:
                    self.certificate_chain_file = Path(cert_path)

        if priv_key_path:
            if Path(priv_key_path).is_file():
                self.private_key = Path(priv_key_path)
        
        logger.debug(f"Certificate file is {self.certificate_file}")
        logger.debug(f"Certificate chain file is {self.certificate_chain_file}")
        logger.debug(f"Private key file is {self.private_key}")

        if not self.private_key.is_file():
            raise RuntimeError(f"Could not find private key: {self.private_key}")

        if self.cert_format == CertFormat.Pem:
            if not self.certificate_chain_file.is_file():
                raise RuntimeError(f"Could not find certificate chain: {self.certificate_chain_file}")

        else:
            if not self.certificate_file.is_file():
                raise RuntimeError(f"Could not find certificate: {self.certificate_file}")

        with open(self.private_key, 'rb') as fd_pkey:
            private_key_data = fd_pkey.read()
        self.signer = serialization.load_der_private_key(
            private_key_data,
            password=None,
            backend=default_backend()
        )

    def verify(self, signature: bytes, digest: bytes, certificate_data: bytes, format: CertFormat) -> bool:
        return self.verify_functions[self.signature_type.value](signature, digest, certificate_data, format)

    def sign(self, data: bytes) -> bytes:
        return self.sign_functions[self.signature_type.value](data)

    def _sign_rsa(self, data: bytes) -> bytes:
        return self.signer.sign(
            data[:HashSize.SHA256.value],
            padding.PKCS1v15(),
            Prehashed(self.hashers[self.hash_type.value])
        )

    def _sign_ec(self, data: bytes) -> bytes:
        der_signature = self.signer.sign(
            data[:HashSize.SHA256.value],
            ECDSA(Prehashed(self.hashers[self.hash_type.value]))
        )
        return sign_utils.der_decode(der_signature)

    def _verify_rsa(self, signature: bytes, digest: bytes, certificate_data: bytes, format: CertFormat) -> bool:
        try:
            if format == CertFormat.Pem:
                certs = load_pem_x509_certificates(certificate_data)
                public_key = certs[0].public_key()
            else:
                public_key = load_der_x509_certificate(certificate_data).public_key()

            public_key.verify(
                signature,
                digest[:HashSize.SHA256.value],
                padding.PKCS1v15(),
                Prehashed(self.hashers[self.hash_type.value])
            )
        except Exception as e:
            logger.debug(repr(e))
            return False
        return True

    def _verify_ec(self, signature: bytes, digest: bytes, certificate_data: bytes, format: CertFormat) -> bool:
        try:
            if format == CertFormat.Pem:
                certs = load_pem_x509_certificates(certificate_data)
                public_key = certs[0].public_key()
            else:
                public_key = load_der_x509_certificate(certificate_data).public_key()

            public_key.verify(
                sign_utils.der_encode(signature),
                digest[:HashSize.SHA256.value],
                ECDSA(Prehashed(self.hashers[self.hash_type.value]))
            )
        except Exception as e:
            logger.debug(repr(e))
            return False
        return True


if __name__ == "__main__":

    logging.basicConfig(format='%(asctime)s,%(msecs)03d %(levelname)-8s [%(filename)s:%(lineno)d:%(funcName)s] %(message)s',
                        datefmt='%Y-%m-%d:%H:%M:%S',
                        level=logging.WARNING)

    logger = logging.getLogger(__name__)

    parser = argparse.ArgumentParser(
        description="Analyze the provided swpkg.bin file")

    parser.add_argument('-s', '--signature', type=str, help="Signature type", required=True)
    parser.add_argument('-d', '--hash', type=str, help="Hash type", required=True)
    parser.add_argument('-o', '--output-dir', type=str, help="Hash type", required=True)
    parser.add_argument('-p', '--pem', help="Certificate type", required=False, action='store_true')
    parser.add_argument('-c', '--certificate', type=Path, help="Certificate Path", required=False, default="")
    parser.add_argument('-k', '--private-key', type=Path, help="Private Key Path", required=False, default="")

    args = parser.parse_args()

    out_dir = Path(args.output_dir)
    digest_file = out_dir.joinpath('digest.bin')
    signature_file = out_dir.joinpath('signature.der')
    certificate_file = out_dir.joinpath('leaf_certificate.der')
    certificate_chain_file = out_dir.joinpath('certificate_chain.pem')
    cert_format: CertFormat = CertFormat.Der
    if args.pem:
        cert_format = CertFormat.Pem

    if not out_dir.is_dir():
        raise RuntimeError(f"Could not find {args.config}")

    if not digest_file.is_file():
        raise RuntimeError(f"could not find digest to be signed in {args.output_dir}")

    with open(digest_file, 'rb') as fd:
        digest_data = fd.read()

    signer = StubSigner(SignatureType[args.signature], HashType[args.hash], cert_format, args.certificate, args.private_key)
    with open(signature_file, 'wb') as fd:
        raw_signature = signer.sign(digest_data)
        if signer.signature_type.value == SignatureType.RSA2048.value:
            fd.write(raw_signature)
        elif signer.signature_type.value == SignatureType.SECP256R1.value:
            fd.write(sign_utils.der_encode(raw_signature))

    if cert_format == CertFormat.Der:
        # copy certificate in output folder
        shutil.copy(signer.certificate_file, certificate_file)
        logger.debug(f"Signature written to {signature_file}, "
                     f"certificate {signer.certificate_file} copied to {certificate_file}")
    else:
        shutil.copy(signer.certificate_chain_file, certificate_chain_file)
        logger.debug(f"Signature written to {signature_file}, "
                     f"certificate {signer.certificate_chain_file} copied to {certificate_chain_file}")
