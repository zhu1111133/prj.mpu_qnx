//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/phm/supervised_entityimpl.hpp
/// @brief     Mock for supervised entity implementation
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_SUPERVISED_ENTITY_IMPL_HPP_INCLUDED
#define MOCK_SUPERVISED_ENTITY_IMPL_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "ara/phm/SupervisedEntityImplWrapper.h"

class MockSupervisedEntityImplWrapper
{
public:
    MOCK_CONST_METHOD1(ReportCheckpoint, void(ara::phm::Checkpoint));
};

MockSupervisedEntityImplWrapper* g_MockSupervisedEntityImplWrapperPtr = nullptr;

CREATE_MOCK_INSTANCE(MockSupervisedEntityImplWrapper, g_MockSupervisedEntityImplWrapperPtr);

namespace ara
{
namespace phm
{

class SupervisedEntityImpl
{
};

SupervisedEntityImplWrapper::SupervisedEntityImplWrapper(ara::core::InstanceSpecifier const&) {}

void SupervisedEntityImplWrapper::ReportCheckpoint(ara::phm::Checkpoint f_checkpoint) const noexcept
{
    g_MockSupervisedEntityImplWrapperPtr->ReportCheckpoint(f_checkpoint);
}

SupervisedEntityImplWrapper::~SupervisedEntityImplWrapper() {}

}  // namespace phm
}  // namespace ara

#endif  // MOCK_SUPERVISED_ENTITY_IMPL_HPP_INCLUDED
