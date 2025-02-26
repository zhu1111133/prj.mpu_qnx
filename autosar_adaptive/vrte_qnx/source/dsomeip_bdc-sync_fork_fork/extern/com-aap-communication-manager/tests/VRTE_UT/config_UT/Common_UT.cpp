//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// We need the protected constructor from InstanceIdentifier
#define protected public
#include "ara/com/types.h"
#undef protected

// Stubs
#include "stubs/COMClientFlatBuffer/comclient_flatcfg_generated.h"

//
#include "config/Service.hpp"
#include "config/someip/Service.hpp"

// Unit Under Test
#include "config/Common.hpp"

#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace ::testing;

namespace com
{
namespace testing
{
/// @defgroup Common_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Common_UT
///     :id: TS_CommonUT
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the comparison operators of the
///          VersionedServiceId, RequiredVersionedInstanceId classes.
///
///      **Test Design**
///
///          Construct various instances and compare them with each other.
///
///     .. doxygengroup:: Common_UT_Test_Cases
///         :project: VRTE
/// @endverbatim

using namespace config;

struct VersionedServiceId_Params
{
    VersionedServiceId id1;
    VersionedServiceId id2;
    bool expectedIsLessThan;
    bool expectedIsEqual;
};

class VersionedServiceId_UT : public TestWithParam<VersionedServiceId_Params>
{
};

INSTANTIATE_TEST_CASE_P(
    ComparisonOperators,
    VersionedServiceId_UT,
    ::testing::Values(
        VersionedServiceId_Params{{ServiceId{5}, MajorVersion{3}}, {ServiceId{5}, MajorVersion{4}}, true, false},
        VersionedServiceId_Params{{ServiceId{5}, MajorVersion{3}}, {ServiceId{5}, MajorVersion{3}}, false, true},
        VersionedServiceId_Params{{ServiceId{5}, MajorVersion{3}}, {ServiceId{5}, MajorVersion{2}}, false, false},
        VersionedServiceId_Params{{ServiceId{8}, MajorVersion{3}}, {ServiceId{7}, MajorVersion{9}}, false, false},
        VersionedServiceId_Params{{ServiceId{7}, MajorVersion{9}}, {ServiceId{8}, MajorVersion{3}}, true, false}));

/// @addtogroup Common_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check operator< and operator== for VersionedServiceId**
///
/// **Test Steps**
///
///  1. Call operator< on two VersionedServiceId.
///  2. Call operator== on two VersionedServiceId.
///
/// **Expected Result**
///
///  1. The return value of operator< is `true` if the VersionedServiceId are ordered, `false` otherwise.
///  2. The return value of operator== is `true` if the VersionedServiceId are equal, `false` otherwise.
///
/// @endverbatim
TEST_P(VersionedServiceId_UT, ComparisonOperators)
{
    const auto& testParams = GetParam();

    EXPECT_EQ((testParams.id1 < testParams.id2), testParams.expectedIsLessThan);
    const bool expectedIsGreaterThan = !testParams.expectedIsEqual && !testParams.expectedIsLessThan;
    EXPECT_EQ((testParams.id2 < testParams.id1), expectedIsGreaterThan);
    EXPECT_EQ((testParams.id1 == testParams.id2), testParams.expectedIsEqual);
    EXPECT_EQ((testParams.id2 == testParams.id1), testParams.expectedIsEqual);
}

struct RequiredVersionedInstanceId_1_Params
{
    RequiredVersionedInstanceId id1;
    RequiredVersionedInstanceId id2;
    bool expectedIsEqual;
};

class RequiredVersionedInstanceId_1_UT : public TestWithParam<RequiredVersionedInstanceId_1_Params>
{
};

INSTANTIATE_TEST_CASE_P(
    ComparisonOperators,
    RequiredVersionedInstanceId_1_UT,
    ::testing::Values(
        // construct with InstanceId
        RequiredVersionedInstanceId_1_Params{{1, MinorVersion{3}, true}, {1, MinorVersion{3}, true}, true},
        RequiredVersionedInstanceId_1_Params{{1, MinorVersion{3}, true}, {1, MinorVersion{3}, false}, false},
        RequiredVersionedInstanceId_1_Params{{1, MinorVersion{3}, true}, {1, MinorVersion{5}, true}, false},
        RequiredVersionedInstanceId_1_Params{{1, MinorVersion{3}, true}, {2, MinorVersion{3}, true}, false},
        // construct with InstanceIdentifier
        RequiredVersionedInstanceId_1_Params{
            {InstanceIdentifier{1, 1, ara::com::DeploymentType::IPC}, MinorVersion{3}, true},
            {InstanceIdentifier{1, 1, ara::com::DeploymentType::IPC}, MinorVersion{3}, true},
            true},
        RequiredVersionedInstanceId_1_Params{
            {InstanceIdentifier{1, 1, ara::com::DeploymentType::IPC}, MinorVersion{3}, true},
            {InstanceIdentifier{1, 1, ara::com::DeploymentType::IPC}, MinorVersion{4}, true},
            false},
        RequiredVersionedInstanceId_1_Params{
            {InstanceIdentifier{1, 1, ara::com::DeploymentType::IPC}, MinorVersion{3}, true},
            {InstanceIdentifier{1, 1, ara::com::DeploymentType::IPC}, MinorVersion{3}, false},
            false},
        RequiredVersionedInstanceId_1_Params{
            {InstanceIdentifier{1, 1, ara::com::DeploymentType::IPC}, MinorVersion{3}, true},
            {InstanceIdentifier{2, 2, ara::com::DeploymentType::IPC}, MinorVersion{3}, true},
            false}));

/// @addtogroup Common_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check operator== for RequiredVersionedInstanceId using the constructor with InstanceId**
///
/// **Test Steps**
///
///  1. Call operator== on two RequiredVersionedInstanceId.
///
/// **Expected Result**
///
///  1. The return value of operator== is `true` if the RequiredVersionedInstanceId are equal, `false` otherwise.
///
/// @endverbatim
TEST_P(RequiredVersionedInstanceId_1_UT, ComparisonOperators)
{
    const auto& testParams = GetParam();

    EXPECT_EQ((testParams.id1 == testParams.id2), testParams.expectedIsEqual);
    EXPECT_EQ((testParams.id2 == testParams.id1), testParams.expectedIsEqual);
}

struct RequiredVersionedInstanceId_2_Params
{
    struct
    {
        InstanceIdentifier instanceIdentifier;
        MinorVersion minorVersion;
        bool minimumMinorVersionFlag;
    } id1, id2;

