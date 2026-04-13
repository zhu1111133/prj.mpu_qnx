.. _Key_Image:

08. Key Image
=============

===========================
Requirements for Key Image
===========================

-------------------------
1. General Description
-------------------------

The Key Image shall support configuration of user-specific cryptographic keys.  
It shall be placed in a dedicated partition of NOR flash that is exclusively accessible by the HSM.  
The Key Image shall be stored securely and authenticated during the secure boot process using AES-GCM to ensure confidentiality and integrity of the key material.

The Key Image shall be flashed either as part of the software container or independently depending on the boot mode.  

During an OTA (Over-the-Air) update, the Key Image header is re-encrypted with HUK keys and subsequently flashed.

-------------------------
2. Requirements
-------------------------

.. req-sw:: Supported Key Types
   :id: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_01
   :da_safety_integrity: QM
   :derives: CB_276402, CB_507466, CB_507467, CB_507463
   :da_general_comment: Reviewed with KDD6KOR, KAK8KOR, NJN6KOR
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_test_platform: Review
   :da_verification_criteria: 1. Verify the generated content of key image binaries against algorithm types from ``key_image.json``. 
                              2. Verify that the implementation adheres to MISRA C/C++ coding rules and is free of static analysis defects (Coverity/QAC).
   :da_cfr_index: Low
   :da_req_category: REQ

   The Key Image shall support the storage of the following Key Types:

   .. list-table:: Supported Key Types
      :header-rows: 1
      :widths: 20 40 40

      * - Key Type
        - Description
        - Supported Length
      * - CA Keys
        - Certification Authority keys
        - CERT_EC_P256
      * - ECC Keys
        - Elliptic Curve Cryptography
        - EC_P256, EC_P384, EC_P521
      * - RSA Keys
        - Rivest-Shamir-Adleman
        - RSA-2K, RSA-3K, RSA-4K
      * - Symmetric Keys
        - Shared secret keys
        - AES_128, AES_256, SM4_128

.. req-sw:: Host Key Access
   :id: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_02
   :da_safety_integrity: QM
   :derives: CB_276402
   :da_general_comment: Reviewed with KDD6KOR, KAK8KOR, NJN6KOR
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_test_platform: Review
   :da_verification_criteria: Validate that KeyIDs are retrieved exclusively through the supplier-provided API using trace logs.
   :da_cfr_index: Low
   :da_req_category: REQ

   Keys from the Key Image shall remain inaccessible to the host; only the corresponding KeyIDs shall be retrieved.

.. req-sw:: Key Image Storage Location
   :id: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_03
   :da_safety_integrity: QM
   :derives: CB_276402, CB_507493, CB_507491, CB_276459, CB_507503
   :da_general_comment: Reviewed with KDD6KOR, KAK8KOR, NJN6KOR
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_test_platform: Review
   :da_verification_criteria: Verify that Key Image is stored in 32 MB NOR Flash.
   :da_cfr_index: Low
   :da_req_category: REQ

   The Key Image shall be stored in 32 MB NOR Flash.

.. req-sw:: Key Image Size
   :id: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_04
   :da_safety_integrity: QM
   :derives: CB_276402
   :da_general_comment: Reviewed with KDD6KOR, KAK8KOR, NJN6KOR
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_test_platform: Review
   :da_verification_criteria: Verify that keys can be stored up to the 256 KB limit and the number corresponds correctly to their sizes.
   :da_cfr_index: Low
   :da_req_category: REQ

   The Key Image size is 256 KB. The number of keys that can be stored depends on the size of each key (e.g., for a 1 KB AES key, up to 256 keys).

2.1 Configuration of Key Image
------------------------------

.. req-sw:: Configuration of Key Image
   :id: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_05
   :da_safety_integrity: QM
   :derives: CB_276402
   :da_general_comment: Reviewed with KDD6KOR, KAK8KOR, NJN6KOR
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_test_platform: Review
   :da_verification_criteria: Successful generation of Key Image
   :da_cfr_index: Low
   :da_req_category: REQ

   The Key Image configuration shall be in JSON file format and include the following parameters:

   - Key Image header size
   - Key Image header
   - Key Material header size
   - Key Material header element

2.2 Structure of Key Image
--------------------------

.. req-sw:: Key Image Header
   :id: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_06
   :da_safety_integrity: QM
   :derives: CB_276402
   :da_general_comment: Reviewed with KDD6KOR, KAK8KOR, NJN6KOR
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_test_platform: Review
   :da_verification_criteria: Verify ``key_image.json`` and review generated Key Image Header
   :da_cfr_index: Low
   :da_req_category: REQ

   The Key Image Header shall contain the following mandatory fields:

   .. list-table:: Key Image Header
      :header-rows: 1
      :widths: 20 15 45 20

      * - Field
        - Size (bytes)
        - Description
        - Value
      * - Magic number
        - 4
        - Magic number identifying the Key Image format
        - 0x51525354
      * - Key Count
        - 4
        - Total number of keys (updated on add/remove)
        - –
      * - KeyMaterialHeaderOffset
        - 4
        - Offset (bytes) to Key Material header
        - –
      * - KeyMaterialHeaderLen
        - 4
        - Length (bytes) of Key Material header section
        - –
      * - Reserve
        - 16
        - Reserved for future use
        - –

.. req-sw:: Key Material Header
   :id: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_07
   :da_safety_integrity: QM
   :derives: CB_276402
   :da_general_comment: Reviewed with KDD6KOR, KAK8KOR, NJN6KOR
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_test_platform: Review
   :da_verification_criteria: Verify ``key_image.json`` and review generated Key Material Header
   :da_cfr_index: Low
   :da_req_category: REQ

   The Key Material Header shall contain the following mandatory fields:
.. list-table::
      :header-rows: 1
      :widths: 15 8 20 20 37

      * - Field
        - Size (bytes)
        - Description
        - Data Type/Value
        - Value
      * - Key Number
        - 4
        - Unique key number
        - Integer
        - –
      * - Key Version
        - 4
        - Version of the key.
        - Integer
        - Default 0x00 (Check with hz)
      * - Key Type
        - 1
        - Type of key material.
        - Hsm_KeyType(ECC/RSA/SM2/SM9)
        -
          Supported KeyTypes (51 key types in total):

          *   ECC
          *   ECIES
          *   RSA
          *   SM2
          *   SM9
          *   EdDSA (Ed25519, Ed448)
          *   XDH (X25519, X448)
          *   Symmetric
          *   AES
          *   SM4
          *   HMAC
          *   Shared secret (DH exchange)
          *   SHE (reserved)
      * - Curve Type
        - 1
        - Type of elliptic curve used.
        - Hsm_EccCurveType
        -
          Supported ECC curves:

          *   NIST P-256
          *   NIST P-384
          *   NIST P-521
          *   Curve25519
          *   Curve448
          *   SM2
          *   SM9 (PKE, DSA, KEP)
      * - KeyBitLen
        - 2
        - Key length in bits.
        - Integer
        - –
      * - KeyElmLen0
        - 2
        - Length of key element 0.
        - RSA_N/ECC_PUB/Symmetric
        -
          *   **RSA_N**: Length of the RSA modulus (n)
          *   **ECC_PUB**: Length of the ECC public key component
          *   **Symmetric**: Length of the symmetric key value
      * - KeyElmLen1
        - 2
        - Length of key element 1.
        - RSA_E/ECC_PRIV
        -
          *   **RSA_E**: Length of RSA public exponent (e)
          *   **ECC_PRIV**: Length of ECC private key component
      * - KeyElmLen2
        - 2
        - Length of key element 2.
        - RSA P/Q/DP/DQ/QINV
        -
          Length of RSA private key components:

          *   **P**: First prime factor of modulus (n = P × Q)
          *   **Q**: Second prime factor of modulus
          *   **DP**: Exponent used with P (d mod (P−1))
          *   **DQ**: Exponent used with Q (d mod (Q−1))
          *   **QINV**: The modular inverse of Q relative to P
      * - KeyUsage
        - 2
        - Purpose of the key.
        - Hsm_KeyUsageType
        -
          Supported key usages:

          *   **0x0**: General usage (key image update)
          *   **0x1**: Key image update
          *   **0x2**: Secure boot of SBL
          *   **0x3**: Secure boot of BL31
          *   **0x4**: Secure boot of OP-TEE
          *   **0x6**: Secure boot of U-Boot
          *   **0x7**: Load BPU
          *   **0x8**: Reserved for future usecase
          *   **0x9**: Import key into HSM
          *   **0xA**: Host Root Certificate Authority
          *   **0xB**: Decrypt efusemap in factory
          *   **0xC**: Use for key store by keyimage
          *   **0xD**: Use for key store by KEK
      * - KeyFlags
        - 2
        - Access permissions and key attributes.
        - Hsm_KeyFlagType
        - ENC, DEC, SIGN, VERIFY, EXCHANGE, DERIVE, AUTH, WRITE_PROT, DEBUG_PROT, EXPORTABLE
      * - KeyOwner
        - 2
        - Owner identifier of the key.
        - Hsm_CoreTypeType
        -
          Supported core types:

          *   **0x0**: None
          *   **0x1**: HSM R52 core
          *   **0x2**: MCU R52 core
          *   **0x4**: Main A78 core
          *   **0x8**: Main Partition 0
          *   **0x10**: Main Partition 1
          *   **0x20**: Main Virtual Machine 0
          *   **0x40**: Main Virtual Machine 1
          *   **0x80**: Main Virtual Machine 2
          *   **0x100**: Main Virtual Machine 3
          *   **0xFDFF**: Core type mask
      * - Reserve
        - 8
        - Reserved field.
        - Integer
        - –

