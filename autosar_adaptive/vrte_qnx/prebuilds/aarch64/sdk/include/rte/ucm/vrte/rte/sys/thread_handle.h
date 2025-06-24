//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/vrte/rte/sys/thread_handle.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_vrte_rte_sys

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_HANDLE_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_HANDLE_H_

#include <thread>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sys/thread_handle.h"
#include "ucm/vrte/rte/sys/exm_include.h"
#include "ucm/vrte/rte/sys/thread_attr.h"

/// @addtogroup bosch_vrte_ucm_vrte_rte_sys
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace sys {

/// @class ThreadHandle thread_handle.h ucm/vrte/rte/sys/thread_handle.h
/// @ingroup bosch_vrte_ucm_vrte_rte_sys
/// @brief VRTE based implementation for @ref ucm::lib::rte::sys::ThreadHandle
///
class ThreadHandle final : public ucm::lib::rte::sys::ThreadHandle
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_rte_sys__ThreadHandle, CTor);
#endif

    using Base = ucm::lib::rte::sys::ThreadHandle;

public:
    explicit ThreadHandle(std::size_t qsize, ThreadAttr&& attribs);

    ThreadHandle(ThreadHandle&&)                 = delete;
    ThreadHandle(const ThreadHandle&)            = delete;

    ThreadHandle& operator=(ThreadHandle&&)      = delete;
    ThreadHandle& operator=(const ThreadHandle&) = delete;

    ~ThreadHandle()                              = default;

protected:
    bool exec_impl() noexcept override;
    bool join_impl() noexcept override;
    bool init_impl() noexcept override;

    const ucm::lib::rte::sys::ThreadAttr& attribs() noexcept override;

private:
    ThreadAttr attribs_;
    std::unique_ptr<bosch::vrte::exm::Thread> thread_{};
};

}  // namespace sys
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_HANDLE_H_
