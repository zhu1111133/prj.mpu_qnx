Key Injection
~~~~~~~~~~~~~
InjectKey interface
^^^^^^^^^^^^^^^^^^^
InjectKey(in key_id of uint8_t,in key_payload of vector_uint8_t, out inject_result of KeyInjectionResult)

input param: key_id:
  - **0x01**: Jetour OEM secure access 2701 key
  - **0x02**: Jetour OEM secure access 2711 key
  - **0x03**: JTAG locking password
  - **0x04**: Bosch Secure flash public key
  - **0x05**: OEM Secure flash public key

input param: key_payload
  - key_payload is defined as below:

  +----------------+--------------+----------------------------------------+
  | parameters     |length(bytes) | vaule                                  |
  +================+==============+========================================+
  | Key_id         | 1            | 0x01~0x05                              |
  +----------------+--------------+----------------------------------------+
  |target location | 1            | 1: Efuse                               |
  |                |              | 2: Key store                           |
  |                |              | 3: RPMB                                |
  +----------------+--------------+----------------------------------------+
  |key_len         | 2            | length of key material in byte         |
  +----------------+--------------+----------------------------------------+
  |Key material    | key_len      | key data                               |
  +----------------+--------------+----------------------------------------+
  |CRC-32          | 4            | CRC value of above bytes               |
  +----------------+--------------+----------------------------------------+

output param:KeyInjectionResult
  struct KeyInjectionResult {
        uint8_t key_id;

        KeyInjectionReturnCode inject_status;
        }

  enum class KeyInjectionReturnCode:uint8_t {
                                  SUCCESS = 0U,

                                  EFUSE_INJECTION_FAIL = 1U,

                                  INVALID_PAYLOAD_FORMAT,

                                  INVALID_STORAGE_LOCATION,

                                  KEY_NOT_EXISTS,

                                  KEY_ID_NOT_SUPPORT,

                                  MEMORY_ALLOC_FAILED,

                                  KEY_STORE_RPMB_FAILED,

                                  CRC_CHECK_FAILED,

                                  GNENRAL_ERROR
                                  };


GetKeyInjectResult
^^^^^^^^^^^^^^^^^^
  GetKeyInjectResult(in key_id of uint8_t, in storage_location of uint8_t, out inject_result of KeyInjectionResult)

input param: key_id
  - same as InjectKey interface

input param: storage_location
  - **0x01**: Efuse
  - **0x02**: Key store
  - **0x03**: RPMB

output param: GetKeyInjectResult
  - same as InjectKey interface

