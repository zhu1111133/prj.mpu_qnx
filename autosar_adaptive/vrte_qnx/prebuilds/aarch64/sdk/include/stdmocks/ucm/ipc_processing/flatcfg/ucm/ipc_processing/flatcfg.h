//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/ipc/flatcfg/ucm/ipc/flatcfg.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCMS_IPC__UCMS_IPC_PROCESSING_CFG__FLATCFG__H_
#define UCMS_IPC__UCMS_IPC_PROCESSING_CFG__FLATCFG__H_

// RULECHECKER_comment(1, 6, check_pragma_usage, "AZB-59047 - suppressed warnings from auto generated files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#include "flatcfg/flatcfg.h"
#pragma GCC diagnostic pop

#include "ucm/ipc_processing/ipc_error.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {

class FlatCfg : virtual protected ucm::mock::Sequence
{
public:
    FlatCfg(const FlatCfg&)            = delete;
    FlatCfg(FlatCfg&&)                 = delete;
    FlatCfg& operator=(const FlatCfg&) = delete;
    FlatCfg& operator=(FlatCfg&&)      = delete;

    static FlatCfg& getInstance()
    {
        static FlatCfg instance;
        return instance;
    }

    IPC_ErrorCode parse() noexcept { return pop<IPC_ErrorCode>(); }
    inline int32_t uid() noexcept { return pop<int32_t>(); }

private:
    FlatCfg() {};
};

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif