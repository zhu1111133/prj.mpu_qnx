.. _08_QNX_Trusted_Disk:

08. QNX Trusted Disk (QTD)
============================

QNX Trusted Disk (QTD) devices provide integrity protection of the underlying disk data in secure boot environments. The QTD protection mechanism is based on a Merkle tree and is supported by the fs-qtd.so shared object.
When building a QTD image, a metadata hash tree is constructed from the blocks of the source filesystem image. On read access, it uses the hash tree metadata to verify the integrity of the data. If the verification fails, an error is returned instead.
The QTD metadata is signed and verified using a key pair. The signature is the root of trust. Verifying the signature ensures that the root hash of the tree is valid and hasn't been tampered.
The following chapter describes QTD requirements.

.. req-sw:: QTD mechanism
   :id: REQ_SW_SYSTEM_SECURITY_QTD_01
   :da_safety_integrity: 
   :derives: CB_276419, CB_276375
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 
   :da_cfr_index: Low

   The integrity of QNX applications shall be protected by QNX Trusted Disk(QTD) mechanism.

.. req-sw:: QTD enabled partitions
   :id: REQ_SW_SYSTEM_SECURITY_QTD_02
   :da_safety_integrity: 
   :derives: CB_276419, CB_276375
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 
   :da_cfr_index: Low

   QTD shall be enabled for system, basesystem, BSW, ASW and dataset partitions.

.. req-sw:: QTD partitions read only
   :id: REQ_SW_SYSTEM_SECURITY_QTD_03
   :da_safety_integrity: 
   :derives: CB_276419
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 
   :da_cfr_index: Low

   Once QTD is enabled, the partitions shall become read only.

.. req-sw:: QTD partitions Integrity
   :id: REQ_SW_SYSTEM_SECURITY_QTD_04
   :da_safety_integrity: 
   :derives: CB_276419
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 
   :da_cfr_index: Low

   QTD shall use the hash tree and QTD metadata signature to verify the integrity of the data.

.. req-sw:: QTD integrity algorithm
   :id: REQ_SW_SYSTEM_SECURITY_QTD_05
   :da_safety_integrity: 
   :derives: CB_276419
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 
   :da_cfr_index: Low

   QTD shall use ECDSA_SECP256 signing algorithm with SHA256 hashing to ensure the integrity of the partitions.

QTD Image Generation
------------------------

.. req-sw:: QTD Signature generation utility
   :id: REQ_SW_SYSTEM_SECURITY_QTD_06
   :da_safety_integrity: 
   :derives: CB_276419
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 
   :da_cfr_index: Low

   The QTD images shall be generated using mkqfs utility with filesystem type qtd.

.. req-sw:: QTD Signature generation key
   :id: REQ_SW_SYSTEM_SECURITY_QTD_07
   :da_safety_integrity: 
   :derives: CB_276419
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 
   :da_cfr_index: Low

   The private key used for by mkqfs utility to sign the partitions shall be stored in Bosch Trust Center.

QTD Partitions Mounting
------------------------

.. req-sw:: QTD images mounting with public key
   :id: REQ_SW_SYSTEM_SECURITY_QTD_08
   :da_safety_integrity: 
   :derives: CB_276419
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 
   :da_cfr_index: Low

   The system shall mount the physical device node using filesystem type qtd with the public key to verify the signature.

..note:: The mount target of REQ_SW_SYSTEM_SECURITY_QTD_08 is the intermediate QTD device node /dev/qtd-<name>. The system then mounts the QTD intermediate device node (/dev/qtd-<name>) as a qnx6 filesystem 

.. req-sw:: QTD Signature verification key
   :id: REQ_SW_SYSTEM_SECURITY_QTD_09
   :da_safety_integrity: 
   :derives: CB_276419
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 
   :da_cfr_index: Low

   The public key used for mounting the QTD enabled partitions shall be stored in QNX IFS.

.. req-sw:: Verification fail system reaction
   :id: REQ_SW_SYSTEM_SECURITY_QTD_10
   :da_safety_integrity: 
   :derives: CB_276419, CB_276375
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 
   :da_cfr_index: Low

   The system shall trigger a system reset if the signature verification fails when mounting the QTD enabled partitions.

Variation for QTD images 
------------------------------------------------

.. req-sw:: QTD varition for release build
   :id: REQ_SW_SYSTEM_SECURITY_QTD_11
   :da_safety_integrity: 
   :derives: CB_276419
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 
   :da_cfr_index: Low

   The QTD mechanisms shall be enabled for release build.

.. req-sw:: QTD varition KMS OFF
   :id: REQ_SW_SYSTEM_SECURITY_QTD_12
   :da_safety_integrity: 
   :derives: CB_276419
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 
   :da_cfr_index: Low

   If the ``PART_BUILD_WITH_KMS_KEYS`` variable is set to OFF, keys from the repository shall be used to sign the QTD images.

..note:: This requirement is for development and testing purpose only. It allows developers to generate QTD images without the need of Bosch Trust Center access. The local keys in the repository are the keys delivered by Horizon and shall be common across all customers.

.. req-sw:: QTD varition KMS OFF
   :id: REQ_SW_SYSTEM_SECURITY_QTD_13
   :da_safety_integrity: 
   :derives: CB_276419
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 
   :da_cfr_index: Low

   If the ``PART_BUILD_WITH_KMS_KEYS`` variable is set to ON, keys from the Bosch Trust Center shall be used to sign the QTD images.