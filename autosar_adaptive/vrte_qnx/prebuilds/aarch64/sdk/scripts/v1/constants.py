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

from enum import Enum, unique
from collections import OrderedDict


### START SW pkg format ###

@unique
class CompressionFlag(Enum):
    """ Block - Compression Flag """
    NOT_COMPRESSED = 0x0000
    COMPRESSED = 0x0001


@unique
class CompressionAlgo(Enum):
    """ BIT Entry - Compression Algorithm """
    NONE = 0x0000
    ZLIB = 0x0001


@unique
class CompressionType(Enum):
    """ BIT Entry - Compression Type """
    NO_COMPRESSION = 0x0000
    COMPRESSED_CHUNKS = 0x0001
    COMPRESSED_WHOLE = 0x0002


@unique
class RecordId(Enum):
    """ BIT Entry - Identification of the record """
    UCM_SOFTWARE_MANIFEST = 0x0003  #
    UCM_SOFTWARE_PACKAGE_APPLICATION = 0x0005
    UCM_SOFTWARE_PACKAGE_BINARY_IMAGE = 0x0007


@unique
class HashType(Enum):
    """ AuthBlock - Block Hash Type """
    CRC32 = 0x0000
    SHA256 = 0x02FC


@unique
class VendorTag(Enum):
    """ AuthBlock - Vendor Tag """
    V0 = 0


@unique
class ContainerFormatVersion(Enum):
    """ AuthBlock - Container Format Version """
    X0306 = 0x0306


### END sw pkg format ###

@unique
class HashSize(Enum):
    """ AuthBlock - Hash Type"""
    SHA256 = 32


@unique
class CertFormat(Enum):
    Der = 0,
    Pem = 1


@unique
class SignatureType(Enum):
    RSA2048 = 0
    SECP256R1 = 1


@unique
class SignatureSize(Enum):
    """ AuthBlock Block - Block Signature Size """
    RSA2048 = 256
    SECP256R1 = 64


### START software cluster parameters ###

@unique
class ArtifactType(Enum):
    """ Artefact Type """
    ARCHIVE_TAR = 'Archive_TAR'
    IMAGE = 'Image'
    IMAGE_XDELTA = 'Image_Xdelta'
    IMAGE_EDELTA = 'Image_Edelta'
    IMAGE_ZIP = 'Image_Zip'


### END software cluster parameters ###

CompAlgoMapping = OrderedDict([
    ('none', CompressionAlgo.NONE.value),
    ('zlib', CompressionAlgo.ZLIB.value),
])

ContainerFormatVersionMapping = OrderedDict([
    ('0x0306', ContainerFormatVersion.X0306.value),
])

SignatureTypeMapping = OrderedDict([
    ('SECP256R1', SignatureType.SECP256R1.value),
    ('RSA2048', SignatureType.RSA2048.value),
])

HashTypeMapping = OrderedDict([
    ('SHA256', HashType.SHA256.value)
])

UpdateTypeMapping = OrderedDict([
    ('Image', RecordId.UCM_SOFTWARE_PACKAGE_BINARY_IMAGE.value),
    ('Application', RecordId.UCM_SOFTWARE_PACKAGE_APPLICATION.value),
])
