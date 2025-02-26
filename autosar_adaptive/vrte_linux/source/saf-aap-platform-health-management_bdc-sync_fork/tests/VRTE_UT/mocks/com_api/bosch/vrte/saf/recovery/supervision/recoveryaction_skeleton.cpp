//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#include "bosch/vrte/saf/recovery/supervision/recoveryaction_skeleton.h"

namespace bosch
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

MockRecoveryActionSkeleton::MockRecoveryActionSkeleton(const ara::com::InstanceIdentifier& f_instance,
                                                       ara::com::MethodCallProcessingMode mode) :
    RecoveryActionSkeleton(f_instance, mode)
{
}

MockRecoveryActionSkeleton::MockRecoveryActionSkeleton(const ara::core::InstanceSpecifier& instanceSpec,
                                                       ara::com::MethodCallProcessingMode mode) :
    RecoveryActionSkeleton(instanceSpec, mode)
{
}

ara::core::String s_mockServiceInstancePath{
    "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
    "StmAdaptiveApp/PPortActionRedAlert"};
ara::com::InstanceIdentifier s_mockServiceInstanceIdentifier(s_mockServiceInstancePath);
ara::core::InstanceSpecifier s_mockServiceInstanceSpecifier(s_mockServiceInstancePath);

ara::core::String s_mockServiceInstanceIdentifierResult;
ara::core::String s_mockServiceInstanceSpecifierResult;

MockRecoveryActionSkeleton* s_mockRecoveryActionSkeleton_p{
    new MockRecoveryActionSkeleton(s_mockServiceInstanceIdentifier)};

ara::core::Result<void> RecoveryActionSkeleton::OfferService(void)
{
    return s_mockRecoveryActionSkeleton_p->OfferService();
}

void RecoveryActionSkeleton::StopOfferService(void)
{
    s_mockRecoveryActionSkeleton_p->StopOfferService();
}

void checkConstructorCall(ara::core::StringView f_instance_value)
{
    s_mockServiceInstanceIdentifierResult = f_instance_value;
}

void checkConstructorCall(const ara::core::InstanceSpecifier& instanceSpec)
{
    s_mockServiceInstanceSpecifierResult = instanceSpec.ToString();
}

RecoveryActionSkeleton::RecoveryActionSkeleton(const ara::com::InstanceIdentifier& f_instance,
                                               ara::com::MethodCallProcessingMode mode)
{

    checkConstructorCall(f_instance.ToString());
    (void)f_instance;
    (void)mode;
}

RecoveryActionSkeleton::RecoveryActionSkeleton(const ara::core::InstanceSpecifier& instanceSpec,
                                               ara::com::MethodCallProcessingMode mode)
{
    checkConstructorCall(instanceSpec);
    (void)instanceSpec;
    (void)mode;
}

}  // namespace skeleton
}  // namespace supervision
}  // namespace recovery
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
