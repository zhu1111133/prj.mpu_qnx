#ifndef SOURCE_CRYPTO_DAEMON_SVC_KSP_KEYSTORAGEPROVIDERHANDLES
#define SOURCE_CRYPTO_DAEMON_SVC_KSP_KEYSTORAGEPROVIDERHANDLES

#include <cstdint>
#include <string>

namespace svc
{
namespace crypto
{
namespace ksp
{

using ResourceId = std::uint32_t;
using KeySlotId = std::uint32_t;
using RuntimeVersionType = std::uint64_t;

struct KeySlotHandleType
{
    KeySlotId Id;
    RuntimeVersionType RuntimeVersion;
};

using IOInterfaceId = std::uint32_t;
using CryptoObjectHandleType = std::uint32_t;

struct IOInterfaceHandleType
{
    IOInterfaceId Id{0};
    RuntimeVersionType RuntimeVersion{0};
    bool WriteAccess{false};
    mutable CryptoObjectHandleType InstanceHandle{0};
};

// It defines key handling behaviour during runtime situation and persistant
enum class KeyDeploymentType : uint16_t
{
    DEFAULT,
    FILESYSTEM,
    MEMORY,
    HARDWARE,
    RT_HARDWARE,
    CUSTOM1,
    CUSTOM2,
    RT_CUSTOM1,
    RT_CUSTOM2,
    // DENSO_CONFIG,
};

enum class CryptoMaterialEncodingFormat : uint32_t
{
    UNDEFINED,
    RAW,
    DER,
    PEM,
    CUSTOM,
    // IMPORT_SPECIFIC,
    // EXPORT_SPECIFIC,
};

using KeyDeploymentProperties = std::pair<KeyDeploymentType, std::string>;


} // namespace ksp
} // namespace crypto
} // namespace svc

#endif /* SOURCE_CRYPTO_DAEMON_SVC_KSP_KEYSTORAGEPROVIDERHANDLES */
