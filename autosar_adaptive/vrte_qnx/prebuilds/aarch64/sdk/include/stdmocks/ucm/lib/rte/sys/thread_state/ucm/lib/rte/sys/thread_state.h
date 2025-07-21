//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/rte/sys/thread_state/ucm/lib/rte/sys/thread_state.h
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

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

class ThreadState final : virtual protected ucm::mock::Sequence
{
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

    static const char* cstr(State) noexcept { return pop<const char*>(); }

    explicit ThreadState() = default;

    ThreadState(ThreadState&&)      = delete;
    ThreadState(const ThreadState&) = delete;

    ThreadState& operator=(ThreadState&&)      = delete;
    ThreadState& operator=(const ThreadState&) = delete;

    ~ThreadState() = default;

    bool enter(const fun::string&, State) noexcept { return pop<bool>(); }
};

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_STATE_H_
