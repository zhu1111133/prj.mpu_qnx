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
#include <csignal>
#include <time.h>

// ─────────────────────────────────────────────────────────────────────────────
// Controllable flags used by MainUtTest to exercise the early-return paths of
// main_ut() without entering the 200-second main loop.
// ─────────────────────────────────────────────────────────────────────────────
bool g_core_init_should_fail   = false;  ///< Make ara::core::Initialize() fail
bool g_exec_report_should_fail = false;  ///< Make ExecutionClient::ReportExecutionState() fail
bool g_deinit_should_fail      = false;  ///< Make ara::core::Deinitialize() fail
int  g_deinit_call_count       = 0;      ///< Counts how many times Deinitialize() was called

// ─────────────────────────────────────────────────────────────────────────────
// nanosleep / clock_nanosleep stubs
//
// std::this_thread::sleep_for(200s) in main_ut's while loop calls nanosleep
// (libstdc++ on Linux uses nanosleep internally).  By defining nanosleep in
// the test binary its PLT entry in libstdc++.so is resolved to this stub at
// load time, making the 200-second sleep a no-op.
//
// When g_raise_sigterm_on_sleep is true the stub also calls raise(SIGTERM)
// before returning.  At this point main_ut has already registered
// Executable::signalHandler for SIGTERM; raise() is synchronous so the
// handler sets Executable::stopMain = true before nanosleep returns.  On the
// next while-condition check the loop exits and the cleanup path runs.
// ─────────────────────────────────────────────────────────────────────────────
bool g_raise_sigterm_on_sleep = false;  ///< Deliver SIGTERM inside nanosleep
int  g_sleep_call_count       = 0;      ///< How many times nanosleep was entered

extern "C" int nanosleep(const struct timespec* /*req*/, struct timespec* rem)
{
    ++g_sleep_call_count;
    if (g_raise_sigterm_on_sleep)
    {
        raise(SIGTERM);  // → Executable::signalHandler → stopMain = true
    }
    if (rem != nullptr) { rem->tv_sec = 0; rem->tv_nsec = 0; }
    return 0;  // success — no remaining time; libstdc++ loop exits immediately
}

extern "C" int clock_nanosleep(clockid_t /*clockid*/, int /*flags*/,
                               const struct timespec* /*req*/,
                               struct timespec* rem)
{
    ++g_sleep_call_count;
    if (g_raise_sigterm_on_sleep)
    {
        raise(SIGTERM);
    }
    if (rem != nullptr) { rem->tv_sec = 0; rem->tv_nsec = 0; }
    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
// signal() stub
//
// main_ut() calls signal(SIGINT, ...) then signal(SIGTERM, ...) to register
// Executable::signalHandler.  On failure it returns EXIT_FAILURE immediately
// (without calling Deinitialize).  We intercept signal() so individual
// registrations can be made to fail.
//
// When the fail flag is NOT set, the handler is forwarded to the kernel via
// sigaction() so raise(SIGTERM) in our nanosleep stub still invokes
// Executable::signalHandler and sets stopMain = true (used by TC-6 / TC-7).
// ─────────────────────────────────────────────────────────────────────────────
bool g_signal_sigint_should_fail  = false;  ///< Make signal(SIGINT,  ...) return SIG_ERR
bool g_signal_sigterm_should_fail = false;  ///< Make signal(SIGTERM, ...) return SIG_ERR

extern "C" __sighandler_t signal(int signum, __sighandler_t handler) noexcept
{
    if (signum == SIGINT  && g_signal_sigint_should_fail)  return SIG_ERR;
    if (signum == SIGTERM && g_signal_sigterm_should_fail) return SIG_ERR;

    // Actually register via sigaction so raise() works correctly in TC-6/TC-7.
    struct sigaction sa{}, old_sa{};
    sa.sa_handler = handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;  // BSD semantics matching the default signal() behaviour
    if (::sigaction(signum, &sa, &old_sa) != 0) return SIG_ERR;
    return old_sa.sa_handler;
}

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
    if (g_core_init_should_fail)
    {
        return Result<void>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure));
    }
    return Result<void>();
}

Result<void> Deinitialize() noexcept
{
    ++g_deinit_call_count;
    if (g_deinit_should_fail)
    {
        return Result<void>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure));
    }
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
    if (g_exec_report_should_fail)
    {
        return ara::core::Result<void>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure));
    }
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
