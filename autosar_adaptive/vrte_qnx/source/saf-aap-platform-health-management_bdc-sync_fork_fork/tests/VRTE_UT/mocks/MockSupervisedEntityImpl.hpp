//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
/// \copyright (c) 2020-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef MOCKSUPERVISEDENTITYIMPL_HPP_INCLUDED
#define MOCKSUPERVISEDENTITYIMPL_HPP_INCLUDED

#include "ara/phm/phmlib/SupervisedEntityImpl.h"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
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

    static bool throwExceptionDuringConstruction;
};
bool MockSupervisedEntityImpl::throwExceptionDuringConstruction = false;

MockSupervisedEntityImpl::MockSupervisedEntityImpl(ara::core::InstanceSpecifier const& instance) :
    SupervisedEntityImpl(instance)
{
}

ara::core::StringView instanceSpecifierPath("Process/RootSwComponent/Prototype");
ara::core::InstanceSpecifier instanceSpecifierObj{ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value()};

MockSupervisedEntityImpl* s_mockSupervisedEntityImpl_p = new MockSupervisedEntityImpl(instanceSpecifierObj);

SupervisedEntityImpl::SupervisedEntityImpl(ara::core::InstanceSpecifier const& instance,
                                           std::unique_ptr<CheckpointIpcClient> f_ipcClient) noexcept(false) :
    logger_r(
        bosch::vrte::saf::logging::PhmLogger::getLogger(bosch::vrte::saf::logging::PhmLogger::EContext::supervision))

{
    (void)instance;
    (void)f_ipcClient;

    if (MockSupervisedEntityImpl::throwExceptionDuringConstruction)
    {
        throw std::runtime_error("Exception during construction");
    }
}

void SupervisedEntityImpl::ReportCheckpoint(Checkpoint checkpointId) const noexcept(true)
{
    s_mockSupervisedEntityImpl_p->ReportCheckpoint(checkpointId);
}

}  // namespace phm
}  // namespace ara

#endif
