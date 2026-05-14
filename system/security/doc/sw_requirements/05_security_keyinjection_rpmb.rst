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
   :widths: 20 20 20

   * - Key ID (Value)
     - Key Type
     - Key Size (in bytes)

   * - RPMB_AES256 (1)
     - TEE_TYPE_AES
     - 32 (in raw binary format)
   * - RPMB_ECDSA256_PUB (2)
     - TEE_TYPE_ECDSA_PUBLIC_KEY
     - 182 (in .pem format)
   * - RPMB_RSA2048_PUB (3)
     - TEE_TYPE_RSA_PUBLIC_KEY
     - 460 (in .pem format)
  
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
     - 0x01 — indicates a request from MCU to MPU

   * - [1]
     - Subfunction
     - 0x01 = inject key; 0x03 = injection status

   * - [2-3]
     - Key Data Length
     - length of the key data

   * - [4 … N]
     - Payload
     - Key ID (1 byte) + Key Length (2 bytes) + Key Data (N bytes)

**IPC Frame Format (Response, MPU → MCU):**

.. list-table::
   :header-rows: 1
   :widths: 15 15 70

   * - Byte(s)
     - Field
     - Description

   * - [0]
     - Message ID
     - 0x02 — indicates a response from MPU to MCU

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

Replay Protected Memory Block
-------------------------------

.. req-sw:: RPMB Partition Usage for Security Data Storage
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_01
   :da_safety_integrity: QM
   :derives: CB_507472, CB_507471, CB_276406, CB_507473, CB_276407, CB_507493, CB_507491, CB_276459, CB_507503, CB_507466
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, VMT2KOR and DMU4KOR
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Agreed
   :da_test_platform: Review
   :da_verification_criteria: 1. Review the interface used to inject the key into RPMB
   :da_cfr_index: Low
   :da_req_category: REQ

   The security component shall use the RPMB (Replay Protected Memory Block) partition of the eMMC for storing the keys injected via UDS 0x31 Routine.

.. req-sw:: Key Injection Access Control via UDS Service
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_02
   :da_safety_integrity: QM
   :derives: CB_507472, CB_507471, CB_276406, CB_507473, CB_276407
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, VMT2KOR and DMU4KOR
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Agreed
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Attempt key injection via UDS service 0x31 RID 0xF1EC without unlocking SEC_LVL_31 (RB Secure Access). 
                              Verify the request is rejected. Then unlock SEC_LVL_31 and confirm the injection proceeds.
   :da_cfr_index: Low
   :da_req_category: REQ

   The security component shall provide a mechanism to inject the keys into RPMB after unlocking RB Secure Access on MCU.

.. req-sw:: RPMB Data Encryption
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_03
   :da_safety_integrity: QM
   :derives: CB_507472, CB_507471, CB_276406, CB_507473, CB_276407, CB_507463
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, DMU4KOR.
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Agreed
   :da_test_platform: Review
   :da_verification_criteria: 1. Code review - verify that keys written to RPMB secure storage is encrypted using AES CBC-256 mode before being written to the partition. 
                              2. Verify that the implementation adheres to MISRA C/C++ coding rules and is free of static analysis defects (Coverity/QAC).
   :da_cfr_index: Low
   :da_req_category: REQ

   Before keys are stored into RPMB, security component shall encrypt the keys using AES CBC-256 mode to ensure the confidentiality of the keys.

.. note:: Requirement REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_03 is already implemented by Horizon. No additional implementation from Bosch.

.. req-sw:: RPMB Data Integrity
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_04
   :da_safety_integrity: QM
   :derives: CB_507472, CB_507471, CB_276406, CB_507473, CB_276407, CB_507503, CB_507467
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, DMU4KOR.
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Agreed
   :da_test_platform: Review
   :da_verification_criteria: Code and concept review. Verify that the key injection process includes HMAC-SHA256 computation and verification to ensure the integrity and authenticity of the data being injected into RPMB.
   :da_cfr_index: Low
   :da_req_category: REQ

   Before keys are written/read, to/from RPMB, security component shall generate/verify the integrity using HMAC-SHA256 algorithm.

.. note:: Requirement REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_04 is an inherent RPMB requirement and does not require any additional Bosch-specific implementation.

.. req-sw:: RPMB Secure Storage Path Convention
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_05
   :da_safety_integrity: QM
   :derives: CB_507473, CB_507493, CB_507491, CB_276459, CB_507503
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, DMU4KOR.
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Agreed
   :da_test_platform: Review
   :da_verification_criteria: Verify that the key can be accessed for cryptographic operations using the path ``/storage/secure/RB_SEC_STORAGE_`` + Key ID value.
   :da_cfr_index: Low
   :da_req_category: REQ

   For every injected key, security component shall store the key in RPMB under the path ``/storage/secure/RB_SEC_STORAGE_`` concatenated with the Key ID value.

