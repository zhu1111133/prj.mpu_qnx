//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/ppl/task.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__TASK_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__TASK_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/ppl/types.h"
#include "ucm/lib/ppl/ident.h"
#include "ucm/lib/ppl/bucket.h"
#include "ucm/lib/ppl/tokens_queue.h"
#include "ucm/lib/sys/posix_barrier.h"
#include "ucm/lib/rte/sys/thread_task.h"
#include "ucm/lib/fun/promise.h"
#include "ucm/lib/fun/future.h"
#include "ucm/lib/log/ref_logger.h"

/// @addtogroup bosch_vrte_ucm_lib_ppl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

/// @class Task task.h ucm/lib/ppl/task.h
/// @ingroup bosch_vrte_ucm_lib_ppl
/// @brief A base class for a PPL Task.
/// A PPL Task is registered with a \ref Pipeline and executed in its own
/// thread. Its life-time can be controlled via injecting tokens.
class Task : public ucm::lib::rte::sys::ThreadTask
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, ctor);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, init);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, set_error1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, set_error2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, produce_enable1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, produce_enable2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, pass_next1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, pass_next2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, pass_next3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, pass_prev1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, pass_prev2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, pass_prev3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, send_next1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, send_next2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, send_prev1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, send_prev2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, consumer);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, producer);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, abort_work);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, bucket_token_acquire);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, command_exec1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, command_exec2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, command_exec3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, command_exec4);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, command_exec5);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, dispatch1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, dispatch2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, exec_impl1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, exec_impl2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, exec_impl3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, exec_impl4);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Task, exec_impl5);
#endif

    using Base = ucm::lib::rte::sys::ThreadTask;

protected:
    using ThreadPointer = Bucket::thread_ptr;
    using TQueuePointer = TokensQStore::shared_ptr;

public:
    // RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
    struct CTorArgs
    {
        fun::string name_;
        Bucket& bucket_;
        ThreadPointer thr_entry_;
        TQueuePointer tok_queue_;
    };

    /// @brief Constructor for a PPL Taks
    explicit Task(CTorArgs&& args) noexcept;

    Task(Task&&)      = delete;
    Task(const Task&) = delete;

    Task& operator=(Task&&)      = delete;
    Task& operator=(const Task&) = delete;

    ~Task() = default;

    /// @brief Re-initialize the Task for re-use.
    /// @note Should only be called if the Task is not scheduled for execution.
    void init() noexcept;

    /// @brief Return the ThreadHandle key for the task.
    key_type thread_key() const noexcept;

    /// @brief Get a pointer to the Task's tokens queue.
    TQueuePointer get_tqueue() noexcept;

    /// @brief Get a reference to the Task's tokens queue.
    TokensQueue& get_tqueue_ref() noexcept;

    /// @brief Get the future with the basic task execution result.
    /// @note This is also a good mechanism for waiting for a task to finish.
    fun::future<bool> get_future() noexcept;

    /// @brief Set the previous task in the PPL chain.
    void tok_prev_queue(TQueuePointer pointer) noexcept;

    /// @brief Set the next task in the PPL chain.
    void tok_next_queue(TQueuePointer pointer) noexcept;

    /// @brief Get a pointer to the previous task token queue.
    TQueuePointer tok_prev_queue() noexcept;

    /// @brief Get a pointer to the next task token queue.
    TQueuePointer tok_next_queue() noexcept;

    /// @brief Set the time task should wait in its own token queue.
    void self_towait(unsigned to) noexcept;

    /// @brief Instruct the task to work as producer.
    void produce_enable(bool flag) noexcept;

