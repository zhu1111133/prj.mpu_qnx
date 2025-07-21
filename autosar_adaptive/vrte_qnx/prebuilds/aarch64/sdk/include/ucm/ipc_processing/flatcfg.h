//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024-2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc_processing/flatcfg.h
/// @brief
/// @copyright    ETAS GmbH 2024-2025
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCMS_IPC__UCMS_IPC_PROCESSING__FLATCFG__H_
#define UCMS_IPC__UCMS_IPC_PROCESSING__FLATCFG__H_

// RULECHECKER_comment(1, 8, check_pragma_usage, "AZB-59047 - suppressed warnings from auto generated files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wpedantic"
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#include "flatcfg/flatcfg.h"
#include "ucm/gen/flatc/ucmsipc_flatcfg_generated.h"
#pragma GCC diagnostic pop

#include "ucm/ipc_processing/ipc_error.h"

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {

/// @brief Reads the configuration using FlatCfg
class FlatCfg
{
public:
    FlatCfg(const FlatCfg&)            = delete;
    FlatCfg(FlatCfg&&)                 = delete;
    FlatCfg& operator=(const FlatCfg&) = delete;
    FlatCfg& operator=(FlatCfg&&)      = delete;

    /// @brief Get the singleton instance of the config class
    /// @return the singleton
    static FlatCfg& getInstance();

    /// @brief Parses the FlatCfg file
    /// @return If parsing was successfull
    IPC_ErrorCode parse() noexcept;

    /// @brief Getter function for the user id
    /// @return user id
    inline int32_t uid() noexcept;

private:
    /// @brief Private constructor
    FlatCfg();
    /// @brief FlatCfg instance
    flatcfg::FlatCfg flatcfg_;
    /// @brief Cache for the user id from FlatCfg
    int32_t uid_ = 0U;
};

int32_t FlatCfg::uid() noexcept
{
    return uid_;
}

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif