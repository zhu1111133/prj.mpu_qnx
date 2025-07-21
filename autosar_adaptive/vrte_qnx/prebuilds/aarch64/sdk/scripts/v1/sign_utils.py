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

import logging
from cryptography.hazmat.primitives.asymmetric.utils import decode_dss_signature, encode_dss_signature
from typing import Tuple
from constants import SignatureType, SignatureSize

logger = logging.getLogger(__name__)


# def der_decode_old(signature: bytes) -> bytes:
#     # DER decode
#     decoder = asn1.Decoder()
#     decoder.start(signature)
#     tag, value = decoder.read()
#     sig = list(value.hex())
#
#     lower = (int(sig[2], 16) << 4) | (int(sig[3], 16))
#     lower = (lower * 2) + 4
#     upper = (int(sig[lower + 2], 16) << 4) | (int(sig[lower + 3], 16))
#     if upper > 32:
#         del sig[lower + 5]
#         del sig[lower + 4]
#     del sig[lower + 3]
#     del sig[lower + 2]
#     del sig[lower + 1]
#     del sig[lower + 0]
#
#     lower = (int(sig[2], 16) << 4) | (int(sig[3], 16))
#     if lower > 32:
#         del sig[5]
#         del sig[4]
#     del sig[3]
#     del sig[2]
#     del sig[1]
#     del sig[0]
#     sig_s = "".join(sig)
#
#     logger.debug(f"Encoded Signature length: {len(value.hex())} bytes\n"
#                  f"Encoded Signature: {value.hex()}\n"
#                  f"Decoded signature size: {len(sig_s)} bytes\n"
#                  f"Decoded signature:\n{sig_s}\n")
#     return sig_s.encode('utf-8')

def der_decode(signature: bytes) -> bytes:
    """ From DER signature return concatenated r and s as bytes in network byte order"""

    r, s = decode_dss_signature(signature)

    r_bytes = r.to_bytes(32, 'big')
    s_bytes = s.to_bytes(32, 'big')
    logger.debug(f"r hex is: {r_bytes.hex()}\n"
                 f"s hex is: {s_bytes.hex()}\n")
    decoded_signature = r_bytes + s_bytes
    logger.debug(f"Decoded signature size: {len(decoded_signature)} bytes\n"
                 f"Decoded signature:\n{decoded_signature.hex()}\n")

    return decoded_signature


def der_encode(signature: bytes) -> bytes:
    """ extract r and s from bytes and produces the DER packaged signature """

    r_bytes = signature[:32]
    s_bytes = signature[32:]

    r = int.from_bytes(r_bytes, 'big')
    s = int.from_bytes(s_bytes, 'big')

    logger.debug(f"r hex is: {r:x}\n"
                 f"s hex is: {s:x}\n")

    der_signature = encode_dss_signature(r, s)
    logger.debug(f"r int is: {r}\n"
                 f"s int is: {s}\n"
                 f"Encoded DER signature length is: {len(der_signature)}\n"
                 f"Encoded DER signature is:\n{der_signature.hex()}\n")
    return der_signature


def validate_and_extract(signature: bytes, signature_type: SignatureType) -> Tuple[bytes, bool]:
    """ extract signature from der container (if needed) and then compares the signature size to the expected one """

    if signature_type.name not in [e.name for e in SignatureSize]:
        logger.error(f"Could not find a size value for signature type {signature_type.name}")
        return b'', False

    if signature_type.value == SignatureType.RSA2048.value:
        raw_signature = signature
    elif signature_type.value == SignatureType.SECP256R1.value:
        raw_signature = der_decode(signature)
    else:
        logger.error(f"Signature type {signature_type.name} is not supported!")
        return b'', False

    if len(raw_signature) != SignatureSize[signature_type.name].value:
        logger.error(f"Signature size mismatch, expected size for {signature_type.name} is "
                     f"{SignatureSize[signature_type.name].value} bytes actual size is {len(raw_signature)} bytes")
        return b'', False

    return raw_signature, True
