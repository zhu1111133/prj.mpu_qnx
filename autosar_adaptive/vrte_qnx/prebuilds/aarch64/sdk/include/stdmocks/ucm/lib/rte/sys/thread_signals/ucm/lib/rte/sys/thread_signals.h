//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/rte/sys/thread_signals/ucm/lib/rte/sys/thread_signals.h
/// @brief
/// @copyright    Robert Bosch GmbH 2018
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_SIGNALS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_SIGNALS_H_

#include <atomic>
#include <csignal>
#include <functional>

#include "ucm/lib/rte/sys/thread_task.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

class ThreadSignals final : public ThreadTask
{

public:
    using callback_function = std::function<void(siginfo_t*)>;

    explicit ThreadSignals(callback_function&&) : ThreadTask("name") {}

    ~ThreadSignals() = default;

protected:
    bool exec_impl() noexcept override { return true; }

    bool stop_impl() noexcept override { return true; }
};

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_SIGNALS_H_
