Binary File Format Specification
=================================

This specification defines the format for binary files with the `.bin` extension.

The x86 architecture is little-endian (endianess = 'little').

The format consists of a sequence of 32-bit little-endian integers, organized into fields.


**Element Expected Values**

.. literalinclude:: /tools/GenImportFormatTool_RB/MetadataV0/vrte_sec_resource_schema_v0.json

**mContentAllowedUsage Values**

To set the value of ``mContentAllowedUsage``.
It represents the usage flags for the key object.
Here is a list of values :

.. code-block:: c++
   :caption: AllowedUsageFlags Options

   const AllowedUsageFlags kAllowPrototypedOnly = 0;
   const AllowedUsageFlags kAllowDataEncryption = 0x0001;
   const AllowedUsageFlags kAllowDataDecryption = 0x0002;
   const AllowedUsageFlags kAllowSignature = 0x0004;
   const AllowedUsageFlags kAllowVerification = 0x0008;
   const AllowedUsageFlags kAllowKeyAgreement = 0x0010;
   const AllowedUsageFlags kAllowKeyDiversify = 0x0020;
   const AllowedUsageFlags kAllowRngInit = 0x0040;
   const AllowedUsageFlags kAllowKdfMaterial = 0x0080;
   const AllowedUsageFlags kAllowKeyExporting = 0x0100;
   const AllowedUsageFlags kAllowKeyImporting = 0x0200;
   const AllowedUsageFlags kAllowExactModeOnly = 0x8000;
   const AllowedUsageFlags kAllowDerivedDataEncryption = kAllowDataEncryption << 16;
   const AllowedUsageFlags kAllowDerivedDataDecryption = kAllowDataDecryption << 16;
   const AllowedUsageFlags kAllowDerivedSignature = kAllowSignature << 16;
   const AllowedUsageFlags kAllowDerivedVerification = kAllowVerification << 16;
   const AllowedUsageFlags kAllowDerivedKeyDiversify = kAllowKeyDiversify << 16;
   const AllowedUsageFlags kAllowDerivedRngInit = kAllowRngInit << 16;
   const AllowedUsageFlags kAllowDerivedKdfMaterial = kAllowKdfMaterial << 16;
   const AllowedUsageFlags kAllowDerivedKeyExporting = kAllowKeyExporting << 16;
   const AllowedUsageFlags kAllowDerivedKeyImporting = kAllowKeyImporting << 16;
   const AllowedUsageFlags kAllowDerivedExactModeOnly = kAllowExactModeOnly << 16;

**File Structure**

The binary file is organized as a sequence of variables, each with a specific data type and size.

The arrangement of these elements ensures that data is aligned correctly in memory.

**File Format Table**

The binary format consists of various elements with specified sizes and padding requirements to ensure proper alignment.

+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| Element                                  | Size (bytes)  | Offset/startaddress    | Padding | Comment                                   |
+==========================================+===============+========================+=========+===========================================+
| mMetadataVersionNumber (uint32_t)        | 4             | 0                      | 0       | -                                         |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mObjectEncoding (uint32_t)               | 4             | 4                      | 0       | -                                         |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mExportAllowed (uint32_t)                | 4             | 8                      | 0       | -                                         |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mUpdateCounter (uint32_t)                | 4             | 12                     | 0       | -                                         |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mSkekEnabled (uint32_t)                  | 4             | 16                     | 0       | -                                         |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mSkekReference : mQwordLs (uint64_t)     | 8             | 20                     | 4       |  mSkekReference : 64-bit x 3              |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mSkekReference : mQwordMs(uint64_t)      | 8             | 32                     | 0       | -                                         |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mSkekReference : mVersionStamp(uint64_t) | 8             | 40                     | 0       | -                                         |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mSkekIv (array<std::uint8_t, 16>)        | 16            | 48                     | 0       | (uint8_t arrays) do not require padding   |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mObjectSize (uint64_t)                   | 8             | 64                     | 0       | calculate it from payload data            |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mPayloadSize (uint64_t)                  | 8             | 72                     | 0       | calculate it from payload data            |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mAlgId (uint64_t)                        | 8             | 80                     | 0       | -                                         |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mContentAllowedUsage (uint32_t)          | 4             | 88                     | 0       | -                                         |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mObjectType (uint32_t)                   | 4             | 92                     | 0       | -                                         |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mObjectUid : mQwordLs (uint64_t)         | 8             | 96                     | 0       | -                                         |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mObjectUid : mQwordMs(uint64_t)          | 8             | 104                    | 0       | -                                         |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| mObjectUid : mVersionStamp(uint64_t)     | 8             | 112                    | 0       | -                                         |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+
| PersistentStoragePayloadData (void*)     | payload size  | 120                    | 0       | (uint8_t arrays) do not require padding   |
+------------------------------------------+---------------+------------------------+---------+-------------------------------------------+


