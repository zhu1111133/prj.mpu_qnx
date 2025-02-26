# *********************************************************************************************************************
#   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#  | | / / _ \/_  __/ __/
#  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as well as the
#  |___/_/|_| /_/ /___/          communication of its contents to others without explicit authorization is prohibited.
#                                Offenders will be held liable for the payment of damages.
#                                All rights reserved in the event of the grant of a patent, utility model or design.

# *********************************************************************************************************************
# / @file      jsonbinmap_v0.py
# / @brief     file containing functions to serialize json to bin for metadata version 0
# / @author    VRTE security team
# / @copyright 2021
# /

import json
from jsonschema import validate, RefResolver

# public functions

# bin serialization for PersistentStorageHeaderType
#
# Parameters:
#  value        dictionary containing the entire configuration file for a key object
#  endianess    'little' or 'big'
#  startaddress start address to allocate the block (for alignment calculation)
# Return:
#  [0]          byte array containing structure in bin format, including padding
#  [1]          byte array length, including padding

def PersistentStorageHeaderType(value, endianess, startaddress):
    returnarray = bytearray()
    subarray = bytearray()
    subsize = 0
    addressarray = startaddress

    subarray, subsize = _mMetadataVersionNumber(
        value['PersistentStorageHeaderType']['mMetadataVersionNumber'], endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    subarray, subsize = _mObjectEncoding(
        value['PersistentStorageHeaderType']['mObjectEncoding'], endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    subarray, subsize = _mExportAllowed(
        value['PersistentStorageHeaderType']['mExportAllowed'], endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    subarray, subsize = _mUpdateCounter(0, endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    subarray, subsize = _mSkekEnabled(0, endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    subarray, subsize = _mSkekReference(0, endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    subarray, subsize = _mSkekIv(0, endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    return returnarray, addressarray-startaddress

# bin serialization for PersistentStoragePayloadPropertiesType
#
# Parameters:
#  value        dictionary containing the entire configuration file for a key object
#  endianess    'little' or 'big'
#  startaddress start address to allocate the block (for alignment calculation)
# Return:
#  [0]          byte array containing structure in bin format, including padding
#  [1]          byte array length, including padding

def PersistentStoragePayloadPropertiesType(value, endianess, startaddress):
    returnarray = bytearray()
    subarray = bytearray()
    subsize = 0
    addressarray = startaddress

    # object size is not an input parameter, we calculate it from payload data
    subarray, subsize = _mObjectSize(
        value['PersistentStoragePayloadData'], endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    # payload size is not an input parameter, we calculate it from payload data
    subarray, subsize = _mPayloadSize(
        value['PersistentStoragePayloadData'], endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    subarray, subsize = _mAlgId(
        value['PersistentStoragePayloadPropertiesType']['mAlgId'], endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    subarray, subsize = _mContentAllowedUsage(
        value['PersistentStoragePayloadPropertiesType']['mContentAllowedUsage'], endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    subarray, subsize = _mObjectType(
        value['PersistentStoragePayloadPropertiesType']['mObjectType'], endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    subarray, subsize = _mObjectUid(
        value['PersistentStoragePayloadPropertiesType']['mObjectUid'], endianess, addressarray)  # todo
    returnarray.extend(subarray)
    addressarray += subsize

    return returnarray, addressarray-startaddress

# bin serialization for PersistentStoragePayloadData
#
# Parameters:
#  value        dictionary containing the entire configuration file for a key object
#  endianess    'little' or 'big'
#  startaddress start address to allocate the block (for alignment calculation)
# Return:
#  [0]          byte array containing structure in bin format, including padding
#  [1]          byte array length, including padding

def PersistentStoragePayloadData(value, endianess, startaddress):
    # uint8 array does not need paddding
    payload = bytearray.fromhex(value['PersistentStoragePayloadData'])
    return payload, len(payload)


# dictionary providing the function to be called to serialize a certain structure
FUNC_MAP = {
    'PersistentStorageHeaderType': PersistentStorageHeaderType,
    'PersistentStoragePayloadPropertiesType': PersistentStoragePayloadPropertiesType,
    'PersistentStoragePayloadData': PersistentStoragePayloadData
}

# private functions

# bin serialization functions for each fields in every structure
#
# Parameters:
#  value        dictionary containing the entire configuration file for a key object
#  endianess    'little' or 'big'
#  startaddress start address to allocate the block (for alignment calculation)
# Return:
#  [0]          byte array containing structure in bin format, including padding
#  [1]          byte array length, including padding


# PersistentStorageHeaderType

def _mMetadataVersionNumber(value, endianess, startaddress):
    padding = _padding(startaddress, 4)
    return padding[0] + value.to_bytes(4, endianess), padding[1] + 4


def _mObjectEncoding(value, endianess, startaddress):
    padding = _padding(startaddress, 4)
    with open('MetadataV0/vrte_sec_resource_schema_v0.json', 'r') as f:
        schema_data = f.read()

    schema = json.loads(schema_data)
    enumIndex = schema['$defs']['PersistentStorageHeaderType']['properties']['mObjectEncoding']['enum'].index(
        value)

    return padding[0] + enumIndex.to_bytes(4, endianess), padding[1] + 4


def _mExportAllowed(value, endianess, startaddress):
    padding = _padding(startaddress, 4)
    return padding[0] + value.to_bytes(4, endianess), padding[1] + 4


def _mUpdateCounter(value, endianess, startaddress):
    padding = _padding(startaddress, 4)
    return padding[0] + value.to_bytes(4, endianess), padding[1] + 4


def _mSkekEnabled(value, endianess, startaddress):
    padding = _padding(startaddress, 4)
    return padding[0] + value.to_bytes(4, endianess), padding[1] + 4


def _mSkekReference(value, endianess, startaddress):
    # this is a placeholder: return 3 x 64-bits
    # std::uint64_t mQwordMs = 0u;
    # std::uint64_t mQwordLs = 0u;
    # std::uint64_t mVersionStamp = 0ULL;

    padding = _padding(startaddress, 8)
    return padding[0] + value.to_bytes(24, endianess), padding[1] + 24


def _mSkekIv(value, endianess, startaddress):
    # this is a placeholder: return empty array of 16 bytes
    # uint8 array does not need paddding
    return bytearray(b'\x00') * 16, 16

# PersistentStoragePayloadPropertiesType


def _mObjectSize(value, endianess, startaddress):
    padding = _padding(startaddress, 8)
    # integer division by two
    size = len(value) // 2
    # size_t consumes 64-bits in qnx http://www.qnx.com/developers/docs/7.0.0/#com.qnx.doc.qnxsdp.migration/topic/data_types.html
    return padding[0] + size.to_bytes(8, endianess), padding[1] + 8

def _mPayloadSize(value, endianess, startaddress):
    padding = _padding(startaddress, 8)
    # integer division by two
    size = len(value) // 2
    # size_t consumes 64-bits in qnx http://www.qnx.com/developers/docs/7.0.0/#com.qnx.doc.qnxsdp.migration/topic/data_types.html
    return padding[0] + size.to_bytes(8, endianess), padding[1] + 8

def _mAlgId(value, endianess, startaddress):
    padding = _padding(startaddress, 8)
    with open('MetadataV0/vrte_sec_resource_schema_v0.json', 'r') as f:
        schema_data = f.read()

    schema = json.loads(schema_data)
    enumIndex = schema['$defs']['PersistentStoragePayloadPropertiesType']['properties']['mAlgId']['enum'].index(
        value)

    return padding[0] + enumIndex.to_bytes(8, endianess), padding[1] + 8


def _mContentAllowedUsage(value, endianess, startaddress):
    padding = _padding(startaddress, 4)

    mask = 0x00000000

    # ignore non-existing fields, set existing fields being set
    if 'kAllowDataEncryption' in value and value['kAllowDataEncryption']:
        mask |= 0x0001

    if 'kAllowDataDecryption' in value and value['kAllowDataDecryption']:
        mask |= 0x0002

    if 'kAllowSignature' in value and value['kAllowSignature']:
        mask |= 0x0004

    if 'kAllowVerification' in value and value['kAllowVerification']:
        mask |= 0x0008

    if 'kAllowKeyAgreement' in value and value['kAllowKeyAgreement']:
        mask |= 0x0010

    if 'kAllowKeyDiversify' in value and value['kAllowKeyDiversify']:
        mask |= 0x0020

    if 'kAllowRngInit' in value and value['kAllowRngInit']:
        mask |= 0x0040

    if 'kAllowKdfMaterial' in value and value['kAllowKdfMaterial']:
        mask |= 0x0080

    if 'kAllowKeyExporting' in value and value['kAllowKeyExporting']:
        mask |= 0x0100

    if 'kAllowKeyImporting' in value and value['kAllowKeyImporting']:
        mask |= 0x0200

    if 'kAllowExport' in value and value['kAllowExport']:
        mask |= 0x0400
		
    if 'kAllowExactModeOnly' in value and value['kAllowExactModeOnly']:
        mask |= 0x8000

    if 'kAllowDerivedDataEncryption' in value and value['kAllowDerivedDataEncryption']:
        mask |= (0x0001 << 16)

    if 'kAllowDerivedDataDecryption' in value and value['kAllowDerivedDataDecryption']:
        mask |= (0x0002 << 16)

    if 'kAllowDerivedSignature' in value and value['kAllowDerivedSignature']:
        mask |= (0x0004 << 16)

    if 'kAllowDerivedVerification' in value and value['kAllowDerivedVerification']:
        mask |= (0x0008 << 16)

    if 'kAllowDerivedKeyDiversify' in value and value['kAllowDerivedKeyDiversify']:
        mask |= (0x0020 << 16)

    if 'kAllowDerivedRngInit' in value and value['kAllowDerivedRngInit']:
        mask |= (0x0040 << 16)

    if 'kAllowDerivedKdfMaterial' in value and value['kAllowDerivedKdfMaterial']:
        mask |= (0x0080 << 16)

    if 'kAllowDerivedKeyExporting' in value and value['kAllowDerivedKeyExporting']:
        mask |= (0x0100 << 16)

    if 'kAllowDerivedKeyImporting' in value and value['kAllowDerivedKeyImporting']:
        mask |= (0x0200 << 16)

    if 'kAllowDerivedExactModeOnly' in value and value['kAllowDerivedExactModeOnly']:
        mask |= (0x8000 << 16)

    return padding[0] + mask.to_bytes(4, endianess), padding[1] + 4


def _mObjectType(value, endianess, startaddress):
    padding = _padding(startaddress, 4)
    with open('MetadataV0/vrte_sec_resource_schema_v0.json', 'r') as f:
        schema_data = f.read()

    schema = json.loads(schema_data)
    enumIndex = schema['$defs']['PersistentStoragePayloadPropertiesType']['properties']['mObjectType']['enum'].index(
        value)

    return padding[0] + enumIndex.to_bytes(4, endianess), padding[1] + 4


def _mObjectUid(value, endianess, startaddress):
    padding = _padding(startaddress, 8)
    returnarray = bytearray()

    returnarray.extend(value['mGeneratorUid']
                       ['mQwordLs'].to_bytes(8, endianess))
    returnarray.extend(value['mGeneratorUid']
                       ['mQwordMs'].to_bytes(8, endianess))
    returnarray.extend(value['mVersionStamp'].to_bytes(8, endianess))

    return padding[0] + returnarray, padding[1] + 24

# helpers

# calculate the needed padding to allocate a variable of a certain length on a certain address
#
# Parameters:
#  startaddress address where the variable needs to be allocated
#  datalength   length of the variable to be allocated
# Return:
#  [0]          byte array containing the padding
#  [1]          length of the padding

def _padding(startaddress, datalength):
    paddinglength = 0 if (startaddress % datalength == 0) else (
        datalength - startaddress % datalength)
    return bytearray(paddinglength), paddinglength
