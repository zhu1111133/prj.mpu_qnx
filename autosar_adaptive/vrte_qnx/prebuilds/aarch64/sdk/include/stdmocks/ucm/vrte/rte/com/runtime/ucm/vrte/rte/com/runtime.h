//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/vrte/rte/com/ara_proxy.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_com

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_COM__RUNTIME_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_COM__RUNTIME_H_

#include <chrono>
#include <memory>
#include <mutex>

#include "ucm/vrte/rte/com/aracom_includes.h"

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

public:
    explicit Runtime()                 = default;

    Runtime(Runtime&&)                 = delete;
    Runtime(Runtime const&)            = delete;

    Runtime& operator=(Runtime&&)      = delete;
    Runtime& operator=(Runtime const&) = delete;

    ~Runtime()                         = default;
};

}  // namespace com
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_COM__RUNTIME_H_