**Padding Calculation:**

- For each element, the start address is checked for alignment with the element size boundary.
- If the start address is already aligned (startaddress % datalength == 0), no padding is needed (paddinglength = 0).
- If the start address is not aligned, calculate the padding needed to reach the next boundary.

  paddinglength = 0 if (startaddress % datalength == 0) else (datalength - startaddress % datalength).

**Next Element's Start Address Calculation:**

- The next element's start address is determined by adding the element's size (datalength), start address, and paddinglength.
  
  Next_Start_Address = startaddress + datalength(element size) + paddinglength.

**Example: 'mQwordLs' Element Padding Calculation**

Suppose 'mSkekReference : mQwordLs' has a size of 8 bytes and is placed after a element with an address not aligned to an 8-byte boundary.

- Current Address: 20 (end of the previous Element)
- 'mSkekReference : mQwordLs' Size: 8 bytes
- Padding Needed: 4 bytes (to align 'mSkekReference : mQwordLs' to the next 8-byte boundary)

**Padding Calculation:**

.. code-block:: c++

   paddinglength  = 0 if (20 % 8 == 0) else (8 - 20 % 8)
                  = 0 if (4 == 0) else (8 - 4)
                  = 0 if False else 4
                  = 4

**Result:**

- Current Address: 20
- 'mSkekReference : mQwordLs' Size: 8 bytes
- Padding: 4 bytes
- Next Start Address: 20 + 8 + 4 = 32 (aligned to the next 8-byte boundary)


**Example**

.. code-block:: json

   {
    "PersistentStorageHeaderType": {
        "mMetadataVersionNumber": 0,
        "mObjectEncoding": "raw",
        "mExportAllowed": true
    },
    "PersistentStoragePayloadPropertiesType": {
        "mAlgId": "AES-128",
        "mContentAllowedUsage": {
            "kAllowSignature": true,
            "kAllowVerification": true
        },
        "mObjectType": "kSymmetricKey",
        "mObjectUid": {
            "mGeneratorUid": {
                "mQwordLs": 1,
                "mQwordMs": 2
            },
            "mVersionStamp": 0
        }
    },
    "PersistentStoragePayloadData": "2b7e151628aed2a6abf7158809cf4f3c"
}

Here's an example of a binary file with its hexadecimal representation:

.. code-block:: c++

   00000000  00 00 00 00 01 00 00 00 01 00 00 00 00 00 00 00
   00000010  00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
   00000020  00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
   00000030  00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
   00000040  10 00 00 00 00 00 00 00 10 00 00 00 00 00 00 00
   00000050  01 00 00 00 00 00 00 00 0C 00 00 00 01 00 00 00
   00000060  01 00 00 00 00 00 00 00 02 00 00 00 00 00 00 00
   00000070  00 00 00 00 00 00 00 00 2B 7E 15 16 28 AE D2 A6
   00000080  AB F7 15 88 09 CF 4F 3C


**Script to generate binary file**

Here's an script to generate an binary file:

.. literalinclude:: /tools/GenImportFormatTool_RB/vrte_sec_resource_gen.py

Here's an script to calculate padding:

.. literalinclude:: /tools/GenImportFormatTool_RB/MetadataV0/jsonbinmap_v0.py