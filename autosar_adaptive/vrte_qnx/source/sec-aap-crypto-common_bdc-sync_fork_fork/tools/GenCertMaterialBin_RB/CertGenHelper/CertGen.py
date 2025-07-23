import datetime
from datetime import timedelta
from dateutil.relativedelta import relativedelta
from enum import Enum
from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import rsa, ec, padding
from cryptography.hazmat.primitives.asymmetric.ed25519 import Ed25519PrivateKey
from cryptography import x509
from cryptography.x509 import ocsp
from cryptography.x509.extensions import ReasonFlags
from cryptography.x509.oid import NameOID
from cryptography.hazmat.backends import default_backend
import os
from os import path
from pprint import pprint

# Experimental Helper Script only.

# keys and certs can be decoded with:
# https://8gwifi.org/PemParserFunctions.jsp
# private key password is the subject name (End_Entity, CA, root)

basepath = path.dirname(__file__)


class AlgId(Enum):
    rsa2048 = 1
    rsa3072 = 2
    secp256r1 = 3
    secp384r1 = 4
    rsa4096 = 5


class HashAlgId(Enum):
    sha256 = 1


def create_certificate(
    isCA,
    subject_name,
    issuer_name,
    own_serial_number,
    CustomOID,
    revoked_serial_number=None,
    create_ocsp_reponse=False,
    ocsp_cert_status=ocsp.OCSPCertStatus.GOOD,
    algId=AlgId.rsa2048,
    hashAlgId=HashAlgId.sha256,
    expired=False,
    not_yet_valid=False,
    wrong_sign=False,
):
    """Create entity's cert, CLR of this entity (if is CA), and OSCP Response (if it is end entity).
    Before an entity's cert can be created, the issuer entity has to be created.
    To create a selfsigned certificate make subject_name = issuer_name

    Keyword arguments:
    isCA -- Whether the certificate can sign certificates. True for every entity but End Entity
    subject_name --
    issuer_name --
    own_serial_number -- unique serial number of certificate
    revoked_serial_number -- serial number to be revoked in this entity's CLR (ignored if isCA is False)
    ocsp_cert_status -- OCSP status in the response to the entity's certificate (ignored if subject == issuer)
    """
    # Generate subject key
    if algId == AlgId.rsa2048:
        subject_key = rsa.generate_private_key(public_exponent=65537, key_size=2048)
    elif algId == AlgId.rsa3072:
        subject_key = rsa.generate_private_key(public_exponent=65537, key_size=3072)
    elif algId == AlgId.rsa4096:
        subject_key = rsa.generate_private_key(public_exponent=65537, key_size=4096)
    elif algId == AlgId.secp256r1:
        subject_key = ec.generate_private_key(ec.SECP256R1())
    elif algId == AlgId.secp384r1:
        subject_key = ec.generate_private_key(ec.SECP384R1())
    else:
        raise ValueError("unsupported algId")

    # Write subject key to disk for safe keeping
    with open(f"{basepath}/own_certificates/{subject_name}_key.pem", "wb") as f:
        f.write(
            subject_key.private_bytes(
                encoding=serialization.Encoding.PEM,
                format=serialization.PrivateFormat.TraditionalOpenSSL,
                encryption_algorithm=serialization.BestAvailableEncryption(
                    bytes(subject_name, encoding="raw_unicode_escape")
                ),
            )
        )

    # issuer key is needed to sign cert
    with open(f"{basepath}/own_certificates/{issuer_name}_key.pem", "rb") as f:
        issuer_key = serialization.load_pem_private_key(
            f.read(),
            password=bytes(issuer_name, encoding="raw_unicode_escape"),
            backend=default_backend(),
        )

    # generate certificate
    # Various details about who we are. For a self-signed certificate the
    # subject and issuer are always the same.
    subject = x509.Name(
        [
            x509.NameAttribute(NameOID.COUNTRY_NAME, "DE"),
            x509.NameAttribute(NameOID.ORGANIZATION_NAME, "XC"),
            x509.NameAttribute(NameOID.COMMON_NAME, subject_name),
        ]
    )
    issuer = x509.Name(
        [
            x509.NameAttribute(NameOID.COUNTRY_NAME, "DE"),
            x509.NameAttribute(NameOID.ORGANIZATION_NAME, "XC"),
            x509.NameAttribute(NameOID.COMMON_NAME, issuer_name),
        ]
    )

    valid_from_time = None
    valid_till_time = None
    if not_yet_valid:
        valid_from_time = datetime.datetime.now().replace(
            hour=0, minute=0, second=0, microsecond=0
        ) + relativedelta(years=10)
    else:
        valid_from_time = datetime.datetime.now().replace(
            hour=0, minute=0, second=0, microsecond=0
        ) - relativedelta(years=10)
    if expired:
        valid_till_time = datetime.datetime.now().replace(
            hour=0, minute=0, second=0, microsecond=0
        ) - relativedelta(years=10)
    else:
        valid_till_time = datetime.datetime.now().replace(
            hour=0, minute=0, second=0, microsecond=0
        ) + relativedelta(years=10)

    cert = (
        x509.CertificateBuilder()
        .subject_name(subject)
        .issuer_name(issuer)
        .public_key(subject_key.public_key())
        .serial_number(own_serial_number)
        .add_extension(
            x509.SubjectAlternativeName(
                [x509.RFC822Name(f"{subject_name}@de.bosch.com")]
            ),
            critical=False,
        )
        .not_valid_before(valid_from_time)
        .not_valid_after(valid_till_time)
    )
    # .add_extension(x509.SubjectKeyIdentifier.from_public_key(subject_key.public_key()), False)

    if isCA:
        cert = cert.add_extension(
            x509.BasicConstraints(ca=isCA, path_length=None), critical=True
        )

    if CustomOID:
        cert = cert.add_extension(
            x509.UnrecognizedExtension(oid=x509.ObjectIdentifier('1.3.6.1.4.1.1.1.1.1'), value=b'\x30\x08\x30\x06\x04\x04\x03\x02\x06\xA0'), critical=False
        ).add_extension(
            x509.UnrecognizedExtension(oid=x509.ObjectIdentifier('1.3.6.1.4.1.1.1.1.2'), value=b'\x30\x05\x30\x03\x02\x01\x03'), critical=False
        ).add_extension(
            x509.UnrecognizedExtension(oid=x509.ObjectIdentifier('1.3.6.1.4.1.1.1.1.3'), value=b'\x01\x01\x01'), critical=False
        ).add_extension(
            x509.UnrecognizedExtension(oid=x509.ObjectIdentifier('1.3.6.1.4.1.1.1.1.4'), value=b'\x05\x00'), critical=False
        ).add_extension(
            x509.UnrecognizedExtension(oid=x509.ObjectIdentifier('1.3.6.1.4.1.1.1.1.5'), value=b'\x13\x04\x74\x65\x73\x74'), critical=False
        ).add_extension(
            x509.UnrecognizedExtension(oid=x509.ObjectIdentifier('1.3.6.1.4.1.1.1.1.6'), value=b'\x0C\x06\xC3\xBC\xC3\xB6\xC3\xA4'), critical=False
        ).add_extension(
            x509.UnrecognizedExtension(oid=x509.ObjectIdentifier('1.3.6.1.4.1.1.1.1.7'), value=b'\x16\x05\x68\x65\x6C\x6C\x6F'), critical=False
        ).add_extension(
            x509.UnrecognizedExtension(oid=x509.ObjectIdentifier('1.3.6.1.4.1.1.1.1.8'), value=b'\x17\x0D\x32\x32\x30\x33\x32\x34\x31\x32\x30\x30\x30\x30\x5A'), critical=False
        ).add_extension(
            x509.UnrecognizedExtension(oid=x509.ObjectIdentifier('1.3.6.1.4.1.1.1.1.9'), value=b'\x03\x03\x06\xD4\x00'), critical=False
        ).add_extension(
            x509.UnrecognizedExtension(oid=x509.ObjectIdentifier('1.3.6.1.4.1.1.1.1.10'), value=b'\x18\x0F\x32\x30\x32\x34\x30\x33\x33\x30\x31\x32\x30\x30\x30\x30\x5A'), critical=False
        )
        # key cert sign & crl sign
        # ).add_extension(x509.KeyUsage(False,False,False,False,False,True,True,False,False), critical=True)
    # else:
    #     # digital_signature=True, content_commitment=True, key_encipherment=True, data_encipherment=True
    #     cert = cert.add_extension(x509.KeyUsage(True,True,True,True,False,False,False,False,False), critical=True)

    # if issuer_name != subject_name:
    #     cert = cert.add_extension(x509.AuthorityKeyIdentifier.from_issuer_public_key(issuer_key.public_key()), False)
    # Sign our certificate with issuer private key
    if hashAlgId == HashAlgId.sha256:
        hashAlgorithm = hashes.SHA256()
    else:
        raise ValueError("unsupported hashAlgId")

    if wrong_sign:
        modified_key = None
        if algId == AlgId.rsa2048:
            modified_key = rsa.generate_private_key(
                public_exponent=65537, key_size=2048
            )
        else:
            raise ValueError("Invalid Sign currently only implemented for RSA2048")
        cert = cert.sign(modified_key, hashAlgorithm)
    else:
        cert = cert.sign(issuer_key, hashAlgorithm)

    # Write certificate to disk
    with open(f"{basepath}/own_certificates/{subject_name}_cert.pem", "wb") as f:
        f.write(cert.public_bytes(serialization.Encoding.PEM))

    with open(f"{basepath}/own_certificates/{subject_name}_cert.der", "wb") as f:
        f.write(cert.public_bytes(serialization.Encoding.DER))

    # generate crl
    if revoked_serial_number is not None and isCA:
        revoked_cert = (
            x509.RevokedCertificateBuilder()
            .serial_number(revoked_serial_number)
            .revocation_date(
                datetime.datetime.now().replace(
                    hour=0, minute=0, second=0, microsecond=0
                )
            )
            .build()
        )

        crl = (
            x509.CertificateRevocationListBuilder()
            .issuer_name(subject)
            .last_update(
                datetime.datetime.now().replace(
                    hour=0, minute=0, second=0, microsecond=0
                )
            )
            .next_update(
                datetime.datetime.now().replace(
                    hour=0, minute=0, second=0, microsecond=0
                )
                + datetime.timedelta(days=1)
            )
            .add_revoked_certificate(revoked_cert)
            .sign(subject_key, hashes.SHA256())
        )

        # Write crl to disk
        with open(f"{basepath}/own_certificates/{subject_name}_crl.pem", "wb") as f:
            f.write(crl.public_bytes(serialization.Encoding.PEM))

    # generate ocsp response, only end entity
    if create_ocsp_reponse and not isCA:
        # issuer cert is needed for creating response
        with open(f"{basepath}/own_certificates/{issuer_name}_cert.pem", "rb") as f:
            issuer = x509.load_pem_x509_certificate(f.read(), default_backend())

        # SHA256 is in this example because while RFC 5019 originally
        # required SHA1 RFC 6960 updates that to SHA256.
        # However, depending on your requirements you may need to use SHA1
        # for compatibility reasons.
        revocation_time = None
        revocation_reason = None
        if ocsp_cert_status != ocsp.OCSPCertStatus.GOOD:
            revocation_time = datetime.datetime.now().replace(
                hour=0, minute=0, second=0, microsecond=0
            )
            revocation_reason = ReasonFlags.key_compromise
        response = (
            ocsp.OCSPResponseBuilder()
            .add_response(
                cert=cert,
                issuer=issuer,
                algorithm=hashes.SHA256(),
                cert_status=ocsp_cert_status,
                this_update=datetime.datetime.now().replace(
                    hour=0, minute=0, second=0, microsecond=0
                ),
                next_update=datetime.datetime.now().replace(
                    hour=0, minute=0, second=0, microsecond=0
                )
                + timedelta(days=1),
                revocation_time=revocation_time,
                revocation_reason=revocation_reason,
            )
            .responder_id(ocsp.OCSPResponderEncoding.HASH, issuer)
            .sign(issuer_key, hashes.SHA256())
        )

        # Write our response out to disk.
        with open(
            f"{basepath}/own_certificates/{subject_name}_ocsp_response.der", "wb"
        ) as f:
            f.write(response.public_bytes(serialization.Encoding.DER))

    return


