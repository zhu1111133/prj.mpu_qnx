/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Common header for all service_deployment tests
#include "Common.hpp"

// Mocks
#include "mocks/ara/com/Mock_ISkeletonEvent.hpp"
#include "mocks/ara/com/Mock_ISkeletonField.hpp"
#include "mocks/ara/com/Mock_ISkeletonMethod.hpp"

// Unit Under Test
#define private public
#define protected public
#include "service_deployment/SkeletonWithMethods.hpp"
#undef private
#undef protected

// Other includes
#include "Config.hpp"
#include "pipc/utils/Optional.hpp"
#include "utils/Placeholder.hpp"
#include "utils/type_traits_utils.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace testing
{
using namespace ::testing;
using namespace ara::com;
using namespace ara::com::testing;
using namespace com::service_deployment;

/// @defgroup SkeletonWithMethods_UT_tests skeleton_with_methods UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SkeletonWithMethods_UT
///     :id: TS_UT_SkeletonWithMethods
///     :status: accepted
///     :tests: SWS_CM_00130, SWS_CM_00152, SWS_CM_00153, SWS_CM_00199, SWS_CM_10470
///
///         **Test Design**
///
///            The test cases cover all methods of SkeletonWithMethods.
///
///         .. doxygengroup:: SkeletonWithMethods_UT_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class SkeletonWithMethods_UT : public Test
{
public:
    SkeletonWithMethods_UT()
    {
        runtime::mockin::MockRuntime = &araComRuntime;
    }

    /** @brief Mocked ara com runtime. */
    NiceMock<runtime::testing::Mock_runtime> araComRuntime;

    /** @brief IPC instance id. */
    InstanceIdentifier instanceIdentifierIpc{CreateInstanceIdentifier(DeploymentType::IPC, 1U)};

    /** @brief SOME_IP instance id. */
    InstanceIdentifier instanceIdentifierSomeIp{CreateInstanceIdentifier(DeploymentType::SOME_IP, 2U)};

    /** @brief Unit under Test. */
    SkeletonWithMethods skeleton{instanceIdentifierIpc, MethodCallProcessingMode::kEvent};
};

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct Skeleton with Instance Identifier**
///
/// **Test Steps**
///
///  1. Check the Skeleton Constructor.
///
/// **Expected Result:**
///     The Constructor does not throw any exception if constructed with the correct parameters.
///     The Constructor throws an exception if not correct parameters are passed.
/// @endverbatim
//@ID{[SWS_CM_00130]}
TEST_F(SkeletonWithMethods_UT, Constructors_InstanceIdentifier)
{
    ara::com::InstanceIdentifier instanceId{"1"};

    EXPECT_NO_THROW(SkeletonWithMethods newSkeleton(instanceId, MethodCallProcessingMode::kEvent));
}

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct Skeleton with Instance Specifier**
///
/// **Test Steps**
///
///  1. Check the Skeleton Constructor.
///
/// **Expected Result:**
///     The Constructor does not throw any exception if constructed with the correct parameters.
///     The Constructor throws an exception if not correct parameters are passed.
/// @endverbatim
//@ID{[SWS_CM_00152]}
TEST_F(SkeletonWithMethods_UT, Constructors_InstanceSpecifier)
{
    ara::core::InstanceSpecifier instanceSpec{"foo"};

    // Error because InstanceSpecifier could not be found
    {
        ON_CALL(araComRuntime, ResolveInstanceIDs)
            .WillByDefault(Return(
                ara::core::Result<InstanceIdentifierContainer>::FromError(ComErrc::kInstanceIDCouldNotBeResolved)));
        EXPECT_THROW(SkeletonWithMethods newSkeleton(instanceSpec, MethodCallProcessingMode::kEvent),
                     std::runtime_error);
    }

    // No instance id
    {
        ON_CALL(araComRuntime, ResolveInstanceIDs)
            .WillByDefault(Return(ara::core::Result<InstanceIdentifierContainer>::FromValue()));
        EXPECT_THROW(SkeletonWithMethods newSkeleton(instanceSpec, MethodCallProcessingMode::kEvent),
                     std::runtime_error);
    }

    // One instance id
    {
        ON_CALL(araComRuntime, ResolveInstanceIDs)
            .WillByDefault(Return(ara::core::Result<InstanceIdentifierContainer>::FromValue(instanceIdentifierIpc)));
        EXPECT_NO_THROW(SkeletonWithMethods newSkeleton(instanceSpec, MethodCallProcessingMode::kEvent));
    }

    // Two instance ids
    {
        ON_CALL(araComRuntime, ResolveInstanceIDs)
            .WillByDefault(Return(ara::core::Result<InstanceIdentifierContainer>::FromValue(instanceIdentifierIpc,
                                                                                            instanceIdentifierIpc)));
        EXPECT_THROW(SkeletonWithMethods newSkeleton(instanceSpec, MethodCallProcessingMode::kEvent),
                     std::runtime_error);
    }
}

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct Skeleton with Instance Specifier**
///
/// **Test Steps**
///
///  1. Check the Skeleton Constructor.
///
/// **Expected Result:**
///     The Constructor does not throw any exception if constructed with the correct parameters.
///     The Constructor throws an exception if not correct parameters are passed.
/// @endverbatim
//@ID{[SWS_CM_00153]}
TEST_F(SkeletonWithMethods_UT, Constructors_InstanceIdentifierContainer)
{
    // No instance id
    {
        InstanceIdentifierContainer instances;
        EXPECT_THROW(SkeletonWithMethods newSkeleton(instances, MethodCallProcessingMode::kEvent), std::runtime_error);
    }

    // One instance id
    {
        InstanceIdentifierContainer instances{instanceIdentifierIpc};
        EXPECT_NO_THROW(SkeletonWithMethods newSkeleton(instances, MethodCallProcessingMode::kEvent));
    }

    // Two instance ids
    {
        InstanceIdentifierContainer instances{instanceIdentifierIpc, instanceIdentifierIpc};
        EXPECT_THROW(SkeletonWithMethods newSkeleton(instances, MethodCallProcessingMode::kEvent), std::runtime_error);
    }
}

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Component initialization**
///
/// **Test Steps**
///
///  1. Creation of mocked components.
///  2. Check of the Skeleton init function.
///
/// **Expected Result:**
///     Initialization with a mocked event does not fail.
/// @endverbatim
TEST_F(SkeletonWithMethods_UT, init)
{
    SkeletonEvent<int> event;
    event.pImpl                         = std::make_unique<Mock_ISkeletonEvent<int>>();
    Mock_ISkeletonEvent<int>& mockEvent = *reinterpret_cast<Mock_ISkeletonEvent<int>*>(event.pImpl.get());
    EXPECT_CALL(mockEvent, init);
    EXPECT_CALL(skeleton.methodQueue_, start);
    skeleton.init(event);
}

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Component deinitialization**
///
/// **Test Steps**
///
///  1. Check the Skeleton deinit function.
///
/// **Expected Result:**
///     Deinitialization with a mocked event does not fail.
/// @endverbatim
TEST_F(SkeletonWithMethods_UT, deinit)
{
    // Deinit with one component
    {
        // Respect the call order of method queue, components & threadsync
        InSequence s;

        SkeletonEvent<int> event;
        event.pImpl                         = std::make_unique<Mock_ISkeletonEvent<int>>();
        Mock_ISkeletonEvent<int>& mockEvent = *reinterpret_cast<Mock_ISkeletonEvent<int>*>(event.pImpl.get());
        EXPECT_CALL(skeleton.methodQueue_, stop);
        EXPECT_CALL(mockEvent, deinit);
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync);
        skeleton.deinit(event);
    }

    // Deinit without components
    {
        EXPECT_CALL(skeleton.methodQueue_, stop);
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(0);
        skeleton.deinit();
    }
}

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Create Skeleton with deployment configuration**
///
/// **Test Steps**
///
///  1. Create a Skeleton with deployment configurations.
///
/// **Expected Result:**
///     The Skeleton can be successfully created with IPC and SOMEIP deployment.
/// @endverbatim
TEST_F(SkeletonWithMethods_UT, createSkeleton)
{
    // IPC
    {
        SkeletonWithMethods newSkeleton{instanceIdentifierIpc, MethodCallProcessingMode::kEvent};
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillOnce(Return("foo"));
        newSkeleton.createSkeleton(MyServiceCfg);
    }

    // SOME/IP with valid configuration
    {
        SkeletonWithMethods newSkeleton{instanceIdentifierSomeIp, MethodCallProcessingMode::kEvent};
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillOnce(Return("foo"));
        newSkeleton.createSkeleton(MyServiceCfg);
    }

    // SOME/IP with invalid configuration
    {
        SkeletonWithMethods newSkeleton{CreateInstanceIdentifier(DeploymentType::SOME_IP, 42U),
                                        MethodCallProcessingMode::kEvent};
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).Times(0);
        EXPECT_THROW(newSkeleton.createSkeleton(MyServiceCfg), ::ara::com::ComException);
    }

    // Unknown deployment
    {
        SkeletonWithMethods newSkeleton{CreateInstanceIdentifier(DeploymentType::UNKNOWN, 42U),
                                        MethodCallProcessingMode::kEvent};
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).Times(0);
        EXPECT_THROW(newSkeleton.createSkeleton(MyServiceCfg), ::ara::com::ComException);
    }

    // Invalid deployment
    {
        SkeletonWithMethods newSkeleton{CreateInstanceIdentifier(static_cast<DeploymentType>(42U), 42U),
                                        MethodCallProcessingMode::kEvent};
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).Times(0);
        EXPECT_THROW(newSkeleton.createSkeleton(MyServiceCfg), ::ara::com::ComException);
    }
}

