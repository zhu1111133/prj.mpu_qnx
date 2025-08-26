//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKSUPERVISEDENTITYIMPL_HPP_INCLUDED
#define MOCKSUPERVISEDENTITYIMPL_HPP_INCLUDED

#include "ara/phm/phmlib/SupervisedEntityImpl.h"
#include "gmock/gmock.h"

namespace ara
{
namespace phm
{

class MockSupervisedEntityImpl : public SupervisedEntityImpl
{
public:
    MockSupervisedEntityImpl(ara::core::InstanceSpecifier const& instance);

    virtual ~MockSupervisedEntityImpl() = default;

    MOCK_METHOD1(ReportCheckpoint, void(Checkpoint checkpointId));
};

MockSupervisedEntityImpl::MockSupervisedEntityImpl(ara::core::InstanceSpecifier const& instance) :
    SupervisedEntityImpl(instance)
{
}

ara::core::StringView instanceSpecifierPath("Process/RootSwComponent/Prototype");
ara::core::InstanceSpecifier instanceSpecifierObj{ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value()};

MockSupervisedEntityImpl* s_mockSupervisedEntityImpl_p = new MockSupervisedEntityImpl(instanceSpecifierObj);

SupervisedEntityImpl::SupervisedEntityImpl(ara::core::InstanceSpecifier const& instance) noexcept(false)
{
    (void)instance;
}

SupervisedEntityImpl::~SupervisedEntityImpl() noexcept(true)
{
}

void SupervisedEntityImpl::ReportCheckpoint(Checkpoint checkpointId) const noexcept(true)
{
    s_mockSupervisedEntityImpl_p->ReportCheckpoint(checkpointId);
}

}  // namespace phm
}  // namespace ara

#endif
