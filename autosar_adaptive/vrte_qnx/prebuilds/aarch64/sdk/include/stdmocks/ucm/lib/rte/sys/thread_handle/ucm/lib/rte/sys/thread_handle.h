//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/rte/sys/thread_handle/ucm/lib/rte/sys/thread_handle.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_HANDLE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_HANDLE_H_

#include <system_error>

#include "ucm/error.h"
#include "ucm/error_code.h"
#include "ucm/mock/sequence.h"

#include "ucm/lib/sys/posix_barrier.h"
#include "ucm/lib/rte/sys/thread_attr.h"
#include "ucm/lib/rte/sys/thread_state.h"
#include "ucm/lib/rte/sys/thread_queue.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

class ThreadHandle : virtual protected ucm::mock::Sequence
{
protected:
    explicit ThreadHandle(std::size_t) {}

public:
    ThreadHandle(ThreadHandle&&)      = delete;
    ThreadHandle(const ThreadHandle&) = delete;

    ThreadHandle& operator=(ThreadHandle&&)      = delete;
    ThreadHandle& operator=(const ThreadHandle&) = delete;

    virtual ~ThreadHandle() = default;

    std::uint64_t sched_accept() const noexcept { return pop<std::uint64_t>(); }

    std::uint64_t sched_reject() const noexcept { return pop<std::uint64_t>(); }

    bool init() noexcept { return pop<bool>(); }

    bool exec() noexcept { return pop<bool>(); }

    bool join() noexcept { return pop<bool>(); }

    bool schedule(std::shared_ptr<ThreadTask>) noexcept { return pop<bool>(); }

    std::function<void()> function_{};

protected:
    virtual bool init_impl() noexcept = 0;

    virtual bool exec_impl() noexcept = 0;

    virtual bool join_impl() noexcept = 0;

    virtual const ThreadAttr& attribs() noexcept = 0;

    void* thread_function(void*) noexcept
    {
        if (function_) {
            function_();
        }
        return nullptr;
    }
};

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_HANDLE_H_
