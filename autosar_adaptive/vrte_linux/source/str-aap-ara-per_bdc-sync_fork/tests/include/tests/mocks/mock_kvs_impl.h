/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_KVS_IMPL_H
#define MOCK_KVS_IMPL_H

#include "key_value_storage/kvs_impl.h"

#include <gmock/gmock.h>

using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;

using pipeline::CIPipe;
using pipeline::PipeIoctl;

using resource_management::SizeObserver;

class MockKvsImpl
{
public:
    MOCK_METHOD(Result<void>, init, (), (noexcept));
    MOCK_METHOD(Result<void>, valid, (), (const));

    MOCK_METHOD(Result<void>, connectPipe, (std::unique_ptr<CIPipe>));
    MOCK_METHOD(Result<void>, ioctl, (PipeIoctl, void*));

    MOCK_METHOD(Result<bool>, KeyExists, (StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<String>>, GetAllKeys, (), (const, noexcept));
    MOCK_METHOD(Result<std::uint64_t>, GetCurrentKeyValueStorageSize, (), (const, noexcept));

    MOCK_METHOD(Result<void>, RemoveKey, (StringView), (noexcept));
    MOCK_METHOD(Result<void>, RemoveAllKeys, (), (noexcept));
    MOCK_METHOD(Result<void>, RecoverKey, (StringView), (noexcept));
    MOCK_METHOD(Result<void>, RecoverKeyValueStorage, (), (noexcept));
    MOCK_METHOD(Result<void>, ResetKey, (StringView), (noexcept));
    MOCK_METHOD(Result<void>, SyncToStorage, (), (noexcept));
    MOCK_METHOD(Result<void>, DiscardPendingChanges, (), (noexcept));
    MOCK_METHOD(Result<void>, RemoveKeyValueStorage, (), (noexcept));

    MOCK_METHOD(Result<Vector<std::uint8_t>>, FetchValueFromRamtable, (StringView, std::uint16_t&), (const, noexcept));
    MOCK_METHOD(void, SetValueToRamtable, (StringView, const Vector<std::uint8_t>&, std::uint16_t&), (const, noexcept));
};

MockKvsImpl* mockKvsImplPtr = nullptr;

namespace key_value_storage
{

KvsImpl::KvsImpl(const config::KeyValueStorage& kvsConfig, const std::shared_ptr<resource_management::SizeObserver>&)
    : m_kvsConfig(kvsConfig)
{ }

Result<void>
KvsImpl::init() noexcept
{
    return mockKvsImplPtr->init();
}

Result<void>
KvsImpl::valid() const
{
    return mockKvsImplPtr->valid();
}

Result<void>
KvsImpl::connectPipe(std::unique_ptr<CIPipe> pipe)
{
    return mockKvsImplPtr->connectPipe(std::move(pipe));
}

Result<void>
KvsImpl::ioctl(PipeIoctl cmd, void* args)
{
    return mockKvsImplPtr->ioctl(cmd, args);
}

Result<bool>
KvsImpl::KeyExists(StringView key) const noexcept
{
    return mockKvsImplPtr->KeyExists(key);
}

Result<Vector<String>>
KvsImpl::GetAllKeys() const noexcept
{
    return mockKvsImplPtr->GetAllKeys();
}

Result<std::uint64_t>
KvsImpl::GetCurrentKeyValueStorageSize() const noexcept
{
    return mockKvsImplPtr->GetCurrentKeyValueStorageSize();
}

Result<void>
KvsImpl::RemoveKey(StringView key) noexcept
{
    return mockKvsImplPtr->RemoveKey(key);
}

Result<void>
KvsImpl::RemoveAllKeys() noexcept
{
    return mockKvsImplPtr->RemoveAllKeys();
}

Result<void>
KvsImpl::RecoverKey(StringView key) noexcept
{
    return mockKvsImplPtr->RecoverKey(key);
}

Result<void>
KvsImpl::RecoverKeyValueStorage() noexcept
{
    return mockKvsImplPtr->RecoverKeyValueStorage();
}

Result<void>
KvsImpl::ResetKey(StringView key) noexcept
{
    return mockKvsImplPtr->ResetKey(key);
}

Result<void>
KvsImpl::SyncToStorage() noexcept
{
    return mockKvsImplPtr->SyncToStorage();
}

Result<void>
KvsImpl::DiscardPendingChanges() noexcept
{
    return mockKvsImplPtr->DiscardPendingChanges();
}

Result<void>
KvsImpl::RemoveKeyValueStorage() noexcept
{
    return mockKvsImplPtr->RemoveKeyValueStorage();
}

Result<Vector<std::uint8_t>>
KvsImpl::FetchValueFromRamtable(StringView key, std::uint16_t& type) const noexcept
{
    return mockKvsImplPtr->FetchValueFromRamtable(key, type);
}

void
KvsImpl::SetValueToRamtable(StringView key, const Vector<std::uint8_t>& value, std::uint16_t& type) noexcept
{
    return mockKvsImplPtr->SetValueToRamtable(key, value, type);
}

}  // namespace key_value_storage

#endif  // MOCK_KVS_IMPL_H
