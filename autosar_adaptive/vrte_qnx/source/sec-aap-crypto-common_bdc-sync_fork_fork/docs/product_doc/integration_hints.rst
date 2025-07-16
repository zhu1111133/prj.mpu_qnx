.. _RST Integration:

#############################
Configuration and Integration
#############################

*******
Purpose
*******

The purpose of this document is to provide a brief on how VRTE-Security module can be built, configured and deployed in the system.


*******************
Supported Platforms
*******************

The following table shows all currently supported platforms:

+------------------------+------------------------------+
| Processor architecture | Operating System / Toolchain |
+------------------------+------------------------------+
| x86-64                 | QNX 7.1                      |
+------------------------+------------------------------+
| x86-64                 | Linux                        |
+------------------------+------------------------------+
| aarch-64               | QNX 7.1                      |
+------------------------+------------------------------+
| aarch-64               | Linux                        |
+------------------------+------------------------------+


******************
Build Instructions
******************

The software build is based on the Conan & CMake tooling. The following tools are required:

* Conan
* CMake (at least version 3.13)
* QNX build environment (for QNX variant)

==============
Build Commands
==============

.. code-block:: bash

   # Conan Install (QNX Variant)
   conan install conanfile-udsshm.py -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality

   # Build:
   conan build conanfile-udsshm.py

===================
Generated Artefacts
===================

The following folders and artifacts are generated upon build and shipped as deliverables:

+-----------------+----------------------------------------------------------------------------+
| *Folder*        | *Content*                                                                  |
+-----------------+----------------------------------------------------------------------------+
| crypto_daemon   | Crypto Daemon Executable                                                   |
+-----------------+----------------------------------------------------------------------------+
| include         | Public header files for use by Adaptive Applications as defined by AUTOSAR |
+-----------------+----------------------------------------------------------------------------+
| integration     | Rule set for integration                                                   |
+-----------------+----------------------------------------------------------------------------+
| lib             | libcrypto_api.so and cmake files for easier integration of the crypto API  |
+-----------------+----------------------------------------------------------------------------+
| share           | Test applications and test data                                            |
+-----------------+----------------------------------------------------------------------------+
| studioartifacts | Support files for the Adaptive Studio                                      |
+-----------------+----------------------------------------------------------------------------+


*********************
Execution and Testing
*********************

The crypto daemon is started and then runs as a background process.
Any applications can then connect with it and perform any supported cryptographic operations.

===================
Starting the Daemon
===================

**Pre-requisite**

- The daemon executable is expected in ``/opt/vrte/crypto_daemon/bin/crypto_daemon``.
- The ``libcrypto_api.so`` shall be available on the target and accessible from any applications intending to use crypto APIs.
- When using the EcuCfg variant:
   - the corresponding ``*_flatcfg.bin`` shall be present at ``/opt/vrte/crypto_daemon/etc/``.
   - Persistent key material (if required) shall be present at ``/opt/vrte/crypto_daemon/per/type2/``.
   - Persistent cert material (if required) shall be present at ``/opt/vrte/crypto_daemon/data/certstore``. (This location can be changed via the -c option of the daemon)

**Execution:**

The daemon can be started either in the FlatCfg or SecCfg variant as follows

.. code-block:: bash

   # EcuCfg Variant
   ./crypto_daemon -k ecucfg -c /opt/vrte/crypto_daemon/data

   # SecCfg Variant
   ./crypto_daemon -k seccfg -c <Config Root Path>

Both variants additionally take the optional parameter ``-c <Config Root Path>``, to specify a custom path to the root config folder.

==================================
Running the Tests (EcuCfg Variant)
==================================

Additionally, to the tests above, in order to run the test, the corresponding test applications and data must be available on the target.

