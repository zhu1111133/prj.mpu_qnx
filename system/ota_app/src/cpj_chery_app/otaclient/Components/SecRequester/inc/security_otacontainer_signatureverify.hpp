// Declaration for signature_verify function
#ifndef SECURITY_OTACONTAINER_SIGNATUREVERIFY_HPP
#define SECURITY_OTACONTAINER_SIGNATUREVERIFY_HPP
 
#include <string>
#include <vector>
#include <cstdint>
#include <openssl/evp.h>
#include <hb_st_key_manager.h>
/* coverity[include_recursion] Circular include guarded by header guards; required for ComponentParameterRef type. */
#include "SecRequester.hpp"
#include "typesdefine.hpp"
namespace bosch {
namespace bsw {
namespace otaclient {
 
// Define constants for better code maintainability
constexpr size_t E_CONST_VALUE_THREE = 3;
constexpr size_t E_CONST_VALUE_FIVE = 5;
constexpr size_t CERT_SIGNATURE_OFFSET = 215;
constexpr size_t CERT_SIGNATURE_SIZE = 64;    // Typical ECDSA P256 signature size
constexpr size_t PUBLIC_KEY_OFFSET = 60;
constexpr size_t PUBLIC_KEY_SIZE = 65;        // Typical ECDSA P256 public key size (uncompressed)
constexpr size_t CONTAINER_SIGNATURE_OFFSET = 279;
constexpr size_t CERT_CONTENT_END_OFFSET = 214;
constexpr size_t ECDSA_TOTAL_SIZE = 343;
 
enum class SignatureVerifyResult : uint8_t {
    E_SUCCESS = 0,
    E_INVALID_FILE_PATHS,
    E_ECDSA_FILE_READ_FAIL,
    E_ECDSA_DATA_MISMATCH,
    E_CERT_SIGNATURE_EXTRACTION_FAIL,
    E_CONTENT_EXTRACTION_FAIL,
    E_USER_CERT_HASH_FAIL,
    E_CERT_SIGNATURE_VERIFY_FAIL,
    E_PUBLIC_KEY_EXTRACTION_FAIL,
    E_CONTAINER_HASH_FAIL,
    E_CONTAINER_SIGNATURE_EXTRACTION_FAIL,
    E_CONTAINER_SIGNATURE_VERIFY_FAIL
};
 
enum class EcdsaVerifyResult : uint8_t {
    E_SUCCESS = 0,
    E_INVALID_PARAMETERS,
    E_KEY_INIT_FAIL,
    E_KEY_IMPORT_FAIL,
    E_AKCIPHER_INIT_FAIL,
    E_VERIFY_FAIL,
    E_KEY_ALLOC_FAIL
};

std::vector<uint8_t> convert_raw_ecdsa_to_pem(ComponentParameterRef& m_paraRef,
                                              const std::vector<uint8_t>& raw_key_65bytes);

std::vector<uint8_t> read_file_data(ComponentParameterRef& m_paraRef,
                                    const std::string& file_path);

EcdsaVerifyResult init_ImportKey(ComponentParameterRef& m_paraRef,
                                         const char* key_path,
                                         int64_t& key_id);

// Key management: initialises secure storage, stores and imports the key, returns key_id.
// Caller must call hb_st_key_deinit() and free() on key_meta_data after use.
EcdsaVerifyResult import_ecdsa_key(ComponentParameterRef& m_paraRef,
                                       const uint8_t* key, size_t keylen,
                                       int64_t& out_key_id,
                                       hb_key_meta_data*& out_key_meta_data);

// Cipher operation: performs ECDSA P256 verify using a previously imported key_id.
EcdsaVerifyResult hsm_akcipher_ecdsa_verify(ComponentParameterRef& m_paraRef,
                                            const uint8_t* sig, size_t siglen,
                                            const uint8_t* tbs, size_t tbslen,
                                            int64_t key_id);

SignatureVerifyResult Otacontainer_Signature_Verify(ComponentParameterRef& m_paraRef,
                                                    const std::string& package_file_path,
                                                    const std::string& ecdsa_file_path);

SignatureVerifyResult Otacontainer_OEM_Signature_Verify(ComponentParameterRef& m_paraRef,
                                                        const std::string& package_file_path,
                                                        const std::string& pubkey_file_path,
                                                        const std::vector<uint8_t>& signature);
bool hsmRsaVerify(ComponentParameterRef& m_paraRef,
                             const std::vector<uint8_t>& pubkey_pem,
                             const std::vector<uint8_t>& tbs,
                             const std::vector<uint8_t>& sig,
                             uint32_t algo);

std::vector<uint8_t> calculateFileMd5(ComponentParameterRef& m_paraRef,
                                      const std::string& file_path);

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // SECURITY_OTACONTAINER_SIGNATUREVERIFY_HPP
