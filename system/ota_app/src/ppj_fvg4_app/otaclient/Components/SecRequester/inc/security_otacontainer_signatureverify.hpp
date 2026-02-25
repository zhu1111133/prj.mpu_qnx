// Declaration for signature_verify function
#ifndef SECURITY_OTACONTAINER_SIGNATUREVERIFY_HPP
#define SECURITY_OTACONTAINER_SIGNATUREVERIFY_HPP

#include <string>
#include "diagdownloadrid.hpp"
#include "diagprovider.hpp"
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

SignatureVerifyResult Otacontainer_Signature_Verify(ComponentParameterRef& m_paraRef, std::string package_file_path, std::string ecdsa_file_path);

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // SECURITY_OTACONTAINER_SIGNATUREVERIFY_HPP
