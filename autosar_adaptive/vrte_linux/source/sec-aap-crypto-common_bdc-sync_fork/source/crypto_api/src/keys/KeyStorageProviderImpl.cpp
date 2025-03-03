/*
 * KeyStorageProviderImpl.cpp
 *
 *  Created on: Oct 28, 2019
 *      Author: silvi
 */

#include "keys/KeyStorageProviderImpl.hpp"

#include "keys/KeySlotImpl.hpp"

namespace ara
{
namespace crypto
{
namespace keys
{
KeyStorageProviderImpl::KeyStorageProviderImpl(ipc::Connection::Uptr conn):
    m_handler{new KeyStorageProviderHandler{std::move(conn)}}
{
}

core::Result<KeySlot::Uptr>
KeyStorageProviderImpl::LoadKeySlot(core::InstanceSpecifier& iSpecify) noexcept
{
    // KeySlot::Uptr aKeySlot(new KeySlotImpl(iSpecify));
    return m_handler->LoadKeySlot(iSpecify);
    // return core::Result<KeySlot::Uptr>::FromValue(std::move(aKeySlot));
}

core::Result<TransactionId>
KeyStorageProviderImpl::BeginTransaction(const TransactionScope& targetSlots) noexcept
{
    // Will be used with not-yet implemented feature: 
    // Feature 17288: [SEC][Crypto][KeyM] Key Storage Provider - Transaction Scope
    static_cast<void>(targetSlots);

    TransactionId anId = 0U;
    return core::Result<TransactionId>::FromValue(anId);
}

core::Result<void> KeyStorageProviderImpl::CommitTransaction(TransactionId id) noexcept
{
    // Will be used with not-yet implemented feature: 
    // Feature 17288: [SEC][Crypto][KeyM] Key Storage Provider - Transaction Scope
    static_cast<void>(id);
    
    return core::Result<void>::FromValue();
}

core::Result<void> KeyStorageProviderImpl::RollbackTransaction(TransactionId id) noexcept
{
    // Will be used with not-yet implemented feature: 
    // Feature 17288: [SEC][Crypto][KeyM] Key Storage Provider - Transaction Scope
    static_cast<void>(id);

    return core::Result<void>::FromValue();
}

UpdatesObserver::Uptr
KeyStorageProviderImpl::RegisterObserver(UpdatesObserver::Uptr observer) noexcept
{
    return observer;
}

core::Result<void> KeyStorageProviderImpl::UnsubscribeObserver(KeySlot& slot) noexcept
{
    // Will be used with not-yet implemented feature: 
	// Feature 17287: [SEC][Crypto][KeyM] Key Storage - Update Observer, Register Observer
	static_cast<void>(slot);
    
    return core::Result<void>::FromValue();
}

UpdatesObserver::Uptr KeyStorageProviderImpl::GetRegisteredObserver() const noexcept
{
    UpdatesObserver::Uptr observer;
    return observer;
}

} // namespace keys
} // namespace crypto
} // namespace ara
