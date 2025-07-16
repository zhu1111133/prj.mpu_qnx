/*
 * KeySlotImpl.hpp
 *
 *  Created on: Nov 5, 2019
 *      Author: silvi
 */

#ifndef SOURCE_CRYPTO_API_INC_KEYS_KEYSLOTIMPL
#define SOURCE_CRYPTO_API_INC_KEYS_KEYSLOTIMPL

#include "AdaptiveCryptoUtils.hpp"
#include "CryptoHandlerCommon.hpp"
#include "ErrorHandlerKeySlot.hpp"
#include "IpcCommonTypes.hpp"
#include "KeySlotHandler.hpp"
#include "ObjectHandles.hpp"
#include "ara/core/instance_specifier.h"
#include "ara/crypto/keys/keyslot.h"
#include "key_slot_content_props.h"
#include "key_slot_prototype_props.h"

namespace ara
{
namespace crypto
{
namespace keys
{
class KeySlotImpl : public KeySlot
{
public:
    KeySlotImpl(ipc::Connection::Uptr conn,
                ipc::crypto_providers::CryptoProviderId serviceProvider,
                KSVersion version,
                KSHandle handle,
                KeySlotContentProps contentProps,
                KeySlotPrototypeProps prototypeProps);
    ~KeySlotImpl() override;

    /// @copydoc ara::crypto::keys::KeySlot::MyProvider()
    core::Result<cryp::CryptoProvider::Uptr> MyProvider() const noexcept override;

    /// @copydoc ara::crypto::keys::KeySlot::IsEmpty()

    /// @copydoc ara::crypto::keys::KeySlot::Clear()
    core::Result<void> Clear() noexcept override;

    /// @copydoc ara::crypto::keys::KeySlot::SaveCopy(const IOInterface& container)
    /// @attention error class kUnreservedResource is not applicable.
    /// When a KeySlot is opened (writeable or non writeable), we get an
    /// IOInterface back. Usually this IOI is the used to Modify the KeySlot
    /// content. If we simply do any modification via the KeySlot object,
    /// there is no relation to the opened IOI.
    /// Instead kBusyResource may be returned, in case an writeable IOI
    // was created by opening the KeySlot. In this case, the IOI is the
    // only means to modify the content of the KeySlot.
    core::Result<void> SaveCopy(const IOInterface& container) noexcept override;

    /// @copydoc ara::cryto::keys::KeySlot::IsEmpty()
    bool IsEmpty() const noexcept override;

    /// @copydoc ara::cryto::keys::KeySlot::GetPrototypedProps()
    core::Result<KeySlotPrototypeProps> GetPrototypedProps() const noexcept override;

    /// @copydoc ara::cryto::keys::KeySlot::GetContentProps()
    /// @attention error class kAccessViolation is not supported yet
    core::Result<KeySlotContentProps> GetContentProps() const noexcept override;

    /// @copydoc ara::cryto::keys::KeySlot::Open(bool subscribeForUpdates = false,
    ///                                          bool writable = false)
    /// @attention error class kModifiedResource is not applicable. Each user gets its own ram copy,
    /// when there is a modification attempt on KeySlot.
    core::Result<IOInterface::Uptr> Open(bool subscribeForUpdates = false,
                                         bool writable = false) const noexcept override;

    /// @brief Custom new
    static void* operator new(std::size_t count) noexcept;
    /// @brief Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    ipc::crypto_providers::CryptoProviderId m_serviceProvider{};
    KSVersion m_version;
    KSHandle m_handle;
    mutable KeySlotContentProps m_contentProps{};
    mutable KeySlotPrototypeProps m_prototypedProps{};
    KeySlotHandler m_ksHandler;

    cryp::ErrorHandlerKeySlot m_ErrorHandler{};
};

} // namespace keys
} // namespace crypto
} // namespace ara

#endif /* SOURCE_CRYPTO_API_INC_KEYS_KEYSLOTIMPL */
