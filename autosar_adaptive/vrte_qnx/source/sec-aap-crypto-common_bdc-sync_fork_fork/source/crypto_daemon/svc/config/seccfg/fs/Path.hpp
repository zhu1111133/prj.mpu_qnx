/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FS_PATH_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FS_PATH_HPP

#include "ara/core/string.h"
#include "ara/core/string_view.h"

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
namespace path
{

/// Join two paths
inline core::String Join(core::StringView a, core::StringView b)
{
    core::String r;
    r += a;
    if (!a.empty() && a.back() != '/')
    {
        r += '/';
    }
    r += b;
    return r;
}

} // namespace path
} // namespace fs
} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
