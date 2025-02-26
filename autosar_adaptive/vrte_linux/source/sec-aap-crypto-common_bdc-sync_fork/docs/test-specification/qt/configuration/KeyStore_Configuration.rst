Keystore
-------------

.. test_conf:: Default key-store configuration
    :id: TC_KeyStore

    This configuration describes content of the key-store used by QTs.


.. _KeySlot-1:

KeySlot-1
~~~~~~~~~

Identification
   - Uid: 1000
   - InstanceSpecifier: "master/symmetric/key"

KsHeader
   - ArVersion: 2011
   - Encoding: 0
   - UpdateCounter: 0
   - CryptoProvider: 0

PrototypeProps
   - SlotType: 1
   - AlgId: 0
   - SlotCapacity: 4096
   - ObjectType: 0
   - AllocateSpareSlot: false
   - AllowContentTypeChange: true
   - MaxUpdateAllowed: -1
   - ExportAllowed: true
   - ContentAllowedUsage: 0

ContentProps
   - COUID.GeneratorUid: 0x b17b8383 50434faa a169c477 eebe22fa
   - COUID.VersionStamp: 1
   - AlgId: 1
   - ObjectSize: 16
   - ContentAllowedUsage: 1795
   - ObjectType: 1

Payload
   - Type: LOCAL
   - Byte-Length: 16
   - Value: 0x00010203 04050607 08090A0B 0C0D0E0F

.. _KeySlot-2:

KeySlot-2
~~~~~~~~~

Identification
   - Uid: 1000
   - InstanceSpecifier: "cp/load/empty"

KsHeader
   - ArVersion: 2011
   - Encoding: 0
   - UpdateCounter: 0
   - CryptoProvider: 0

PrototypeProps
   - SlotType: 1
   - AlgId: 0
   - SlotCapacity: 4096
   - ObjectType: 0
   - AllocateSpareSlot: false
   - AllowContentTypeChange: true
   - MaxUpdateAllowed: -1
   - ExportAllowed: true
   - ContentAllowedUsage: 0

ContentProps
   - COUID.GeneratorUid: 0
   - COUID.VersionStamp: 0
   - AlgId: 0
   - ObjectSize: 0
   - ContentAllowedUsage: 0
   - ObjectType: 0

Payload
   - Type: LOCAL
   - Byte-Length: 0
   - Value: 0

.. _KeySlot-3:

KeySlot-3
~~~~~~~~~

Identification
   - Uid: 1000
   - InstanceSpecifier: "empty_ks_with_restricted_type"

KsHeader
   - ArVersion: 2011
   - Encoding: 0
   - UpdateCounter: 0
   - CryptoProvider: 0

PrototypeProps
   - SlotType: 1
   - AlgId: 0
   - SlotCapacity: 4096
   - ObjectType: 1
   - AllocateSpareSlot: false
   - AllowContentTypeChange: false
   - MaxUpdateAllowed: -1
   - ExportAllowed: true
   - ContentAllowedUsage: 0

ContentProps
   - COUID.GeneratorUid: 0
   - COUID.VersionStamp: 0
   - AlgId: 0
   - ObjectSize: 0
   - ContentAllowedUsage: 0
   - ObjectType: 0

Payload
   - Type: LOCAL
   - Byte-Length: 0
   - Value: 0
