#include "config/seccfg/FsUtilImpl.hpp"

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
FsUtilImpl::FsUtilImpl(const Fs& fs): mFs{fs}
{
}

bool FsUtilImpl::ReadFile(const std::string& file, std::vector<uint8_t>& buf) const noexcept
{
    return true;
}

bool FsUtilImpl::WriteFile(const std::string& file,
                           const std::vector<std::uint8_t>& buf) const noexcept
{
    return true;
}

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
