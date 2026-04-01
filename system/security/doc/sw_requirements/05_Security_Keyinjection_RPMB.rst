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

   * - [2–3]
     - Key Data Length
     - length of the key data

   * - [4 … 4+N+2]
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
     - Echo of the subfunction from the request (0xFF on error)

   * - [2]
     - Result
     - Return code from ``E_rpmb_keyinject_ret_value`` (see return code table below)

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
     - Key storage path error or file read error (mapped from both HBST_STORE_ERR_KEYPATH and HBST_STORE_ERR_FILERD)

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
   :da_verification_criteria: Inspect the IPC RX frame received by the MPU and verify that byte [4] is the Key ID, bytes [5–6] are the big-endian Key Length, and bytes [7 onwards] contain the raw key data of the declared length.
   :da_cfr_index: Low
   :da_req_category: REQ

   The key payload embedded in the IPC request frame (starting at byte offset 4) shall be structured as: Key ID (1 byte) + Key Length (2 bytes, big-endian) + Key Data (N bytes).

.. req-sw:: Supported Key Types
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_2
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Inject each supported key type with its correct length and confirm E_RESP_OK (0x00) is returned. Inject a key with an unsupported Key ID (e.g. 0xFF) and confirm E_KEYID_INVALID (0x01) is returned.
   :da_cfr_index: Low
   :da_req_category: REQ

   The key injection component shall support the following key types:

   - Key ID 0x01: OTA Encryption Key — type TEE_TYPE_AES, expected key length 32 bytes, key bit size 256.
   - Key ID 0x02: OTA Signature Verification Key — type TEE_TYPE_ECDSA_PUBLIC_KEY, expected key length 178 bytes, key bit size 256.
   - Key ID 0x03: RSA Public Key — type TEE_TYPE_RSA_PUBLIC_KEY, expected key length 460 bytes, key bit size 2048.

   Any Key ID not in this list shall be rejected.

.. req-sw:: Key ID Validation
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_3
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Send a key injection request with an unsupported Key ID and confirm that InitKeyInjection returns E_KEYID_INVALID (0x01) and the IPC response carries 0x01 in the result byte.
   :da_cfr_index: Low
   :da_req_category: REQ

   If the Key ID extracted from byte [0] of the key payload is not present in the supported key list, ``InitKeyInjection`` shall return E_KEYID_INVALID (0x01) and key injection shall not proceed.

.. req-sw:: Key Length Validation
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_4
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Send a key injection request with a valid Key ID but a key length that does not match the expected value in the key list. Confirm that InitKeyInjection returns E_KEY_TYPE_INVALID (0x02) and the IPC response carries 0x02 in the result byte.
   :da_cfr_index: Low
   :da_req_category: REQ

   If the key length extracted from bytes [1–2] (big-endian) of the key payload does not equal the expected length for the given Key ID, ``InitKeyInjection`` shall return E_KEY_TYPE_INVALID (0x02) and key injection shall not proceed.

.. req-sw:: Null Payload Rejection
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_5
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Call InitKeyInjection and InjectKeyIntoRPMB each with a null pointer argument and confirm that each returns E_RESP_GENERAL_ERROR (0x03) without accessing the pointer.
   :da_cfr_index: Low
   :da_req_category: REQ

   If the key payload pointer passed to ``InitKeyInjection`` or ``InjectKeyIntoRPMB`` is null, the function shall return E_RESP_GENERAL_ERROR (0x03) immediately without any further processing.

.. req-sw:: Key Store Initialization
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_6
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Simulate a failure of hb_st_key_init (return value != HBST_OK) and confirm that InitKeyInjection returns E_RESP_GENERAL_ERROR (0x03) and InjectKeyIntoRPMB is not called.
   :da_cfr_index: Low
   :da_req_category: REQ

   ``InitKeyInjection`` shall call ``hb_st_key_init(NULL, NULL)`` after successful validation of the key payload. If ``hb_st_key_init`` does not return HBST_OK, ``InitKeyInjection`` shall return E_RESP_GENERAL_ERROR (0x03) and the injection shall not proceed.

