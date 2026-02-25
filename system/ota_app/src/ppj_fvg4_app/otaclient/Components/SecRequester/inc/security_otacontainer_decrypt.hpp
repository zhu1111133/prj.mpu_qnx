#ifndef SECURITY_OTACONTAINER_DECRYPT_HPP
#define SECURITY_OTACONTAINER_DECRYPT_HPP

#include <cstdint>
#include <string>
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

AesDecryptResult Otacontainer_Decrypt(ComponentParameterRef& m_paraRef, const std::string& encrypted_file_path,
                                     const std::string& decrypted_file_path, const uint8_t* aes_iv, const uint8_t* expected_hash);

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // SECURITY_OTACONTAINER_DECRYPT_HPP