def sign_data_with_private_key(private_key, msg):
    signature = private_key.sign(bytes(msg), padding.PKCS1v15(), hashes.SHA256())
    return signature


def sign_data_with_private_key_pkcs12(key_file_path, msg):
    private_key = None
    with open(key_file_path, "rb") as f:
        (private_key, _, _) = serialization.pkcs12.load_key_and_certificates(
            f.read(), password=b"password"
        )
    signature = sign_data_with_private_key(private_key, msg)
    with open(f"{key_file_path}_msg.bin", "wb") as f:
        f.write(bytes(msg))
    with open(f"{key_file_path}_sign.bin", "wb") as f:
        f.write(signature)


def sign_data_with_private_key_pem(issuer_name, msg):
    private_key = None
    with open(f"{basepath}/own_certificates/{issuer_name}_key.pem", "rb") as f:
        private_key = serialization.load_pem_private_key(
            f.read(),
            password=bytes(issuer_name, encoding="raw_unicode_escape"),
            backend=default_backend(),
        )

    signature = sign_data_with_private_key(private_key, msg)
    with open(f"{basepath}/own_certificates/{issuer_name}_msg.bin", "wb") as f:
        f.write(bytes(msg))
    with open(f"{basepath}/own_certificates/{issuer_name}_sign.bin", "wb") as f:
        f.write(signature)