2.3 Generation of Key Image
---------------------------

.. req-sw:: Generation of Key Image
   :id: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_08
   :da_safety_integrity: QM
   :derives: CB_276402
   :da_general_comment: Reviewed with KDD6KOR, KAK8KOR, NJN6KOR
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_test_platform: Review
   :da_verification_criteria: Successful generation of Key Image
   :da_cfr_index: Low
   :da_req_category: REQ

   Key Image binaries shall be generated only if all mandatory structures are provided in the configuration.  
   The binaries are generated through the build process using command ``bdm hbbin``.

.. req-sw:: Key Image Root Public Key Support for Secure Access
   :id: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_09
   :da_safety_integrity: QM
   :derives: CB_276402, CB_507503, CB_507493, CB_507491
   :da_general_comment: Reviewed with KDD6KOR, KAK8KOR, NJN6KOR
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_test_platform: Review
   :da_verification_criteria: Positive response for ``0x2762`` Secure Access request
   :da_cfr_index: Low
   :da_req_category: REQ

   The Key Image shall support customer project-specific Bosch Root public key.

2.4 Utilizing the Keys from Key Image for Crypto Operations
------------------------------------------------------------

.. req-sw:: Accessing Keys from Key Image
   :id: REQ_SW_SYSTEM_SECURITY_KEY_IMAGE_10
   :da_safety_integrity: QM
   :derives: CB_276402
   :da_general_comment: Reviewed with KDD6KOR, KAK8KOR, NJN6KOR
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_test_platform: Review
   :da_verification_criteria: Print/trace logs shall confirm that the API Crypto_GetKeyIdInImage is invoked for retrieving the Key ID.
   :da_cfr_index: Low
   :da_req_category: REQ

   - The host shall retrieve the Key ID from the Key Image exclusively through the API ``Crypto_GetKeyIdInImage``.
   - The retrieved Key ID shall be used for cryptographic operations.