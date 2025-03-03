/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// COM mockins
// runtime mockin first
#include "mockins/ara/com/runtime/runtime_Static.h"
//
#include "fakes/com/someip/logger/someip_log.hpp"
// #include "mockins/com/sd/Client.hpp"
// #include "mockins/com/sd/FindServiceDispatcher.hpp"
// #include "mockins/com/sd/GatewayClient.hpp"
// #include "stubs/ara/com/runtime/runtime.h"

// Unit Under Test
#define private public
#define protected public
#include "ServiceHandleFilter.cpp"
#undef private
#undef protected

// Other includes
#include "Config.hpp"
#include "pipc/utils/Optional.hpp"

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
///     :tests: SWS_CM_99003
///
///         **Test Design**
///
///            Unit tests for ServiceHandleFilter.
///
///         .. doxygengroup:: ServiceHandleFilter_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class ServiceHandleFilter_UT : public Test
{
public:
    const com::ServiceHandle serviceHandle{NetworkBindingEnum::SOME_IP, 1, 1};
    com::ServiceHandleContainer serviceHandles{serviceHandle};
    ::com::config::someip::ServiceInterface IAppUT_serviceIntfCfg{1, 1, 1, nullptr, nullptr, nullptr};
    const com::config::someip::RequiredServiceInstance someIpRequiredServiceInstance{&IAppUT_serviceIntfCfg,
                                                                                     1,
                                                                                     config::ANY_MINOR_VERSION,
                                                                                     true,
                                                                                     {}};
    SomeIpRequiredServiceInstanceContainer someIpRequiredServiceInstances{someIpRequiredServiceInstance};
};

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ServiceHandleFilter construction and call operator**
///
/// **Test Steps**
///     1. Construct a ServiceHandleFilter and call it.
///
/// **Expected Result:**
///     1. The find service handler is called.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Constructor_CallOperator)
{
    someIpRequiredServiceInstances[0].minimumMinorVersionFlag = false;
    MockFunction<void(ServiceHandleContainer, FindServiceHandle)> findServiceHandler;
    ServiceHandleFilter serviceHandleFilter{findServiceHandler.AsStdFunction(),
                                            std::move(someIpRequiredServiceInstances),
                                            MyServiceCfg};
    FindServiceHandle findServiceHandle{DeploymentType::SOME_IP, 1U};
    
    EXPECT_CALL(findServiceHandler, Call(serviceHandles, findServiceHandle));
    serviceHandleFilter(serviceHandles, findServiceHandle);
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when InstanceId is not found**
///
/// **Test Steps**
///     1. Call Apply
///     2. Verify the return value
///
/// **Expected Result:**
///     1. The result of Apply has a value in OK case.
///     2. The result of Apply has no value in NG case.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_NotFoundInstanceId)
{
    // The test case:
    // - serviceHandles is empty
    serviceHandles.clear();
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case:
    // - serviceHandles is not empty
    // - someIpRequiredServiceInstances is empty
    serviceHandles.push_back(serviceHandle);
    someIpRequiredServiceInstances.clear();
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case:
    // someIpRequiredServiceInstance.instanceId != foundInstanceId
    // && someIpRequiredServiceInstance.instanceId != ALL_INSTANCE_IDS_SOMEIP
    someIpRequiredServiceInstances.push_back(someIpRequiredServiceInstance);
    someIpRequiredServiceInstances[0].instanceId = 10;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 0);
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when find behavior is minimum**
///
/// **Test Steps**
///     1. Call Apply
///     2. Verify the return value
///
/// **Expected Result:**
///     1. The result of Apply has a value in OK case.
///     2. The result of Apply has no value in NG case.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_FindBehaviorMinimum)
{
    // The test case: serviceHandle.minorVersion_ < someIpRequiredServiceInstance.minorVersion
    serviceHandles[0].minorVersion_                = 1;
    someIpRequiredServiceInstances[0].minorVersion = 2;
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case: serviceHandle.minorVersion_ == someIpRequiredServiceInstance.minorVersion
    serviceHandles[0].minorVersion_                = 1;
    someIpRequiredServiceInstances[0].minorVersion = 1;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: serviceHandle.minorVersion_ > someIpRequiredServiceInstance.minorVersion
    serviceHandles[0].minorVersion_                = 1;
    someIpRequiredServiceInstances[0].minorVersion = 0;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 1);
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when find behavior is exact or Any**
///
/// **Test Steps**
///     1. Call Apply
///     2. Verify the return value
///
/// **Expected Result:**
///     1. The result of Apply has a value in OK case.
///     2. The result of Apply has no value in NG case.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_FindBehaviorExact)
{
    someIpRequiredServiceInstances[0].minimumMinorVersionFlag = false;

    // The test case: someIpRequiredServiceInstances.minorVersion != ANY_MINOR_VERSION
    //                && someIpRequiredServiceInstances.minorVersion != serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_                = 1;
    someIpRequiredServiceInstances[0].minorVersion = 2;
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case: someIpRequiredServiceInstances.minorVersion != ANY_MINOR_VERSION
    //                && someIpRequiredServiceInstances.minorVersion == serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_                = 1;
    someIpRequiredServiceInstances[0].minorVersion = 1;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: someIpRequiredServiceInstances.minorVersion == ANY_MINOR_VERSION
    //                && someIpRequiredServiceInstances.minorVersion != serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_                = 1;
    someIpRequiredServiceInstances[0].minorVersion = config::ANY_MINOR_VERSION;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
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
///     1. Call Apply
///     2. Verify the return value
///
/// **Expected Result:**
///     1. The result of Apply has a value in OK case.
///     2. The result of Apply has no value in NG case.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_Blacklist)
{
    someIpRequiredServiceInstances[0].minimumMinorVersionFlag = false;
    someIpRequiredServiceInstances[0].blacklistedVersions     = {2};

    // The test case: blacklistedVersion == serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_ = 2;
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case: blacklistedVersion != serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_ = 1;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 1);
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when find behavior is minimum and instance id is Any**
/// **Test Steps**
///     1. Call Apply
///     2. Verify the return value
///
/// **Expected Result:**
///     1. The result of Apply has a value in OK case.
///     2. The result of Apply has no value in NG case.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_FindBehaviorMinimumAllInstance)
{
    someIpRequiredServiceInstances[0].instanceId = config::ALL_INSTANCE_IDS_SOMEIP;

    // The test case: serviceHandle.minorVersion_ < someIpRequiredServiceInstance.minorVersion
    serviceHandles[0].minorVersion_                = 1;
    someIpRequiredServiceInstances[0].minorVersion = 2;
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case: serviceHandle.minorVersion_ == someIpRequiredServiceInstance.minorVersion
    serviceHandles[0].minorVersion_                = 1;
    someIpRequiredServiceInstances[0].minorVersion = 1;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: serviceHandle.minorVersion_ > someIpRequiredServiceInstance.minorVersion
    serviceHandles[0].minorVersion_                = 1;
    someIpRequiredServiceInstances[0].minorVersion = 0;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 1);
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when find behavior is exact or Any and instance id is Any**
///
/// **Test Steps**
///     1. Call Apply
///     2. Verify the return value
///
/// **Expected Result:**
///     1. The result of Apply has a value in OK case.
///     2. The result of Apply has no value in NG case.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_FindBehaviorExactAllInstance)
{
    someIpRequiredServiceInstances[0].instanceId              = config::ALL_INSTANCE_IDS_SOMEIP;
    someIpRequiredServiceInstances[0].minimumMinorVersionFlag = false;

    // The test case: someIpRequiredServiceInstances.minorVersion != ANY_MINOR_VERSION
    //                && someIpRequiredServiceInstances.minorVersion != serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_                = 1;
    someIpRequiredServiceInstances[0].minorVersion = 2;
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case: someIpRequiredServiceInstances.minorVersion != ANY_MINOR_VERSION
    //                && someIpRequiredServiceInstances.minorVersion == serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_                = 1;
    someIpRequiredServiceInstances[0].minorVersion = 1;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: someIpRequiredServiceInstances.minorVersion == ANY_MINOR_VERSION
    //                && someIpRequiredServiceInstances.minorVersion != serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_                = 1;
    someIpRequiredServiceInstances[0].minorVersion = config::ANY_MINOR_VERSION;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: someIpRequiredServiceInstances.minorVersion == ANY_MINOR_VERSION
    //                && someIpRequiredServiceInstances.minorVersion == serviceHandle.minorVersion_
    {
        // It is impossible.
    }
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when has blacklist and instance id is Any**
///
/// **Test Steps**
///     1. Call Apply
///     2. Verify the return value
///
/// **Expected Result:**
///     1. The result of Apply has a value in OK case.
///     2. The result of Apply has no value in NG case.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_BlacklistAllInstance)
{
    someIpRequiredServiceInstances[0].instanceId              = config::ALL_INSTANCE_IDS_SOMEIP;
    someIpRequiredServiceInstances[0].minimumMinorVersionFlag = false;
    someIpRequiredServiceInstances[0].blacklistedVersions     = {2};

    // The test case: blacklistedVersion == serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_ = 2;
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 0);

    // The test case: blacklistedVersion != serviceHandle.minorVersion_
    serviceHandles[0].minorVersion_ = 1;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 1);
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when there is no config for instance id**
///
/// **Test Steps**
///     1. Call Apply
///     2. Verify the return value
///
/// **Expected Result:**
///     1. The result of Apply has no value.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_NoConfigAllInstance)
{
    someIpRequiredServiceInstances[0].instanceId              = config::ALL_INSTANCE_IDS_SOMEIP;
    someIpRequiredServiceInstances[0].minimumMinorVersionFlag = false;

    // The test case: instanceId has no config
    com::ServiceHandle serviceHandle2{NetworkBindingEnum::SOME_IP, 2, 2};
    serviceHandles.clear();
    serviceHandles.push_back(serviceHandle2);
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 0);
}

/// @addtogroup ServiceHandleFilter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Apply behaves correctly when instance ids are Any and other.**
/// **Test Steps**
///     1. Call Apply
///     2. Verify the return value
///
/// **Expected Result:**
///     1. The result of Apply has a value.
///
/// @endverbatim
TEST_F(ServiceHandleFilter_UT, Apply_AllAndOtherInstance)
{
    // The test case: Any is first, the other instance id is the same as found instance id. First instance id matches.
    someIpRequiredServiceInstances[0].instanceId   = config::ALL_INSTANCE_IDS_SOMEIP;
    someIpRequiredServiceInstances[0].minorVersion = 1;
    const com::config::someip::RequiredServiceInstance someIpRequiredServiceInstance2{&IAppUT_serviceIntfCfg,
                                                                                      1,
                                                                                      2,
                                                                                      true,
                                                                                      {}};
    someIpRequiredServiceInstances.push_back(someIpRequiredServiceInstance2);
    auto serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: Any is last, the other instance id is the same as found instance id. First instance id matches.
    someIpRequiredServiceInstances[0].instanceId   = 1;
    someIpRequiredServiceInstances[0].minorVersion = 1;
    someIpRequiredServiceInstances[1].instanceId   = config::ALL_INSTANCE_IDS_SOMEIP;
    someIpRequiredServiceInstances[1].minorVersion = 2;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: Any is first, the other instance id is the same as found instance id. Last instance id matches.
    someIpRequiredServiceInstances[0].instanceId   = config::ALL_INSTANCE_IDS_SOMEIP;
    someIpRequiredServiceInstances[0].minorVersion = 2;
    someIpRequiredServiceInstances[1].instanceId   = 1;
    someIpRequiredServiceInstances[1].minorVersion = 1;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: Any is last, the other instance id is the same as found instance id. Last instance id matches.
    someIpRequiredServiceInstances[0].instanceId   = 1;
    someIpRequiredServiceInstances[0].minorVersion = 2;
    someIpRequiredServiceInstances[1].instanceId   = config::ALL_INSTANCE_IDS_SOMEIP;
    someIpRequiredServiceInstances[1].minorVersion = 1;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: Any is first, the other instance id is different from found instance id
    someIpRequiredServiceInstances[0].instanceId   = config::ALL_INSTANCE_IDS_SOMEIP;
    someIpRequiredServiceInstances[0].minorVersion = 1;
    someIpRequiredServiceInstances[1].instanceId   = 2;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 1);

    // The test case: Any is last, the other instance id is different from found instance id
    someIpRequiredServiceInstances[0].instanceId = 2;
    someIpRequiredServiceInstances[1].instanceId = config::ALL_INSTANCE_IDS_SOMEIP;
    serviceHandlesRet = ServiceHandleFilter::Apply(serviceHandles, someIpRequiredServiceInstances, MyServiceCfg);
    EXPECT_EQ(serviceHandlesRet.size(), 1);
}

} // namespace sd_ut
} // namespace test
