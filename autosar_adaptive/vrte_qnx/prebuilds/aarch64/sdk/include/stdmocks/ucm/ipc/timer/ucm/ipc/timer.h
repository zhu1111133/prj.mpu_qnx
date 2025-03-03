//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/ipc/timer/ucm/ipc/timer.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCM_AAP_IPC__UCM_IPC__TIMER__H_
#define UCM_AAP_IPC__UCM_IPC__TIMER__H_

#include "ucm/mock/sequence.h"
#include "ucm/ipc/message.h"

// RULECHECKER_comment(1, 17, check_pragma_usage, "suppressed warnings from auto generated files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wswitch-default"
#include "pipc_sa/pimp/Socket.hpp"
#pragma GCC diagnostic pop

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc {


/// @brief Timer wrapper
class Timer : virtual protected ::bosch::vrte::ucm::mock::Sequence
{
public:
    Timer() {}
    void reset()
    {
    }

    uint32_t delta_ms()
    {
        return pop<uint32_t>();
    }
};

}  // namespace ipc
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_IPC__UCM_IPC__TIMER__H_
