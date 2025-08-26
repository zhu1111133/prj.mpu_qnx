//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#include "xaap/vrte/saf/recovery/supervision/recoveryaction_skeleton.h"

namespace xaap
{
namespace vrte
{
namespace saf
{
namespace recovery
{
namespace supervision
{
namespace skeleton
{

MockRecoveryActionSkeleton::MockRecoveryActionSkeleton(const ara::core::InstanceSpecifier& instanceSpec,
                                                       ara::com::MethodCallProcessingMode mode) :
    RecoveryActionSkeleton(instanceSpec, mode)
{
}

ara::core::String s_mockServiceInstancePath{
    "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
    "StmAdaptiveApp/PPortActionRedAlert"};
ara::core::InstanceSpecifier s_mockServiceInstanceSpecifier(s_mockServiceInstancePath);

ara::core::String s_mockServiceInstanceSpecifierResult;
bool s_mockRecoveryActionSkeletonThrowException{false};

MockRecoveryActionSkeleton* s_mockRecoveryActionSkeleton_p{
    new MockRecoveryActionSkeleton(s_mockServiceInstanceSpecifier)};

ara::core::Result<void> RecoveryActionSkeleton::OfferService(void)
{
    return s_mockRecoveryActionSkeleton_p->OfferService();
}

void RecoveryActionSkeleton::StopOfferService(void)
{
    s_mockRecoveryActionSkeleton_p->StopOfferService();
}

void checkConstructorCall(const ara::core::InstanceSpecifier& instanceSpec)
{
    s_mockServiceInstanceSpecifierResult = instanceSpec.ToString();
}

RecoveryActionSkeleton::RecoveryActionSkeleton(const ara::core::InstanceSpecifier& instanceSpec,
                                               ara::com::MethodCallProcessingMode mode)
{
    checkConstructorCall(instanceSpec);
    (void)instanceSpec;
    (void)mode;

    if (s_mockRecoveryActionSkeletonThrowException)
    {
        throw std::runtime_error("");
    }
}

}  // namespace skeleton
}  // namespace supervision
}  // namespace recovery
}  // namespace saf
}  // namespace vrte
}  // namespace xaap