os.makedirs(f"{basepath}/own_certificates/", exist_ok=True)
for i in os.listdir(f"{basepath}/own_certificates/"):
    os.remove(f"{basepath}/own_certificates/{i}")

# create_certificate(True,"root","root",1,revoked_serial_number = 10,algId=AlgId.rsa3072, hashAlgId=HashAlgId.sha256)
# create_certificate(True,"CA","root",2,revoked_serial_number = 102,algId=AlgId.rsa3072, hashAlgId=HashAlgId.sha256)
# create_certificate(False,"End_Entity","CA",102, create_ocsp_reponse=False, ocsp_cert_status = ocsp.OCSPCertStatus.GOOD,algId=AlgId.rsa3072, hashAlgId=HashAlgId.sha256)
# create_certificate(True,"root","root",1,revoked_serial_number = 10,algId=AlgId.secp384r1, hashAlgId=HashAlgId.sha256)
# create_certificate(True,"CA","root",2,revoked_serial_number = 102,algId=AlgId.secp384r1, hashAlgId=HashAlgId.sha256)
# create_certificate(False,"End_Entity","CA",102, create_ocsp_reponse=False, ocsp_cert_status = ocsp.OCSPCertStatus.GOOD,algId=AlgId.secp384r1, hashAlgId=HashAlgId.sha256)

