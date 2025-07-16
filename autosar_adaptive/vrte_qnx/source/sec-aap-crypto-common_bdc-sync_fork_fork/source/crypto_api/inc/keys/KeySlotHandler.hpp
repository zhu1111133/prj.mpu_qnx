#ifndef SOURCE_CRYPTO_API_INC_KEYS_KEYSLOTIMPL_KEYSLOTHANDLER_H
#define SOURCE_CRYPTO_API_INC_KEYS_KEYSLOTIMPL_KEYSLOTHANDLER_H

#include "AdaptiveCryptoUtils.hpp"
#include "Connection.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcCommonTypes.hpp"
#include "ObjectHandles.hpp"
#include "ara/core/optional.h"
#include "ara/core/result.h"
#include "ara/crypto/keys/key_slot_content_props.h"
#include "ara/crypto/keys/key_slot_prototype_props.h"
#include "io_interface.h"

namespace ara
{
namespace crypto
{
namespace keys
{
class KeySlotHandler : public KeyHandlerCommon
{
public:
    /// @brief KeySlotHandler ctor
    /// @param conn IPC connection
    KeySlotHandler(ipc::Connection::Uptr conn) noexcept;

    /// @brief Sends back-end request for opening the key slot
    /// @param provider[in]
    /// @param handle[in]
    /// @param version[in]
    /// @param contentProps[in]
    /// @param subscribeForUpdates[in]
    /// @param writable[in]
    core::Result<IOInterface::Uptr>
    OpenKeySlot(ipc::crypto_providers::CryptoProviderId provider,
                KSHandle handle,
                KSVersion version,
                const KeySlotContentProps& contentProps,
                const KeySlotPrototypeProps& prototypeProps,
                bool subscribeForUpdates,
                bool writable) const noexcept;

    /// @brief Sends back-end request for decrementing the key slot reference count
    /// @param handle[in] Back-end handle for the key slot
    core::Result<void> DecrementRefCount(const KSHandle handle);

    /// @brief Sends the back-end request for clearing the key slot content
    /// @param handle[in] Back-end handle for the key slot
    core::Result<void> Clear(KSHandle handle, KSVersion& version);

    /// @note Implented but not used by KeySlot
    core::Result<void>
    SaveCopy(const IOInterfaceImpl& srcIoi, KSHandle targetKS, KSVersion& ksversion);
    core::Result<bool> IsEmpty(KSHandle handle, const KSVersion& version) const noexcept;
    core::Result<KeySlotContentProps::Uptr>
    GetContentProps(KSHandle handle, const KSVersion& version) const noexcept;
    core::Result<KeySlotPrototypeProps::Uptr>
    GetPrototypedProps(KSHandle handle, const KSVersion& version) const noexcept;
};

} // namespace keys
} // namespace crypto
} // namespace ara

#endif // SOURCE_CRYPTO_API_INC_KEYS_KEYSLOTIMPL_KEYSLOTHANDLER_H
