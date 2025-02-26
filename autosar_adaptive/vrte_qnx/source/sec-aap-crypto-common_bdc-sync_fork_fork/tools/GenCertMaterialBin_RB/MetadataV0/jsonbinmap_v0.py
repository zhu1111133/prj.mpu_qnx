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
        value['PersistentStorageHeaderType']['metadataVersionNumber'], endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    subarray, subsize = _mCertificateEncoding(
        value['PersistentStorageHeaderType']['certificateEncoding'], endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    subarray, subsize = _mExportAllowed(
        value['PersistentStorageHeaderType']['exportAllowed'], endianess, addressarray)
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

    # certificate size is not an input parameter, we calculate it from payload data
    subarray, subsize = _mCertificateSize(
        value['PersistentStoragePayloadData']['payloadData'], endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    subarray, subsize = _mCertificateType(
        value['PersistentStoragePayloadPropertiesType']['certificateType'], endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    subarray, subsize = _mIsRoot(
        value['PersistentStoragePayloadPropertiesType']['isRoot'], endianess, addressarray)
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
    returnarray = bytearray()
    subarray = bytearray()
    subsize = 0
    addressarray = startaddress

    subarray, subsize = _mPayloadData(value['PersistentStoragePayloadData']['payloadData'],endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    return returnarray, addressarray-startaddress

# bin serialization for PersistentStorageFooterType
#
# Parameters:
#  value        dictionary containing the entire configuration file for a key object
#  endianess    'little' or 'big'
#  startaddress start address to allocate the block (for alignment calculation)
# Return:
#  [0]          byte array containing structure in bin format, including padding
#  [1]          byte array length, including padding


def PersistentStorageFooterType(value, endianess, startaddress):
    returnarray = bytearray()
    subarray = bytearray()
    subsize = 0
    addressarray = startaddress

    subarray, subsize = _mCmac(endianess, addressarray)
    returnarray.extend(subarray)
    addressarray += subsize

    return returnarray, addressarray-startaddress

# dictionary providing the function to be called to serialize a certain structure
FUNC_MAP = {
    'PersistentStorageHeaderType': PersistentStorageHeaderType,
    'PersistentStoragePayloadPropertiesType': PersistentStoragePayloadPropertiesType,
    'PersistentStoragePayloadData': PersistentStoragePayloadData,
    'PersistentStorageFooterType': PersistentStorageFooterType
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


def _mCertificateEncoding(value, endianess, startaddress):
    padding = _padding(startaddress, 4)
    with open('MetadataV0/vrte_sec_certificate_schema_v0.json', 'r') as f:
        schema_data = f.read()

    schema = json.loads(schema_data)
    enumIndex = schema['$defs']['PersistentStorageHeaderType']['properties']['certificateEncoding']['enum'].index(
        value)

    return padding[0] + enumIndex.to_bytes(4, endianess), padding[1] + 4


def _mExportAllowed(value, endianess, startaddress):
    padding = _padding(startaddress, 4)
    return padding[0] + value.to_bytes(4, endianess), padding[1] + 4


# PersistentStoragePayloadPropertiesType
def _mCertificateSize(value, endianess, startaddress):
    padding = _padding(startaddress, 8)
    # integer division by two
    size = len(value) // 2
    # size_t consumes 64-bits in qnx http://www.qnx.com/developers/docs/7.0.0/#com.qnx.doc.qnxsdp.migration/topic/data_types.html
    return padding[0] + size.to_bytes(8, endianess), padding[1] + 8


def _mCertificateType(value, endianess, startaddress):
    padding = _padding(startaddress, 4)
    with open('MetadataV0/vrte_sec_certificate_schema_v0.json', 'r') as f:
        schema_data = f.read()

    schema = json.loads(schema_data)
    enumIndex = schema['$defs']['PersistentStoragePayloadPropertiesType']['properties']['certificateType']['enum'].index(
        value)

    return padding[0] + enumIndex.to_bytes(4, endianess), padding[1] + 4


def _mIsRoot(value, endianess, startaddress):
    padding = _padding(startaddress, 4)
    return padding[0] + value.to_bytes(4, endianess), padding[1] + 4

# PersistentStoragePayloadData
def _mPayloadData(value, endianess, startaddress):
    # impose 16 bytes aligment for der formatted certificate
    padding = _padding(startaddress, 16)

    # todo: take endianess into account

    # uint8 array does not need paddding
    payload = bytearray.fromhex(value)

    return padding[0]+ payload, padding[1] + len(payload)


# PersistentStorageFooterType
def _mCmac(endianess, startaddress):
    # impose 16 bytes aligment for cmac
    padding = _padding(startaddress, 16)

    # todo: here a cmac of the binary file should be calculated with some key
    # todo: take endianess into account
    cmac = bytearray([0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 
                      0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF])
    return padding[0]+ cmac, padding[1] + len(cmac)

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
