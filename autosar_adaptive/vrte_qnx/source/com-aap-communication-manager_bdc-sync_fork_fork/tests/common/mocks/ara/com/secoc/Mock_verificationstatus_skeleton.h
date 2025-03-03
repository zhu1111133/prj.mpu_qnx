/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef ARA_COM_TESTING_MOCK_SERVICE_VERIFICATIONSTATUS_SKELETON_H_INCLUDED
#define ARA_COM_TESTING_MOCK_SERVICE_VERIFICATIONSTATUS_SKELETON_H_INCLUDED

#include "Mock_impl_type_verificationstatuscontainer.h"
#include "ara/com/types.h"

#include "gmock/gmock.h"

namespace ara
{
namespace com
{
namespace secoc
{
namespace testing
{
class Mock_VerificationStatusEvent
{
public:
    MOCK_METHOD1(Send, void(const Mock_VerificationStatusContainer&));
};

class Mock_VerificationStatusSkeleton
{
public:
    Mock_VerificationStatusSkeleton()
    {
    }

    Mock_VerificationStatusSkeleton(const ara::core::InstanceSpecifier&)
    {
    }

    MOCK_METHOD0(OfferService, void());

    ::testing::NiceMock<Mock_VerificationStatusEvent> VerificationStatus;
};

} // namespace testing
} // namespace secoc
} // namespace com
} // namespace ara
#endif