Key Injection Application
-------------------------------

.. req-sw:: Key Injection Request Routing via IPC
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_06
   :da_safety_integrity: QM
   :derives: CB_507472, CB_507471, CB_276406, CB_507473
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, DMU4KOR.
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Agreed
   :da_test_platform: Debugger_HoL
   :da_verification_criteria: 1. Send UDS command 31| 01| F1EC| KeyPayload service to inject the key and 31| 03| F1EC to check the status of injected key.
                              1. Observe the trace prints (IPC instance and channel)
   :da_cfr_index: Low
   :da_req_category: REQ

   The security components on MPU shall receive the key injection commands from fv_sec component on MCU over IPC Instance 3, Channel 0.
   
.. req-sw:: Key Injection Response Routing via IPC
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_07
   :da_safety_integrity: QM
   :derives: CB_507472, CB_507471, CB_276406, CB_507473
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, DMU4KOR.
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Agreed
   :da_test_platform: Debugger_HoL
   :da_verification_criteria: 1. Send UDS command 31| 01| F1EC| KeyPayload service to inject the key and 31| 03| F1EC to check the status of injected key.
                              2. Observe the trace prints (IPC instance and channel)
   :da_cfr_index: Low
   :da_req_category: REQ
   
   The security component on MPU shall send the respective key injection response back to fv_sec on MCU over IPC Instance 3, Channel 1.

.. req-sw:: IPC Background Polling Thread
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_08
   :da_safety_integrity: QM
   :derives: CB_507472, CB_507471, CB_276406, CB_507473
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, VMT2KOR and DMU4KOR
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Agreed
   :da_test_platform: BSW_HoL, Debugger_SoL
   :da_verification_criteria: 1. Disable the key inject application via SSH and trigger UDS service 0x31 RID 0xF1EC. Since the application is unavailable, key injection request is rejected (NRC 0x10 - General Reject is received)
                              1. Unit test ReadIPCdataPerEachcycle_sec function.
   :da_cfr_index: Low
   :da_req_category: REQ

   The security component shall poll for key injection request over IPC.

Functional Behaviour
-------------------------------

.. req-sw:: Key Payload Structure
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_09
   :da_safety_integrity: QM
   :derives: CB_507472, CB_507471, CB_276406, CB_507473
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, DMU4KOR.
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Agreed
   :da_test_platform: Review
   :da_verification_criteria: Review the IPC RX frame received by the MPU and verify that the key payload contains the Key ID, Key Length, and the key data of the declared length.
   :da_cfr_index: Low
   :da_req_category: REQ

   The security component shall receive the key payload using the IPC, containing Key ID (1 byte) + Key Length (2 bytes) + Key Data (N bytes).

.. req-sw:: Subfunction 01 — Key Injection Initialisation
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_10
   :da_safety_integrity: QM
   :derives: CB_507472, CB_507471, CB_276406, CB_507473, CB_507466, CB_507467
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, VMT2KOR and DMU4KOR
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Agreed
   :da_test_platform: BSW_HoL, Debugger_SoL
   :da_verification_criteria: 1. Send UDS command 31| 01| F1EC| KeyPayload service to inject the key 71| 01| F1EC| 32| 00 is received as response.
                              1. Unit test InitKeyInjection function.
   :da_cfr_index: Low
   :da_req_category: REQ

   When Key Injection request with subfunction 0x01 is received over the IPC, the security component shall validate the Key ID, key length and initialize the secure storage Trusted Application.

.. req-sw:: Key ID Validation
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_11
   :da_safety_integrity: QM
   :derives: CB_507472, CB_507471, CB_276406, CB_507473
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, VMT2KOR and DMU4KOR
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Agreed
   :da_test_platform: BSW_HoL, Debugger_SoL
   :da_verification_criteria: 1. Send UDS command 31| 01| F1EC| KeyPayload service to inject the key, with keyid in keypayload not matching any key ID in Key List. 71| 01| F1EC| 31| 01 is received as response.
                              2. Unit test InitKeyInjection function for condition in (1.) and check the return value, it should be E_KEYID_INVALID.
   :da_cfr_index: Low
   :da_req_category: REQ

   The security component on MPU shall return ``KEYID INVALID`` as response to fv_sec on MCU if the Key ID in the key payload is other than the keys listed in table ``RPMB Dynamic Key Storage``.

.. req-sw:: Key Length Validation
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_12
   :da_safety_integrity: QM
   :derives: CB_507472, CB_507471, CB_276406, CB_507473
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, VMT2KOR and DMU4KOR
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Agreed
   :da_test_platform: BSW_HoL, Debugger_SoL
   :da_verification_criteria: 1. Send UDS command 31| 01| F1EC| KeyPayload service to inject the key, with Key length in payload set to 'x' and Key data provided is x bytes where x is not a supported key length. 71| 01| F1EC| 31| 02 is received as response.
                              2. Unit test InitKeyInjection function for condition in (1.) and check the return value, it should be E_KEY_TYPE_INVALID.
   :da_cfr_index: Low
   :da_req_category: REQ

   The security component on MPU shall return ``KEY TYPE INVALID`` as response to fv_sec on MCU if the injected key length does not match the key length listed in table ``RPMB Dynamic Key Storage``.

