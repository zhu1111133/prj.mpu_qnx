.. _05_Security_Keyinjection_RPMB:

05. Security Keyinjection RPMB
=================================

-------------------------
1. General Description
-------------------------

The RPMB (Replay Protected Memory Block) is one of the eMMC partitions dedicated to store security related information such as keys, certificates etc. The RPMB partition is protected through replay protection protocol that prevents it from replay attacks.
The partition helps in maintaining the confidentiality of the stored data by using encryption in AES CBC-256 mode and replay protection protocol.
The keys can be dynamically injected into RPMB using UDS 0x31 Service RID 0xF1EC in Robert Bosch End of Line.

.. list-table:: RPMB Dynamic Key Storage
   :header-rows: 1
   :widths: 25 30 20 25

   * - Key ID (Value)
     - Key Type
     - Key Length (bytes)
     - Key Bit Size

   * - OTA Encryption Key (0x01)
     - TEE_TYPE_AES
     - 32 (raw binary)
     - 256

   * - OTA Signature Verification Key (0x02)
     - TEE_TYPE_ECDSA_PUBLIC_KEY
     - 178 (PEM format)
     - 256

   * - RSA Public Key (0x03)
     - TEE_TYPE_RSA_PUBLIC_KEY
     - 460 (PEM format)
     - 2048

The key injection routine is protected by RB Secure Access (SEC_LVL_31) and the service is executed over CAN (via MCU).

The diagnostic request is routed from DIA (MCU) to SEC (MCU), which in turn invokes the SEC component on the MPU side to perform the actual key injection into RPMB via IPC. The result of the key injection is returned from SEC (MPU) to SEC (MCU) via IPC and subsequently forwarded to DIA (MCU). The final result is transmitted as a response to the diagnostic tester tool.

IPC Instance 3 is used for all key injection communication. Channel 0 is the RX channel used by the MPU to receive key injection commands from the MCU. Channel 1 is the TX channel used by the MPU to send the key injection response back to the MCU. 

**IPC Frame Format (Request, MCU → MPU):**

.. list-table::
   :header-rows: 1
   :widths: 15 15 70

   * - Byte(s)
     - Field
     - Description

   * - [0]
     - Message ID
     - Always 0x01 — indicates a request from MCU to MPU

   * - [1]
     - Subfunction
     - 0x01 = inject key; 0x03 = injection status

   * - [2-3]
     - Key Data Length
     - length of the key data

   * - [4 … N]
     - Payload
     - Key ID (1 byte) + Key Length (2 bytes, big-endian) + Key Data (N bytes)

**IPC Frame Format (Response, MPU → MCU):**

.. list-table::
   :header-rows: 1
   :widths: 15 15 70

   * - Byte(s)
     - Field
     - Description

   * - [0]
     - Message ID
     - Always 0x02 — indicates a response from MPU to MCU

   * - [1]
     - Subfunction
     - subfunction from the request

   * - [2]
     - Result
     - Return code (see return code table below)

.. list-table:: Key Injection Return Codes
   :header-rows: 1
   :widths: 15 35 50

   * - Code (hex)
     - Enum Name
     - Description

   * - 0x00
     - E_RESP_OK
     - Operation completed successfully

   * - 0x01
     - E_KEYID_INVALID
     - Key ID is not in the supported key list

   * - 0x02
     - E_KEY_TYPE_INVALID
     - Key length does not match the expected length for the given Key ID

   * - 0x03
     - E_RESP_GENERAL_ERROR
     - General error (null payload, key store init failure, or unknown subfunction / message ID)

   * - 0x04
     - E_RPMB_ERR_GENERIC
     - Generic RPMB key store error

   * - 0x05
     - E_RPMB_PARAM_ERROR
     - Invalid parameter passed to key store API

   * - 0x06
     - E_RPMB_KEYPATH_ERROR
     - Key storage path error 

   * - 0x07
     - E_RPMB_ERR_MALLOC
     - Memory allocation failure

   * - 0x08
     - E_RPMB_ERR_FILEOPEN
     - Failed to open key storage file

   * - 0x09
     - E_RPMB_ERR_DELFILE
     - Failed to delete key storage file

   * - 0x0A
     - E_RPMB_ERR_FILEWR
     - Failed to write key storage file

   * - 0x0B
     - E_RPMB_ERR_FILERD
     - Null file handle (mapped from HBST_STORE_ERR_FILENULL)

   * - 0x0C
     - E_RPMB_ERR_FILENULL
     - Null file reference

   * - 0x0D
     - E_RPMB_ERR_OLDFILE
     - Outdated key file detected

   * - 0x0E
     - E_RPMB_ERR_BADFILE
     - Corrupt or malformed key file

   * - 0x0F
     - E_RPMB_ERR_VERIFY
     - Key verification failure

   * - 0x10
     - E_RPMB_ERR_ENCRYPT
     - Encryption operation failure

   * - 0x11
     - E_RPMB_ERR_FILELCK
     - File lock error

   * - 0x12
     - E_RPMB_ERR_FILEUNLCK
     - File unlock error

   * - 0x13
     - E_RPMB_ERR_CIPHER
     - Cipher operation failure

   * - 0x14
     - E_RPMB_ERR_HASH
     - Hash computation failure

   * - 0x15
     - E_RESP_PENDING
     - Operation is pending

   * - 0x16
     - E_RESP_NOT_OK
     - Operation did not succeed (default / unknown key store error)

   * - 0x17
     - E_RESP_AES_ENCRYPT_ERR
     - AES key TEE import or device-KEK encryption failure

