//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// © 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

// Unit(s) under Test
#include "Definitions.hpp"
#include "iam/IamImpl.hpp"

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace testing
{
namespace ct
{
namespace iam_integration
{
#define APP_NAME "/app1"

using namespace ::testing;

/// @brief IAM Integration Component Test
///
/// @page CT_IAM_Integration
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: IAM_Integration_CT
///     :id: TS_CT_IAM_Integration
///     :status: accepted
///     :tests: SC_COM_IAM
///     :tags: test_interface
///
///     **Test Scope**
///         This component test verifies the integration of the IAM library
///
///     **Test Design**
///
///         The configuration contains two different processes with different
///         UIDs, two instances of the same service, one process is granted to
///         offer both, one only has a grant for one instance.
///
///         Create an instance of IAM Impl and call the public API and verify
///         the result against the configuration.
///
///     .. doxygenpage:: IamIntegrationTestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

/// @page IamIntegrationTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IAM Interface**
///
/// **Test Steps**
///     1. Call isOfferGranted for App1, Service-Instance 1 for Service A.
///     2. Call isOfferGranted for App1, Service-Instance 2 for Service A.
///     3. Call isOfferGranted for App2, Service-Instance 1 for Service A.
///     4. Call isOfferGranted for App2, Service-Instance 2 for Service A.
///
/// **Expected Result**
///     1. Expect offer service to be granted.
///     2. Expect offer service to be granted.
///     3. Expect offer service to be granted.
///     4. Expect offer service not to be granted.
///
/// @endverbatim
/// @}
TEST(IamIntegration_CT, TestIAMInterface)
{
    iam::IamImpl iamImpl;
    EXPECT_TRUE(
        iamImpl.isOfferGranted({APP1_UID, SERVICE_A_INSTANCE_ID_1, SERVICE_A_INTERFACE_ID, NetworkBindingEnum::IPC}));
    EXPECT_TRUE(
        iamImpl.isOfferGranted({APP1_UID, SERVICE_A_INSTANCE_ID_2, SERVICE_A_INTERFACE_ID, NetworkBindingEnum::IPC}));
    EXPECT_TRUE(
        iamImpl.isOfferGranted({APP2_UID, SERVICE_A_INSTANCE_ID_1, SERVICE_A_INTERFACE_ID, NetworkBindingEnum::IPC}));
    EXPECT_FALSE(
        iamImpl.isOfferGranted({APP2_UID, SERVICE_A_INSTANCE_ID_2, SERVICE_A_INTERFACE_ID, NetworkBindingEnum::IPC}));
}

} // namespace iam_integration
} // namespace ct
} // namespace testing
} // namespace com
