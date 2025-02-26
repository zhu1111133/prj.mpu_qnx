/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#include "keys/KeyStorageProviderImpl.hpp"

#include "ActualInstanceSpecifier.hpp"
#include "ObjectAllocator.hpp"
#include "keys/KeySlotImpl.hpp"

namespace ara
{
namespace crypto
{
namespace keys
{
KeyStorageProviderImpl::KeyStorageProviderImpl(ipc::Connection::Uptr conn):
    KeyStorageProvider(),
    m_handler{std::move(conn)}
{
}

core::Result<KeySlot::Uptr>
KeyStorageProviderImpl::LoadKeySlot(core::InstanceSpecifier& iSpecify) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto actualIspecResult = CreateActualInstanceSpecifier(iSpecify);
    if (!actualIspecResult)
    {
        return core::Result<KeySlot::Uptr>::FromError(actualIspecResult.Error());
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto actualIspec = std::move(actualIspecResult).Value();
    return m_handler.LoadKeySlot(actualIspec);
}

core::Result<KeySlot::Uptr> KeyStorageProviderImpl::LoadKeySlot(core::InstanceSpecifier& iSpecify,
                                                                FunctionalCluster fc) noexcept
{
    if  ((fc == FunctionalCluster::kAraCom) || (fc == FunctionalCluster::kAraPer))
    {
        // send LoadKeySlot request to the daemon with the InstanceSpecifier
        // given by the user without prepending the ProcessIdentifier
        return m_handler.LoadKeySlot(iSpecify.ToString());
    }

    else
    {
        LOG_ERROR << "the given FunctionalCluster is not supported";
        return core::Result<KeySlot::Uptr>::FromError(CryptoErrc::kUnsupported);
    }
}

core::Result<TransactionId>
KeyStorageProviderImpl::BeginTransaction(const TransactionScope& targetSlots) noexcept
{
    // Will be used with not-yet implemented feature:
    // Feature 17288: [SEC][Crypto][KeyM] Key Storage Provider - Transaction Scope
    static_cast<void>(targetSlots);

    TransactionId anId{0U};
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
    UpdatesObserver::Uptr observer{};
    return observer;
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* KeyStorageProviderImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocKeyStorageProvider(count);
}

void KeyStorageProviderImpl::operator delete(void* ptr) noexcept
{
    GetObjectAllocator().FreeKeyStorageProvider(ptr);
}

} // namespace keys
} // namespace crypto
} // namespace ara
