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

/// @defgroup SkeletonWithMethods_UT_Tests skeleton_with_methods UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SkeletonWithMethods_UT
///     :id: TS_UT_SkeletonWithMethods
///     :status: accepted
///     :tests: SWS_CM_EXT_00130_1, SWS_CM_EXT_00152_1, SWS_CM_EXT_00153_1, SWS_CM_EXT_00199_1, SWS_CM_EXT_10470_1,
///             SC_COM_SERVICE_DEPLOYMENT, SWS_CM_EXT_00500 :tags: test_req_based
///
///     **Test Scope**
///
///         The test cases cover all methods of SkeletonWithMethods.
///
///     **Test Design**
///
///         Check the creation of a new SkeletonWithMethods instance and call the various member functions.
///
///     .. doxygengroup:: SkeletonWithMethods_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class SkeletonWithMethods_UT : public Test
{
public:
    SkeletonWithMethods_UT()
    {
        runtime::mockin::MockRuntime = &araComRuntime;
        commonExpects();
    }

    /** @brief Mocked ara com runtime. */
    NiceMock<runtime::testing::Mock_runtime> araComRuntime;

    /** @brief IPC instance id. */
    InstanceIdentifier instanceIdentifierIpc{"IPC:1"};

    /** @brief SOME_IP instance id. */
    InstanceIdentifier instanceIdentifierSomeIp{"someip:2"};

    /** @brief Limit of the methods for the capacity calculation of the command queue. */
    static constexpr size_t Methods{100};

    /** @brief Unit under Test. */
    SkeletonWithMethods<Methods> skeleton{instanceIdentifierIpc, MethodCallProcessingMode::kEvent};
};

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct Skeleton with Instance Identifier**
///
/// **Test Steps**
///  1. Check the Skeleton constructor.
///
/// **Expected Result**
///  The constructor does not throw any exception if constructed with the correct parameters.
///  The constructor throws an exception if not correct parameters are passed.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00130_1]}
TEST_F(SkeletonWithMethods_UT, Constructors_InstanceIdentifier)
{
    ara::com::InstanceIdentifier instanceId{"1"};

    EXPECT_NO_THROW(SkeletonWithMethods<Methods> newSkeleton(instanceId, MethodCallProcessingMode::kEvent));
}

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct skeleton with mode specified**
///
/// **Test Steps**
///
///  1. Check the Skeleton Constructor(mode only).
///
/// **Expected Result:**
///     The constructor does not throw any exception if constructed with the correct parameters.
/// @endverbatim
TEST_F(SkeletonWithMethods_UT, Constructors_mode)
{
    EXPECT_NO_THROW(SkeletonWithMethods<Methods> newSkeleton(MethodCallProcessingMode::kEvent));
}

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct Skeleton with Instance Specifier**
///
/// **Test Steps**
///  1. Check the Skeleton constructor.
///
/// **Expected Result**
///  The constructor does not throw any exception if constructed with the correct parameters.
///  The constructor throws an exception if not correct parameters are passed.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00152_1]}
TEST_F(SkeletonWithMethods_UT, Constructors_InstanceSpecifier)
{
    ara::core::InstanceSpecifier instanceSpec{"foo"};

    // Error because InstanceSpecifier could not be found
    {
        ON_CALL(araComRuntime, ResolveInstanceIDs)
            .WillByDefault(Return(
                ara::core::Result<InstanceIdentifierContainer>::FromError(ComErrc::kInstanceIDCouldNotBeResolved)));
        EXPECT_THROW(SkeletonWithMethods<Methods> newSkeleton(instanceSpec, MethodCallProcessingMode::kEvent),
                     std::runtime_error);
    }

    // No instance id
    {
        ON_CALL(araComRuntime, ResolveInstanceIDs)
            .WillByDefault(Return(ara::core::Result<InstanceIdentifierContainer>::FromValue()));
        EXPECT_THROW(SkeletonWithMethods<Methods> newSkeleton(instanceSpec, MethodCallProcessingMode::kEvent),
                     std::runtime_error);
    }

    // One instance id
    {
        ON_CALL(araComRuntime, ResolveInstanceIDs)
            .WillByDefault(Return(ara::core::Result<InstanceIdentifierContainer>::FromValue({instanceIdentifierIpc})));
        EXPECT_NO_THROW(SkeletonWithMethods<Methods> newSkeleton(instanceSpec, MethodCallProcessingMode::kEvent));
    }

    // Two instance ids
    {
        ON_CALL(araComRuntime, ResolveInstanceIDs)
            .WillByDefault(Return(ara::core::Result<InstanceIdentifierContainer>::FromValue(
                {instanceIdentifierIpc, instanceIdentifierIpc})));
        EXPECT_THROW(SkeletonWithMethods<Methods> newSkeleton(instanceSpec, MethodCallProcessingMode::kEvent),
                     std::runtime_error);
    }
}

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct Skeleton with Instance ID Container**
///
/// **Test Steps**
///  1. Check the Skeleton constructor.
///
/// **Expected Result**
///  The constructor does not throw any exception if constructed with the correct parameters.
///  The constructor throws an exception if not correct parameters are passed.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00153_1]}
TEST_F(SkeletonWithMethods_UT, Constructors_InstanceIdentifierContainer)
{
    // No instance id
    {
        InstanceIdentifierContainer instances;
        EXPECT_THROW(SkeletonWithMethods<Methods> newSkeleton(instances, MethodCallProcessingMode::kEvent),
                     std::runtime_error);
    }

    // One instance id
    {
        InstanceIdentifierContainer instances{instanceIdentifierIpc};
        EXPECT_NO_THROW(SkeletonWithMethods<Methods> newSkeleton(instances, MethodCallProcessingMode::kEvent));
    }

    // Two instance ids
    {
        InstanceIdentifierContainer instances{instanceIdentifierIpc, instanceIdentifierIpc};
        EXPECT_THROW(SkeletonWithMethods<Methods> newSkeleton(instances, MethodCallProcessingMode::kEvent),
                     std::runtime_error);
    }
}

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Component initialization**
///
/// **Test Steps**
///  1. Creation of mocked components.
///  2. Check of the Skeleton init function.
///
/// **Expected Result**
///  Initialization with a mocked event does not fail.
/// @endverbatim
TEST_F(SkeletonWithMethods_UT, init)
{
    SkeletonEvent<int> event;
    event.pImpl                         = std::make_unique<Mock_ISkeletonEvent<int>>();
    Mock_ISkeletonEvent<int>& mockEvent = *reinterpret_cast<Mock_ISkeletonEvent<int>*>(event.pImpl.get());
    EXPECT_CALL(mockEvent, init);
    EXPECT_CALL(skeleton.methodQueue_, start);
    skeleton.init();
    skeleton.initComponent(event);
}

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Component deinitialization**
///
/// **Test Steps**
///  1. Check the Skeleton deinit function.
///
/// **Expected Result**
///  Deinitialization with a mocked event does not fail.
/// @endverbatim
TEST_F(SkeletonWithMethods_UT, deinit)
{
    // Deinit with one component
    {
        // Respect the call order of method queue, components
        InSequence s;

        SkeletonEvent<int> event;
        event.pImpl                         = std::make_unique<Mock_ISkeletonEvent<int>>();
        Mock_ISkeletonEvent<int>& mockEvent = *reinterpret_cast<Mock_ISkeletonEvent<int>*>(event.pImpl.get());
        EXPECT_CALL(skeleton.methodQueue_, stop);
        EXPECT_CALL(mockEvent, deinit);
        skeleton.deinit();
        skeleton.deinitComponent(event);
    }
}

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check offerComponent and stopOfferComponent**
///
/// **Test Steps**
///  1. Call offerComponent and stopOfferComponent.
///
/// **Expected Result**
///  The skeleton starts and stops offering as expected.
///
/// @endverbatim
TEST_F(SkeletonWithMethods_UT, offerComponent_stopOfferComponent)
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
        skeleton.offerComponent(event0);
        skeleton.offerComponent(event1);
    }

    // 2 components stop offering
    {
        EXPECT_CALL(mockEvent0, StopOffer);
        EXPECT_CALL(mockEvent1, StopOffer);
        skeleton.stopOfferComponent(event0);
        skeleton.stopOfferComponent(event1);
    }
}

