//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/ppl/pipeline.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__PIPELINE_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__PIPELINE_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/ppl/task.h"
#include "ucm/lib/ppl/bucket.h"
#include "ucm/lib/log/ref_logger.h"
#include "ucm/lib/utl/safe_value.h"
#include "ucm/lib/rte/sys/service.h"
#include "ucm/lib/ppl/tokens_queue.h"

/// @addtogroup bosch_vrte_ucm_lib_ppl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

/// @class Pipeline pipeline.h ucm/lib/ppl/pipeline.h
/// @ingroup bosch_vrte_ucm_lib_ppl
/// @brief Facade class for the pipeline processing.
///
class Pipeline final
{
#if defined(UCMS_GTEST_SOURCES)
    friend class TestUT__ucm_lib_ppl__Pipeline;
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, ctor);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, token_acquire);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, recv_token);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, send_token);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, create_task1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, create_task2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, create_task3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, create_task4);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, create_task5);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, init);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, startoff_self1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, startoff_self2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, startoff_self3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, startoff_tasks1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, startoff_tasks2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, startoff_tasks3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, startoff1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, startoff2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, startoff3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, shutdown_self);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, shutdown_tasks1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, shutdown_tasks2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, shutdown_tasks3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, shutdown);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, register_task1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, register_task2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, link_tasks1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, link_tasks2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, unlink_tasks);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Pipeline, tasklist_reset);
#endif

    using SysService    = rte::sys::Service;
    using ThreadPointer = Bucket::thread_ptr;
    using TQueuePointer = TokensQStore::shared_ptr;

public:
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static std::size_t maxtasks{8U};

    explicit Pipeline(Bucket& bucket, SysService& sys_service,
                      TokensQStore& tok_qcache) noexcept;

    Pipeline(Pipeline&&)      = delete;
    Pipeline(Pipeline const&) = delete;

    Pipeline& operator=(Pipeline&&)      = delete;
    Pipeline& operator=(Pipeline const&) = delete;

    ~Pipeline();

    Bucket& bucket() noexcept;

    key_type key() const noexcept;

    /// @brief Re-initialize the Pipeline for re-use.
    void init() noexcept;

    bool startoff() noexcept;

    bool shutdown() noexcept;

    Bucket::token_ptr token_acquire() noexcept;

    Bucket::token_ptr recv_token() noexcept;
    Bucket::token_ptr recv_token_no_wait() noexcept;

    bool send_token(Bucket::token_ptr&& token) noexcept;

    template <class T, class... Args>
    std::shared_ptr<T> create_task(fun::string&& name, Args&&... args) noexcept
    {
        auto thrent{bucket().thread_acquire()};
        if (not thrent) {
            log_error() << "Failed to acquire Bucket::thread_ptr!";
            oslog_abort("Failed to acquire Bucket::thread_ptr!");
        }

        auto tqueue{tok_qstore_.make_shared(name, bucket_.config())};
        if (not tqueue) {
            log_error() << "Failed to acquire TokenQueue!";
            oslog_abort("Failed to acquire TokenQueue!");
        }

        lib::ppl::Task::CTorArgs targs{std::move(name), bucket_,
                                       std::move(thrent), tqueue};
        auto task{
            std::make_shared<T>(std::move(targs), std::forward<Args>(args)...)};

        if (not register_task(task)) {
            log_error() << "Failed to register Task!";
            oslog_abort("Failed to register Task!");
        }

        return task;
    }

    bool is_running() const noexcept;

private:
    bool startoff_self() noexcept;
    void shutdown_self() noexcept;

    bool startoff_tasks() noexcept;
    bool shutdown_tasks() noexcept;

    void link_tasks() noexcept;
    void unlink_tasks() noexcept;
    void tasklist_reset() noexcept;

    bool register_task(std::shared_ptr<Task> task) noexcept;

private:
    bool shutdown_{false};
    bool running_{false};
    Bucket& bucket_;
    SysService& sys_service_;
    TokensQStore& tok_qstore_;
    ThreadPointer thr_handle_;
    TQueuePointer tok_self_queue_;
    TQueuePointer tok_next_queue_;
    utl::SafeValue<std::size_t> tasksidx_{0, 0, maxtasks};
    std::array<std::shared_ptr<Task>, maxtasks> tasklist_{};
};

inline Bucket& Pipeline::bucket() noexcept
{
    return bucket_;
}

inline key_type Pipeline::key() const noexcept
{
    return thr_handle_ ? thr_handle_->key() : invalid_key();
}

inline Bucket::token_ptr Pipeline::token_acquire() noexcept
{
    return bucket_.token_acquire(thr_handle_->key());
}

inline Bucket::token_ptr Pipeline::recv_token() noexcept
{
    return tok_self_queue_->acquire();
}

inline Bucket::token_ptr Pipeline::recv_token_no_wait() noexcept
{
    return tok_self_queue_->acquire_no_wait();
}

inline bool Pipeline::send_token(Bucket::token_ptr&& token) noexcept
{
    return tok_next_queue_->release(std::move(token)).first;
}

inline bool Pipeline::is_running() const noexcept{
    return running_;
}

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__PIPELINE_H_
