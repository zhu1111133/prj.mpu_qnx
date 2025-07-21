//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/sys/thread_queue.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_QUEUE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_QUEUE_H_

#include <list>
#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/fifo.h"
#include "ucm/lib/utl/shared_locker.h"
#include "ucm/lib/utl/shared_object.h"
#include "ucm/lib/rte/sys/thread_task.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_sys
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

/// @class ThreadQueue thread_task_list.h ucm/lib/rte/sys/thread_task_list.h
/// @ingroup bosch_vrte_ucm_lib_rte_sys
/// @brief Store a list of std::shared_ptr<@ref ThreadTask> in FIFO container.
///
class ThreadQueue final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadQueue, CTor);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadQueue, del);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadQueue, add);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadQueue, clear);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadQueue, foreach);
#endif

    using Locker = lib::utl::SharedLocker<ThreadTask>;

public:
    using FIFO      = ucm::lib::fun::FIFO;
    using SharedPtr = std::shared_ptr<ThreadTask>;
    using List      = fun::vector<SharedPtr>;

public:
    explicit ThreadQueue(std::size_t size);

    ThreadQueue(ThreadQueue&&)      = delete;
    ThreadQueue(const ThreadQueue&) = delete;

    ThreadQueue& operator=(ThreadQueue&&)      = delete;
    ThreadQueue& operator=(const ThreadQueue&) = delete;

    ~ThreadQueue() = default;

    /// @brief Read accessor for the maximum size of the task list.
    std::size_t max_size() const noexcept;

    /// @brief Read accessor for the current size of the task list.
    std::size_t cur_size() const noexcept;

    /// @brief Remove a ThreadTask from the list.
    SharedPtr del() noexcept;

    /// @brief Add a ThreadTask to the list with locking.
    bool add(SharedPtr& item) noexcept;

    /// @brief Release all pointers from the task list.
    void clear() noexcept;

    void foreach (std::function<bool(SharedPtr&)> cb) noexcept;

private:
    FIFO fifo_;
    List container_{};
};

inline std::size_t ThreadQueue::max_size() const noexcept
{
    return fifo_.size();
}

inline std::size_t ThreadQueue::cur_size() const noexcept
{
    return fifo_.fill();
}

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_QUEUE_H_
