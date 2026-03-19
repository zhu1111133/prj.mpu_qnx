/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2026 by Robert Bosch GmbH. All rights reserved.
/// ==============================================================================
///
/// @file  persistency_stubs.cpp
/// @brief Stub implementations of external symbols required to link
///        PersistencyManagerTest without the real AUTOSAR middleware libraries.
/// ==============================================================================

// Must be defined before serde.h to prevent the header-only specializations
// from conflicting with the primary template definitions we provide below.
#define APEXT_PER_SERDE_CPP_IMPL

#include <ara/core/abort.h>
#include <ara/core/initialization.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>
#include <ara/per/file_storage.h>
#include <ara/per/shared_handle.h>
#include <ara/per/per_error_domain.h>
#include <ara/per/serde.h>
#include <ara/exec/execution_client.h>

#include <cstdlib>
#include <iostream>
#include <cstring>

// ─────────────────────────────────────────────────────────────────────────────
// ara::core stubs
// ─────────────────────────────────────────────────────────────────────────────
namespace ara { namespace core {

[[noreturn]] void Abort(char const* text) noexcept
{
    std::cerr << "[STUB] ara::core::Abort called: " << (text ? text : "") << std::endl;
    std::abort();
}

Result<void> Initialize() noexcept
{
    return Result<void>();
}

Result<void> Deinitialize() noexcept
{
    return Result<void>();
}

}} // namespace ara::core

// ─────────────────────────────────────────────────────────────────────────────
// ara::per::OpenFileStorage stub
// ─────────────────────────────────────────────────────────────────────────────
namespace ara { namespace per {

ara::core::Result<void>
RecoverKeyValueStorage(const ara::core::InstanceSpecifier& /*kvs*/) noexcept
{
    return ara::core::Result<void>();
}

ara::core::Result<void>
ResetKeyValueStorage(const ara::core::InstanceSpecifier& /*kvs*/) noexcept
{
    return ara::core::Result<void>();
}

ara::core::Result<std::uint64_t>
GetCurrentKeyValueStorageSize(const ara::core::InstanceSpecifier& /*kvs*/) noexcept
{
    return ara::core::Result<std::uint64_t>(0U);
}

}} // namespace ara::per

// ─────────────────────────────────────────────────────────────────────────────
// ara::exec::ExecutionClient stubs
// ─────────────────────────────────────────────────────────────────────────────
namespace ara { namespace exec {

ExecutionClient::ExecutionClient() noexcept
    : client(*static_cast<exm::exclt::ExecutionClientImpl*>(nullptr))
{
}

ara::core::Result<void>
ExecutionClient::ReportExecutionState(ExecutionState /*state*/) const noexcept
{
    return ara::core::Result<void>();
}

}} // namespace ara::exec

// ─────────────────────────────────────────────────────────────────────────────
// apext::per::Serde<uint64_t> primary-template explicit instantiation stubs.
//
// These are the base integer serializer functions used by the string/enum
// specializations.  They perform little-endian fixed-width encoding.
// ─────────────────────────────────────────────────────────────────────────────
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
            ara::core::ErrorCode(ara::per::PerErrc::kExtBufferTooSmall));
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
            ara::core::ErrorCode(ara::per::PerErrc::kExtBufferTooSmall));
    }
    ByteCountAnd<std::uint64_t> result {};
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
            ara::core::ErrorCode(ara::per::PerErrc::kExtBufferTooSmall));
    }
    std::memcpy(&outputObject, inputBuffer.data(), sizeof(std::uint64_t));
    return sizeof(std::uint64_t);
}

}} // namespace apext::per
