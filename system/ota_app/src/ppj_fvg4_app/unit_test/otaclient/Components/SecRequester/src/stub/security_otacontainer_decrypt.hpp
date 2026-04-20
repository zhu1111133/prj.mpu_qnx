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

inline bool g_stub_decrypt_called = false;

inline void StubResetDecryptCalled()
{
    g_stub_decrypt_called = false;
}

inline bool StubWasDecryptCalled()
{
    return g_stub_decrypt_called;
}

inline AesDecryptResult Otacontainer_Decrypt(
    ComponentParameterRef&, const std::string&, const std::string&,
    const uint8_t*, const uint8_t*)
{
    g_stub_decrypt_called = true;
    return AesDecryptResult::E_SUCCESS;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif
