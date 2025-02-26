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
Currently only ``raw`` type of ``mObject`` is supported

**SessionFlag**

Currently unused. Reserved for session information.

**mObject**

Contains the actual key data being imported.

=============
Sample Values
=============

.. literalinclude:: /tests/VRTE_QT/QT_APP/import_data/aes_ctr.json
   :caption: ASN.1 Import Format Sample Values


*************************
Configuration of KeySlots
*************************

In order to load from or store to a KeySlot, it has to be configured and the corresponding ``*.bin`` needs to be available on the target.

.. note::
   | `Option 1:`
   | Existing key slots can be re-used to save the key material.
   | Example: ``ara::core::InstanceSpecifier("CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot1")``
   
   | `Option 2:`
   | Add Key slot in the configuration - (flatcfg/ecucfg).
   | Add an empty file for import in the path/filename defined in the config(if not present).
   | Perform the import.

   Detailed guide for configuration is TBD.


************************************
Parsing certificates in binary files
************************************

| ``X509ProviderImpl::ParseCert(ReadOnlyMemRegion cert, Serializable::FormatId formatId)`` takes a ``ReadOnlyMemRegion`` as input parameter. 
| If the certificate to be parsed is provided as a binary file, the content of the file has to be made available as a ``vector of uint8_t``.
| An example on how to achieve this is provided in test ``TEST(X509Parse, DISABLED_External_der_cert)``. 
| The example assumes that the file contains a DER-formatted certificate.
