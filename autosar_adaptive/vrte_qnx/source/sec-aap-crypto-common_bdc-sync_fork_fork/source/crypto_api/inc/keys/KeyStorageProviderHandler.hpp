#ifndef SOURCE_CRYPTO_API_INC_KEYS_KEYSLOTIMPL_KEYSTOREPROVIDERHANDLER_H
#define SOURCE_CRYPTO_API_INC_KEYS_KEYSLOTIMPL_KEYSTOREPROVIDERHANDLER_H

#include "AdaptiveCryptoUtils.hpp"
#include "Connection.hpp"
#include "IpcCommonTypes.hpp"
#include "KeySlotImpl.hpp"
#include "ObjectHandles.hpp"

namespace ara
{
namespace crypto
{
namespace keys
{
class KeyStorageProviderHandler : public KeyHandlerCommon
{
public:
    KeyStorageProviderHandler(ipc::Connection::Uptr conn) noexcept;

    /// @brief Return valid KeySlot or kAccessViolation
    /// @param iSpecify InstanceSpecifier of the key slot
    core::Result<KeySlot::Uptr> LoadKeySlot(core::StringView iSpecify);
};

} // namespace keys
} // namespace crypto
} // namespace ara

#endif // SOURCE_CRYPTO_API_INC_KEYS_KEYSLOTIMPL_KEYSTOREPROVIDERHANDLER_H
