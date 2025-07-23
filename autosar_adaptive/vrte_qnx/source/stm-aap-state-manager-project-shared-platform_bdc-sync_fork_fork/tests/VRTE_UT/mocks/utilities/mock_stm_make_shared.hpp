//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/utilities/mock_stm_make_shared.hpp
/// @brief     Mock memory alocatin
/// @copyright Robert Bosch GmbH 2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_STM_MAKE_SHARED_HPP_INCLUDED
#define MOCK_STM_MAKE_SHARED_HPP_INCLUDED

#include "ara/core/promise.h"
#include "ara/sm/statemachineservice_types.h"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/types.hpp"
#include <memory>

class MockStmMakeShared
{
public:
    MOCK_METHOD0(stm_make_shared, std::shared_ptr<ara::core::Promise<ara::sm::OutputRequestState>>());
    MOCK_METHOD1(stm_make_shared, std::shared_ptr<ara::core::Promise<ara::sm::OutputRequestState>>(ara::core::pmr::polymorphic_allocator<ara::core::Promise<ara::sm::OutputRequestState> >&));
    
};

MockStmMakeShared* g_MockStmMakeSharedPtr = nullptr;

CREATE_MOCK_INSTANCE(MockStmMakeShared, g_MockStmMakeSharedPtr);

template <typename T, typename... Args> std::shared_ptr<T> stmMakeSharedMock(Args&&... args)
{
    return g_MockStmMakeSharedPtr->stm_make_shared(std::forward<Args>(args)...);
}

#endif  // MOCK_STM_MAKE_SHARED_HPP_INCLUDED
