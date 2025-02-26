/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// We need this to change ServiceHandle.minorVersion_
#define private public
#include "com/Types.hpp"
#undef private

// first
#include "stubs/COMClientFlatBuffer/comclient_flatcfg_generated.h"
// second
#include "mockins/com/config/ClientFlatConfig.hpp"

// COM mockins
// runtime mockin first
#include "mockins/ara/com/runtime/runtime_Static.h"
//
#include "fakes/com/someip/logger/someip_log.hpp"

// Unit Under Test
#define private public
#define protected public
#include "ServiceHandleFilter.cpp"
#undef private
#undef protected

#include "utils/MockFunctionWrapper.hpp"

#include "gtest/gtest.h"

using namespace ::testing;
using namespace com;
using namespace com::sd;

namespace test
{
namespace sd_ut
{
/// @defgroup ServiceHandleFilter_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ServiceHandleFilter_UT
///     :id: TS_UT_ServiceHandleFilter
///     :status: accepted
///     :tests: SWS_CM_EXT_99003_1, SC_COM_SERVICE_DEPLOYMENT
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Unit tests for ServiceHandleFilter.
///
///     **Test Design**
///
///         Check the various member functions of ServiceHandleFilter.
///
///         .. doxygengroup:: ServiceHandleFilter_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class ServiceHandleFilter_UT : public Test
{
public:
    ServiceHandleFilter_UT()
    {
        EXPECT_CALL(someIpRequiredServiceInstance, instanceId).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(someIpRequiredServiceInstance, requiredMinVersion)
            .Times(AnyNumber())
            .WillRepeatedly(Return(config::ANY_MINOR_VERSION));
        EXPECT_CALL(someIpRequiredServiceInstance, minimumMinorVersionFlag)
            .Times(AnyNumber())
            .WillRepeatedly(Return(true));
        EXPECT_CALL(someIpRequiredServiceInstance, blacklistVersions).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
    }

    void getSomeipRequiredInstanceExpect()
    {
        EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getSomeipRequiredInstance).WillOnce([&](auto, auto) {
            return new config::someip::RequiredServiceInstance();
        });
    }

