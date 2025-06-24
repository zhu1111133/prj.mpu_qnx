/// @copyright 2025 DENSO CORPORATION. All rights reserved.

#ifndef ARA_CRYPTO_VERSION_H
#define ARA_CRYPTO_VERSION_H

// clang-format off
#define ARA_CRYPTO_VERSION_MAJOR 9
#define ARA_CRYPTO_VERSION_MINOR 6
#define ARA_CRYPTO_VERSION_PATCH 5
#define ARA_CRYPTO_VERSION_STRING "9.6.5"
<<<<<<< HEAD
#define ARA_CRYPTO_VERSION_CONTROL_ID "343d0ca3cb7849168745df738a333113e0ce9764"
=======
#define ARA_CRYPTO_VERSION_CONTROL_ID "0a45ed194da843c1efb069fc564683463c991390"
>>>>>>> b736d092a (MPCGIV-2908 Integrate VRTEB and QNX prebuild files from VRTE 25_04)
// clang-format on

#include "ara/core/extension/version_info.h"

namespace apext
{
namespace crypto
{

/// Get version information
inline ara::core::extension::VersionInfoView Version() noexcept
{
    return ara::core::extension::VersionInfoView(ARA_CRYPTO_VERSION_MAJOR,
                                                 ARA_CRYPTO_VERSION_MINOR,
                                                 ARA_CRYPTO_VERSION_PATCH,
                                                 ARA_CRYPTO_VERSION_STRING,
                                                 ARA_CRYPTO_VERSION_CONTROL_ID);
}

} // namespace crypto
} // namespace apext

#endif
