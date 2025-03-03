//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/extras/plugins/phm/phmrecoveryaction/mock_phmrecoveryaction.hpp
/// @brief     Mock get/set environment variable
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_PHMRECOVERYACTION_HPP_INCLUDED
#define MOCK_PHMRECOVERYACTION_HPP_INCLUDED

#define private public
#define protected public
#include "extras/plugins/phm/phmrecoveryaction/phmrecoveryaction.hpp"
#undef private
#undef protected
#include "bosch/vrte/stm/mock_base.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class MockPhmRecoveryAction
{
public:
    MOCK_METHOD0(ConstructorCalled, void());
    MOCK_METHOD2(RecoveryHandler, void(const ara::exec::ExecutionErrorEvent&, ara::phm::TypeOfSupervision));
    MOCK_METHOD2(RecoveryHandlerAsync,
                 ara::phm::PmrFuture<bool>(const ara::exec::ExecutionErrorEvent&, ara::phm::TypeOfSupervision));
    MOCK_METHOD2(acceptEventFromEh, void(const uint64_t, const bosch::vrte::stm::String));
    MOCK_METHOD2(handleEvent, void(const uint64_t, const bosch::vrte::stm::String));
    MOCK_METHOD1(addToWaitList, std::shared_ptr<CPhmRecoveryAction::WaitElement>(const bosch::vrte::stm::String&));
    MOCK_METHOD1(findInWaitList, std::shared_ptr<CPhmRecoveryAction::WaitElement>(const bosch::vrte::stm::String&));
    MOCK_METHOD1(removeFromWaitList, void(const bosch::vrte::stm::String&));
};

MockPhmRecoveryAction* mockPhmRecoveryActionPtr = nullptr;

CPhmRecoveryAction::CPhmRecoveryAction(const ara::core::InstanceSpecifier& instance,
                                       CIEventHandler&                     f_eh,
                                       ecucfg::CIConfigManager&            f_ecucfg)
    : ara::phm::RecoveryAction(instance)
    , m_eh(f_eh)
    , m_events(std::bind(&CPhmRecoveryAction::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::EH,
               "IF_PhmRecoveryAction")
    , m_ecucfg(f_ecucfg)
{
    static_cast<void>(instance);
    static_cast<void>(instance);
    static_cast<void>(f_ecucfg);
    mockPhmRecoveryActionPtr->ConstructorCalled();
}

CPhmRecoveryAction::~CPhmRecoveryAction() {}

void CPhmRecoveryAction::RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                                         ara::phm::TypeOfSupervision           supervision)
{
    return mockPhmRecoveryActionPtr->RecoveryHandler(executionError, supervision);
}

ara::phm::PmrFuture<bool> CPhmRecoveryAction::RecoveryHandlerAsync(const ara::exec::ExecutionErrorEvent& executionError,
                                                                   ara::phm::TypeOfSupervision           supervision)
{
    return mockPhmRecoveryActionPtr->RecoveryHandlerAsync(executionError, supervision);
}

void CPhmRecoveryAction::acceptEventFromEh(const uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    return mockPhmRecoveryActionPtr->acceptEventFromEh(f_event, f_data);
}

void CPhmRecoveryAction::handleEvent(const uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    return mockPhmRecoveryActionPtr->handleEvent(f_event, f_data);
}

std::shared_ptr<CPhmRecoveryAction::WaitElement>
CPhmRecoveryAction::addToWaitList(const bosch::vrte::stm::String& f_fgName)
{
    return mockPhmRecoveryActionPtr->addToWaitList(f_fgName);
}

std::shared_ptr<CPhmRecoveryAction::WaitElement>
CPhmRecoveryAction::findInWaitList(const bosch::vrte::stm::String& f_fgName)
{
    return mockPhmRecoveryActionPtr->findInWaitList(f_fgName);
}

void CPhmRecoveryAction::removeFromWaitList(const bosch::vrte::stm::String& f_fgName)
{
    return mockPhmRecoveryActionPtr->removeFromWaitList(f_fgName);
}

CREATE_MOCK_INSTANCE(MockPhmRecoveryAction, mockPhmRecoveryActionPtr);

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_PHMRECOVERYACTION_HPP_INCLUDED
