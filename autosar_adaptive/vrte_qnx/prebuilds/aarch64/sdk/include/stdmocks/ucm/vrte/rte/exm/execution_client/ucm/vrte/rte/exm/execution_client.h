//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/vrte/rte/exm/execution_client/ucm/vrte/rte/exm/execution_client.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_exm

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_EXM__EXECUTION_CLIENT_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_EXM__EXECUTION_CLIENT_H_

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace exm {

class ExecutionClient final : protected bosch::vrte::ucm::mock::Sequence
{
public:
    enum class State : unsigned
    {
        kUndef,
        kStarting,
        kRunning,
        kStopping
    };

    explicit ExecutionClient() = default;

    // copy semantics
    ExecutionClient(const ExecutionClient&)            = delete;
    ExecutionClient& operator=(const ExecutionClient&) = delete;

    // move semantic
    ExecutionClient(ExecutionClient&&)            = delete;
    ExecutionClient& operator=(ExecutionClient&&) = delete;

    ~ExecutionClient() = default;

    bool exm_state(State) noexcept { return pop<bool>(); }
};

}  // namespace exm
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_EXM__EXECUTION_CLIENT_H_