.. req-sw:: AES Key - TEE Import and Device-KEK Encryption
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_7
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Inject a valid AES key (Key ID 0x01). Confirm that hb_st_key_import is called with key_st_type=0x00 (plaintext), that hb_st_skey_read is subsequently called to retrieve the device-KEK-encrypted blob, and that the blob length is non-negative. If either step fails, confirm that E_RESP_AES_ENCRYPT_ERR (0x17) is returned and hb_st_key_deinit is called.
   :da_cfr_index: Low
   :da_req_category: REQ

   For AES keys (Key ID 0x01), ``InjectKeyIntoRPMB`` shall:

   1. Build an ``hb_key_meta_data`` structure with ``key_st_type = 0x00`` (plaintext), ``version = 0xbadbeef``, ``key_src = 0``, ``export_type = 0``, ``key_type = TEE_TYPE_AES``, ``keysize = 256``, ``keydata_len`` set to the actual key size, ``digest_len = 0``, and copy the key payload into the structure.
   2. Import the plaintext key into the TEE via ``hb_st_key_import(NULL, key_meta_data)``. If the returned serial number is negative, return E_RESP_AES_ENCRYPT_ERR (0x17) after calling ``hb_st_key_deinit``.
   3. Read the device-KEK-encrypted key blob via ``hb_st_skey_read`` using a minimum read buffer of 96 bytes. If the returned encrypted length is negative, return E_RESP_AES_ENCRYPT_ERR (0x17) after calling ``hb_st_key_deinit``.

.. req-sw:: AES Key - Encrypted Storage to RPMB
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_8
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: After a successful AES key TEE import and hb_st_skey_read, confirm that hb_st_key_store is called with an hb_key_meta_data structure where key_st_type=0b1 (device-KEK-encrypted), store_mode=SECURE_STORAGE_PRIVATE_RPMB, and the payload contains the encrypted blob returned by hb_st_skey_read.
   :da_cfr_index: Low
   :da_req_category: REQ

   After successfully reading the device-KEK-encrypted AES key blob, ``InjectKeyIntoRPMB`` shall store it to RPMB via ``hb_st_key_store`` using an ``hb_key_meta_data`` structure with:

   - ``version = 0xbadbeef``
   - ``key_src = 0``
   - ``export_type = 0``
   - ``key_st_type = 0b1`` (device-KEK-encrypted)
   - ``key_type = TEE_TYPE_AES``
   - ``keysize = 256``
   - ``keydata_len`` = the encrypted blob length returned by ``hb_st_skey_read``
   - ``store_mode = SECURE_STORAGE_PRIVATE_RPMB``
   - payload set to the encrypted blob

   The memory allocated for the encrypted metadata shall be freed after the store call.

.. req-sw:: Asymmetric Key Metadata Composition and Storage
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_9
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Inject a valid ECDSA or RSA key (Key ID 0x02 or 0x03) and confirm that hb_st_key_store is called with hb_key_meta_data where key_st_type=0b00000, store_mode=SECURE_STORAGE_PRIVATE_RPMB, key_type and keysize match the KeyList entry, and the payload equals the received key data.
   :da_cfr_index: Low
   :da_req_category: REQ

   For asymmetric keys (Key ID 0x02 and 0x03), ``InjectKeyIntoRPMB`` shall store the key directly to RPMB via ``hb_st_key_store`` using an ``hb_key_meta_data`` structure with:

   - ``version = 0xbadbeef``
   - ``key_src = 0``
   - ``export_type = 0``
   - ``key_workspace = 0`` (HSM)
   - ``keydata_len`` = size of the key payload in bytes
   - ``data_type = 0``
   - ``key_type`` = value from the key list for the given Key ID
   - ``keysize`` = bit size from the key list for the given Key ID
   - ``digest_len = 0``
   - ``store_mode = SECURE_STORAGE_PRIVATE_RPMB``
   - ``key_st_type = 0b00000``
   - payload copied from the received key data

   The allocated metadata buffer shall be freed after the store call.

.. req-sw:: Secure Storage Path
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_10
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Verify that after a successful injection the key file exists at /storage/secure/RB_SEC_STORAGE_<keyid> where <keyid> is the decimal string representation of the Key ID byte (e.g. "1" for Key ID 0x01).
   :da_cfr_index: Low
   :da_req_category: REQ

   The key shall be stored in RPMB secure storage under the path formed by concatenating the prefix ``/storage/secure/RB_SEC_STORAGE_`` with the decimal string representation of the Key ID.

