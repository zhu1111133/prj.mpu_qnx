//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/sys/thread_signals.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_SIGNALS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_SIGNALS_H_

#include <atomic>
#include <csignal>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sys/thread_task.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

/// @class ThreadSignals thread_signals.h ucm/lib/rte/sys/thread_signals.h
/// @ingroup bosch_vrte_ucm_lib_rte_sys
/// @brief Signals handling thread for UCM pkgmanager
class ThreadSignals final : public ThreadTask
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadSignals, ctor);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadSignals, impl);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadSignals, impl2);
#endif

    using Base = ThreadTask;

public:
    using callback_function = std::function<void(siginfo_t*)>;

    explicit ThreadSignals(callback_function&& callback);

    ThreadSignals(ThreadSignals&&)      = delete;
    ThreadSignals(const ThreadSignals&) = delete;

    ThreadSignals& operator=(ThreadSignals&&)      = delete;
    ThreadSignals& operator=(const ThreadSignals&) = delete;

    ~ThreadSignals() override = default;

protected:
    bool exec_impl() noexcept override;

    bool stop_impl() noexcept override;

private:
    pthread_t self_{};
    std::atomic_bool quit_{false};
    callback_function callback_;
};

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_SIGNALS_H_
