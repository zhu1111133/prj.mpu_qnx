//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/sys/thread_handle.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_HANDLE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_HANDLE_H_

#include <mutex>
#include <atomic>
#include <system_error>
#include <condition_variable>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/error.h"
#include "ucm/error_code.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/sys/posix_barrier.h"
#include "ucm/lib/rte/sys/thread_attr.h"
#include "ucm/lib/rte/sys/thread_state.h"
#include "ucm/lib/rte/sys/thread_queue.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_sys
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

/// @class ThreadHandle thread_handle.h ucm/lib/rte/sys/thread_handle.h
/// @ingroup bosch_vrte_ucm_lib_rte_sys
/// @brief Class responsible for managing a single thread in a unified manner.
///
/// The ThreadHandle class encapsulates the functionality for managing a
/// single thread (i.e. start, stop, create) in a unified way.
/// Note that this is a variation point, depending on the runtime environment.
/// Since the expected environment is POSIX all threads are initially created
/// with <b>PTHREAD_CANCEL_DISABLE</b> and <b>PTHREAD_CANCEL_DEFERRED</b>.
/// It is fawned upon to at all call <b>pthread_cancel</b>;
///
class ThreadHandle
{
#if defined(UCMS_GTEST_SOURCES)
    friend class ThreadHandleImplUT;
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, CTor);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, init);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, join);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, exec1);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, exec2);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, exec3);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, exec4);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, schedule);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, task_stop);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, exec_queue_01);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, exec_queue_02);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, exec_queue_03);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, exec_queue_03b);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, exec_queue_04);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, exec_queue_04b);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, real_cur_size);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadHandle, thread_function);
#endif

    using Mutex   = std::mutex;
    using CondV   = std::condition_variable;
    using Barrier = lib::sys::PosixBarrier;

protected:
    /// @brief The handle constructor.
    explicit ThreadHandle(std::size_t qsize);

public:
    ThreadHandle(ThreadHandle&&)      = delete;
    ThreadHandle(const ThreadHandle&) = delete;

    ThreadHandle& operator=(ThreadHandle&&)      = delete;
    ThreadHandle& operator=(const ThreadHandle&) = delete;

    virtual ~ThreadHandle() = default;

    std::uint64_t sched_accept() const noexcept;
    std::uint64_t sched_reject() const noexcept;

    /// @brief Initialize the ThreadHandle.
    ///
    /// Note that the object is initialized after its construction.
    /// This method needs to be called if for some reason the thread had
    /// been joined and one wants to respawn it.
    ///
    /// @returns true On success
    /// @returns false On failure
    bool init() noexcept;

    /// @brief Synchronously spawn the thread.
    ///
    /// The method will call @ref exec_impl which performs the real spawning
    /// and calling the @ref thread_function. Upon success synchronize on the
    /// barrier and return only after both the calling and the new thread reach
    /// the barrier.
    /// Since there can be an error in the newly spawn thread itself, after a
    /// successful call to @ref exec_impl and pass via the barrier, the value of
    /// the @ref therr_ is checked to determine error cases.
    ///
    /// @returns true On success
    /// @returns false On failure
    bool exec() noexcept;

    /// @brief Synchronously join the thread.
    ///
    /// @returns true On success
    /// @returns false On failure
    bool join() noexcept;

    /// @brief Schedule a @ref ThreadTask for execution
    bool schedule(std::shared_ptr<ThreadTask> task) noexcept;

protected:
    bool exec_wait() noexcept;

    void exec_wait(bool flag) noexcept;

    /// @brief Implementation specific initialization of a ThreadHandle.
    ///
    /// The method implementation should try to initialize the ThreadHandle.
    virtual bool init_impl() noexcept = 0;

    /// @brief Implementation specific spawning of a thread.
    ///
    /// The method implementation should try to spawn the new thread.
    /// Since there can be an error in the newly spawn thread itself, only
    /// errors returned in the calling thread are processed.
    ///
    /// @returns true If the new thread is spawned
    /// @returns false If the system fails to spawn a thread.
    virtual bool exec_impl() noexcept = 0;

    /// @brief Implementation specific joining of a thread.
    ///
    /// The method implementation should try to join the spawned thread.
    virtual bool join_impl() noexcept = 0;

    /// @brief Read accessor for the associated ThreadAttr object.
    ///
    virtual const ThreadAttr& attribs() noexcept = 0;

    /// @brief The main function, responsible for the thread life-cycle.
    ///
    /// This de-facto is the function running in the newly created execution
    /// context.
    /// @return Always nullptr_t
    virtual void* thread_function(void* arg) noexcept;

private:
    bool condflag_{false};
    std::atomic<bool> threadok_{false};
    std::atomic<std::uint64_t> sched_accept_{0};
    std::atomic<std::uint64_t> sched_reject_{0};
    Mutex mutex_{};
    CondV condv_{};
    Barrier barrier_{};
    ThreadState state_{};
    ThreadQueue queue_;
    std::shared_ptr<ThreadTask> task_{};  // currently running task

    /// @brief Send signal to the execution thread to stop.
    void exec_stop() noexcept;

    /// @bried Execute a @ref ThreadTask.
    void task_exec() noexcept;

    /// @bried Execute a @ref ThreadTask.
    void task_stop() noexcept;

    /// @bried Execute scheduled @ref ThreadTask items in a loop.
    void exec_queue() noexcept;

    std::size_t real_cur_size() const noexcept;

    void sched_accept_pp() noexcept;
    void sched_reject_pp() noexcept;
};

inline std::uint64_t ThreadHandle::sched_accept() const noexcept
{
    return sched_accept_.load(std::memory_order_relaxed);
}

inline std::uint64_t ThreadHandle::sched_reject() const noexcept
{
    return sched_reject_.load(std::memory_order_relaxed);
}

inline void ThreadHandle::sched_accept_pp() noexcept
{
    static_cast<void>(sched_accept_.fetch_add(1U, std::memory_order_relaxed));
}

inline void ThreadHandle::sched_reject_pp() noexcept
{
    static_cast<void>(sched_reject_.fetch_add(1U, std::memory_order_relaxed));
}

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_HANDLE_H_