.. req-sw:: Key Initialization Validation
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_13
   :da_safety_integrity: QM
   :derives: CB_507472, CB_507471, CB_276406, CB_507473
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, VMT2KOR and DMU4KOR
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Agreed
   :da_test_platform: BSW_HoL, Debugger_SoL
   :da_verification_criteria: 1. Send UDS command 31| 01| F1EC| KeyPayload service to inject the key 71| 01| F1EC| 32| 00 is received as response.
                              2. Unit test ``InitKeyInjection`` with a successful TA initialization and confirm the return value is E_RESP_OK.
                              3. Unit test ``InitKeyInjection`` with TA initialization forced to fail and confirm the return value is E_RESP_GENERAL_ERROR.
   :da_cfr_index: Low
   :da_req_category: REQ

   The security component on MPU shall return ``RESP OK`` as response if the secure storage Trusted Application initialization is successful, else ``RESP GENERAL ERROR`` to fv_sec on MCU.

.. req-sw:: Subfunction 01 — Key Injection Execution After Successful Init
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_14
   :da_safety_integrity: QM
   :derives: CB_507472, CB_507471, CB_276406, CB_507473
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, DMU4KOR.
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Agreed
   :da_test_platform: Debugger_SoL, Debugger_HoL
   :da_verification_criteria: 1. Unit test ``InjectKeyIntoRPMB`` function.
                              2. Modify the return value of InitKeyInjection function and verify that the keys are not injected into RPMB.
   :da_cfr_index: Low
   :da_req_category: REQ

   The security component shall perform the key injection into RPMB on successful key injection request validation and secure storage Trusted Application initialization.

.. req-sw:: Key Store Error Code Mapping
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_15
   :da_safety_integrity: QM
   :derives: CB_507472, CB_507471, CB_276406, CB_507473
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, DMU4KOR. Requirement is obsolete as function names are not in scope for SWE.1 and will be handled in design.
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Obsolete
   :da_test_platform: Debugger_SoL
   :da_verification_criteria: Unit test InjectKeyResult function
   :da_cfr_index: Low
   :da_req_category: REQ

   The result of ``InjectKeyIntoRPMB`` shall be mapped to the internal return code enumeration using ``InjectKeyResult`` and the mapped result shall be stored in the global result variable.

.. req-sw:: Subfunction 03 — Injection Result Query
   :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECT_16
   :da_safety_integrity: QM
   :derives: CB_507472, CB_507471, CB_276406, CB_507473
   :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, VMT2KOR and DMU4KOR
   :da_safety_relevance: NO
   :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
   :da_security_relevance: YES
   :da_status: Agreed
   :da_test_platform: BSW_HoL, Debugger_SoL
   :da_verification_criteria: 1. Send UDS command 31| 03| F1EC service to check the routine results 71| 01| F1EC| 30| xx is received as response. (Refer Key Injection Return Codes table for expected value of xx based on the result of key injection)
                              2. After a key injection sequence triggered by subfunction 0x01, send an IPC subfunction 0x03 request and verify the response byte contains the same result code as was returned by the last ``InjectKeyIntoRPMB`` call.
                              3. Unit test InjectKeyIntoRPMB to return different error codes and verify that the same code is returned in the global result variable and in the IPC response when subfunction 0x03 is triggered.
   :da_cfr_index: Low
   :da_req_category: REQ

   The security component on MPU shall respond with the return codes to fv_sec on MCU after remapping it to corresponding internal return code during key injection into RPMB.

.. req-sw:: Key injection IPC response message format
  :id: REQ_SW_SYSTEM_SECURITY_RPMB_KEY_INJECTION_17
  :da_safety_integrity: QM
  :derives: CB_507472, CB_507471, CB_276406, CB_507473
  :da_general_comment: Reviewed by NJN6KOR, DBE6KOR, DMU4KOR. 
  :da_safety_relevance: NO
  :da_feature_name: PDS_MPC4_ECUPersistentDataStorage_FNID_1283
  :da_security_relevance: YES
  :da_status: Agreed
  :da_test_platform: Debugger_HoL
  :da_verification_criteria: 1. Monitor the data sent via IPC to MCU when F1EC service is triggered.
  :da_cfr_index: Low
  :da_req_category: REQ

  The security component on MPU shall construct an RPMB key injection response message containing:
      | messageID (request identifier)
      | subfunc (subfunction)
      | response code (key length)
