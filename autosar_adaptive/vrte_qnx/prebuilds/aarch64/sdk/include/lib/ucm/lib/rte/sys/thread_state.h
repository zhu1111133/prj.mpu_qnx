//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/sys/thread_state.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_STATE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_STATE_H_

#include <mutex>
#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_lib_rte_sys
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

/// @class ThreadState thread_state.h ucm/lib/rte/sys/thread_state.h
/// @ingroup bosch_vrte_ucm_lib_rte_sys
/// @brief Class responsible for managing threads states.
///
/// The ThreadState class encapsulates the functionality for managing the
/// state of a @ref ThreadHandle in a synchronized manner.
///
class ThreadState final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadState, cstr);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadState, CTor);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadState, enter);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadState, may_enter);
#endif

public:
    enum class State : unsigned
    {
        kInit     = 3U,
        kExec     = 5U,
        kJoin     = 7U,
        kInitFail = 11U,
        kExecFail = 13U,
        kJoinFail = 17U,
    };

    static const char* cstr(State state) noexcept;

    explicit ThreadState() = default;

    ThreadState(ThreadState&&)      = delete;
    ThreadState(const ThreadState&) = delete;

    ThreadState& operator=(ThreadState&&)      = delete;
    ThreadState& operator=(const ThreadState&) = delete;

    ~ThreadState() = default;

    bool enter(const fun::string& name, State nstate) noexcept;

private:
    mutable std::mutex mutex_{};
    State curr_state_{State::kInit};
    State prev_state_{State::kInit};

    bool may_enter(State nstate) noexcept;
};

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_STATE_H_
