#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FSUTIL_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FSUTIL_HPP

#include <string>
#include <vector>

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
class FsUtil
{
public:
    FsUtil() = default;
    virtual ~FsUtil() = default;

    virtual bool ReadFile(const std::string& file, std::vector<uint8_t>& buf) const noexcept = 0;
    virtual bool WriteFile(const std::string& file,
                           const std::vector<std::uint8_t>& buf) const noexcept = 0;

protected:
    FsUtil(const FsUtil&) = default;
    FsUtil& operator=(const FsUtil&) = default;
    FsUtil(FsUtil&&) = default;
    FsUtil& operator=(FsUtil&&) = default;
};

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