/// @addtogroup SkeletonWithMethods_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to ProcessNextMethodCall**
///
/// **Test Steps**
///  1. Check that ProcessNextMethodCall is redirected to the our vendor specific implementation.
///
/// **Expected Result**
///  MethodQueue's ProcessNextMethodCall is invoked without failure.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00199_1]}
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
///  1. Check the signature of E2EErrorHandler.
///  2. Check that E2EErrorHandler can be called.
///
/// **Expected Result**
///  1. The method's name is "E2EErrorHandler" with the parameters 'ara::com::e2e::E2EErrorCode errorCode,
///     ara::com::e2e::DataID dataID, ara::com::e2e::MessageCounter messageCounter' and it has a void return type.
///     The method can be overriden with an 'override' keyword without compilation errors (which means it is virtual).
///  2. The E2EErrorHandler can be called without failure.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_10470_1]}
TEST_F(SkeletonWithMethods_UT, E2EErrorHandler)
{
    // Check the API
    using MethodTraits = function_traits<decltype(&SkeletonWithMethods<Methods>::E2EErrorHandler)>;
    EXPECT_EQ(MethodTraits().NArgs, 3);
    EXPECT_TRUE((is_same_v<MethodTraits::return_type, void>));
    EXPECT_TRUE((is_same_v<MethodTraits::arg<0>::type, ara::com::e2e::E2EErrorCode>));
    EXPECT_TRUE((is_same_v<MethodTraits::arg<1>::type, ara::com::e2e::DataID>));
    EXPECT_TRUE((is_same_v<MethodTraits::arg<2>::type, ara::com::e2e::MessageCounter>));

    // Check that override works without a compilation error
    class TestOverride : public SkeletonWithMethods<Methods>
    {
        void E2EErrorHandler(ara::com::e2e::E2EErrorCode, ara::com::e2e::DataID, ara::com::e2e::MessageCounter) override;
    };

    // Check that E2EErrorHandler can be called
    skeleton.E2EErrorHandler({}, {}, {});
}

} // namespace testing
} // namespace com