.. req-sw:: Key Store Error Code Mapping
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_11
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

   The result of ``hb_st_key_store`` shall be mapped to the internal return code by ``InjectKeyResult`` as follows:

   - HBST_OK → E_RESP_OK (0x00)
   - HBST_STORE_ERR_GENERIC → E_RPMB_ERR_GENERIC (0x04)
   - HBST_STORE_ERR_PARAM → E_RPMB_PARAM_ERROR (0x05)
   - HBST_STORE_ERR_KEYPATH → E_RPMB_KEYPATH_ERROR (0x06)
   - HBST_STORE_ERR_MALLOC → E_RPMB_ERR_MALLOC (0x07)
   - HBST_STORE_ERR_FILEOPEN → E_RPMB_ERR_FILEOPEN (0x08)
   - HBST_STORE_ERR_DELFILE → E_RPMB_ERR_DELFILE (0x09)
   - HBST_STORE_ERR_FILEWR → E_RPMB_ERR_FILEWR (0x0A)
   - HBST_STORE_ERR_FILERD → E_RPMB_KEYPATH_ERROR (0x06)
   - HBST_STORE_ERR_FILENULL → E_RPMB_ERR_FILERD (0x0B)
   - HBST_STORE_ERR_OLDFILE → E_RPMB_ERR_OLDFILE (0x0D)
   - HBST_STORE_ERR_BADFILE → E_RPMB_ERR_BADFILE (0x0E)
   - HBST_STORE_ERR_VERIFY → E_RPMB_ERR_VERIFY (0x0F)
   - HBST_STORE_ERR_ENCRYPT → E_RPMB_ERR_ENCRYPT (0x10)
   - HBST_STORE_ERR_CIPHER → E_RPMB_ERR_CIPHER (0x13)
   - HBST_STORE_ERR_HASH → E_RPMB_ERR_HASH (0x14)
   - Any other value → E_RESP_NOT_OK (0x16)

.. req-sw:: Key Store Deinitialization
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_12
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Confirm that hb_st_key_deinit is called after hb_st_key_store for both successful and failed store operations, and also after AES TEE import/read failures.
   :da_cfr_index: Low
   :da_req_category: REQ

   ``hb_st_key_deinit`` shall be called after every ``hb_st_key_store`` call and after any AES TEE operation failure (``hb_st_key_import`` or ``hb_st_skey_read``), regardless of the result, to ensure proper release of key store resources.

.. req-sw:: Memory Allocation Failure Handling
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_13
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Simulate malloc failure for both the key_meta_data and enc_meta_data (AES path) allocations. Confirm that E_RPMB_ERR_MALLOC (0x07) is returned in each case, that hb_st_key_deinit is called where applicable, and that no null pointer dereference occurs.
   :da_cfr_index: Low
   :da_req_category: REQ

   If memory allocation (``malloc``) for the key metadata buffer fails, ``InjectKeyIntoRPMB`` shall return E_RPMB_ERR_MALLOC (0x07) immediately. For the AES path, if allocation of the encrypted metadata buffer fails, ``hb_st_key_invalidate`` shall be called on the TEE key serial number and ``hb_st_key_deinit`` shall be called before returning E_RPMB_ERR_MALLOC (0x07).

.. req-sw:: Subfunction 01 — Key Injection Trigger
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_14
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Invoke security_app_subfunc01 with a valid payload and confirm that InitKeyInjection is called and its result is returned immediately if non-zero. If zero, confirm that the function returns without calling InjectKeyIntoRPMB (injection is deferred to security_app_injection).
   :da_cfr_index: Low
   :da_req_category: REQ

   ``security_app_subfunc01`` shall call ``InitKeyInjection`` with the full payload pointer and return its result code. It shall not call ``InjectKeyIntoRPMB`` directly; key injection is deferred to ``security_app_injection``.

.. req-sw:: Security App Injection — Key Injection Execution
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_15
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: After security_app_subfunc01 returns 0x00, confirm that security_app_injection is called with the same payload pointer, that InjectKeyIntoRPMB is called with the payload offset by 3 bytes and the previously extracted key length, and that g_respRPMB is updated with the result.
   :da_cfr_index: Low
   :da_req_category: REQ

   ``security_app_injection`` shall call ``InjectKeyIntoRPMB`` with the key payload pointer advanced by 3 bytes (skipping the Key ID and Key Length header fields) and the key length extracted during ``InitKeyInjection``. The result shall be stored in the member variable ``g_respRPMB``.

.. req-sw:: IPC Command Dispatch — Subfunction 01
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_16
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Send an IPC frame with Message ID 0x01 and subfunction 0x01. Confirm that security_app_subfunc01 is called, that an IPC response with Message ID 0x02, subfunction 0x01, and the result code is sent back to the MCU. Confirm that security_app_injection is called subsequently only if the result code is 0x00.
   :da_cfr_index: Low
   :da_req_category: REQ

   When an IPC frame is received with Message ID 0x01 and subfunction byte 0x01, the key injection application shall:

   1. Extract the payload from byte offset 4 of the IPC frame (length = key data length + 3).
   2. Call ``security_app_subfunc01`` with the payload buffer.
   3. Compose an IPC response frame (Message ID = 0x02, subfunction = 0x01, result = return code) and send it to the MCU via ``ipc_send_keyinject`` on Channel 1.
   4. If and only if the return code is 0x00, call ``security_app_injection`` with the same payload buffer to perform the actual key storage.

