/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FS_IMPL_DIR_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FS_IMPL_DIR_HPP

#include "config/seccfg/fs/Dir.hpp"
#include "config/seccfg/fs/Fs.hpp"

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

class Dir : public fs::Dir
{
public:
    Dir(Fs& fs);
    ~Dir() override;

    bool Open(const char* path) noexcept override;

    bool Close() noexcept override;

    bool ReadFile(core::StringView filename, core::Vector<uint8_t>& data) const noexcept override;

    bool WriteFile(core::StringView filename,
                   core::Span<const std::uint8_t> data) const noexcept override;

private:
    /// reference to FS interface
    Fs& mFs;

    /// directory file descriptor
    int mFd{-1};

    /// directory path
    const char* mPath{nullptr};
};

} // namespace impl
} // namespace fs
} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
