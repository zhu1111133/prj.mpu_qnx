//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024-2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/version.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024-2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__VERSION_H_
#define UCMS_PLATFORM__VERSION_H_

#include "ara/core/extension/version_info.h"

#if !defined(BUILD_TYPE_STRING)
#define BUILD_TYPE_STRING "undefined"
#endif

#if !defined(GIT_COMMIT_HASH)
#define GIT_COMMIT_HASH "undefined"
#endif

// clang-format off
#define ARAPKGMANAGERD_VERSION_STRING \
    "ara-pkgmanagerd_version3.32.3"
// clang-format on

namespace bosch {
namespace vrte {
namespace ucm {

extern const char* ara_pkgmangerd_version_string;

constexpr static const char* project_name() noexcept
{
    return "ucms-platform";
}

constexpr static const char* version_string() noexcept
{
    return "3.32.3";
}

constexpr static const char* project_buildid() noexcept
{
    return "ucms-platform v3.32.3 "
           "(" BUILD_TYPE_STRING ") / built " __DATE__ " : " __TIME__;
}

constexpr static const char* buildtype_string() noexcept
{
    return BUILD_TYPE_STRING;
}

constexpr static const char* commitid_string() noexcept
{
<<<<<<< HEAD
    return "e99ea65d85609894cc1163ab176a396561ce44db";
=======
    return "698c8839cb4ccf9c17ab44475d326b2a2f13e407";
>>>>>>> b736d092a (MPCGIV-2908 Integrate VRTEB and QNX prebuild files from VRTE 25_04)
}

constexpr static const char* version_info_string() noexcept
{

    return ARAPKGMANAGERD_VERSION_STRING;
}

ara::core::extension::VersionInfoView Version() noexcept;

}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__VERSION_H_
