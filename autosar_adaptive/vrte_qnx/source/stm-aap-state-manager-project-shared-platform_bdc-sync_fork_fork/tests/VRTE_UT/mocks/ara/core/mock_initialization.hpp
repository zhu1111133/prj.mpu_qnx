//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/core/initialization.hpp
/// @brief     Mock implementation of ara::core::initialization
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef ARA_CORE_INITIALIZATION__INCLUDED_H
#define ARA_CORE_INITIALIZATION__INCLUDED_H

#include <ara/core/result.h>

#include "bosch/vrte/stm/mock_base.hpp"

#include <memory>
// We need a mock class so that gmock can add state
class AraCoreInitializationMock
{
public:
    MOCK_METHOD0(Initialize, ara::core::Result<void>());
    MOCK_METHOD0(Deinitialize, ara::core::Result<void>());
};

AraCoreInitializationMock* g_araCoreInitializationMockPtr = nullptr;

namespace ara
{
namespace core
{

/// @uptrace{SWS_CORE_10001}
Result<void> Initialize() noexcept
{
    return g_araCoreInitializationMockPtr->Initialize();
}

/// @uptrace{SWS_CORE_10002}
Result<void> Deinitialize() noexcept
{
    return g_araCoreInitializationMockPtr->Deinitialize();
}

CREATE_MOCK_INSTANCE(AraCoreInitializationMock, g_araCoreInitializationMockPtr);

}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INITIALIZATION__INCLUDED_H