- Persistent key material from ``PersistentKeysRbQT`` need to be copied to ``/opt/vrte/crypto_daemon/per/type2/`` (copy the individual files)
- Persistent cert material from ``certstore`` need to be copied to ``/opt/vrte/crypto_daemon/data/certstore/`` (copy the individual files)`
- Copy ``crypto__prp_class1_SWCL_flatcfg.bin`` to ``/opt/vrte/crypto_daemon/etc/``
- Copy the desired QTs executable (e.g. ``crypto_qtapp`` or ``qt_KeySlot``) and any additionally required data to the target.
- Start the crypto daemon
- Run the test executable.


.. _RST ImportFormat:

****************************
Import Format - ASN.1 Schema
****************************

The crypto APIs allow importing and exporting key material.
In order to make use of the APIs the key material need to provided in a specific structure, the Import Format.
Additionally, the data must be encoded.
The Import Format uses ASN.1 for the schema definition and DER encoding.
In the following, the import format is described.

.. literalinclude:: /tools/ASN.1-schema/key_schema_v0.asn1
   :caption: Import Format - ASN.1 Schema

The meaning of the individual elements is described in the following.

**Metadata Version Number**

Version number associated with the import format.

.. note::
   For vrte 22_01, 22_04, 22_06, 22_08 releases `metadataVersionNumber` shall be set to 0.
   From vrte 24_04 release, for import, `metadataVersionNumber` shall be set to 1. `metadataVersionNumber` 0 will be also supported.
   From vrte 24_04 release, for export, only `metadataVersionNumber` 1 will be supported.
   The user input ``mObjectSize`` will be unused, as it is internally derived as payloadSize.
   ``mObjectSize`` will be reserved for future use and will not be removed from the schema.
   ``mObject`` is same as ``mPayload`` in import format tool.

**Crypto Object UID (COUID)**

| ``mObjectUidQwordMs, mObjectUidQwordLs`` together form the Generator UID and therefore uniquely indicate the creator of the key material.
| The generator UID (``mObjectUidQwordMs, mObjectUidQwordLs``) and the ``mObjectUidVersionStamp`` together form the COUID, and thus form a identifier for the key material.

The following constrains shall be maintained for the COUID:

- For Imported keys COUID shall be provided by the vender.
- Generator UID remains constant for all keys generated by a generator. Version stamp changes to maintain uniqueness
- The COUID of a public and private key pair shall be the same (also the version stamp shall be the same).

**ObjectSize**

``mObjectSize`` contains size of the Object in bytes.

Example: RSA 2048 uses 2048 bits key. The size field shall be set to 256 (bytes).


**ObjectType**

``mObjectType`` is the type of crypto object being imported.

**Algorithm Id**

This defines the algorithm of the key material.


**AllowedUsageFlags**

To set the value of ``mContentAllowedUsage`` in the ASN.1 schema, please refer to ``base_id_types.h`` released by AUTOSAR.
It represents the usage flags for the key object.
Here is a list of values for AR21-11:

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

**Object Encoding**

Represents the encoding of the actual key data(``mObject``). Enum in the schema can be used to set ``mObjectEncoding`` values.

**SessionFlag**

Currently unused. Reserved for session information.

**mObject**

Contains the actual key data being imported.

=============
Sample Values
=============

.. literalinclude:: /tests/VRTE_BT/QT_APP/import_data/aes_ctr.json
   :caption: ASN.1 Import Format Sample Values


*****************************************
Binary File Format Specification For Key
*****************************************

This specification defines the format for binary files with the `.bin` extension.

.. toctree::
    :maxdepth: 1

    ../../docs/user_doc/BinaryFileFormatSpecification.rst


*************************
Configuration of KeySlots
*************************

In order to load from or store to a KeySlot, it has to be configured and the corresponding ``*.bin`` needs to be available on the target.

.. note::
   | `Option 1:`
   | Existing key slots can be re-used to save the key material.
   | Example: ``ara::core::InstanceSpecifier("CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_Customkeyslot1")``

   | `Option 2:`
   | Add Key slot in the configuration - (flatcfg/ecucfg).
   | Add an empty file for import in the path/filename defined in the config(if not present).
   | Perform the import.

   Detailed guide for configuration is TBD.

*********************************************
Configuration of KeySlots for SecOC use-cases
*********************************************

In order to use a KeySlot for SecOC, the following elements need to be configured:

- The KeySlot to be used needs to be of Machine Type and mapped to the respective service elements via the ``ComSecOcToCryptoKeySlotMapping``.
- All processes of the COM FC require a configured ``Process`` definition including ``UID`` assignment (ExecutionManifest).
- The ``CryptoModuleInstantiation`` shall be extended as per the following example, with ``<SDX-REF>`` elements referring to each ``Process`` of COM.

.. literalinclude:: /docs/detailed-design/key_storage_provider/concepts/assets/code/COM_SDG.xml
   :language: xml

********************************
Configuration of CryptoProvider
********************************
In order to load and perform any cryptographic operations using Crypto provider,
it has to be configured and the corresponding ``*.bin`` needs to be available on the target.

   Detailed guide for configuration is TBD.

************************************
Parsing certificates in binary files
************************************

| ``X509ProviderImpl::ParseCert(ReadOnlyMemRegion cert, Serializable::FormatId formatId)`` takes a ``ReadOnlyMemRegion`` as input parameter.
| If the certificate to be parsed is provided as a binary file, the content of the file has to be made available as a ``vector of uint8_t``.
| An example on how to achieve this is provided in test ``TEST(X509Parse, DISABLED_External_der_cert)``.
| The example assumes that the file contains a DER-formatted certificate.


.. _RST_ispec_fmt_ara_crypto:

********************************************
InstanceSpecifier format used by ara::crypto
********************************************

Every resource of ara::crypto(CryptoProvider, KeySlot, Certificate) is identified by an InstanceSpecifier.

The format of the InstanceSpecifier is based on the SWS_CORE_10200(for application interactions) and SWS_CORE_10203(for functional cluster interaction).


**Application interaction**

The InstanceSpecifier for application interaction is derived from a PortPrototype mapping.

For example, a CryptoProvider(see TPS_MANIFEST for CryptoKeySlot and CryptoCertificate mappings) to PortPrototype mappings would look like this:

.. code-block:: xml

   <CRYPTO-PROVIDER-TO-PORT-PROTOTYPE-MAPPING>
     <SHORT-NAME>CPMap_CryptoProviderToPortPrototypeQT</SHORT-NAME>
     <CRYPTO-PROVIDER-REF DEST="CRYPTO-PROVIDER">/RB/VRTE/Machines/FlexibleSafety/CryptoModuleInstantiation_PrpClass1/WOLFCRYPT_PROVIDER</CRYPTO-PROVIDER-REF>
     <PORT-PROTOTYPE-IREF>
       <CONTEXT-ROOT-SW-COMPONENT-PROTOTYPE-REF DEST="ROOT-SW-COMPONENT-PROTOTYPE">/RB/VRTE/FlexibleSafety/Executables/CryptoQTExecutable/RSCP_CryptoQTUser</CONTEXT-ROOT-SW-COMPONENT-PROTOTYPE-REF>
       <TARGET-PORT-PROTOTYPE-REF DEST="R-PORT-PROTOTYPE">/RB/VRTE/SWC_CryptoQTApp/RP_CryptoQTApp_CP</TARGET-PORT-PROTOTYPE-REF>
     </PORT-PROTOTYPE-IREF>
     <PROCESS-REF DEST="PROCESS">/RB/VRTE/FlexibleSafety/Processs/CryptoQTProcess</PROCESS-REF>
   </CRYPTO-PROVIDER-TO-PORT-PROTOTYPE-MAPPING>

The InstanceSpecifier derived from this would be:
"CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"(i.e. "Process.shortName/Executable.shortName/RootSwCompProto.shortName/PortPrototype.shortName").

However, to support the usecase of multiple processes created from the same executable, the application has to provide
as InstanceSpecifier the string from above but without the Process.shortName: "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP".

The Process.shortName will be added by ara::crypto at runtime based on the value of the PROCESSIDENTIFER variable from ExecutionManager
(i.e. PROCESSIDENTIFER must be set to Process.shortName).

**Functional cluster interaction**

At the moment only the interaction with ara::com(SecOC usecase) is specified.

The InstanceSpecifier for ara::com SecOC is derived from the ComSecOcToCryptoKeySlotMapping element.

The InstanceSpecifier is the full ARXML path to the ComSecOcToCryptoKeySlotMapping element.

Example:

.. code-block:: xml

   <AR-PACKAGES>
     <AR-PACKAGE>
       <SHORT-NAME>RB</SHORT-NAME>
       <AR-PACKAGES>
         <AR-PACKAGE>
           <SHORT-NAME>VRTE</SHORT-NAME>
           <ELEMENTS>
           <COM-SEC-OC-TO-CRYPTO-KEY-SLOT-MAPPING UUID="">
             <SHORT-NAME>MySecOcKeySlotMapping</SHORT-NAME>
             <CRYPTO-KEY-SLOT-REF DEST="CRYPTO-KEY-SLOT">/RB/VRTE/Machines/FlexibleSafety/CryptoModuleInstantiation_PrpClass1/WOLFCRYPT_PROVIDER/COM_MachineKey</CRYPTO-KEY-SLOT-REF>
             <SERVICE-ELEMENT-SECURE-COM-CONFIG-REF DEST="SERVICE-INTERFACE-ELEMENT-SECURE-COM-CONFIG">/RB/VRTE/ServiceInstances/MachineDesign_PSSI/ServiceInterfaceElementSecureComConfig</SERVICE-ELEMENT-SECURE-COM-CONFIG-REF>
           </COM-SEC-OC-TO-CRYPTO-KEY-SLOT-MAPPING>

In this example the InstanceSpecifier would be: "RB/VRTE/MySecOcKeySlotMapping".



******************************
Formats used for CryptoObjects
******************************

==============
Storage format
==============

Formats used by CryptoProviders to store CryptoObjects:

- SymmetricKey:

  .. list-table::
   :header-rows: 1
   :widths: 15 85

   *  - Algorithm
      - Format
   *  - AES
      - raw bytes

- PrivateKey:

  .. list-table::
   :header-rows: 1
   :widths: 15 85

   *  - Algorithm
      - Format
   *  - RSA
      - ASN.1 DER; see RFC 8017, A.1.2 - RSA Private Key Syntax: https://datatracker.ietf.org/doc/html/rfc8017#appendix-A.1.2
   *  - ED25519
      - raw bytes: 64 bytes = 32 bytes private key + 32 bytes public key; see RFC8032, 5.1.5. Key Generation: https://datatracker.ietf.org/doc/html/rfc8032#section-5.1.5
   *  - CURVE25519
      - raw bytes: 32 bytes; see RFC7748, 4.1. Curve25519: https://datatracker.ietf.org/doc/html/rfc7748#section-4.1
   *  - SECP256R1
      - raw bytes: 32 bytes(d); see SEC 1: Elliptic Curve Cryptography, Version 2.0, 3.2 Elliptic Curve Key Pairs: https://www.secg.org/sec1-v2.pdf

- PublicKey:

  .. list-table::
   :header-rows: 1
   :widths: 15 85

   *  - Algorithm
      - Format
   *  - RSA
      - ASN.1 DER; see RFC8017, Section A.1.1 - RSA Public Key Syntax: https://datatracker.ietf.org/doc/html/rfc8017#appendix-A.1.1
   *  - ED25519
      - raw bytes: 32 bytes; see RFC8032, 5.1.5. Key Generation: https://datatracker.ietf.org/doc/html/rfc8032#section-5.1.5
   *  - CURVE25519
      - raw bytes: 32 bytes; see RFC7748, 4.1. Curve25519: https://datatracker.ietf.org/doc/html/rfc7748#section-4.1
   *  - SECP256R1
      - raw bytes: 64 bytes(Qx + Qy); see SEC 1: Elliptic Curve Cryptography, Version 2.0, 3.2 Elliptic Curve Key Pairs https://www.secg.org/sec1-v2.pdf

- Signature: raw bytes

  .. list-table::
   :header-rows: 1
   :widths: 15 85

   *  - Algorithm
      - Format
   *  - RSA
      - raw bytes: size based on key size(256, 384, etc.)
   *  - ED25519
      - raw bytes: 64 bytes
   *  - SECP256R1
      - raw bytes: 64 bytes public key(R + S)
   *  - AES(MACs)
      - raw bytes: size based on MAC algorithm

- SecretSeed: raw bytes

=====================
ExportPublicly format
=====================

The default format is kFormatRawValueOnly.

Formats used by CryptoObjects when ExportPublicly is called on them:

- PublicKey:

  - RAW:

    .. list-table::
      :header-rows: 1
      :widths: 15 85

      *  - Algorithm
         - Format
      *  - RSA
         - raw bytes: concatenate modulus n and public exponent e (n + e); see RFC 8017, Section A.1.1 - RSA Public Key Syntax: https://datatracker.ietf.org/doc/html/rfc8017#appendix-A.1.1
      *  - ED25519
         - raw bytes: 32 bytes; see RFC8032, 5.1.5. Key Generation: https://datatracker.ietf.org/doc/html/rfc8032#section-5.1.5
      *  - CURVE25519
         - raw bytes: 32 bytes; see RFC7748, 4.1. Curve25519: https://datatracker.ietf.org/doc/html/rfc7748#section-4.1
      *  - SECP256R1
         - raw bytes: 64 bytes(Qx + Qy); see SEC 1: Elliptic Curve Cryptography, Version 2.0, 3.2 Elliptic Curve Key Pairs https://www.secg.org/sec1-v2.pdf

  - DER:

    .. list-table::
      :header-rows: 1
      :widths: 15 85

      *  - Algorithm
         - Format
      *  - RSA
         - see RFC 8017, Section A.1.1 - RSA Public Key Syntax: https://datatracker.ietf.org/doc/html/rfc8017#appendix-A.1.1
      *  - ED25519
         - see RFC 8410, Section 4 - Subject Public Key Fields: https://datatracker.ietf.org/doc/html/rfc8410#section-4
      *  - CURVE25519
         - see RFC 8410, Section 4 - Subject Public Key Fields: https://datatracker.ietf.org/doc/html/rfc8410#section-4
      *  - SECP256R1
         - see RFC 5480, Section 2.2 - Subject Public Key, uncompressed: https://datatracker.ietf.org/doc/html/rfc5480#section-2.2

  - PEM: format is defined by the following ASN.1 definition Value ::= OCTET STRING encoded as DER, where for the OCTET STRING we use the RAW format defined above

- Signature:

  - RAW:

    .. list-table::
      :header-rows: 1
      :widths: 15 85

      *  - Algorithm
         - Format
      *  - RSA
         - raw bytes: size based on signature size(256, 384, etc.)
      *  - ED25519
         - raw bytes: 64 bytes
      *  - SECP256R1
         - raw bytes: 64 bytes signature(R + S)
      *  - AES(MACs)
         - raw bytes: size based on MAC algorithm

  - DER:

    .. list-table::
      :header-rows: 1
      :widths: 15 85

      *  - Algorithm
         - Format
      *  - RSA
         - size based on signature size(256, 384, etc.)
      *  - ED25519
         - 64 bytes
      *  - SECP256R1
         - 64 bytes (R + S)
      *  - AES(MACs)
         - size based on MAC algorithm

  - PEM: format is defined by the following ASN.1 definition Value ::= OCTET STRING encoded as DER, where for the OCTET STRING we use the RAW format defined above

*******************
HADL Configuration
*******************

To get started look at the example projects in VRTE Adaptive Studio and the `Adaptive Studio step-by-step example <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-AdaptiveTooling/vrte-adaptive-studio/ud-edtr-hadl-editor.html>`_


***************************************
HADL Configuration - KeySlot interface
***************************************
A CryptoProviderInterface (CPI_CryptoQTApp) is created first inorder to create and configure the keyslots.
Further we have several CryptoKeySlotInterfaces (Ex: KSI_CryptoQTApp_PrvKey , KSI_CryptoQTApp_PubKey) with the respective attributes and values.
Further we have Adaptive Application Sw Compontent Type (KSI_CryptoQTApp_PrvKey) for the respective crypto keyslots (Ex: RP_missingKeyFile)

.. code-block::


   package RB.VRTE {

   interface<CryptoProviderInterface> CPI_CryptoQTApp {
   }

   interface<CryptoKeySlotInterface> KSI_CryptoQTApp_PrvKey {
      allocateShadowCopy = false
      cryptoAlgId = "0"
      cryptoObjectType = PRIVATE_KEY
      slotCapacity = 100
      slotType = APPLICATION
   }

   interface<CryptoKeySlotInterface> KSI_CryptoQTApp_PubKey {
      allocateShadowCopy = false
      cryptoAlgId = "0"
      cryptoObjectType = PUBLIC_KEY
      slotCapacity = 100
      slotType = APPLICATION
   }

   interface<CryptoKeySlotInterface> KSI_CryptoQTApp_SymKey {
      allocateShadowCopy = false
      cryptoAlgId = "0"
      cryptoObjectType = SYMMETRIC_KEY
      slotCapacity = 100
      slotType = APPLICATION
   }

   interface<CryptoKeySlotInterface> KSI_CryptoQTApp_COMMachineKey {
      allocateShadowCopy = false
      cryptoAlgId = "0"
      cryptoObjectType = SYMMETRIC_KEY
      slotCapacity = 100
      slotType = MACHINE
   }

   interface<CryptoKeySlotInterface> KSI_CryptoQTApp_MachineKey {
      allocateShadowCopy = false
      cryptoAlgId = "0"
      cryptoObjectType = SYMMETRIC_KEY
      slotCapacity = 100
      slotType = MACHINE
   }

   interface<CryptoKeySlotInterface> KSI_CryptoQTApp_EmptyKeySlot {
      allocateShadowCopy = false
      cryptoAlgId = "0"
      cryptoObjectType = UNDEFINED
      slotCapacity = 4096
      slotType = MACHINE
   }

   interface<CryptoKeySlotInterface> KSI_CryptoQTApp_EmptyKeySlotWithContentRestriction {
      allocateShadowCopy = false
      cryptoAlgId = "0"
      cryptoObjectType = SYMMETRIC_KEY
      slotCapacity = 4096
      slotType = APPLICATION
   }

   interface<CryptoKeySlotInterface> KSI_iam_ks {
      allocateShadowCopy = false
      cryptoAlgId = "0"
      cryptoObjectType = SYMMETRIC_KEY
      slotCapacity = 100
      slotType = APPLICATION
   }


   component SWC_CryptoQTApp {

      require RP_CryptoQTApp_CP for CPI_CryptoQTApp

      require RP_missingKeyFile for KSI_CryptoQTApp_PrvKey

      require RP_ed25519_privateKey for KSI_CryptoQTApp_PrvKey

      require RP_ed25519_privateKey2 for KSI_CryptoQTApp_PrvKey

      require RP_ed25519_publicKey for KSI_CryptoQTApp_PubKey

      require RP_ed25519_publicKey2 for KSI_CryptoQTApp_PubKey

      require RP_keywrapKek_symkey for KSI_CryptoQTApp_SymKey

      require RP_eccP256_publicKey for KSI_CryptoQTApp_PubKey

      require RP_importTestKey for KSI_CryptoQTApp_PrvKey

      require RP_WrongAccessKey for KSI_CryptoQTApp_SymKey

      require RP_keyDataToWrap_symkey for KSI_CryptoQTApp_SymKey

      require RP_Commoncmactestkey for KSI_CryptoQTApp_SymKey

      require RP_EmptyFile for KSI_CryptoQTApp_PrvKey

      require RP_NoKeyVal for KSI_CryptoQTApp_PrvKey

      require RP_ed25519_publicKey_mismatch for KSI_CryptoQTApp_PubKey

      require RP_aes128_1_copy for KSI_CryptoQTApp_SymKey

      require RP_master_symmetric_key for KSI_CryptoQTApp_SymKey

      require RP_ecb_symmetric_key for KSI_CryptoQTApp_SymKey

      require RP_pbkdf2_password for KSI_CryptoQTApp_SymKey

      require RP_SHE_Master for KSI_CryptoQTApp_SymKey

      require RP_SHE_Key1 for KSI_CryptoQTApp_SymKey

      require RP_wrap_symmetric_key for KSI_CryptoQTApp_SymKey

      require RP_public_key for KSI_CryptoQTApp_PubKey

      require RP_private_key for KSI_CryptoQTApp_PrvKey

      require RP_keyslot_to_be_cleared for KSI_CryptoQTApp_PubKey

      require RP_key_from_trusted for KSI_CryptoQTApp_SymKey

      require RP_test_symmetricKeySlotWithInsufficientSize for KSI_CryptoQTApp_SymKey

      require RP_SecOCCmac for KSI_CryptoQTApp_SymKey

      require RP_AllowPrototypedOnly for KSI_CryptoQTApp_PrvKey

      require RP_OneTimeUpdatable for KSI_CryptoQTApp_SymKey

      require RP_COMMachineKey for KSI_CryptoQTApp_COMMachineKey

      require RP_MachineKey for KSI_CryptoQTApp_MachineKey

      require RP_empty_keyslot for KSI_CryptoQTApp_EmptyKeySlot

      require RP_CryptoQTApp_CP_SP1 for CPI_CryptoQTApp

      require RP_CryptoQTApp_CP_WP1 for CPI_CryptoQTApp

      require RP_CryptoQTApp_DummyCP for CPI_CryptoQTApp

      require RP_empty_ks_with_restricted_type for KSI_CryptoQTApp_EmptyKeySlotWithContentRestriction

      require RP_aes128_1_symkey for KSI_CryptoQTApp_SymKey

      require RP_iam_ks_1 for KSI_iam_ks

      require RP_iam_ks_2 for KSI_iam_ks

   }

   }


*******************************************
HADL Configuration - Certificate Interface
*******************************************

A CryptoCertificateInterface (CCI_CryptoQTApp_Certificate) is created first inorder to configure the certificate.
Further we have Adaptive Application Sw Compontent Type (SWC_CryptoQTApp_Certificate) for the crypto certificate (Ex: RP_TrustAnchorRootCertificate )


.. code-block::


   package RB.VRTE.CERT {

   interface<CryptoCertificateInterface> CCI_CryptoQTApp_Certificate {
      isPrivate=false
      writeAccess=false
   }

   component SWC_CryptoQTApp_Certificate {

      require RP_TrustAnchorRootCertificate for CCI_CryptoQTApp_Certificate

      require RP_GoodCACert for CCI_CryptoQTApp_Certificate

      require RP_RSA4096RootCertificate for CCI_CryptoQTApp_Certificate

      require RP_EECert1 for CCI_CryptoQTApp_Certificate

      require RP_RandomObject for CCI_CryptoQTApp_Certificate

      require RP_RSA3072RootCertificate for CCI_CryptoQTApp_Certificate

      require RP_RSA2048RootCA for CCI_CryptoQTApp_Certificate

      require RP_RootForIntermediateIssuerNotMatchingRoot for CCI_CryptoQTApp_Certificate

      require RP_RootForInValidSignedRoot for CCI_CryptoQTApp_Certificate

      require RP_RootForNotYetValidRoot for CCI_CryptoQTApp_Certificate

      require RP_RootForExpiredRoot for CCI_CryptoQTApp_Certificate

      require RP_EECertReadOnly for CCI_CryptoQTApp_Certificate

      require RP_SecureAuth_root_cert for CCI_CryptoQTApp_Certificate

      require RP_SECP256R1Root for CCI_CryptoQTApp_Certificate

      require RP_RSA4096CA for CCI_CryptoQTApp_Certificate

      require RP_MachineRoot_2048 for CCI_CryptoQTApp_Certificate

      require RP_SECP256R1CA for CCI_CryptoQTApp_Certificate

      }

   }

.. note::
    Incase of Certficate and Keyslot Configuration , DSL not picking config because the process design does not support .