# create_certificate(True,"rsa3072root","rsa3072root",1,revoked_serial_number = 10,algId=AlgId.rsa3072, hashAlgId=HashAlgId.sha256)
# create_certificate(False,"rsa3072CA","rsa3072root",2,revoked_serial_number = 10,algId=AlgId.rsa3072, hashAlgId=HashAlgId.sha256)
# sign_data_with_private_key_pem("rsa3072root", [0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F])

# Utillity for NIST provided .p12 key files
# sign_data_with_private_key_pkcs12("GoodCACert.p12", [0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F])

# create_certificate(True,"expiredRoot","expiredRoot",1,revoked_serial_number = 10,algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256, expired=True)
# create_certificate(True,"expiredRootFineIntermediate","expiredRoot",1,revoked_serial_number = 10,algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True,"expiredRootFineEntity","expiredRootFineIntermediate",1,revoked_serial_number = 10,algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)

# create_certificate(True,"notYetValidRoot","notYetValidRoot",1,revoked_serial_number = 10,algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256, not_yet_valid=True)
# create_certificate(True,"notYetValidrootFineIntermediate","notYetValidRoot",1,revoked_serial_number = 10,algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True,"notYetValidRootFineEntity","notYetValidrootFineIntermediate",1,revoked_serial_number = 10,algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)

# create_certificate(True,"invalidSignRoot","invalidSignRoot",1,revoked_serial_number = 10,algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256, wrong_sign=True)
# create_certificate(True,"invalidSignRootFineIntermediate","invalidSignRoot",1,revoked_serial_number = 10,algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True,"invalidSignRootFineEntity","invalidSignRootFineIntermediate",1,revoked_serial_number = 10,algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)

# create_certificate(True,"interIssuerNotMatchingRoot","interIssuerNotMatchingRoot",1,revoked_serial_number = 10,algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True,"interIssuerNotMatchingRootInter","interIssuerNotMatchingRootFineRoot",1,revoked_serial_number = 10,algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True,"interIssuerNotMatchingRootFineEntity","interIssuerNotMatchingRootInter",1,revoked_serial_number = 10,algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)

# create_certificate(True, "rsa4096root", "rsa4096root", 1, revoked_serial_number=12, algId=AlgId.rsa4096, hashAlgId=HashAlgId.sha256)
# create_certificate(True, "rsa4096CA", "rsa4096root", 2, revoked_serial_number=12, algId=AlgId.rsa4096, hashAlgId=HashAlgId.sha256)
# create_certificate(False, "rsa4096EE", "rsa4096CA", 3, revoked_serial_number=12, algId=AlgId.rsa4096, hashAlgId=HashAlgId.sha256)
# sign_data_with_private_key_pem("rsa4096root", [0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F])

