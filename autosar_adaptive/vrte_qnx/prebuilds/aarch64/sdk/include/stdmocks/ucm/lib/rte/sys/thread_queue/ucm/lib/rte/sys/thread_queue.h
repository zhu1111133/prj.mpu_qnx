//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/rte/sys/thread_queue/ucm/lib/rte/sys/thread_queue.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_QUEUE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_QUEUE_H_

#include "ucm/lib/fun/string.h"

#include "ucm/mock/sequence.h"

#include "ucm/lib/fun/fifo.h"
#include "ucm/lib/utl/shared_locker.h"
#include "ucm/lib/utl/shared_object.h"
#include "ucm/lib/rte/sys/thread_task.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

class ThreadQueue final : virtual protected ucm::mock::Sequence
{
    using Locker = lib::utl::SharedLocker<ThreadTask>;

public:
    using FIFO      = ucm::lib::fun::FIFO;
    using SharedPtr = std::shared_ptr<ThreadTask>;
    using List      = fun::vector<SharedPtr>;

public:
    explicit ThreadQueue(std::size_t) {}

    ThreadQueue(ThreadQueue&&)      = delete;
    ThreadQueue(const ThreadQueue&) = delete;

    ThreadQueue& operator=(ThreadQueue&&)      = delete;
    ThreadQueue& operator=(const ThreadQueue&) = delete;

    ~ThreadQueue() = default;

    std::size_t max_size() const noexcept { return pop<std::size_t>(); }

    std::size_t cur_size() const noexcept { return pop<std::size_t>(); }

    SharedPtr del() noexcept { return pop<SharedPtr>(); }

    bool add(SharedPtr&) noexcept { return pop<bool>(); }

    /// @brief Release all pointers from the task list.
    void clear() noexcept {}

    void foreach (std::function<bool(SharedPtr&)>) noexcept {}
};

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_QUEUE_H_
