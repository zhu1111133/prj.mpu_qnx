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

/// @file         VRTE_UT/stdmocks/ucm/lib/rte/sys/thread_task/ucm/lib/rte/sys/thread_task.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_TASK_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_TASK_H_

#include "ucm/lib/fun/string.h"

#include "ucm/mock/sequence.h"
#include "ucm/lib/utl/shared_object.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

class ThreadTask : public ucm::lib::utl::SharedObject,
                   virtual protected ucm::mock::Sequence
{
protected:
    explicit ThreadTask(fun::string&&) {}

public:
    ThreadTask(ThreadTask&&)      = default;
    ThreadTask(const ThreadTask&) = default;

    ThreadTask& operator=(ThreadTask&&)      = default;
    ThreadTask& operator=(const ThreadTask&) = default;

    virtual ~ThreadTask() = default;

    void startoff_wait() noexcept {}

    void shutdown_wait() noexcept {}

    void startoff_post() noexcept {}

    void shutdown_post() noexcept
    {
        // Execute the function retrieved with the pop()
        ucm::mock::Sequence::pop<std::function<void()>>()();
    }

    void notify() noexcept {}

    bool exec() noexcept { return pop<bool>(); }

    bool stop() noexcept { return pop<bool>(); }

    const fun::string& name() const noexcept
    {
        return pop<const fun::string&>();
    }

protected:
    virtual bool exec_impl() noexcept = 0;

    virtual bool stop_impl() noexcept = 0;
};

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_TASK_H_
