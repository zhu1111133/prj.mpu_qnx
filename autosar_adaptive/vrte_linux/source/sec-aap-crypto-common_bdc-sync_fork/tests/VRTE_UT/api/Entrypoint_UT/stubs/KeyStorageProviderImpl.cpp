#include "keys/KeyStorageProviderImpl.hpp"

namespace ara
{
namespace crypto
{
namespace keys
{
KeyStorageProviderImpl::KeyStorageProviderImpl(ipc::Connection::Uptr conn)
{
}

core::Result<KeySlot::Uptr>
KeyStorageProviderImpl::LoadKeySlot(core::InstanceSpecifier& iSpecify) noexcept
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

} // namespace keys
} // namespace crypto
} // namespace ara
