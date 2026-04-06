#ifndef SECURITY_OTACONTAINER_DECRYPT_HPP
#define SECURITY_OTACONTAINER_DECRYPT_HPP

#include <cstdint>
#include <string>

namespace bosch {
namespace bsw {
namespace otaclient {

struct ComponentParameterRef;

enum class AesDecryptResult : uint8_t {
    E_SUCCESS = 0,
    E_INVALID_PARAMETERS,
    E_KEY_INIT_FAIL,
};

inline AesDecryptResult Otacontainer_Decrypt(
    ComponentParameterRef&, const std::string&, const std::string&,
    const uint8_t*, const uint8_t*)
{
    return AesDecryptResult::E_SUCCESS;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif
