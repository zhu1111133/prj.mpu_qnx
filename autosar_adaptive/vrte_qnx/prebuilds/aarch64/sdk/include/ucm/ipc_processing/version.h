//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024-2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/ipc_processing/version.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024-2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_IPC__UCM_IPC_PROCESSING__VERSION_H
#define UCMS_IPC__UCM_IPC_PROCESSING__VERSION_H

#pragma GCC diagnostic pop
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#include "ara/core/extension/version_info.h"
#pragma GCC diagnostic pop

#if !defined(BUILD_TYPE_STRING)
#define BUILD_TYPE_STRING "undefined"
#endif

// clang-format off
#define UCMS_IPC_PROCESSING_VERSION_MAJOR 1
#define UCMS_IPC_PROCESSING_VERSION_MINOR 0
#define UCMS_IPC_PROCESSING_VERSION_PATCH 0
#define UCMS_IPC_PROCESSING_VERSION_STRING "ara-ucms-ipc_processing_version1.0.0"
<<<<<<< HEAD
#define UCMS_IPC_PROCESSING_VERSION_CONTROL_ID "5d82fcf397f68c11bfac63ae20b87c60009586ee"
=======
#define UCMS_IPC_PROCESSING_VERSION_CONTROL_ID "6d32ed31cb8a0b08a2b65d509adcbfb58323049b"
>>>>>>> b736d092a (MPCGIV-2908 Integrate VRTEB and QNX prebuild files from VRTE 25_04)
// clang-format on

namespace apext {
namespace ucm {
namespace ipc_processing {

constexpr static const char* project_name() noexcept
{
    return "ucms-ipc_processing";
}

constexpr static const char* version_string() noexcept
{
    return UCMS_IPC_PROCESSING_VERSION_STRING;
}

constexpr static const char* project_buildid() noexcept
{
    return "ara-ucms-ipc_processing v4.15.0 "
           "(" BUILD_TYPE_STRING ") / built " __DATE__ " : " __TIME__;
}

constexpr static const char* buildtype_string() noexcept
{
    return BUILD_TYPE_STRING;
}

ara::core::extension::VersionInfoView Version() noexcept;

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace apext

#endif  // UCMS_IPC__UCM_IPC_PROCESSING__VERSION_H
