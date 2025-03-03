/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#include "keys/KeyStorageProviderImpl.hpp"

namespace ara
{
namespace crypto
{
namespace keys
{
KeyStorageProviderImpl::KeyStorageProviderImpl(ipc::Connection::Uptr conn) : KeyStorageProvider(), m_handler(std::move(conn))
{
}

core::Result<KeySlot::Uptr>
KeyStorageProviderImpl::LoadKeySlot(core::InstanceSpecifier& iSpecify) noexcept
{
    return {{}};
}

core::Result<KeySlot::Uptr> KeyStorageProviderImpl::LoadKeySlot(core::InstanceSpecifier& iSpecify,
                                                                FunctionalCluster fc) noexcept
{
    return {{}};
}

core::Result<TransactionId>
KeyStorageProviderImpl::BeginTransaction(const TransactionScope& targetSlots) noexcept
{
    return {{}};
}

core::Result<void> KeyStorageProviderImpl::CommitTransaction(TransactionId id) noexcept
{
    return {};
}

core::Result<void> KeyStorageProviderImpl::RollbackTransaction(TransactionId id) noexcept
{
    return {};
}

UpdatesObserver::Uptr
KeyStorageProviderImpl::RegisterObserver(UpdatesObserver::Uptr observer) noexcept
{
    return {};
}

core::Result<void> KeyStorageProviderImpl::UnsubscribeObserver(KeySlot& slot) noexcept
{
    return {};
}

UpdatesObserver::Uptr KeyStorageProviderImpl::GetRegisteredObserver() const noexcept
{
    return {};
}

static void* KeyStorageProviderImpl::operator new(std::size_t count) noexcept
{
    return malloc(count);
}

static void KeyStorageProviderImpl::operator delete(void* ptr) noexcept
{
    free(ptr);
}


} // namespace keys
} // namespace crypto
} // namespace ara
