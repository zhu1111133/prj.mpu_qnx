/// ==============================================================================
/// Linker stubs for symbols referenced by persistency.cpp but not provided by
/// the unittest stub headers. Only symbols needed outside of main() are stubbed
/// here; main() itself is excluded from the test build via UNIT_TEST guard.
/// ==============================================================================

#include <ara/per/file_storage.h>
#include <ara/per/key_value_storage.h>
#include <ara/per/serde.h>
#include <ara/core/result.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/string.h>
#include <ara/core/span.h>

#include <memory>
#include <cstdlib>

// ---------------------------------------------------------------------------
// ara::core::Abort — called from template bodies in the stub headers when
// invariants are violated; a std::abort() is sufficient for the test context.
// ---------------------------------------------------------------------------
namespace ara {
namespace core {

void Abort(const char* /*message*/) noexcept
{
    std::abort();
}

}  // namespace core
}  // namespace ara

// ---------------------------------------------------------------------------
// ara::per free-function stubs
// ---------------------------------------------------------------------------
namespace ara {
namespace per {

// Required by SharedHandle<KeyValueStorage>::~SharedHandle() template body.
ara::core::Result<void>
RemoveKeyValueStorageCache(std::shared_ptr<void> /*kvsImpl*/) noexcept
{
    return ara::core::Result<void>{};
}

namespace internal {
ara::core::Result<void>
RemoveKeyValueStorageCache(std::shared_ptr<void> /*kvsImpl*/) noexcept
{
    return ara::core::Result<void>{};
}
}  // namespace internal

}  // namespace per
}  // namespace ara

// ---------------------------------------------------------------------------
// apext::per::Serde<std::uint64_t> explicit template specialisations.
//
// The String specialisation in serde.h uses SizeT = std::uint64_t internally
// and delegates to Serde<SizeT>::Size/Serialize/Deserialize. Those are
// declared in the primary Serde<T> template but defined only in the
// (unavailable) serde.cpp. We provide them here.
// ---------------------------------------------------------------------------
namespace apext {
namespace per {

template <>
std::size_t Serde<std::uint64_t>::Size(const std::uint64_t& /*value*/) noexcept
{
    return sizeof(std::uint64_t);
}

template <>
std::uint64_t Serde<std::uint64_t>::Identity() noexcept
{
    return 0x0008U;  // 8 bytes
}

template <>
ara::core::Result<std::size_t>
Serde<std::uint64_t>::Serialize(const std::uint64_t& value,
                                 ara::core::Span<unsigned char> buf) noexcept
{
    if (buf.size() < sizeof(std::uint64_t))
    {
        return ara::core::Result<std::size_t>::FromError(
            ara::per::MakeErrorCode(ara::per::PerErrc::kPhysicalStorageFailure, 0));
    }
    std::memcpy(buf.data(), &value, sizeof(std::uint64_t));
    return ara::core::Result<std::size_t>{sizeof(std::uint64_t)};
}

template <>
ara::core::Result<ByteCountAnd<std::uint64_t>>
Serde<std::uint64_t>::Deserialize(
    ara::core::Span<const unsigned char> buf) noexcept
{
    if (buf.size() < sizeof(std::uint64_t))
    {
        return ara::core::Result<ByteCountAnd<std::uint64_t>>::FromError(
            ara::per::MakeErrorCode(ara::per::PerErrc::kPhysicalStorageFailure, 0));
    }
    std::uint64_t val{};
    std::memcpy(&val, buf.data(), sizeof(std::uint64_t));
    ByteCountAnd<std::uint64_t> result{};
    result.object = val;
    result.byteCount = sizeof(std::uint64_t);
    return ara::core::Result<ByteCountAnd<std::uint64_t>>{result};
}

template <>
ara::core::Result<std::size_t>
Serde<std::uint64_t>::Deserialize(ara::core::Span<const unsigned char> buf,
                                   std::uint64_t& out) noexcept
{
    if (buf.size() < sizeof(std::uint64_t))
    {
        return ara::core::Result<std::size_t>::FromError(
            ara::per::MakeErrorCode(ara::per::PerErrc::kPhysicalStorageFailure, 0));
    }
    std::memcpy(&out, buf.data(), sizeof(std::uint64_t));
    return ara::core::Result<std::size_t>{sizeof(std::uint64_t)};
}

}  // namespace per
}  // namespace apext

// ---------------------------------------------------------------------------
// ara::log::LogStream stubs
//
// Inline free-function operators in ara/log/log_stream.h (e.g. operator<<
// for std::string and InstanceSpecifier) call these non-inline LogStream
// member functions.  When -fkeep-inline-functions is applied to
// persistency.cpp, those inline wrappers are emitted as out-of-line symbols
// and their dependencies must be satisfied by the test build.
// ---------------------------------------------------------------------------
#include <ara/log/log_stream.h>

namespace ara {
namespace log {

LogStream& LogStream::operator<<(const char* const /*value*/) noexcept
{
    return *this;
}

LogStream& LogStream::operator<<(const ara::core::StringView /*value*/) noexcept
{
    return *this;
}

}  // namespace log
}  // namespace ara
