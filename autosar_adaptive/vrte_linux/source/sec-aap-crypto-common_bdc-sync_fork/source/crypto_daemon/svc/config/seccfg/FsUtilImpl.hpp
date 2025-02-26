#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FSUTILIMPL_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FSUTILIMPL_HPP

#include "config/seccfg/Fs.hpp"
#include "config/seccfg/FsUtil.hpp"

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

class FsUtilImpl final : public FsUtil
{
public:
    FsUtilImpl(const Fs& fs);

    bool ReadFile(const std::string& file, std::vector<uint8_t>& buf) const noexcept override;
    bool WriteFile(const std::string& file,
                   const std::vector<std::uint8_t>& buf) const noexcept override;

private:
    const Fs& mFs;
};

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
