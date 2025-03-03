//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc/timer.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCM_AAP_IPC__UCM_IPC__TIMER__H_
#define UCM_AAP_IPC__UCM_IPC__TIMER__H_

#include <chrono>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc {

/// @brief Timer class
class Timer
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_ipc__Timer, CTor);
    FRIEND_TEST(Test__ucm_lib_ipc__Timer, reset);
#endif

public:
    /// @brief Constructor, resets the timer
    Timer() noexcept;

    ~Timer() = default;
    Timer(Timer&&)                 = default;
    Timer(Timer const&)            = default;
    Timer& operator=(Timer&&)      = default;
    Timer& operator=(Timer const&) = default;

    /// @brief Resets the timer

    void reset() noexcept;
    /// @brief Returns the delta time in ms after construction or reset
    /// @return Delta time in ms
    uint32_t delta_ms() noexcept;

private:
    /// @brief saves the timepoint at construction or reset
    std::chrono::time_point<std::chrono::high_resolution_clock> start_time_{};
};

}  // namespace ipc
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_IPC__UCM_IPC__TIMER__H_
