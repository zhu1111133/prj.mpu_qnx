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
/// @file      tests/VRTE_UT/mocks/ara/diag/mock_ecureset.cpp
/// @brief     Mock implementation for ara::diag::EcuResetRequestImpl class
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================
#include "mock_ecureset.h"

namespace ara
{
namespace diag
{

EcuResetRequest::~EcuResetRequest() = default;

EcuResetRequest::EcuResetRequest(const ara::core::InstanceSpecifier& /*f_portName*/) {}

ara::core::Result<void> EcuResetRequest::Offer() const
{
    ara::diag::MockCAraDiagEcuReset::GetDelegatee().Offer();
    return ara::core::Result<void>();
}

void EcuResetRequest::StopOffer() const
{
    ara::diag::MockCAraDiagEcuReset::GetDelegatee().StopOffer();
}

}  // namespace diag
}  // namespace ara
