Configuration: Key Management Test Configuration
------------------------------------------------

.. test_conf:: FlatCfg key-store configuration
    :id: TC_FLATCFG_KEYSTORE

    This document describes the configuration for the FlatCfg KeyStore QTs

.. _TC_FLATCFG_KEYSTORE KeySlot Private Key:

KeySlot Private Key
~~~~~~~~~~~~~~~~~~~

Identification
   - InstanceSpecifier: "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_privateKey2"

PrototypeProps
   - SlotType: kApplication
   - AlgId: kAlgIdAny
   - SlotCapacity: 100U
   - ObjectType: kPrivateKey
   - AllocateSpareSlot: false
   - AllowContentTypeChange": false
   - MaxUpdateAllowed: 100
   - ExportAllowed: false
   - ContentAllowedUsage: kAllowSignature

ContentProps
   - COUID.GeneratorUid.mQwordMs: 0x 1
   - COUID.GeneratorUid.mQwordLs: 0x 2
   - COUID.VersionStamp: 0
   - AlgId: kEd25519
   - ObjectSize: 64U
   - ContentAllowedUsage: kAllowSignature
   - ObjectType: kPrivateKey

Payload
   - Byte-Length: 64
   - Value: 0xc5aa8df43f9f837bedb7442f31dcb7b166d38535076f094b85ce3a2e0b4458f7fc51cd8e6218a1a38da47ed00230f0580816ed13ba3303ac5deb911548908025

Mapped UID 
   - 5001

.. _TC_FLATCFG_KEYSTORE KeySlot Public Key:

KeySlot Public Key
~~~~~~~~~~~~~~~~~~

Identification
   - InstanceSpecifier: "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_publicKey2"

PrototypeProps
   - SlotType: kApplication
   - AlgId: kAlgIdAny
   - SlotCapacity: 100U
   - ObjectType: kPublicKey
   - AllocateSpareSlot: false
   - AllowContentTypeChange": false
   - MaxUpdateAllowed: 100
   - ExportAllowed: false
   - ContentAllowedUsage: kAllowVerification

ContentProps
   - COUID.GeneratorUid.mQwordMs: 0x 1
   - COUID.GeneratorUid.mQwordLs: 0x 2
   - COUID.VersionStamp: 0
   - AlgId: kEd25519
   - ObjectSize: 32U
   - ContentAllowedUsage: kAllowVerification
   - ObjectType: kPublicKey

Payload
   - Byte-Length: 32
   - Value: fc51cd8e6218a1a38da47ed00230f0580816ed13ba3303ac5deb911548908025

.. _TC_FLATCFG_KEYSTORE KeySlot Symmetric Key:

KeySlot Symmetric Key
~~~~~~~~~~~~~~~~~~~~~

Identification
   - InstanceSpecifier: "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_Commoncmactestkey"

PrototypeProps
   - SlotType: kApplication
   - AlgId: kAes128
   - SlotCapacity: 256U
   - ObjectType: kSymmetricKey
   - AllocateSpareSlot: false
   - AllowContentTypeChange": false
   - MaxUpdateAllowed: 10
   - ExportAllowed: false
   - ContentAllowedUsage: kAllowVerification | kAllowSignature

ContentProps
   - COUID.GeneratorUid.mQwordMs: 0x 1
   - COUID.GeneratorUid.mQwordLs: 0x 2
   - COUID.VersionStamp: 0
   - AlgId: kAes128
   - ObjectSize: 16U
   - ContentAllowedUsage: kAllowVerification | kAllowSignature
   - ObjectType: kSymmetricKey

Payload
   - Byte-Length: 16
   - Value: 2b7e151628aed2a6abf7158809cf4f3c

.. _TC_FLATCFG_KEYSTORE KeySlot MachineType:

KeySlot MachineType
~~~~~~~~~~~~~~~~~~~

Identification
   - InstanceSpecifier: "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_MachineKey"

PrototypeProps
   - SlotType: kMachine
   - AlgId: kAes128
   - SlotCapacity: 100U
   - ObjectType: kSymmetricKey
   - AllocateSpareSlot: false
   - AllowContentTypeChange": false
   - MaxUpdateAllowed: 1
   - ExportAllowed: true
   - ContentAllowedUsage: kAllowVerification | kAllowSignature

ContentProps
   - COUID.GeneratorUid.mQwordMs: 0x 1
   - COUID.GeneratorUid.mQwordLs: 0x 2
   - COUID.VersionStamp: 0
   - AlgId: kAes128
   - ObjectSize: 16U
   - ContentAllowedUsage: kAllowVerification | kAllowSignature
   - ObjectType: kSymmetricKey