/** @test Calls to startOffer & stopOffer. */
TEST_F(SkeletonWithMethods_UT, startOffer_stopOffer)
{
    SkeletonEvent<int> event0;
    event0.pImpl                         = std::make_unique<Mock_ISkeletonEvent<int>>();
    Mock_ISkeletonEvent<int>& mockEvent0 = *reinterpret_cast<Mock_ISkeletonEvent<int>*>(event0.pImpl.get());

    SkeletonEvent<int> event1;
    event1.pImpl                         = std::make_unique<Mock_ISkeletonEvent<int>>();
    Mock_ISkeletonEvent<int>& mockEvent1 = *reinterpret_cast<Mock_ISkeletonEvent<int>*>(event1.pImpl.get());

    // 2 components start offering, both succeed
    {
        EXPECT_CALL(mockEvent0, Offer);
        EXPECT_CALL(mockEvent1, Offer);
        skeleton.startOffer(event0, event1);
    }

    // 2 components start offering, first fails
    {
        EXPECT_CALL(mockEvent0, Offer).WillOnce(Return(Result<void>::FromError(ComErrc::kNetworkBindingFailure)));
        EXPECT_CALL(mockEvent1, Offer).Times(0);
        skeleton.startOffer(event0, event1);
    }

    // 2 components stop offering
    {
        EXPECT_CALL(mockEvent0, StopOffer);
        EXPECT_CALL(mockEvent1, StopOffer);
        skeleton.stopOffer(event0, event1);
    }
}

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to ProcessNextMethodCall**
///
/// **Test Steps**
///
///  1. Check that ProcessNextMethodCall is redirected to the our vendor specific implementation.
///
/// **Expected Result:**
///     MethodQueue's ProcessNextMethodCall is invoked without failure.
/// @endverbatim
//@ID{[SWS_CM_00199]}
TEST_F(SkeletonWithMethods_UT, ProcessNextMethodCall)
{
    // Call without executor
    EXPECT_CALL(skeleton.methodQueue_, ProcessNextMethodCall);
    skeleton.ProcessNextMethodCall();
}

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: API signature and call of E2EErrorHandler**
///
/// **Test Steps**
///
/// 1. Check the signature of E2EErrorHandler.
///
///    **Expected Result:**
///      1. The method's name is "E2EErrorHandler" with the parameters 'ara::com::e2e::E2EErrorCode errorCode,
///      ara::com::e2e::DataID dataID, ara::com::e2e::MessageCounter messageCounter'
///      and it has a void return type
///      2. The method can be overriden with an 'override' keyword without compilation errors (which means it is virtual)
///
/// 2. Check that E2EErrorHandler can be called.
///
///    **Expected Result:**
///      1. The E2EErrorHandler can be called without failure.
/// @endverbatim
// @ID{[SWS_CM_10470]}
TEST_F(SkeletonWithMethods_UT, E2EErrorHandler)
{
    // Check the API
    using MethodTraits = function_traits<decltype(&SkeletonWithMethods::E2EErrorHandler)>;
    EXPECT_EQ(MethodTraits().NArgs, 3);
    EXPECT_TRUE((is_same_v<MethodTraits::return_type, void>));
    EXPECT_TRUE((is_same_v<MethodTraits::arg<0>::type, ara::com::e2e::E2EErrorCode>));
    EXPECT_TRUE((is_same_v<MethodTraits::arg<1>::type, ara::com::e2e::DataID>));
    EXPECT_TRUE((is_same_v<MethodTraits::arg<2>::type, ara::com::e2e::MessageCounter>));

    // Check that override works without a compilation error
    class TestOverride : public SkeletonWithMethods
    {
        void E2EErrorHandler(ara::com::e2e::E2EErrorCode, ara::com::e2e::DataID, ara::com::e2e::MessageCounter) override;
    };

    // Check that E2EErrorHandler can be called
    skeleton.E2EErrorHandler({}, {}, {});
}

} // namespace testing
} // namespace com