# create_certificate(True, "secp256r1root", "secp256r1root", 1, revoked_serial_number=13, algId=AlgId.secp256r1, hashAlgId=HashAlgId.sha256)
# create_certificate(True, "secp256r1CA", "secp256r1root", 2, revoked_serial_number=13, algId=AlgId.secp256r1, hashAlgId=HashAlgId.sha256)
# create_certificate(False, "secp256r1EE", "secp256r1CA", 3, revoked_serial_number=13, algId=AlgId.secp256r1, hashAlgId=HashAlgId.sha256)

# create_certificate(True, "MachineRoot_2048", "MachineRoot_2048", 1, revoked_serial_number=11, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True, "ICA_2048", "MachineRoot_2048", 2, revoked_serial_number=12, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True, "EE_2048", "ICA_2048", 3, revoked_serial_number=13, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)

# create_certificate(True, "RootCA", "RootCA", 1, revoked_serial_number=9, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True, "GoodICA", "RootCA", 2, revoked_serial_number=10, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True, "BadSignICA", "RootCA", 3, revoked_serial_number=11, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256, wrong_sign=True)
# create_certificate(True, "EndEntity", "GoodICA", 4, revoked_serial_number=12, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True, "BadSignEndEntity", "GoodICA", 5, revoked_serial_number=13, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256, wrong_sign=True)


# create_certificate(True, "ExtensionParserRoot", "ExtensionParserRoot", 1, False, revoked_serial_number=11, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True, "ExtensionParserICA", "ExtensionParserRoot", 2, False, revoked_serial_number=12, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True, "ExtensionParserEE", "ExtensionParserICA", 3, True, revoked_serial_number=13, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True, "ExtensionParserBadEE", "ExtensionParserICA", 4, True, revoked_serial_number=14, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256, wrong_sign=True)
# create_certificate(True, "ExtensionParserAfterDateEE", "ExtensionParserICA", 5, True, revoked_serial_number=15, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256,expired=True)
# create_certificate(True, "ExtensionParserBadSign_ExpireDateEE", "ExtensionParserICA", 6, True, revoked_serial_number=16, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256,expired=True, wrong_sign=True)

# create_certificate(True, "ExtensionParserexpireRoot", "ExtensionParserexpireRoot", 7, True, revoked_serial_number=11, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256,expired=True)

# create_certificate(True, "ExtensionParserExpireICAExpireRoot", "ExtensionParserexpireRoot", 8, True, revoked_serial_number=12, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256,expired=True)
# create_certificate(True, "ExtensionParserExpireICAGoodRoot", "ExtensionParserRoot", 9, True, revoked_serial_number=12, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256,expired=True)
# create_certificate(True, "ExtensionParserGoodICAExpireRoot", "ExtensionParserexpireRoot", 10, True, revoked_serial_number=12, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)

# create_certificate(True, "ExtensionParserGoodEEGoodICAExpireRoot", "ExtensionParserGoodICAExpireRoot", 11, True, revoked_serial_number=13, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True, "ExtensionParserExpireEEExpireICAExpireRoot", "ExtensionParserExpireICAExpireRoot", 12, True, revoked_serial_number=14, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256,expired=True)
# create_certificate(True, "ExtensionParserGoodEEExpireICAGoodRoot", "ExtensionParserExpireICAGoodRoot", 13, True, revoked_serial_number=13, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True, "ExtensionParserGoodEEExpireICAExpireRoot", "ExtensionParserExpireICAExpireRoot", 12, True, revoked_serial_number=14, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)
# create_certificate(True, "ExtensionParserExpireEEExpireICAGoodRoot", "ExtensionParserExpireICAGoodRoot", 14, True, revoked_serial_number=13, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256,expired=True)
# create_certificate(True, "ExtensionParserExpireEEGoodICAExpireRoot", "ExtensionParserGoodICAExpireRoot", 15, True, revoked_serial_number=13, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256,expired=True)

#create_certificate(True, "ParseCustomExtension", "ParseCustomExtension", 1, True, revoked_serial_number=11, algId=AlgId.rsa2048, hashAlgId=HashAlgId.sha256)