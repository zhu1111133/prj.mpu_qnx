//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "ara/phm/SupervisedEntityImplWrapper.h"

#include "ara/phm/phmlib/SupervisedEntityImpl.h"
#include "ara/phm/supervised_entity.h"

namespace ara
{
namespace phm
{

SupervisedEntityImplWrapper::SupervisedEntityImplWrapper(
    const ara::core::InstanceSpecifier& f_instanceSpecifier_r) noexcept(false) :
    // coverity[autosar_cpp14_a15_5_2_violation] This warning comes from pipc-sa(external library)
    supervisedEntityImplPtr(std::make_unique<SupervisedEntityImpl>(f_instanceSpecifier_r))
{
}

SupervisedEntityImplWrapper::~SupervisedEntityImplWrapper() noexcept(true)
{
    supervisedEntityImplPtr.reset();
}

void SupervisedEntityImplWrapper::ReportCheckpoint(ara::phm::Checkpoint f_checkpointId) const noexcept(true)
{
    if (supervisedEntityImplPtr.get() != nullptr)
    {
        supervisedEntityImplPtr->ReportCheckpoint(f_checkpointId);
    }
}

}  // namespace phm
}  // namespace ara
