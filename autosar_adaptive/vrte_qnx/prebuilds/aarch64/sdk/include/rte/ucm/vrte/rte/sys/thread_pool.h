//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/vrte/rte/sys/thread_pool.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_vrte_rte_sys

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_POOL_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_POOL_H_

#include "ucm/lib/fun/vector.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sys/thread_pool.h"
#include "ucm/vrte/rte/sys/thread_attr.h"
#include "ucm/vrte/rte/sys/thread_handle.h"

/// @addtogroup bosch_vrte_ucm_vrte_rte_sys
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace sys {

/// @class ThreadPool thread_pool.h ucm/vrte/rte/sys/thread_pool.h
/// @ingroup bosch_vrte_ucm_app_rte_sys
/// @brief Thread pool implementation.
///
/// The ThreadPool provides functionality for managing group of threads
/// with similar characteristics.
///
// coverity[autosar_cpp14_a12_1_6_violation:FALSE] #68777 - The constructor adds new initializations with respect the base class one
class ThreadPool : public ucm::lib::rte::sys::ThreadPool
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_rte_sys__ThreadPool, CTor);
#endif

    using Base = ucm::lib::rte::sys::ThreadPool;

public:
    explicit ThreadPool(std::size_t psize, std::size_t qsize,
                        ucm::lib::fun::string&& name);
    ThreadPool(ThreadPool&&)      = delete;
    ThreadPool(const ThreadPool&) = delete;

    ThreadPool& operator=(ThreadPool&&)      = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

    ~ThreadPool() = default;

private:
    void create_handles() noexcept;
};

}  // namespace sys
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_POOL_H_