Payload
   - Byte-Length: 16
   - Value: 2b7e151628aed2a6abf7158809cf4f3c

.. _TC_FLATCFG_KEYSTORE KeySlot Empty:

KeySlot Empty
~~~~~~~~~~~~~

Identification
   - InstanceSpecifier: "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_EmptyFile"

PrototypeProps
   - SlotType: kApplication
   - AlgId: kAlgIdAny
   - SlotCapacity: 100U
   - ObjectType: kPrivateKey
   - AllocateSpareSlot: false
   - AllowContentTypeChange": false
   - MaxUpdateAllowed: 100
   - ExportAllowed: false
   - ContentAllowedUsage: kAllowSignature

.. _TC_FLATCFG_KEYSTORE KeySlot Corrupt KeyFile:

KeySlot Corrupt KeyFile
~~~~~~~~~~~~~~~~~~~~~~~

Identification
   - InstanceSpecifier: "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_NoKeyVal"

PrototypeProps
   - SlotType: kApplication
   - AlgId: kAlgIdAny
   - SlotCapacity: 100U
   - ObjectType: kPrivateKey
   - AllocateSpareSlot: false
   - AllowContentTypeChange": false
   - MaxUpdateAllowed: 100
   - ExportAllowed: false
   - ContentAllowedUsage: kAllowSignature

.. _TC_FLATCFG_KEYSTORE KeySlot For Modifications:

KeySlot For Modifications
~~~~~~~~~~~~~~~~~~~~~~~~~

Identification
   - InstanceSpecifier: "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy"

PrototypeProps
   - SlotType: kApplication
   - AlgId: kAes128
   - SlotCapacity: 256U
   - ObjectType: kSymmetricKey
   - AllocateSpareSlot: false
   - AllowContentTypeChange": false
   - MaxUpdateAllowed: 100
   - ExportAllowed: true
   - ContentAllowedUsage: kAllowSignature

ContentProps
   - COUID.GeneratorUid.mQwordMs: 0x 1
   - COUID.GeneratorUid.mQwordLs: 0x 2
   - COUID.VersionStamp: 0
   - AlgId: kAes128
   - ObjectSize: 16U
   - ContentAllowedUsage: kAllowVerification | kAllowSignature
   - ObjectType: kSymmetricKey

Payload
   - Byte-Length: 16
   - Value: 2b7e151628aed2a6abf7158809cf4f3c

.. _TC_FLATCFG_KEYSTORE KeySlot One Time Updatable:

KeySlot One Time Updatable
~~~~~~~~~~~~~~~~~~~~~~~~~~

Identification
   - InstanceSpecifier: "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_OneTimeUpdatable"

PrototypeProps
   - SlotType: kApplication
   - AlgId: kAes128
   - SlotCapacity: 256U
   - ObjectType: kSymmetricKey
   - AllocateSpareSlot: false
   - AllowContentTypeChange": false
   - MaxUpdateAllowed: 100
   - ExportAllowed: true
   - ContentAllowedUsage: kAllowSignature

ContentProps
   - COUID.GeneratorUid.mQwordMs: 0x 1
   - COUID.GeneratorUid.mQwordLs: 0x 2
   - COUID.VersionStamp: 0
   - AlgId: kAes128
   - ObjectSize: 16U
   - ContentAllowedUsage: kAllowVerification | kAllowSignature
   - ObjectType: kSymmetricKey

Payload
   - Byte-Length: 16
   - Value: 2b7e151628aed2a6abf7158809cf4f3c


.. _TC_FLATCFG_KEYSTORE KeySlot Wrong Access:

KeySlot Wrong Access
~~~~~~~~~~~~~~~~~~~~~~~~~~

Identification
   - InstanceSpecifier: "CryptoQTWrongAccessProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_WrongAccessKey"


PrototypeProps
   - SlotType: kApplication
   - AlgId: kAlgIdAny
   - SlotCapacity: 256U
   - ObjectType: kSymmetricKey
   - AllocateSpareSlot: false
   - AllowContentTypeChange": false
   - MaxUpdateAllowed: 100
   - ExportAllowed: true
   - ContentAllowedUsage: kAllowSignature

ContentProps
   - COUID.GeneratorUid.mQwordMs: 0x 1
   - COUID.GeneratorUid.mQwordLs: 0x 2
   - COUID.VersionStamp: 0
   - AlgId: kAes128
   - ObjectSize: 16U
   - ContentAllowedUsage: kAllowVerification | kAllowSignature
   - ObjectType: kSymmetricKey

