//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/rte/sys/thread_task.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_TASK_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_TASK_H_

#include "ucm/lib/fun/string.h"
#include <atomic>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/sys/posix_sem.h"
#include "ucm/lib/utl/shared_object.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_sys
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

/// @class ThreadTask thread_task.h ucm/lib/rte/sys/thread_task.h
/// @ingroup bosch_vrte_ucm_lib_rte_sys
/// @brief The basic executable piece for the @ref ThreadQueue
///
/// The ThreadTask class defines an API for executing code within the context
/// of the thread managed by the @ref ThreadHandle. A ThreadTask is pushed to
/// the @ref ThreadQueue and then executed.
/// The API does not define any means of propagating input parameter or output
/// values. Since this is too generic, it is left to the implementor to
/// design a class derived from ThreadTask which encapsulates the input
/// parameters and at some point of time (synchronously or asynchronously)
/// get the result of execution if needed.
///
class ThreadTask : public ucm::lib::utl::SharedObject
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadTask, CTor);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadTask, exec);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadTask, stop);
#endif

protected:
    /// @brief Create a ThreadTask object
    /// @param name The name of the task as it will appear in the logs.
    /// @param async If the task is asynchronous.
    explicit ThreadTask(fun::string&& name, bool async = false);

public:
    ThreadTask(ThreadTask&&)      = delete;
    ThreadTask(const ThreadTask&) = delete;

    ThreadTask& operator=(ThreadTask&&)      = delete;
    ThreadTask& operator=(const ThreadTask&) = delete;

    virtual ~ThreadTask() = default;

    /// @brief Wait for task to be started
    ///
    void startoff_wait() noexcept;

    /// @brief Wait for task to be stopped
    ///
    void shutdown_wait() noexcept;

    /// @brief Notify for task being started
    ///
    void startoff_post() noexcept;

    /// @brief Notify for task being stopped
    ///
    void shutdown_post() noexcept;

    /// @brief Execute the code associated with the task.
    ///
    /// @return true On successful start
    /// @return false On failure to start
    bool exec() noexcept;

    /// @brief Try to synchronously interrupt the task execution.
    ///
    /// @return true If the task has been stopped.
    /// @return false If the task cannot be stopped.
    bool stop() noexcept;

    /// @brief Read accessor for the task name.
    const fun::string& name() const noexcept;

protected:
    /// @brief Internally called by @ref exec()
    virtual bool exec_impl() noexcept = 0;

    /// @brief Internally called by @ref stop()
    virtual bool stop_impl() noexcept = 0;

private:
    bool async_;
    fun::string name_;
    std::atomic_bool running_{false};
    lib::sys::PosixSem semaphore_{};
};

inline const fun::string& ThreadTask::name() const noexcept
{
    return name_;
}

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_TASK_H_
