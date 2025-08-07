Secure Update
~~~~~~~~~~~~~
GetHash
^^^^^^^
  GetHash(in hash_req of gethashrequest, out hash_result of gethashresult)

  input param: hash_req:
    struct gethashrequest{
        hash_alg of hashalgorithm

        file_path of string}

    enum hashalgorithm of uint8_t{
        SHA_256 = 0,

        SHA_512 = 1}

  output param: hash_result
    struct gethashresult{
      hash_str of vector<uint8_t>

      result of crypresult}

    enum crypresult of uint8_t{
        SUCCESS = 0,

        FAILURE = 1}

RsaVerify
^^^^^^^^^
  RsaVerify(in rsa_ver_req of rsaverifyrequest, out rsa_ver_result of crypresult)

  input param: rsa_ver_req:
    struct rsaverifyrequest{
        key_id of rsa_public_key_list

        sig_alg of rsaalrorithm

        hash_str of vector<uint8_t>

        sig_str of vector<uint8_t>}

  enum rsa_public_key_list of uint8_t{
        SECURE_FLASH_PUB_KEY = 0}

  enum rsaalrorithm of uint8_t{
        RSA_3072 = 0,

        RSA_4096 = 1}

  output param: hash_rsa_ver_resultresult

  enum crypresult of uint8_t{
        SUCCESS = 0,

        FAILURE = 1}