    const char* interfaceName = "niceName";
    const com::ServiceHandle serviceHandle{NetworkBindingEnum::SOME_IP, 1, 1, 1};
    com::ServiceHandleContainer serviceHandles{serviceHandle};
    const config::someip::RequiredServiceInstance someIpRequiredServiceInstance;
    SomeIpRequiredServiceInstanceContainer someIpRequiredServiceInstances{&someIpRequiredServiceInstance};
};

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ServiceHandleFilter construction and call operator**
///
/// **Test Steps**
///  1. Construct a ServiceHandleFilter and call it.
///
/// **Expected Result**
///  The findServiceHandler is called.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Constructor_CallOperator)
{
    EXPECT_CALL(*someIpRequiredServiceInstances[0], minimumMinorVersionFlag)
        .Times(AnyNumber())
        .WillRepeatedly(Return(false));
    MockFunctionWrapper<void(ServiceHandleContainer, FindServiceHandle)> findServiceHandler;
    ServiceHandleFilter serviceHandleFilter{findServiceHandler.asCommand(),
                                            std::move(someIpRequiredServiceInstances),
                                            interfaceName};
    FindServiceHandle findServiceHandle{DeploymentType::SOME_IP, 1U};

    EXPECT_CALL(findServiceHandler, Call(serviceHandles, findServiceHandle));
    serviceHandleFilter(serviceHandles, findServiceHandle);
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when InstanceId is not found**
///
/// **Test Steps**
///  1. Call Apply.
///  2. Verify the return value.
///
/// **Expected Result**
///  The result of Apply has a value in OK case and no value in NG case.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_NotFoundInstanceId)
{
    // The test case:
    // - serviceHandles is empty
    serviceHandles.clear();
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case:
    // - serviceHandles is not empty
    // - someIpRequiredServiceInstances is empty
    serviceHandles.push_back(serviceHandle);
    someIpRequiredServiceInstances.clear();
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case:
    // someIpRequiredServiceInstance.instanceId != foundInstanceId
    // && someIpRequiredServiceInstance.instanceId != ALL_INSTANCE_IDS_SOMEIP
    someIpRequiredServiceInstances.push_back(&someIpRequiredServiceInstance);
    EXPECT_CALL(*someIpRequiredServiceInstances[0], instanceId).Times(AnyNumber()).WillRepeatedly(Return(10));
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 0);
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when find behavior is minimum**
///
/// **Test Steps**
///  1. Call Apply.
///  2. Verify the return value.
///
/// **Expected Result**
///  The result of Apply has a value in OK case and no value in NG case.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_FindBehaviorMinimum)
{
    // The test case: serviceHandle.minorVersion_ < someIpRequiredServiceInstance.minorVersion
    serviceHandles[0].minorVersion_ = 1;
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(2));
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case: serviceHandle.minorVersion_ == someIpRequiredServiceInstance.minorVersion
    serviceHandles[0].minorVersion_ = 1;
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: serviceHandle.minorVersion_ > someIpRequiredServiceInstance.minorVersion
    serviceHandles[0].minorVersion_ = 1;
    testing::Mock::VerifyAndClearExpectations(&(someIpRequiredServiceInstances[0]));
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(0));
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when find behavior is exact or Any**
///
/// **Test Steps**
///  1. Call Apply.
///  2. Verify the return value.
///
/// **Expected Result**
///  The result of Apply has a value in OK case and no value in NG case.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_FindBehaviorExact)
{
    EXPECT_CALL(*someIpRequiredServiceInstances[0], minimumMinorVersionFlag)
        .Times(AnyNumber())
        .WillRepeatedly(Return(false));

    // The test case: someIpRequiredServiceInstances.minorVersion != ANY_MINOR_VERSION
    //                && someIpRequiredServiceInstances.minorVersion != serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_ = 1;
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(2));
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case: someIpRequiredServiceInstances.minorVersion != ANY_MINOR_VERSION
    //                && someIpRequiredServiceInstances.minorVersion == serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_ = 1;
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: someIpRequiredServiceInstances.minorVersion == ANY_MINOR_VERSION
    //                && someIpRequiredServiceInstances.minorVersion != serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_ = 1;
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion)
        .Times(AnyNumber())
        .WillRepeatedly(Return(config::ANY_MINOR_VERSION));
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: someIpRequiredServiceInstances.minorVersion == ANY_MINOR_VERSION
    //                && someIpRequiredServiceInstances.minorVersion == serviceHandle.minorVersion_
    {
        // It is impossible.
    }
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when has blacklist**
///
/// **Test Steps**
///  1. Call Apply.
///  2. Verify the return value.
///
/// **Expected Result**
///  The result of Apply has a value in OK case and no value in NG case.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_Blacklist)
{
    EXPECT_CALL(*someIpRequiredServiceInstances[0], minimumMinorVersionFlag)
        .Times(AnyNumber())
        .WillRepeatedly(Return(false));

    std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::BlacklistVersion>> blacklist(1);
    EXPECT_CALL(*blacklist[0], minorVersion).Times(AnyNumber()).WillRepeatedly(Return(2));
    EXPECT_CALL(*someIpRequiredServiceInstances[0], blacklistVersions)
        .Times(AnyNumber())
        .WillRepeatedly(Return(&blacklist));

    // The test case: blacklistedVersion == serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_ = 2;
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case: blacklistedVersion != serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_ = 1;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when find behavior is minimum and instanceId is Any**
///
/// **Test Steps**
///  1. Call Apply.
///  2. Verify the return value.
///
/// **Expected Result**
///  The result of Apply has a value in OK case and no value in NG case.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_FindBehaviorMinimumAllInstance)
{
    EXPECT_CALL(*someIpRequiredServiceInstances[0], instanceId)
        .Times(AnyNumber())
        .WillRepeatedly(Return(::com::ALL_INSTANCE_IDS));

    // The test case: serviceHandle.minorVersion_ < someIpRequiredServiceInstance.minorVersion
    serviceHandles[0].minorVersion_ = 1;
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(2));
    getSomeipRequiredInstanceExpect();
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case: serviceHandle.minorVersion_ == someIpRequiredServiceInstance.minorVersion
    serviceHandles[0].minorVersion_ = 1;
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
    getSomeipRequiredInstanceExpect();
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: serviceHandle.minorVersion_ > someIpRequiredServiceInstance.minorVersion
    serviceHandles[0].minorVersion_ = 1;
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(0));
    getSomeipRequiredInstanceExpect();
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when find behavior is exact or Any and instanceId is Any**
///
/// **Test Steps**
///  1. Call Apply.
///  2. Verify the return value.
///
/// **Expected Result**
///  The result of Apply has a value in OK case and no value in NG case.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_FindBehaviorExactAllInstance)
{
    EXPECT_CALL(*someIpRequiredServiceInstances[0], instanceId)
        .Times(AnyNumber())
        .WillRepeatedly(Return(::com::ALL_INSTANCE_IDS));
    EXPECT_CALL(*someIpRequiredServiceInstances[0], minimumMinorVersionFlag)
        .Times(AnyNumber())
        .WillRepeatedly(Return(false));

    // The test case: someIpRequiredServiceInstances.minorVersion != ANY_MINOR_VERSION
    //                && someIpRequiredServiceInstances.minorVersion != serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_ = 1;
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(2));
    getSomeipRequiredInstanceExpect();
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case: someIpRequiredServiceInstances.minorVersion != ANY_MINOR_VERSION
    //                && someIpRequiredServiceInstances.minorVersion == serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_ = 1;
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
    getSomeipRequiredInstanceExpect();
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: someIpRequiredServiceInstances.minorVersion == ANY_MINOR_VERSION
    //                && someIpRequiredServiceInstances.minorVersion != serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_ = 1;
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion)
        .Times(AnyNumber())
        .WillRepeatedly(Return(config::ANY_MINOR_VERSION));
    getSomeipRequiredInstanceExpect();
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: someIpRequiredServiceInstances.minorVersion == ANY_MINOR_VERSION
    //                && someIpRequiredServiceInstances.minorVersion == serviceHandle.minorVersion_
    {
        // It is impossible.
    }
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when has blacklist and instanceId is Any**
///
/// **Test Steps**
///  1. Call Apply.
///  2. Verify the return value.
///
/// **Expected Result**
///  The result of Apply has a value in OK case and no value in NG case.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_BlacklistAllInstance)
{
    EXPECT_CALL(*someIpRequiredServiceInstances[0], instanceId)
        .Times(AnyNumber())
        .WillRepeatedly(Return(::com::ALL_INSTANCE_IDS));
    EXPECT_CALL(*someIpRequiredServiceInstances[0], minimumMinorVersionFlag)
        .Times(AnyNumber())
        .WillRepeatedly(Return(false));

    std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::BlacklistVersion>> blacklist(1);
    EXPECT_CALL(*blacklist[0], minorVersion).Times(AnyNumber()).WillRepeatedly(Return(2));
    EXPECT_CALL(*someIpRequiredServiceInstances[0], blacklistVersions)
        .Times(AnyNumber())
        .WillRepeatedly(Return(&blacklist));

    // The test case: blacklistedVersion == serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_ = 2;
    getSomeipRequiredInstanceExpect();
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case: blacklistedVersion != serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_ = 1;
    getSomeipRequiredInstanceExpect();
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when there is no config for instanceId**
///
/// **Test Steps**
///  1. Call Apply.
///  2. Verify the return value.
///
/// **Expected Result**
///  The result of Apply has no value.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_NoConfigAllInstance)
{
    EXPECT_CALL(*someIpRequiredServiceInstances[0], instanceId)
        .Times(AnyNumber())
        .WillRepeatedly(Return(::com::ALL_INSTANCE_IDS));
    EXPECT_CALL(*someIpRequiredServiceInstances[0], minimumMinorVersionFlag)
        .Times(AnyNumber())
        .WillRepeatedly(Return(false));

    // The test case: instanceId has no config
    com::ServiceHandle serviceHandle2{NetworkBindingEnum::SOME_IP, 2, 2, 2};
    serviceHandles.clear();
    serviceHandles.push_back(serviceHandle2);
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getSomeipRequiredInstance).Times(1);
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 0);
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when instanceIds are Any and other**
///
/// **Test Steps**
///  1. Call Apply.
///  2. Verify the return value.
///
/// **Expected Result**
///  The result of Apply has a value.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_AllAndOtherInstance)
{
    // The test case: Any is first, the other instanceId is the same as found instanceId. First instanceId matches.
    EXPECT_CALL(*someIpRequiredServiceInstances[0], instanceId)
        .Times(AnyNumber())
        .WillRepeatedly(Return(::com::ALL_INSTANCE_IDS));
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(1));

    const config::someip::RequiredServiceInstance someIpRequiredServiceInstance2;
    EXPECT_CALL(someIpRequiredServiceInstance2, instanceId).Times(AnyNumber()).WillRepeatedly(Return(1));
    EXPECT_CALL(someIpRequiredServiceInstance2, requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(2));
    EXPECT_CALL(someIpRequiredServiceInstance2, minimumMinorVersionFlag).Times(AnyNumber()).WillRepeatedly(Return(true));
    EXPECT_CALL(someIpRequiredServiceInstance2, blacklistVersions).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
    someIpRequiredServiceInstances.push_back(&someIpRequiredServiceInstance2);

    getSomeipRequiredInstanceExpect();
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: Any is last, the other instanceId is the same as found instanceId. First instanceId matches.
    EXPECT_CALL(*someIpRequiredServiceInstances[0], instanceId).Times(AnyNumber()).WillRepeatedly(Return(1));
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
    EXPECT_CALL(*someIpRequiredServiceInstances[1], instanceId)
        .Times(AnyNumber())
        .WillRepeatedly(Return(::com::ALL_INSTANCE_IDS));
    EXPECT_CALL(*someIpRequiredServiceInstances[1], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(2));
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: Any is first, the other instanceId is the same as found instanceId. Last instanceId matches.
    EXPECT_CALL(*someIpRequiredServiceInstances[0], instanceId)
        .Times(AnyNumber())
        .WillRepeatedly(Return(::com::ALL_INSTANCE_IDS));
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(2));
    EXPECT_CALL(*someIpRequiredServiceInstances[1], instanceId).Times(AnyNumber()).WillRepeatedly(Return(1));
    EXPECT_CALL(*someIpRequiredServiceInstances[1], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
    getSomeipRequiredInstanceExpect();
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: Any is last, the other instanceId is the same as found instanceId. Last instanceId matches.
    EXPECT_CALL(*someIpRequiredServiceInstances[0], instanceId).Times(AnyNumber()).WillRepeatedly(Return(1));
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(2));
    EXPECT_CALL(*someIpRequiredServiceInstances[1], instanceId)
        .Times(AnyNumber())
        .WillRepeatedly(Return(::com::ALL_INSTANCE_IDS));
    EXPECT_CALL(*someIpRequiredServiceInstances[1], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
    getSomeipRequiredInstanceExpect();
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: Any is first, the other instanceId is different from found instanceId
    EXPECT_CALL(*someIpRequiredServiceInstances[0], instanceId)
        .Times(AnyNumber())
        .WillRepeatedly(Return(::com::ALL_INSTANCE_IDS));
    EXPECT_CALL(*someIpRequiredServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
    EXPECT_CALL(*someIpRequiredServiceInstances[1], instanceId).Times(AnyNumber()).WillRepeatedly(Return(2));
    getSomeipRequiredInstanceExpect();
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: Any is last, the other instanceId is different from found instanceId
    EXPECT_CALL(*someIpRequiredServiceInstances[0], instanceId).Times(AnyNumber()).WillRepeatedly(Return(2));
    EXPECT_CALL(*someIpRequiredServiceInstances[1], instanceId)
        .Times(AnyNumber())
        .WillRepeatedly(Return(::com::ALL_INSTANCE_IDS));
    getSomeipRequiredInstanceExpect();
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, interfaceName);
    EXPECT_EQ(serviceHandlesRet.size(), 1);
}

} // namespace sd_ut
} // namespace test
