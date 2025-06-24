//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/vrte/rte/sys/thread_pool/ucm/vrte/rte/sys/thread_pool.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_vrte_rte_sys

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_POOL_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_POOL_H_

#include "ucm/lib/fun/vector.h"

#include "ucm/lib/rte/sys/thread_pool.h"
#include "ucm/mock/sequence.h"
#include "ucm/vrte/rte/sys/thread_attr.h"
#include "ucm/vrte/rte/sys/thread_handle.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace sys {

class ThreadPool : public ucm::lib::rte::sys::ThreadPool,
                   virtual protected ucm::mock::Sequence
{
    using Base = ucm::lib::rte::sys::ThreadPool;

public:
    explicit ThreadPool(std::size_t psize, std::size_t qsize,
                        ucm::lib::fun::string&& name)
        : Base(psize, qsize, std::move(name))
    {}

    ThreadPool(ThreadPool&&)      = delete;
    ThreadPool(const ThreadPool&) = delete;

    ThreadPool& operator=(ThreadPool&&)      = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

    ~ThreadPool() = default;
};

}  // namespace sys
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_POOL_H_