    bool expectedIsEqual;
};

class RequiredVersionedInstanceId_2_UT : public TestWithParam<RequiredVersionedInstanceId_2_Params>
{
};

INSTANTIATE_TEST_CASE_P(
    ComparisonOperators,
    RequiredVersionedInstanceId_2_UT,
    ::testing::Values(RequiredVersionedInstanceId_2_Params{{{"42"}, 3, true}, {{"42"}, 3, true}, true},
                      RequiredVersionedInstanceId_2_Params{{{"42"}, 3, true}, {{"10"}, 3, true}, false},
                      RequiredVersionedInstanceId_2_Params{{{"ipc:42"}, 3, true}, {{"someip:43"}, 3, true}, false},
                      RequiredVersionedInstanceId_2_Params{{{"42"}, 3, true}, {{"42"}, 4, true}, false},
                      RequiredVersionedInstanceId_2_Params{{{"42"}, 3, true}, {{"42"}, 3, false}, false},
                      RequiredVersionedInstanceId_2_Params{{{"ipc:123"}, 3, true}, {{"someip:321"}, 5, false}, false}));

/// @addtogroup Common_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check operator== for RequiredVersionedInstanceId using the constructor with InstanceIdentifier**
///
/// **Test Steps**
///
///  1. Call operator== on two RequiredVersionedInstanceId.
///
/// **Expected Result**
///
///  1. The return value of operator== is `true` if the RequiredVersionedInstanceId are equal, `false` otherwise.
///
/// @endverbatim
TEST_P(RequiredVersionedInstanceId_2_UT, ComparisonOperators)
{
    const auto& testParams = GetParam();

    InstanceIdentifier id1 = testParams.id1.instanceIdentifier;
    RequiredVersionedInstanceId requiredVersionedInstanceId1{id1,
                                                             testParams.id1.minorVersion,
                                                             testParams.id1.minimumMinorVersionFlag};

    InstanceIdentifier id2 = testParams.id2.instanceIdentifier;
    RequiredVersionedInstanceId requiredVersionedInstanceId2{id2,
                                                             testParams.id2.minorVersion,
                                                             testParams.id2.minimumMinorVersionFlag};

    EXPECT_EQ((requiredVersionedInstanceId1 == requiredVersionedInstanceId2), testParams.expectedIsEqual);
    EXPECT_EQ((requiredVersionedInstanceId2 == requiredVersionedInstanceId1), testParams.expectedIsEqual);
}

struct RequiredVersionedInstanceId_3_Params
{
    InstanceId instanceId;
    MinorVersion requiredMinVersion;
    bool minimumMinorVersionFlag;
    RequiredVersionedInstanceId expectedRequiredVersionedInstanceId;
};

class RequiredVersionedInstanceId_3_UT : public TestWithParam<RequiredVersionedInstanceId_3_Params>
{
};

INSTANTIATE_TEST_CASE_P(
    CreateFromRequiredServiceInstance,
    RequiredVersionedInstanceId_3_UT,
    ::testing::Values(
        RequiredVersionedInstanceId_3_Params{1, 2, true, {1, MinorVersion{2}, true}},
        RequiredVersionedInstanceId_3_Params{1, 2, false, {1, MinorVersion{2}, false}},
        RequiredVersionedInstanceId_3_Params{5, 3, true, {5, MinorVersion{3}, true}},
        RequiredVersionedInstanceId_3_Params{ALL_INSTANCE_IDS, 2, true, {ALL_INSTANCE_IDS, MinorVersion{2}, true}}));

/// @addtogroup Common_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the correct RequiredVersionedInstanceId is returned**
/// **from getRequiredVersionedInstanceId from RequiredServiceInstance**
///
/// **Test Steps**
///
///  1. Call getRequiredVersionedInstanceId.
///
/// **Expected Result**
///
///  1. The returned RequiredVersionedInstanceId is equal to the expected one.
///
/// @endverbatim
TEST_P(RequiredVersionedInstanceId_3_UT, CreateFromRequiredServiceInstance)
{
    const auto& testParams = GetParam();

    config::someip::RequiredServiceInstance requiredServiceInstance;
    EXPECT_CALL(requiredServiceInstance, instanceId).WillOnce(Return(testParams.instanceId));
    EXPECT_CALL(requiredServiceInstance, requiredMinVersion).WillOnce(Return(testParams.requiredMinVersion));
    EXPECT_CALL(requiredServiceInstance, minimumMinorVersionFlag).WillOnce(Return(testParams.minimumMinorVersionFlag));

    auto requiredVersionedInstanceId = com::config::Service::GetRequiredVersionedInstanceId(requiredServiceInstance);
    EXPECT_EQ(requiredVersionedInstanceId, testParams.expectedRequiredVersionedInstanceId);
}

} // namespace testing
} // namespace com
