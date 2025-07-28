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

/// @file         ucm/lib/rte/sys/thread_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_FACTORY_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sys/thread_pool.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_sys
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

/// @class ThreadFactory thread_factory.h ucm/lib/rte/sys/thread_factory.h
/// @ingroup bosch_vrte_ucm_lib_rte_sys
/// @brief Thread factory API class.
///
/// The ThreadFactory class defines an API for creating @ref ThreadPool objects
/// of the given scheduling class as defined by @ref ThreadFactory::Type.
///
class ThreadFactory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadFactory, CTor);
#endif

protected:
    explicit ThreadFactory() = default;

public:
    ThreadFactory(ThreadFactory&&)                 = default;
    ThreadFactory(const ThreadFactory&)            = default;

    ThreadFactory& operator=(ThreadFactory&&)      = default;
    ThreadFactory& operator=(const ThreadFactory&) = default;

    virtual ~ThreadFactory()                       = default;

    virtual std::unique_ptr<ThreadPool> create_pool(const ThreadPool::Config& config) noexcept = 0;
};

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_FACTORY_H_
