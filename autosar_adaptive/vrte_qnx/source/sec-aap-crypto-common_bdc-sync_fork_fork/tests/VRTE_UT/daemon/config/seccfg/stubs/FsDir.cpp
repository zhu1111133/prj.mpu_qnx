/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#include "config/seccfg/fs/impl/Dir.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace config
{
namespace seccfg
{
namespace fs
{
namespace impl
{

Dir::Dir(Fs& fs): mFs{fs}
{
}

Dir::~Dir()
{
}

bool Dir::Open(const char* path) noexcept
{
    return true;
}

bool Dir::Close() noexcept
{
    return true;
}

bool Dir::ReadFile(core::StringView filename, core::Vector<uint8_t>& data) const noexcept
{
    return true;
}

bool Dir::WriteFile(core::StringView filename, core::Span<const std::uint8_t> data) const noexcept
{
    return true;
}

} // namespace impl
} // namespace fs
} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
