//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/diag/mock_ecureset.h
/// @brief     MockDelegatee for ara::diag::EcuResetRequestImpl class
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef MOCK_ECURESET_H_INCLUDED
#define MOCK_ECURESET_H_INCLUDED

#include "ara/core/promise.h"
#include "ara/core/result.h"
#include "ara/diag/ecu_reset_request.h"
#include "utilities/mock_delegatee.h"

namespace ara
{
namespace diag
{

/// @brief: MockDelegatee for ara::diag::EcuResetRequestImpl class. All the functions of
/// ara::diag::EcuResetRequestImpl class shall call these functions

class MockCAraDiagEcuReset : public MockDelegatee<MockCAraDiagEcuReset>
{
public:
    static inline const char* GetMockName()
    {
        return "MockCAraDiagEcuReset";
    }
    static MockCAraDiagEcuReset& GetDelegatee()
    {
        return MockDelegatee<MockCAraDiagEcuReset>::GetDelegatee();
    }

    MOCK_CONST_METHOD0(Offer, ara::core::Result<void>());
    MOCK_CONST_METHOD0(StopOffer, void());
};

}  // namespace diag
}  // namespace ara

#endif  // MOCK_ECURESET_H_INCLUDED
