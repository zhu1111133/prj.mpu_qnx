// Declaration for signature_verify function
#ifndef SECURITY_OTACONTAINER_SIGNATUREVERIFY_HPP
#define SECURITY_OTACONTAINER_SIGNATUREVERIFY_HPP
 
#include <string>
#include <vector>
#include <cstdint>
#include <openssl/evp.h>
#include "SecRequester.hpp"
#include "typesdefine.hpp"
namespace bosch {
namespace bsw {
namespace otaclient {
 
// Define constants for better code maintainability
constexpr size_t E_CONST_VALUE_THREE = 3;
constexpr size_t E_CONST_VALUE_FIVE = 5;
constexpr size_t CERT_SIGNATURE_OFFSET = 223;
constexpr size_t CERT_SIGNATURE_SIZE = 64;    // Typical ECDSA P256 signature size
constexpr size_t PUBLIC_KEY_OFFSET = 67;
constexpr size_t PUBLIC_KEY_SIZE = 65;        // Typical ECDSA P256 public key size (uncompressed)
constexpr size_t CONTAINER_SIGNATURE_OFFSET = 287;
constexpr size_t CERT_CONTENT_END_OFFSET = 222;
constexpr size_t ECDSA_TOTAL_SIZE = 351;
 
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
    E_KEY_STORE_FAIL,
    E_KEY_IMPORT_FAIL,
    E_AKCIPHER_INIT_FAIL,
    E_VERIFY_FAIL
};

/*oem file structure*/
struct OtaSecurityFileData {
    std::vector<uint8_t> signature;      // RSA signature
    std::vector<uint8_t> signer_cert;    //OEM OTASIGN cert
    std::vector<uint8_t> issuer_cert;    //OEM OTA SubCA
};

struct CertTbsAndSig {
    std::vector<uint8_t> tbs;  // TBS (To Be Signed) 
    std::vector<uint8_t> sig;  // signature
};

std::vector<uint8_t> convert_raw_ecdsa_to_pem(ComponentParameterRef& m_paraRef,
                                              const std::vector<uint8_t>& raw_key_65bytes);

std::vector<uint8_t> read_file_data(ComponentParameterRef& m_paraRef,
                                    const std::string& file_path);

EcdsaVerifyResult hsm_engine_pkey_ecdsa_verify(ComponentParameterRef& m_paraRef,
                                               const uint8_t* sig, size_t siglen,
                                               const uint8_t* tbs, size_t tbslen,
                                               const uint8_t* key, size_t keylen,
                                               const char* key_path,
                                               const char* key_name);
 
SignatureVerifyResult Otacontainer_Signature_Verify(ComponentParameterRef& m_paraRef,
                                                    const std::string& package_file_path,
                                                    const std::string& ecdsa_file_path);

std::vector<uint8_t> calculateFileMd5(ComponentParameterRef& m_paraRef,
                                      const std::string& file_path);

SignatureVerifyResult Otacontainer_OEM_Signature_Verify(ComponentParameterRef& m_paraRef,
                                                        const std::string& package_file_path,
                                                        const std::string& security_file_path);

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // SECURITY_OTACONTAINER_SIGNATUREVERIFY_HPP
