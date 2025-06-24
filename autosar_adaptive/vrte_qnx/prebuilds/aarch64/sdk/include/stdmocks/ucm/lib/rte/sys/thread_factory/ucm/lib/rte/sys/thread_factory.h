//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/rte/sys/thread_factory/ucm/lib/rte/sys/thread_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_FACTORY_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/rte/sys/thread_pool.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

class ThreadFactory : virtual protected ucm::mock::Sequence
{
protected:
    explicit ThreadFactory() = default;

public:
    ThreadFactory(ThreadFactory&&)                 = default;
    ThreadFactory(const ThreadFactory&)            = default;

    ThreadFactory& operator=(ThreadFactory&&)      = default;
    ThreadFactory& operator=(const ThreadFactory&) = default;

    virtual ~ThreadFactory()                       = default;

    virtual std::unique_ptr<ThreadPool> create_pool(
        const ThreadPool::Config&) noexcept = 0;
};

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_FACTORY_H_