Payload
   - Byte-Length: 16
   - Value: 2b7e151628aed2a6abf7158809cf4f3c

Mapped UID 
   - 5009


.. _TC_FLATCFG_KEYSTORE KeySlot MachineType for ComSecOcToCryptoKeySlotMapping:

KeySlot MachineType for ComSecOcToCryptoKeySlotMapping
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Identification
   - InstanceSpecifier: "RB/VRTE/MySecOcKeySlotMapping"


PrototypeProps
   - SlotType: kApplication
   - AlgId: kAlgIdAny
   - SlotCapacity: 256U
   - ObjectType: kSymmetricKey
   - AllocateSpareSlot: false
   - AllowContentTypeChange": false
   - MaxUpdateAllowed: 100
   - ExportAllowed: true
   - ContentAllowedUsage: kAllowSignature

ContentProps
   - COUID.GeneratorUid.mQwordMs: 0x 1
   - COUID.GeneratorUid.mQwordLs: 0x 2
   - COUID.VersionStamp: 0
   - AlgId: kAes128
   - ObjectSize: 16U
   - ContentAllowedUsage: kAllowVerification | kAllowSignature
   - ObjectType: kSymmetricKey

Payload
   - Byte-Length: 16
   - Value: 2b7e151628aed2a6abf7158809cf4f3c

Mapped UID 
   - 5001 and 5009


.. _TC_FLATCFG_KEYSTORE KeySlot MachineType for PersistencyDeploymentToCryptoKeySlotMapping - File Storage:

KeySlot MachineType for PersistencyDeploymentToCryptoKeySlotMapping - File Storage
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Identification
   - InstanceSpecifier: "RB/VRTE/MyPersistencyFileStorageToKeyslotMapping"


PrototypeProps
   - SlotType: kMachine

Mapped UID 
   - 5001


.. note:: Other configuration parameters of the keyslot not significant (don't care) for this test case and hence not added. Because only LoadKeySlot() is being tested

.. _TC_FLATCFG_KEYSTORE KeySlot MachineType for PersistencyDeploymentToCryptoKeySlotMapping - Key Value Storage:

KeySlot MachineType for PersistencyDeploymentToCryptoKeySlotMapping  - Key Value Storage
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Identification
   - InstanceSpecifier: "RB/VRTE/MyPersistencyKVSToCryptKeyslotMapping"


PrototypeProps
   - SlotType: kMachine

Mapped UID 
   - 5002

.. note:: Other configuration parameters of the keyslot not significant (don't care) for this test case and hence not added. Because only LoadKeySlot() is being tested

.. _TC_FLATCFG_KEYSTORE KeySlot MachineType for PersistencyDeploymentElementToCryptoKeySlotMapping - File:

KeySlot MachineType for PersistencyDeploymentElementToCryptoKeySlotMapping  - File
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Identification
   - InstanceSpecifier: "RB/VRTE/MyPersistencyFileToKeyslotMapping"


PrototypeProps
   - SlotType: kMachine

Mapped UID 
   - 5001

.. note:: Other configuration parameters of the keyslot not significant (don't care) for this test case and hence not added. Because only LoadKeySlot() is being tested


.. _TC_FLATCFG_KEYSTORE KeySlot MachineType for PersistencyDeploymentElementToCryptoKeySlotMapping - Key-Value Pair:

KeySlot MachineType for PersistencyDeploymentElementToCryptoKeySlotMapping  - Key-Value Pair
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Identification
   - InstanceSpecifier: "RB/VRTE/MyPersistencyKVPairToCryptoKeyMapping"


PrototypeProps
   - SlotType: kMachine

Mapped UID 
   - 5002

.. note:: Other configuration parameters of the keyslot not significant (don't care) for this test case and hence not added. Because only LoadKeySlot() is being tested

.. _TC_FLATCFG_KEYSTORE KeySlot MachineType mapped by Persistency deployment an Application Process:

KeySlot MachineType Mapped by Persistency deployment an Application Process
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Identification
   - InstanceSpecifier: "KeyManagerApplicationPer/PerKeyTestExecutable/PerMachineKeySWC/RP_PersistencyMachineKeyslotTest"


PrototypeProps
   - SlotType: kMachine

Mapped UID 
   - 10002

.. note:: Other configuration parameters of the keyslot not significant (don't care) for this test case and hence not added. Because only LoadKeySlot() is being tested
