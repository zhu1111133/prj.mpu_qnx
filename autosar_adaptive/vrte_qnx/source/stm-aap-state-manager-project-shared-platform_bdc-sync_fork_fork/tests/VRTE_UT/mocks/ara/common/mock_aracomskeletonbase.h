//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/common/mock_aracomskeletonbase.h
/// @brief     Mock implementation of base skeleton class for the offer service methods.
/// @copyright DENSO Corporation 2018-2023
/// @author    PiNTeam
//
//=============================================================================
#ifndef MOCK_ARACOMSKELETONBASE_H_INCLUDED
#define MOCK_ARACOMSKELETONBASE_H_INCLUDED

#include "ara/core/result.h"
#include <gmock/gmock.h>

namespace ara
{

namespace common
{
class MockAraComSkeletonBase
{
public:
    /// @brief : Mocked implementation of OfferService Method. Expectations are set on this
    ///          mock method to verify the behaviour of OfferService method.
    MOCK_METHOD0(MockOfferService, ara::core::Result<void>());
    /// @brief : Mocked implementation of StopOfferService Method. Expectations are set on this mock method to verify
    ///          the behaviour of StopOfferService method.
    MOCK_METHOD0(MockStopOfferService, void());
};
}  // namespace common

}  // namespace ara

#endif  // MOCK_ARACOMSKELETONBASE_H_INCLUDED
