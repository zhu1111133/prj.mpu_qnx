//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/vrte/rte/sys/thread_handle/ucm/vrte/rte/sys/thread_handle.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_app_rte_sys

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_HANDLE_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_HANDLE_H_

#include <thread>

#include "ucm/lib/rte/sys/thread_handle.h"
#include "ucm/mock/sequence.h"
#include "ucm/vrte/rte/sys/exm_include.h"
#include "ucm/vrte/rte/sys/thread_attr.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace sys {

class ThreadHandle final : public ucm::lib::rte::sys::ThreadHandle,
                           virtual protected ucm::mock::Sequence
{
    using Base = ucm::lib::rte::sys::ThreadHandle;

public:
    explicit ThreadHandle(std::size_t qsize, ThreadAttr&&) : Base(qsize) {}

    ThreadHandle(ThreadHandle&&)                 = delete;
    ThreadHandle(const ThreadHandle&)            = delete;

    ThreadHandle& operator=(ThreadHandle&&)      = delete;
    ThreadHandle& operator=(const ThreadHandle&) = delete;

    ~ThreadHandle()                              = default;

protected:
    bool exec_impl() noexcept override { return pop<bool>(); }

    bool join_impl() noexcept override { return pop<bool>(); }

    bool init_impl() noexcept override { return pop<bool>(); }

    const ucm::lib::rte::sys::ThreadAttr& attribs() noexcept override
    {
        return pop<const ucm::lib::rte::sys::ThreadAttr&>();
    }
};

}  // namespace sys
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_HANDLE_H_
