#ifndef SECURITY_OTACONTAINER_SIGNATUREVERIFY_HPP
#define SECURITY_OTACONTAINER_SIGNATUREVERIFY_HPP

#include <cstdint>
#include <string>
#include <vector>

namespace bosch {
namespace bsw {
namespace otaclient {

struct ComponentParameterRef;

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
};

inline SignatureVerifyResult Otacontainer_Signature_Verify(
    ComponentParameterRef&, const std::string&, const std::string&)
{
    return SignatureVerifyResult::E_SUCCESS;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif
