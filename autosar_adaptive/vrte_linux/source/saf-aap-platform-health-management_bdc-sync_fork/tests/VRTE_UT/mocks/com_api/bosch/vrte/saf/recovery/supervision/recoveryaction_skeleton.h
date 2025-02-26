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

#ifndef RECOVERYACTION_SKELETON_H_INCLUDED
#define RECOVERYACTION_SKELETON_H_INCLUDED

#include <ara/core/future.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/string.h>

#include "bosch/vrte/saf/recovery/supervision/recoveryaction_common.h"
#include "gmock/gmock.h"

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

class RecoveryActionSkeleton
{
public:
    explicit RecoveryActionSkeleton(
        const ara::com::InstanceIdentifier& instanceSpec,
        ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    explicit RecoveryActionSkeleton(
        const ara::core::InstanceSpecifier& instanceSpec,
        ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    ~RecoveryActionSkeleton() = default;

    ara::core::Result<void> OfferService();

    void StopOfferService();

    virtual ara::core::Future<OutputRecoveryHandlerWrapper> RecoveryHandlerWrapper(
        const bosch::vrte::saf::recovery::supervision::SupervisionErrorInfo input0) = 0;
};

class MockRecoveryActionSkeleton : public RecoveryActionSkeleton
{
public:
    explicit MockRecoveryActionSkeleton(
        const ara::com::InstanceIdentifier& f_instance,
        ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    explicit MockRecoveryActionSkeleton(
        const ara::core::InstanceSpecifier& instanceSpec,
        ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    virtual ~MockRecoveryActionSkeleton() = default;

    MOCK_METHOD0(OfferService, ara::core::Result<void>(void));

    MOCK_METHOD0(StopOfferService, void(void));

    MOCK_METHOD1(RecoveryHandlerWrapper,
                 ara::core::Future<OutputRecoveryHandlerWrapper>(
                     const bosch::vrte::saf::recovery::supervision::SupervisionErrorInfo input0));
};

extern ara::core::String s_mockServiceInstancePath;
extern ara::com::InstanceIdentifier s_mockServiceInstanceIdentifier;
extern ara::core::InstanceSpecifier s_mockServiceInstanceSpecifier;
extern ara::core::String s_mockServiceInstanceIdentifierResult;
extern ara::core::String s_mockServiceInstanceSpecifierResult;
extern MockRecoveryActionSkeleton* s_mockRecoveryActionSkeleton_p;
void checkConstructorCall(ara::core::StringView);
void checkConstructorCall(const ara::core::InstanceSpecifier&);

}  // namespace skeleton
}  // namespace supervision
}  // namespace recovery
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
