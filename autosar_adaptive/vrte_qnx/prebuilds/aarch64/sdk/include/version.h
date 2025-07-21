/// @copyright (c) 2025 ETAS GmbH . All rights reserved.

#ifndef IAM_VERSION_H
#define IAM_VERSION_H

// clang-format off
#define IAM_VERSION_MAJOR 2
#define IAM_VERSION_MINOR 15
#define IAM_VERSION_PATCH 3
#define IAM_VERSION_STRING "2.15.3"
#define IAM_VERSION_CONTROL_ID "c06d96e"
// clang-format on

#include "ara/core/extension/version_info.h"

namespace apext
{
namespace iam
{

/// Get version information
inline ara::core::extension::VersionInfoView Version() noexcept
{
    return ara::core::extension::VersionInfoView(IAM_VERSION_MAJOR,
                                                 IAM_VERSION_MINOR,
                                                 IAM_VERSION_PATCH,
                                                 IAM_VERSION_STRING,
                                                 IAM_VERSION_CONTROL_ID);
}

} // namespace iam
} // namespace apext

#endif
