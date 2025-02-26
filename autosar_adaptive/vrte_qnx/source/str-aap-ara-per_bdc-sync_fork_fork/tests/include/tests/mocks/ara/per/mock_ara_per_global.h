/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_ARA_PER_GLOBAL_FUNCTIONS_H
#define MOCK_ARA_PER_GLOBAL_FUNCTIONS_H

#include <ara/per/file_storage.h>
#include <ara/per/key_value_storage.h>
#include <ara/per/update.h>

#include <gmock/gmock.h>

#include <memory>

using ara::core::InstanceSpecifier;
using ara::core::Result;
using ara::core::String;

using ara::per::FileStorage;
using ara::per::KeyValueStorage;
using ara::per::SharedHandle;

class MockGlobalFunctions
{
public:
    // Persistency global functions
    MOCK_METHOD(Result<void>, UpdatePersistency, (), (noexcept));
    MOCK_METHOD(Result<void>, ResetPersistency, (), (noexcept));
    MOCK_METHOD(void,
                RegisterApplicationDataUpdateCallback,
                (std::function<void(const InstanceSpecifier&, String)>),
                (noexcept));

    // FS related functions
    MOCK_METHOD(Result<SharedHandle<FileStorage>>, OpenFileStorage, (const InstanceSpecifier&), (noexcept));
    MOCK_METHOD(Result<void>, RecoverAllFiles, (const InstanceSpecifier&), (noexcept));
    MOCK_METHOD(Result<void>, ResetAllFiles, (const InstanceSpecifier&), (noexcept));
    MOCK_METHOD(Result<std::uint64_t>, GetCurrentFileStorageSize, (const InstanceSpecifier&), (noexcept));

    // KVS related functions
    MOCK_METHOD(Result<SharedHandle<KeyValueStorage>>, OpenKeyValueStorage, (const InstanceSpecifier&), (noexcept));
    MOCK_METHOD(Result<void>, RecoverKeyValueStorage, (const InstanceSpecifier&), (noexcept));
    MOCK_METHOD(Result<void>, ResetKeyValueStorage, (const InstanceSpecifier&), (noexcept));
    MOCK_METHOD(Result<void>, RemoveKeyValueStorageCache, (std::shared_ptr<void> kvsImpl), (noexcept));
    MOCK_METHOD(Result<std::uint64_t>, GetCurrentKeyValueStorageSize, (const InstanceSpecifier&), (noexcept));
};

static MockGlobalFunctions* mockGlobalFunctionsPtr = nullptr;

namespace ara
{
namespace per
{
// Persistency global functions
Result<void>
UpdatePersistency() noexcept
{
    return mockGlobalFunctionsPtr->UpdatePersistency();
}

Result<void>
ResetPersistency() noexcept
{
    return mockGlobalFunctionsPtr->ResetPersistency();
}

void
RegisterApplicationDataUpdateCallback(std::function<void(const InstanceSpecifier&, String)> callback) noexcept
{
    mockGlobalFunctionsPtr->RegisterApplicationDataUpdateCallback(callback);
}

// FS related functions
Result<SharedHandle<FileStorage>>
OpenFileStorage(const InstanceSpecifier& fs) noexcept
{
    return mockGlobalFunctionsPtr->OpenFileStorage(fs);
}

Result<void>
RecoverAllFiles(const InstanceSpecifier& fs) noexcept
{
    return mockGlobalFunctionsPtr->RecoverAllFiles(fs);
}

Result<void>
ResetAllFiles(const InstanceSpecifier& fs) noexcept
{
    return mockGlobalFunctionsPtr->ResetAllFiles(fs);
}

Result<std::uint64_t>
GetCurrentFileStorageSize(const InstanceSpecifier& fs) noexcept
{
    return mockGlobalFunctionsPtr->GetCurrentFileStorageSize(fs);
}

// KVS related functions
Result<SharedHandle<KeyValueStorage>>
OpenKeyValueStorage(const InstanceSpecifier& kvs) noexcept
{
    return mockGlobalFunctionsPtr->OpenKeyValueStorage(kvs);
}

Result<void>
RecoverKeyValueStorage(const InstanceSpecifier& kvs) noexcept
{
    return mockGlobalFunctionsPtr->RecoverKeyValueStorage(kvs);
}

Result<void>
ResetKeyValueStorage(const InstanceSpecifier& kvs) noexcept
{
    return mockGlobalFunctionsPtr->ResetKeyValueStorage(kvs);
}

Result<void>
RemoveKeyValueStorageCache(std::shared_ptr<void> kvsImpl) noexcept
{
    return mockGlobalFunctionsPtr->RemoveKeyValueStorageCache(kvsImpl);
}

Result<std::uint64_t>
GetCurrentKeyValueStorageSize(const InstanceSpecifier& kvs) noexcept
{
    return mockGlobalFunctionsPtr->GetCurrentKeyValueStorageSize(kvs);
}

}  // namespace per
}  // namespace ara

#endif  // MOCK_ARA_PER_GLOBAL_FUNCTIONS_H
