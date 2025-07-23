//============================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================================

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

    core::Result<KeySlot::Uptr> LoadKeySlot(core::InstanceSpecifier& iSpecify,
                                            FunctionalCluster fc) noexcept override;

    core::Result<TransactionId>
    BeginTransaction(const TransactionScope& targetSlots) noexcept override;

    core::Result<void> CommitTransaction(TransactionId id) noexcept override;

    core::Result<void> RollbackTransaction(TransactionId id) noexcept override;

    UpdatesObserver::Uptr
    RegisterObserver(UpdatesObserver::Uptr observer = nullptr) noexcept override;

    core::Result<void> UnsubscribeObserver(KeySlot& slot) noexcept override;

    UpdatesObserver::Uptr GetRegisteredObserver() const noexcept override;

    /// @brief Custom new
    static void* operator new(std::size_t count) noexcept;
    /// @brief Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    KeyStorageProviderHandler m_handler;
};

} // namespace keys
} // namespace crypto
} // namespace ara

#endif /* SOURCE_CRYPTO_API_INC_KEYS_KEYSTORAGEPROVIDERIMPL */
