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

#ifndef UCM_AAP_IPC__UCM_IPC_PROCESSING__TIMER__H_
#define UCM_AAP_IPC__UCM_IPC_PROCESSING__TIMER__H_

#include <chrono>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#include "gmock/gmock.h"
#endif

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

class Timer_Mock
{
public:
    MOCK_METHOD(void, reset, (), (noexcept));
    MOCK_METHOD(uint32_t, delta_ms, (), (noexcept));

    Timer_Mock()
    {
        using ::testing::Return;
        ON_CALL(*this, delta_ms).WillByDefault(Return(100));
    }
};

#pragma GCC diagnostic pop

using Timer_NiceMock = ::testing::NiceMock<Timer_Mock>;
using Timer_MockPtr  = std::unique_ptr<Timer_NiceMock>;
extern Timer_MockPtr Timer_mock;

class Timer
{
public:
    static Timer_MockPtr make_mock()
    {
        return std::make_unique<Timer_NiceMock>();
    }

    static Timer_Mock& mock() { return *Timer_mock; }

    void reset() noexcept { mock().reset(); }

    uint32_t delta_ms() noexcept { return mock().delta_ms(); }
};

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_IPC__UCM_IPC_PROCESSING__TIMER__H_