protected:
    /// @brief Called when scheduled for execution.
    bool exec_impl() noexcept override;

    /// @brief Asynchronously stop task's execution.
    /// @note Should never be called directly.
    bool stop_impl() noexcept override;

    /// @brief Called when the task is scheduled for execution.
    void on_acquire() noexcept override;

    /// @brief Called when the task is removed from the thread worker.
    void on_release() noexcept override;

    /// @brief Raise the quit flag, which should terminate the task.
    void quit(bool flag) noexcept;

    /// @brief Set the error from the last operation.
    bool set_error(lib::err::Error&& error) noexcept;

    /// @brief Dispatch a received token for processing.
    virtual void dispatch(Bucket::token_ptr&& token) noexcept;

    /// @brief Pass a token to the next task, without safety check.
    std::pair<bool, Bucket::token_ptr>
    pass_next(Bucket::token_ptr&& token) noexcept;

    /// @brief Pass a token to the prev task, without safety check.
    std::pair<bool, Bucket::token_ptr>
    pass_prev(Bucket::token_ptr&& token) noexcept;

    /// @brief Pass a token to the next task, with safety check.
    std::pair<bool, Bucket::token_ptr>
    send_next(Bucket::token_ptr&& token) noexcept;

    /// @brief Pass a token to the prev task, with safety check.
    std::pair<bool, Bucket::token_ptr>
    send_prev(Bucket::token_ptr&& token) noexcept;

    /// @brief Set the task execution result, which can be obtain
    /// via the task future.
    bool set_success(bool flag) noexcept;

    /// @brief Get the current task execution result.
    bool get_success() const noexcept;

    /// @brief Acquire a token from the token bucket.
    Bucket::token_ptr bucket_token_acquire() noexcept;

    /// @brief Abort current work.
    virtual void abort_work() noexcept;

    /// @brief Produce a token.
    /// @note The default behaviour is to do nothing and return true.
    virtual bool producer() noexcept;

    /// @brief Consume a token.
    /// @note The default behaviour is to do nothing.
    virtual bool consumer(Bucket::token_ptr&& token) noexcept;

private:
    /// @brief Execute command coming with the token.
    /// @note Only Token::Command::kQuit and Token::Command::kPing are executed.
    /// @note any other token types are passed to the upper layer.
    void command_exec(Bucket::token_ptr&& token) noexcept;

private:
    Bucket& bucket_;            ///< References to the Bucket.
    bool success_{true};        ///< Result of the task exectuion.
    bool produce_{false};       ///< Set if acting as producer.
    unsigned self_towait_{0U};  ///< Timeout to wait on its own queue.
    sys::PosixBarrier barrier_{};
    std::atomic_bool quit_{false};  ///< Stop execution if the flag is set.
    ThreadPointer thr_entry_;       ///< Pointer to the Thread entry.
    TQueuePointer tok_self_queue_;  ///< Pointer to the own Token queue.
    TQueuePointer tok_prev_queue_;  ///< Pointer to the next Token queue.
    TQueuePointer tok_next_queue_;  ///< Pointer to the prev Token queue.
    fun::promise<bool> promise_{lib::fun::create_promise<
        bool>()};  ///< std::promise for the Task result.
    mem::AlignedObject<err::Error> objerr_{};
};

inline key_type Task::thread_key() const noexcept
{
    return thr_entry_->key();
}

inline void Task::quit(bool flag) noexcept
{
    quit_ = flag;
}

inline Task::TQueuePointer Task::get_tqueue() noexcept
{
    return tok_self_queue_;
}

inline TokensQueue& Task::get_tqueue_ref() noexcept
{
    return *tok_self_queue_;
}

inline fun::future<bool> Task::get_future() noexcept
{
    try{
        return promise_.get_future();
    // coverity[autosar_cpp14_a15_3_4_violation:FALSE] The catch block is needed here as get_future().get() can throw exception.
    }catch (const std::exception& e) {
        log_error() << "Error: " << e.what();
        return fun::future<bool>{};
    }
}

inline void Task::tok_prev_queue(TQueuePointer pointer) noexcept
{
    tok_prev_queue_ = pointer;
}

inline void Task::tok_next_queue(TQueuePointer pointer) noexcept
{
    tok_next_queue_ = pointer;
}

inline Task::TQueuePointer Task::tok_prev_queue() noexcept
{
    return tok_prev_queue_;
}

inline Task::TQueuePointer Task::tok_next_queue() noexcept
{
    return tok_next_queue_;
}

inline void Task::self_towait(unsigned to) noexcept
{
    self_towait_ = to;
}

inline Bucket::token_ptr Task::bucket_token_acquire() noexcept
{
    return bucket_.token_acquire(thr_entry_->key());
}

inline bool Task::set_success(bool flag) noexcept
{
    success_ = flag;
    return success_;
}

inline bool Task::get_success() const noexcept
{
    return success_;
}

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__TASK_H_
