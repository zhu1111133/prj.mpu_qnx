//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/app/rte/sys/thread_factory/ucm/app/rte/sys/thread_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_app_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_APP_RTE_SYS__THREAD_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_APP_RTE_SYS__THREAD_FACTORY_H_

#include "ucm/mock/sequence.h"
#include "ucm/app/rte/sys/thread_pool.h"
#include "ucm/lib/rte/sys/thread_factory.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace sys {

class ThreadFactory final : public ucm::lib::rte::sys::ThreadFactory,
                            virtual protected ucm::mock::Sequence
{
public:
    using Config = ucm::lib::rte::sys::ThreadPool::Config;

    explicit ThreadFactory()       = default;

    ThreadFactory(ThreadFactory&&) = default;
    ThreadFactory(const ThreadFactory&)            = default;

    ThreadFactory& operator=(ThreadFactory&&)      = default;
    ThreadFactory& operator=(const ThreadFactory&) = default;

    ~ThreadFactory()                               = default;

    std::unique_ptr<ucm::lib::rte::sys::ThreadPool> create_pool(
        const Config&) noexcept override
    {
        return pop<std::unique_ptr<ucm::app::rte::sys::ThreadPool>>();
    }
};

}  // namespace sys
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_SYS__THREAD_FACTORY_H_
