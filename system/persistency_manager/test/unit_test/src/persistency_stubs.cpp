/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
/// ==============================================================================
///
/// Stub implementation of ara::per and ara::core free functions / templates
/// needed by persistency.cpp under unit test.
///

// Must be defined before serde.h so the uint64_t specialisation bodies
// are NOT inlined (they are declared extern here and defined below).
#define APEXT_PER_SERDE_CPP_IMPL

#include <ara/per/key_value_storage.h>
#include <ara/per/file_storage.h>
#include <ara/per/shared_handle.h>
#include <ara/per/serde.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>
#include <ara/core/abort.h>

#include <cstdint>
#include <cstring>
#include <memory>
#include <cstdlib>

// ============================================================
// ara::core::Abort stub
// ============================================================
namespace ara { namespace core {
[[noreturn]] void Abort(char const* /*text*/) noexcept
{
    std::abort();
}
AbortHandler SetAbortHandler(AbortHandler handler) noexcept
{
    return handler;
}
} }

// ============================================================
// apext::per::Serde<uint64_t> — needed by string/vector serde
// ============================================================
namespace apext { namespace per {

template <>
std::size_t Serde<std::uint64_t>::Size(const std::uint64_t& /*object*/) noexcept
{
    return sizeof(std::uint64_t);
}

template <>
std::uint64_t Serde<std::uint64_t>::Identity() noexcept
{
    return 0x0004U;
}

template <>
ara::core::Result<std::size_t>
Serde<std::uint64_t>::Serialize(const std::uint64_t& inputObject,
                                 ara::core::Span<unsigned char> outputBuffer) noexcept
{
    if (outputBuffer.size() < sizeof(std::uint64_t))
    {
        return ara::core::Result<std::size_t>::FromError(
            ara::per::MakeErrorCode(ara::per::PerErrc::kExtBufferTooSmall, 0));
    }
    std::memcpy(outputBuffer.data(), &inputObject, sizeof(std::uint64_t));
    return sizeof(std::uint64_t);
}

template <>
ara::core::Result<ByteCountAnd<std::uint64_t>>
Serde<std::uint64_t>::Deserialize(ara::core::Span<const unsigned char> inputBuffer) noexcept
{
    if (inputBuffer.size() < sizeof(std::uint64_t))
    {
        return ara::core::Result<ByteCountAnd<std::uint64_t>>::FromError(
            ara::per::MakeErrorCode(ara::per::PerErrc::kExtBufferTooSmall, 0));
    }
    ByteCountAnd<std::uint64_t> result;
    std::memcpy(&result.object, inputBuffer.data(), sizeof(std::uint64_t));
    result.byteCount = sizeof(std::uint64_t);
    return result;
}

template <>
ara::core::Result<std::size_t>
Serde<std::uint64_t>::Deserialize(ara::core::Span<const unsigned char> inputBuffer,
                                   std::uint64_t& outputObject) noexcept
{
    if (inputBuffer.size() < sizeof(std::uint64_t))
    {
        return ara::core::Result<std::size_t>::FromError(
            ara::per::MakeErrorCode(ara::per::PerErrc::kExtBufferTooSmall, 0));
    }
    std::memcpy(&outputObject, inputBuffer.data(), sizeof(std::uint64_t));
    return sizeof(std::uint64_t);
}

} } // namespace apext::per

// ============================================================
// ara::per free function stubs
// ============================================================
namespace ara { namespace per {

/// Pointer set by unit tests to inject the desired KVS instance.
KeyValueStorage* g_mock_kvs_ptr = nullptr;

/// When true, OpenKeyValueStorage returns kStorageNotFound.
bool g_kvs_open_fail = false;

/// When >= 0, OpenKeyValueStorage succeeds this many times then returns kStorageNotFound.
/// Default -1 means no countdown (always use g_kvs_open_fail only).
int g_kvs_open_succeed_count = -1;

/// Pointer set by unit tests to inject the desired FileStorage instance.
FileStorage* g_mock_fs_ptr = nullptr;

/// When true, OpenFileStorage returns kStorageNotFound.
bool g_fs_open_fail = false;

/// HandleFactory is declared friend inside SharedHandle<T> and UniqueHandle<T>.
/// Defining it here lets us construct handles in test stubs.
class HandleFactory
{
public:
    template <typename T>
    static SharedHandle<T> Make(std::shared_ptr<T> ptr)
    {
        return SharedHandle<T>(std::move(ptr));
    }

    template <typename T>
    static UniqueHandle<T> MakeUnique(std::unique_ptr<T> ptr)
    {
        return UniqueHandle<T>(std::move(ptr));
    }
};

/// Helper for tests: wraps a heap-allocated ReadWriteAccessor* in a UniqueHandle.
/// Ownership is transferred — UniqueHandle will delete the object when it goes out of scope.
UniqueHandle<ReadWriteAccessor> MakeRWAUniqueHandle(ReadWriteAccessor* ptr)
{
    return HandleFactory::MakeUnique(std::unique_ptr<ReadWriteAccessor>(ptr));
}

ara::core::Result<SharedHandle<KeyValueStorage>>
OpenKeyValueStorage(const ara::core::InstanceSpecifier& /*kvs*/) noexcept
{
    if (g_kvs_open_fail || (g_mock_kvs_ptr == nullptr))
    {
        return ara::core::Result<SharedHandle<KeyValueStorage>>::FromError(
            MakeErrorCode(PerErrc::kStorageNotFound, 0));
    }
    // Countdown: fail once the budget is exhausted.
    if (g_kvs_open_succeed_count == 0)
    {
        return ara::core::Result<SharedHandle<KeyValueStorage>>::FromError(
            MakeErrorCode(PerErrc::kStorageNotFound, 0));
    }
    if (g_kvs_open_succeed_count > 0)
    {
        --g_kvs_open_succeed_count;
    }
    // Wrap raw pointer with no-op deleter — test owns the lifetime.
    std::shared_ptr<KeyValueStorage> sp(g_mock_kvs_ptr, [](KeyValueStorage*){});
    return ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
        HandleFactory::Make(std::move(sp)));
}

ara::core::Result<SharedHandle<FileStorage>>
OpenFileStorage(const ara::core::InstanceSpecifier& /*fs*/) noexcept
{
    if (g_fs_open_fail || (g_mock_fs_ptr == nullptr))
    {
        return ara::core::Result<SharedHandle<FileStorage>>::FromError(
            MakeErrorCode(PerErrc::kStorageNotFound, 0));
    }
    // Wrap raw pointer with no-op deleter — test owns the lifetime.
    std::shared_ptr<FileStorage> sp(g_mock_fs_ptr, [](FileStorage*){});
    return ara::core::Result<SharedHandle<FileStorage>>::FromValue(
        HandleFactory::Make(std::move(sp)));
}

// Declared in namespace ara::per (shared_handle.h forward-declares it here)
ara::core::Result<void>
RemoveKeyValueStorageCache(std::shared_ptr<void> /*kvsImpl*/) noexcept
{
    return ara::core::Result<void>();
}

namespace internal {
// Declared in namespace ara::per::internal (key_value_storage.h)
ara::core::Result<void>
RemoveKeyValueStorageCache(std::shared_ptr<void> /*kvsImpl*/) noexcept
{
    return ara::core::Result<void>();
}
} // namespace internal

} } // namespace ara::per
