#ifndef SOURCE_CRYPTO_DAEMON_SVC_KSP_KEYSTORAGEPROVIDERHANDLES
#define SOURCE_CRYPTO_DAEMON_SVC_KSP_KEYSTORAGEPROVIDERHANDLES

#include <cstdint>

namespace svc
{
namespace crypto
{
namespace keystore
{

using ResourceId = std::uint32_t;
using KeySlotIdType = std::uint32_t;
using RuntimeVersionType = std::uint64_t;

struct KeySlotHandleType
{
    KeySlotIdType Id;
    RuntimeVersionType RuntimeVersion;
};

using IOInterfaceIdType = std::uint32_t;
using CryptoObjectHandleType = std::uint32_t;

struct IOInterfaceHandleType
{
    IOInterfaceIdType Id{0};
    RuntimeVersionType RuntimeVersion{0};
    bool WriteAccess{false};
    mutable CryptoObjectHandleType InstanceHandle{0};
};

} // namespace keystore
} // namespace crypto
} // namespace svc

#endif /* SOURCE_CRYPTO_DAEMON_SVC_KSP_KEYSTORAGEPROVIDERHANDLES */