.. req-sw:: IPC Command Dispatch — Subfunction 03
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_17
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Send an IPC frame with Message ID 0x01 and subfunction 0x03 after a preceding injection. Confirm that security_app_subfunc03 is called and the response frame carries the result of the last injection in the data byte.
   :da_cfr_index: Low
   :da_req_category: REQ

   When an IPC frame is received with Message ID 0x01 and subfunction byte 0x03, the key injection application shall call ``security_app_subfunc03`` to retrieve the last stored injection result, compose an IPC response frame (Message ID = 0x02, subfunction = 0x03, result = ``g_respRPMB``), and send it to the MCU via ``ipc_send_keyinject`` on Channel 1.

.. req-sw:: IPC Command Dispatch — Unknown Subfunction or Message ID
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_18
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Send an IPC frame with Message ID 0x01 and an unsupported subfunction (e.g. 0x02). Confirm that a NACK response is sent with subfunction = 0xFF and result = 0x03 (E_RESP_GENERAL_ERROR). Repeat with Message ID != 0x01 and confirm the same NACK response.
   :da_cfr_index: Low
   :da_req_category: REQ

   If an IPC frame is received with Message ID 0x01 and an unsupported subfunction, or with a Message ID other than 0x01, the key injection application shall send a NACK response frame (Message ID = 0x02, subfunction = 0xFF, result = 0x03) to the MCU via ``ipc_send_keyinject`` on Channel 1.

.. req-sw:: IPC Response Send with Retry
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_19
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Simulate hb_ipcfhal_send returning a value other than the expected length and confirm that the send is retried up to 5 times with a 1-second delay between each retry. Confirm that an error is logged if all retries are exhausted.
   :da_cfr_index: Low
   :da_req_category: REQ

   ``ipc_send_keyinject`` shall send the response frame via ``hb_ipcfhal_send``. If the number of bytes sent does not equal the expected length, the send shall be retried up to 5 times with a 1-second interval between retries. If all retries are exhausted without success, an error shall be logged.

.. req-sw:: IPC Channel Initialization
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_20
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: At application startup confirm that hb_ipcfhal_getchan_byjson, hb_ipcfhal_init and hb_ipcfhal_config are called for both the RX channel (cpu2mcu_ins3ch0, IPC Instance 3 Channel 0) and the TX channel (cpu2mcu_ins3ch1, IPC Instance 3 Channel 1) using the configuration file /opt/app/secmanager/etc/Sec_ipcfhal_config.json. Confirm that the application exits with EXIT_FAILURE if any initialization step fails.
   :da_cfr_index: Low
   :da_req_category: REQ

   On startup, the key injection application shall initialize both IPC channels using the configuration file ``/opt/app/secmanager/etc/Sec_ipcfhal_config.json``:

   - RX channel ``cpu2mcu_ins3ch0`` (IPC Instance 3, Channel 0): used to receive key injection commands from the MCU.
   - TX channel ``cpu2mcu_ins3ch1`` (IPC Instance 3, Channel 1): used to send key injection responses to the MCU.

   Each channel shall be initialized via ``hb_ipcfhal_getchan_byjson``, ``hb_ipcfhal_init``, and ``hb_ipcfhal_config`` in sequence. If any step fails, the application shall log an error, call ``cleanup_ipc``, and exit with ``EXIT_FAILURE``.

.. req-sw:: IPC Polling Thread
   :id: REQ_SW_SYSTEM_SECURITY_KEYINJECT_APP_21
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: NO
   :da_security_relevance: YES
   :da_status: Submitted
   :da_test_platform: Review
   :da_verification_criteria: Confirm that after successful IPC initialization, a background thread is started that polls the RX channel every 10 ms, calls KeyinjectIPCCmd on each received frame, and terminates cleanly when the application shuts down.
   :da_cfr_index: Low
   :da_req_category: REQ

   After successful IPC channel initialization, the application shall launch a dedicated background thread (``ReadIPCdataPerEachcycle_sec``) that:

   1. Waits 1000 ms (IPC_STARTUP_DELAY_MS) before entering the polling loop.
   2. Polls the RX channel via ``ipc_recv_keyinject`` (``hb_ipcfhal_recv`` with a 5000 ms timeout) every 10 ms (IPC_POLL_INTERVAL_MS).
   3. On receipt of data (return value > 0), stores the received length in ``g_ipc_recv_len`` and calls ``KeyinjectIPCCmd`` to process the frame.
   4. Terminates when the ``g_endflag`` atomic flag is set to true.

   The thread shall be stopped and joined during application shutdown via ``StopIPCPollThread``, which also calls ``cleanup_ipc`` to deinitialize the IPC channels.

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