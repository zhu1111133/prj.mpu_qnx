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

/// @file         VRTE_UT/stdmocks/ucm/lib/ppl/task/ucm/lib/ppl/task.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__TASK_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__TASK_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/ppl/types.h"
#include "ucm/lib/ppl/ident.h"
#include "ucm/lib/ppl/bucket.h"
#include "ucm/lib/ppl/tokens_queue.h"
#include "ucm/lib/rte/sys/thread_task.h"
#include "ucm/lib/fun/future.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

class Task : public ucm::lib::rte::sys::ThreadTask,
             virtual protected ucm::mock::Sequence
{
    using Base = ucm::lib::rte::sys::ThreadTask;

protected:
    using ThreadPointer = Bucket::thread_ptr;
    using TQueuePointer = TokensQStore::shared_ptr;

public:
    struct CTorArgs
    {
        fun::string name_;
        Bucket& bucket_;
        ThreadPointer thr_entry_;
        TQueuePointer tok_queue_;
    };

    explicit Task(CTorArgs&& args) noexcept : Base{std::move(args.name_)} {}

    Task(Task&&)      = delete;
    Task(const Task&) = delete;

    Task& operator=(Task&&)      = delete;
    Task& operator=(const Task&) = delete;

    ~Task() = default;

    void init() noexcept {}

    key_type thread_key() const noexcept { return pop<key_type>(); }

    TQueuePointer get_tqueue() noexcept { return pop<TQueuePointer>(); }

    TokensQueue& get_tqueue_ref() noexcept { return pop<TokensQueue&>(); }

    fun::future<bool> get_future() noexcept { return pop<fun::future<bool>>(); }

    void tok_prev_queue(TQueuePointer) noexcept {}

    void tok_next_queue(TQueuePointer) noexcept {}

    TQueuePointer tok_prev_queue() noexcept { return pop<TQueuePointer>(); }

    TQueuePointer tok_next_queue() noexcept { return pop<TQueuePointer>(); }

    void self_towait(unsigned) noexcept {}

    void produce_enable(bool) noexcept {}

protected:
    bool exec_impl() noexcept override { return pop<bool>(); }

    bool stop_impl() noexcept override { return pop<bool>(); }

    void on_acquire() noexcept override {}

    void on_release() noexcept override {}

    void quit(bool) noexcept {}

    bool set_error(lib::err::Error&&) noexcept { return pop<bool>(); }

    virtual void dispatch(Bucket::token_ptr&&) noexcept {}

    std::pair<bool, Bucket::token_ptr> pass_next(Bucket::token_ptr&&) noexcept
    {
        return std::make_pair(pop<bool>(), Bucket::token_nullptr());
    }

    std::pair<bool, Bucket::token_ptr> pass_prev(Bucket::token_ptr&&) noexcept
    {
        return std::make_pair(pop<bool>(), Bucket::token_nullptr());
    }

    std::pair<bool, Bucket::token_ptr> send_next(Bucket::token_ptr&&) noexcept
    {
        return std::make_pair(pop<bool>(), Bucket::token_nullptr());
    }

    std::pair<bool, Bucket::token_ptr> send_prev(Bucket::token_ptr&&) noexcept
    {
        return std::make_pair(pop<bool>(), Bucket::token_nullptr());
    }

    bool set_success(bool) noexcept { return pop<bool>(); }

    bool get_success() const noexcept { return pop<bool>(); }

    Bucket::token_ptr bucket_token_acquire() noexcept
    {
        return pop<Bucket::token_ptr>();
    }

    virtual void abort_work() noexcept {}

    virtual bool producer() noexcept { return pop<bool>(); }

    virtual bool consumer(Bucket::token_ptr&&) noexcept { return pop<bool>(); }
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__TASK_H_
