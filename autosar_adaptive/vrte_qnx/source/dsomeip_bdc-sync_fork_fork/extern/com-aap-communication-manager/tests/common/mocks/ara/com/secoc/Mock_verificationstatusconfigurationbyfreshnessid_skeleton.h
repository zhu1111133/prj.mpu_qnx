/// @copyright : 2022 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#ifndef ARA_COM_TESTING_MOCK_SERVICE_VERIFICATIONSTATUSCONFIGURATIONBYFRESHNESSID_SKELETON_H_INCLUDED
#define ARA_COM_TESTING_MOCK_SERVICE_VERIFICATIONSTATUSCONFIGURATIONBYFRESHNESSID_SKELETON_H_INCLUDED

#include "Mock_impl_type_overridestatus.h"

#include "gmock/gmock.h"

namespace ara
{
namespace com
{
namespace secoc
{
namespace testing
{
class Mock_VerificationStatusConfigurationByFreshnessIdSkeleton
{
public:
    Mock_VerificationStatusConfigurationByFreshnessIdSkeleton()
    {
    }

    Mock_VerificationStatusConfigurationByFreshnessIdSkeleton(const ara::core::InstanceSpecifier&)
    {
    }

    virtual ara::core::Future<void> VerifyStatusOverride(const uint16_t, const Mock_OverrideStatus, const uint8_t) = 0;

    MOCK_METHOD0(OfferService, void());
};
} // namespace testing
} // namespace secoc
} // namespace com
} // namespace ara

#endif
