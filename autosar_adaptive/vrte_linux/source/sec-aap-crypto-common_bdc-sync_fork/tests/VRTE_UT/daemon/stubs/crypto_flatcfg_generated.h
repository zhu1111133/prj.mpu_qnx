#ifndef TESTS_VRTE_UT_DAEMON_STUBS_CRYPTO_FLATCFG_GENERATED
#define TESTS_VRTE_UT_DAEMON_STUBS_CRYPTO_FLATCFG_GENERATED

#include "mock_crypto_flatcfg_generated.h"

#include "flatbuffers/vrte.h"
#include <gmock/gmock.h>
#include <stdint.h>
#include <string>

namespace flatbuffers
{
namespace vrte
{
struct CRYPTO : public FcBase<CRYPTO>
{
private:
    static constexpr int32_t _versionMajor() noexcept
    {
        return static_cast<int32_t>(2L);
    }
    static constexpr int32_t _versionMinor() noexcept
    {
        return static_cast<int32_t>(0L);
    }
    static constexpr const char* _name() noexcept
    {
        return "CRYPTO";
    }
    friend FcBase<CRYPTO>;
};

} // namespace vrte
} // namespace flatbuffers

namespace CRYPTOFlatBuffer
{
using Process = testing::Mock_Process;

using CryptoKeySlotInterface = testing::Mock_CryptoKeySlotInterface;

using CryptoKeySlotInterfaceAllowedUsage = testing::Mock_CryptoKeySlotInterfaceAllowedUsage;

using CryptoProviderInterface = testing::Mock_CryptoProviderInterface;

using CryptoPortPrototype = testing::Mock_CryptoPortPrototype;

using CryptoModuleInstantiation = testing::Mock_CryptoModuleInstantiation;

using CryptoProviderRefs = testing::Mock_CryptoProviderRefs;

using CryptoProvider = testing::Mock_CryptoProvider;

using CryptoKeySlotRefs = testing::Mock_CryptoKeySlotRefs;

using CryptoKeySlot = testing::Mock_CryptoKeySlot;

using CryptoKeySlotContentAllowedUsage = testing::Mock_CryptoKeySlotContentAllowedUsage;

using CryptoKeySlotToPortPrototypeMapping = testing::Mock_CryptoKeySlotToPortPrototypeMapping;

// using CryptoKeySlotToPortPrototypeIref = testing::Mock_CryptoKeySlotToPortPrototypeIref;

using CryptoProviderToPortPrototypeMapping = testing::Mock_CryptoProviderToPortPrototypeMapping;

using CryptoProviderToPortPrototypeIref = testing::Mock_CryptoProviderToPortPrototypeIref;

using CRYPTOEcuCfg = testing::Mock_CRYPTOEcuCfg;

inline const CRYPTOFlatBuffer::CRYPTOEcuCfg* GetCRYPTOEcuCfg(const void* buf)
{
    return (CRYPTOFlatBuffer::CRYPTOEcuCfg*)buf;
}
} // namespace CRYPTOFlatBuffer

#endif /* TESTS_VRTE_UT_DAEMON_STUBS_CRYPTO_FLATCFG_GENERATED */
