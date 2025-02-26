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

// Mock for ara/core/initialization.h
#include <gmock/gmock.h>
#include <memory>
// We need a mock class so that gmock can add state
class AraCoreInitializationMock
{
public:
    MOCK_METHOD0(Initialize, ara::core::Result<void>());
    MOCK_METHOD0(Deinitialize, ara::core::Result<void>());
};

extern AraCoreInitializationMock* araCoreInitializationMockPtr;

namespace ara
{
namespace core
{

/// @uptrace{SWS_CORE_10001}
static inline Result<void> Initialize()
{
    if (araCoreInitializationMockPtr)
    {
        return araCoreInitializationMockPtr->Initialize();
    }

    return ara::core::Result<void>::FromValue();
}

/// @uptrace{SWS_CORE_10002}
static inline Result<void> Deinitialize()
{
    if (araCoreInitializationMockPtr)
    {
        return araCoreInitializationMockPtr->Deinitialize();
    }

    return ara::core::Result<void>::FromValue();
}

}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INITIALIZATION__INCLUDED_H
