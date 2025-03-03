/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef ARA_COM_TESTING_MOCK_SERVICE_VERIFICATIONSTATUSCONFIGURATIONBYDATAID_SKELETON_H_INCLUDED
#define ARA_COM_TESTING_MOCK_SERVICE_VERIFICATIONSTATUSCONFIGURATIONBYDATAID_SKELETON_H_INCLUDED

#include "Mock_impl_type_overridestatus.h"

#include "gmock/gmock.h"

namespace ara
{
namespace com
{
namespace testing
{
class Mock_VerificationStatusConfigurationByDataIdSkeleton
{
public:
    Mock_VerificationStatusConfigurationByDataIdSkeleton()
    {
    }

    Mock_VerificationStatusConfigurationByDataIdSkeleton(const ara::com::InstanceIdentifier&)
    {
    }

    virtual void VerifyStatusOverride(const uint16_t, const Mock_OverrideStatus, const uint8_t) = 0;

    MOCK_METHOD0(OfferService, void());
};

} // namespace testing
} // namespace com
} // namespace ara

#endif
