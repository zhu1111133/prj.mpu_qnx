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
//=============================================================================

#ifndef MOCK_CPHMRECOVERYACTION_H_INCLUDED
#define MOCK_CPHMRECOVERYACTION_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "mock_base.h"

#include "extras/plugins/phm/phmrecoveryaction/phmrecoveryaction.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class MockCPhmRecoveryAction
{
public:
    MOCK_METHOD2(RecoveryHandler, void(const ara::exec::ExecutionErrorEvent&, ara::phm::TypeOfSupervision));
    MOCK_METHOD2(acceptEventFromEh, void(const uint64_t, const std::string&));
};

MockCPhmRecoveryAction* mockCPhmRecoveryActionPtr = nullptr;

void CPhmRecoveryAction::RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                                         ara::phm::TypeOfSupervision           supervision)
{
    mockCPhmRecoveryActionPtr->RecoveryHandler(executionError, supervision);
}

void CPhmRecoveryAction::acceptEventFromEh(const uint64_t f_event, const std::string& f_data)
{
    mockCPhmRecoveryActionPtr->acceptEventFromEh(f_event, f_data);
}

CREATE_MOCK_INSTANCE(MockCPhmRecoveryAction, mockCPhmRecoveryActionPtr);

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_PHMRECOVERYACTION
