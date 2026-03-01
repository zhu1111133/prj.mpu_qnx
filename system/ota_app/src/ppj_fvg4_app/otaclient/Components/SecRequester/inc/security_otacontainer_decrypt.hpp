#ifndef SECURITY_OTACONTAINER_DECRYPT_HPP
#define SECURITY_OTACONTAINER_DECRYPT_HPP

#include <cstdint>
#include <string>
#include <fstream>
#include <openssl/evp.h>
#include <hsm_crypto_interface.h>
#include <hb_st_key_manager.h>
#include "diagdownloadrid.hpp"
#include "diagprovider.hpp"
#include "typesdefine.hpp"

namespace bosch {
namespace bsw {
namespace otaclient {

enum class AesDecryptResult : uint8_t {
    E_SUCCESS = 0,
    E_INVALID_PARAMETERS,
    E_KEY_INIT_FAIL,
    E_KEY_STORE_FAIL,
    E_KEY_IMPORT_FAIL,
    E_FILE_WRITE_FAIL,
    E_HASH_INIT_FAIL,
    E_HASH_UPDATE_FAIL,
    E_HASH_FINAL_FAIL,
    E_HASH_MISMATCH,
    E_SKCIPHER_INIT_FAIL,
    E_SKCIPHER_UPDATE_FAIL,
    E_SKCIPHER_FINAL_FAIL
};

AesDecryptResult validateInputs(ComponentParameterRef& m_paraRef,
                                const std::string& encrypted_file_path,
                                const std::string& decrypted_file_path,
                                const uint8_t* aes_iv,
                                const uint8_t* expected_hash);

AesDecryptResult initAndImportKey(ComponentParameterRef& m_paraRef,
                                  const size_t keylen,
                                  const int dig_len,
                                  char* key_path,
                                  char* key_name,
                                  hb_key_meta_data*& key_meta_data,
                                  int64_t& key_id);

AesDecryptResult initCipher(ComponentParameterRef& m_paraRef,
                            const uint8_t* aes_iv,
                            const size_t ivlen,
                            int64_t& key_id,
                            const size_t keylen,
                            const int dig_len,
                            char* key_path,
                            hb_key_meta_data* key_meta_data,
                            struct hb_crypto_st& context,
                            hb_skcipher_config& cipher_config);

AesDecryptResult initHashContext(ComponentParameterRef& m_paraRef,
                                 int64_t& key_id,
                                 const size_t keylen,
                                 const int dig_len,
                                 char* key_path,
                                 hb_key_meta_data* key_meta_data,
                                 struct hb_crypto_st& context,
                                 EVP_MD_CTX*& hash_context);

AesDecryptResult processFileChunks(ComponentParameterRef& m_paraRef,
                                   struct hb_crypto_st& context,
                                   EVP_MD_CTX* hash_context,
                                   std::ifstream& input_file,
                                   std::ofstream& output_file);

AesDecryptResult finalizeAndVerifyHash(ComponentParameterRef& m_paraRef,
                                       EVP_MD_CTX* hash_context,
                                       const uint8_t* expected_hash);

AesDecryptResult Otacontainer_Decrypt(ComponentParameterRef& m_paraRef, const std::string& encrypted_file_path,
                                     const std::string& decrypted_file_path, const uint8_t* aes_iv, const uint8_t* expected_hash);

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // SECURITY_OTACONTAINER_DECRYPT_HPP
