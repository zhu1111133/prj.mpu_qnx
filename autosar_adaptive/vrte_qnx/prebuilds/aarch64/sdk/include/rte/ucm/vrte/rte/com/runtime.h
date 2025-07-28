//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/vrte/rte/com/runtime.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_rte_com

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_COM__RUNTIME_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_COM__RUNTIME_H_

#include <chrono>
#include <memory>
#include <mutex>

#if defined(UCMS_GTEST_SOURCES)
#include <gtest/gtest_prod.h>
#endif

#include "ucm/vrte/rte/com/aracom_includes.h"

/// @addtogroup bosch_vrte_ucm_vrte_com
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace com {

/// @brief COM runtime handling implementation.
///

class Runtime final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_vrte_com_runtime, Ctor);
#endif
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* ara_mq_app_name{
        "/UpdateConfigurationManagement"};

    using runtime_type = ::ara::Runtime;

public:
    explicit Runtime();

    Runtime(Runtime&&)                 = delete;
    Runtime(Runtime const&)            = delete;

    Runtime& operator=(Runtime&&)      = delete;
    Runtime& operator=(Runtime const&) = delete;

    ~Runtime()                         = default;

private:
    runtime_type& ara_runtime_;
};

}  // namespace com
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_COM__RUNTIME_H_
