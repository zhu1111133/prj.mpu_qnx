/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FS_DIR_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FS_DIR_HPP

#include "ara/core/span.h"
#include "ara/core/string_view.h"
#include "ara/core/vector.h"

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

/// FS Directory abstraction
class Dir
{
public:
    /// dtor
    virtual ~Dir() = default;

    /// Open the given directory path
    virtual bool Open(const char* path) noexcept = 0;

    /// Close directory
    virtual bool Close() noexcept = 0;

    /// Read the given file name(relative to this @Dir) and store its content into data
    virtual bool ReadFile(core::StringView filename,
                          core::Vector<uint8_t>& data) const noexcept = 0;

    /// Write the given data into the given file name(relative to this @Dir)
    virtual bool WriteFile(core::StringView filename,
                           core::Span<const std::uint8_t> data) const noexcept = 0;
};

} // namespace fs
} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
