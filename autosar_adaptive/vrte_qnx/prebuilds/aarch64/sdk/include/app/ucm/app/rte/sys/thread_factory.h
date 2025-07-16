//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/app/rte/sys/thread_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_app_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_APP_RTE_SYS__THREAD_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_APP_RTE_SYS__THREAD_FACTORY_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sys/thread_factory.h"

/// @addtogroup bosch_vrte_ucm_app_rte_sys
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace sys {

/// @class ThreadFactory thread_factory.h ucm/app/rte/sys/thread_factory.h
/// @ingroup bosch_vrte_ucm_app_rte_sys
/// @brief Default implementation of bosch::vrte::ucm::lib::rte::sys::ThreadFacotry.
///
class ThreadFactory final : public ucm::lib::rte::sys::ThreadFactory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_rte_sys__ThreadFactory, Simple);
#endif

public:
    using Config = ucm::lib::rte::sys::ThreadPool::Config;

    explicit ThreadFactory() = default;

    ThreadFactory(ThreadFactory&&)      = default;
    ThreadFactory(const ThreadFactory&) = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - operator= is used without hiding the base-class one", false);
    ThreadFactory& operator=(ThreadFactory&&)      = default;
    ThreadFactory& operator=(const ThreadFactory&) = default;

    ~ThreadFactory() = default;

    std::unique_ptr<ucm::lib::rte::sys::ThreadPool>
    create_pool(const Config& config) noexcept override;
};

}  // namespace sys
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_SYS__THREAD_FACTORY_H_
