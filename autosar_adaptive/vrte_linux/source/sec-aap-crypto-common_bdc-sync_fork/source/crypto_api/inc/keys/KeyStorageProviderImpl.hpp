
/*
 * KeyStorageProvider.hpp
 *
 *  Created on: Oct 25, 2019
 *      Author: silvi
 */

#ifndef SOURCE_CRYPTO_API_INC_KEYS_KEYSTORAGEPROVIDERIMPL
#define SOURCE_CRYPTO_API_INC_KEYS_KEYSTORAGEPROVIDERIMPL

#include "KeyStorageProviderHandler.hpp"
#include "ara/crypto/keys/key_storage_provider.h"

namespace ara
{
namespace crypto
{
namespace keys
{
class KeyStorageProviderImpl : public KeyStorageProvider
{
public:
    /// @brief Constructor
    KeyStorageProviderImpl(ipc::Connection::Uptr conn);

    core::Result<KeySlot::Uptr> LoadKeySlot(core::InstanceSpecifier& iSpecify) noexcept override;

    core::Result<TransactionId>
    BeginTransaction(const TransactionScope& targetSlots) noexcept override;

    core::Result<void> CommitTransaction(TransactionId id) noexcept override;

    core::Result<void> RollbackTransaction(TransactionId id) noexcept override;

    UpdatesObserver::Uptr
    RegisterObserver(UpdatesObserver::Uptr observer = nullptr) noexcept override;

    core::Result<void> UnsubscribeObserver(KeySlot& slot) noexcept override;

    UpdatesObserver::Uptr GetRegisteredObserver() const noexcept override;

private:
    std::unique_ptr<KeyStorageProviderHandler> m_handler;
};

} // namespace keys
} // namespace crypto
} // namespace ara


#endif /* SOURCE_CRYPTO_API_INC_KEYS_KEYSTORAGEPROVIDERIMPL */
