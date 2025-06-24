//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024-2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/tar/version.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024-2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_SAFE_TAR__UCMS_TAR__VERSION_H_
#define UCMS_SAFE_TAR__UCMS_TAR__VERSION_H_

#include "ara/core/extension/version_info.h"

#if !defined(BUILD_TYPE_STRING)
#define BUILD_TYPE_STRING "undefined"
#endif

// clang-format off
#define UCMS_SAFE_TAR_VERSION_MAJOR 5
#define UCMS_SAFE_TAR_VERSION_MINOR 11
#define UCMS_SAFE_TAR_VERSION_PATCH 0
#define UCMS_SAFE_TAR_VERSION_STRING "ara-ucms-safe-tar_version5.11.0"
<<<<<<< HEAD
#define UCMS_SAFE_TAR_VERSION_CONTROL_ID "b69f392058a6ed4444aef4a287eda5569a8a43a5"
=======
#define UCMS_SAFE_TAR_VERSION_CONTROL_ID "04f75325828d0a96baaa3004363f93c54408c109"
>>>>>>> b736d092a (MPCGIV-2908 Integrate VRTEB and QNX prebuild files from VRTE 25_04)
// clang-format on

namespace apext {
namespace ucm {
namespace tar {

constexpr static const char* project_name() noexcept
{
    return "ucms-safe-tar";
}

constexpr static const char* version_string() noexcept
{
    return UCMS_SAFE_TAR_VERSION_STRING;
}

constexpr static const char* project_buildid() noexcept
{
    return "ucms-safe-tar v5.11.0 "
           "(" BUILD_TYPE_STRING ") / built " __DATE__ " : " __TIME__;
}

constexpr static const char* buildtype_string() noexcept
{
    return BUILD_TYPE_STRING;
}

constexpr static const char* commitid_string() noexcept
{
    return UCMS_SAFE_TAR_VERSION_CONTROL_ID;
}

ara::core::extension::VersionInfoView Version() noexcept;

}  // namespace tar
}  // namespace ucm
}  // namespace apext

#endif  // UCMS_SAFE_TAR__UCMS_TAR__VERSION_H_