-------------------------
1. Requirements
-------------------------

.. req-sw:: Key Payload Structure
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_1
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Review the IPC RX frame received by the MPU and verify that byte [4] is the Key ID, bytes [5,6] are Key Length, and bytes [7 onwards] contains the key data of the declared length.
   :da_cfr_index: Low
   :da_req_category: REQ

  The key payload in the IPC request frame shall contain Key ID (1 byte) + Key Length (2 bytes, big-endian) + Key Data (N bytes).

.. req-sw:: Key Store Initialization
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_2
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Debugger_SoL
   :da_verification_criteria: 1. Unit test Unit test InitKeyInjection function.
   :da_cfr_index: Low
   :da_req_category: REQ

  Key Inject app shall use ``InitKeyInjection`` interface to validate the key ID, supported key length and initialize the secure storage trusted application. 

.. req-sw:: Key ID Validation
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_3
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: BSW_HoL, Debugger_SoL
   :da_verification_criteria: 1. Send UDS command 31| 01| F1EC| KeyPayload service to inject the key, with keyid in keypayload not matching any key ID in Key List. 71| 01| F1EC| 31| 01 is received as response.
                              1. Unit test InitKeyInjection function for condition in (1.) and check the return value, it should be E_KEYID_INVALID.
   :da_cfr_index: Low
   :da_req_category: REQ

  Key Inject App shall return E_KEYID_INVALID to MCU if the Key ID in the key payload is not present in the supported key list, 

.. req-sw:: Key Length Validation
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_3
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: 1. Send UDS command 31| 01| F1EC| KeyPayload service to inject the key, with Key length in payload set to 'x' and Key data provided is x bytes where x is not a supported key length. 71| 01| F1EC| 31| 02 is received as response.
                              2. Unit test InitKeyInjection function for condition in (1.) and check the return value, it should be E_KEY_TYPE_INVALID.
   :da_cfr_index: Low
   :da_req_category: REQ

  Key Inject App shall return E_KEY_TYPE_INVALID to MCU if the injected key length does not match the key length supported by the key type.

.. req-sw:: Key Initialization Validation
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_3
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: 1. Send UDS command 31| 01| F1EC| KeyPayload service to inject the key 71| 01| F1EC| 32| 00 is received as response.
                              2. Unit test InitKeyInjection function for condition in (1.) and check the return value, it should be E_RESP_OK.
                              3. Unit test InitKeyInjection function with initialization not ok and check the return value, it should be E_RESP_GENERAL_ERROR.
   :da_cfr_index: Low
   :da_req_category: REQ

  Key Inject App shall return E_RESP_OK if the secure storage TA initialization is successful, else it returns E_RESP_GENERAL_ERROR to MCU.

.. req-sw:: AES Key - TEE Import and Device-KEK Encryption
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_7
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Debugger_SoL
   :da_verification_criteria: 1. Unit test Unit test InitKeyInjection function.
   :da_cfr_index: Low
   :da_req_category: REQ

  Key Inject app shall use ``InjectKeyIntoRPMB`` interface to inject the key into RPMB. 

..note:: The key will be stored in RPMB secure storage under the path  ``/storage/secure/RB_SEC_STORAGE_`` + Key ID.

.. req-sw:: Key Store Error Code Mapping
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_8
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Simulate each hb_st_key_store error return code listed below and confirm that InjectKeyResult maps it to the correct E_rpmb_keyinject_ret_value.
   :da_cfr_index: Low
   :da_req_category: REQ

   The result of ``InjectKeyIntoRPMB`` shall be mapped to the internal return code using ``InjectKeyResult`` and stored in a global variable.

.. req-sw:: Subfunction 03 — Injection Status Query
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_22
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: After a key injection attempt via security_app_subfunc01 / security_app_injection, call security_app_subfunc03 and confirm the returned value equals the result stored in g_respRPMB from the last injection.
   :da_cfr_index: Low
   :da_req_category: REQ

   ``security_app_subfunc03`` shall return the current value of ``g_respRPMB`` as a ``uint8_t``, representing the result code of the most recent RPMB key injection operation.